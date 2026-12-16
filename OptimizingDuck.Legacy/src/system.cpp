#include "system.h"

#include <objbase.h>
#include <shlobj.h>
#include <srrestoreptapi.h>

#include <cstdio>

namespace od {
namespace {

typedef BOOL(WINAPI* IsWow64ProcessFn)(HANDLE, PBOOL);
typedef BOOL(WINAPI* SRSetRestorePointWFn)(PRESTOREPOINTINFOW, PSTATEMGRSTATUS);

// GetProcAddress returns a generic pointer; going through void* avoids the
// incompatible-function-cast warning without changing behavior.
template <typename Fn>
Fn Resolve(HMODULE module, const char* name) {
    if (!module)
        return nullptr;
    return reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(module, name)));
}

bool IsRunningUnderWow64() {
    // IsWow64Process exists from XP SP2; resolve it at run time to stay loadable everywhere.
    HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
    IsWow64ProcessFn fn = Resolve<IsWow64ProcessFn>(kernel, "IsWow64Process");
    BOOL wow64 = FALSE;
    return fn && fn(GetCurrentProcess(), &wow64) && wow64;
}

REGSAM NativeView(REGSAM access) {
    static const bool wow64 = IsRunningUnderWow64();
    return wow64 ? (access | KEY_WOW64_64KEY) : access;
}

SRSetRestorePointWFn LoadRestoreApi() {
    static HMODULE module = LoadLibraryW(L"srclient.dll");
    return Resolve<SRSetRestorePointWFn>(module, "SRSetRestorePointW");
}

}  // namespace

OsInfo DetectOs() {
    OsInfo info;
    OSVERSIONINFOEXW version = {};
    version.dwOSVersionInfoSize = sizeof(version);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
    // Without a Windows 8+ entry in the manifest, Windows 8 and later report 6.2,
    // which is exactly what marks them as "use the regular OptimizingDuck".
    GetVersionExW(reinterpret_cast<OSVERSIONINFOW*>(&version));
#pragma GCC diagnostic pop
    info.major = version.dwMajorVersion;
    info.minor = version.dwMinorVersion;
    info.build = version.dwBuildNumber;
    info.servicePack = version.wServicePackMajor;
    info.is64BitWindows = IsRunningUnderWow64();

    const wchar_t* name = L"Windows";
    if (info.major == 5 && info.minor >= 1) {
        info.mask = OS_XP;
        name = info.minor == 1 ? L"Windows XP" : L"Windows XP x64 / Server 2003";
    } else if (info.major == 6 && info.minor == 0) {
        info.mask = OS_VISTA;
        name = L"Windows Vista";
    } else if (info.major == 6 && info.minor == 1) {
        info.mask = OS_7;
        name = L"Windows 7";
    }

    wchar_t buffer[128];
    if (info.servicePack > 0)
        swprintf(buffer, 128, L"%ls SP%u (Build %lu, %ls)", name, info.servicePack,
                 info.build, info.is64BitWindows ? L"64-bit" : L"32-bit");
    else
        swprintf(buffer, 128, L"%ls (Build %lu, %ls)", name, info.build,
                 info.is64BitWindows ? L"64-bit" : L"32-bit");
    info.displayName = buffer;
    return info;
}

bool ReadRaw(HKEY root, const wchar_t* path, const wchar_t* name, RawValue& out) {
    out = RawValue();
    HKEY key = nullptr;
    LONG status = RegOpenKeyExW(root, path, 0, NativeView(KEY_QUERY_VALUE), &key);
    if (status == ERROR_FILE_NOT_FOUND)
        return true;  // missing key: the value simply does not exist
    if (status != ERROR_SUCCESS)
        return false;

    DWORD type = REG_NONE;
    DWORD size = 0;
    status = RegQueryValueExW(key, name, nullptr, &type, nullptr, &size);
    if (status == ERROR_SUCCESS) {
        out.data.resize(size);
        status = RegQueryValueExW(key, name, nullptr, &type,
                                  size ? out.data.data() : nullptr, &size);
        out.data.resize(size);
    }
    RegCloseKey(key);

    if (status == ERROR_FILE_NOT_FOUND)
        return true;
    if (status != ERROR_SUCCESS)
        return false;
    out.exists = true;
    out.type = type;
    return true;
}

bool WriteRaw(HKEY root, const wchar_t* path, const wchar_t* name, const RawValue& value) {
    if (!value.exists) {
        HKEY key = nullptr;
        LONG status = RegOpenKeyExW(root, path, 0, NativeView(KEY_SET_VALUE), &key);
        if (status == ERROR_FILE_NOT_FOUND)
            return true;
        if (status != ERROR_SUCCESS)
            return false;
        status = RegDeleteValueW(key, name);
        RegCloseKey(key);
        return status == ERROR_SUCCESS || status == ERROR_FILE_NOT_FOUND;
    }

    HKEY key = nullptr;
    LONG status = RegCreateKeyExW(root, path, 0, nullptr, REG_OPTION_NON_VOLATILE,
                                  NativeView(KEY_SET_VALUE), nullptr, &key, nullptr);
    if (status != ERROR_SUCCESS)
        return false;
    status = RegSetValueExW(key, name, 0, value.type,
                            value.data.empty() ? nullptr : value.data.data(),
                            static_cast<DWORD>(value.data.size()));
    RegCloseKey(key);
    return status == ERROR_SUCCESS;
}

bool WriteDword(HKEY root, const wchar_t* path, const wchar_t* name, DWORD value) {
    RawValue raw;
    raw.exists = true;
    raw.type = REG_DWORD;
    const BYTE* bytes = reinterpret_cast<const BYTE*>(&value);
    raw.data.assign(bytes, bytes + sizeof(value));
    return WriteRaw(root, path, name, raw);
}

bool WriteString(HKEY root, const wchar_t* path, const wchar_t* name, const wchar_t* value) {
    RawValue raw;
    raw.exists = true;
    raw.type = REG_SZ;
    const BYTE* bytes = reinterpret_cast<const BYTE*>(value);
    raw.data.assign(bytes, bytes + (wcslen(value) + 1) * sizeof(wchar_t));
    return WriteRaw(root, path, name, raw);
}

ServiceQuery GetServiceStartType(const wchar_t* service, DWORD& startType) {
    SC_HANDLE manager = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (!manager)
        return ServiceQuery::Error;
    SC_HANDLE handle = OpenServiceW(manager, service, SERVICE_QUERY_CONFIG);
    if (!handle) {
        DWORD error = GetLastError();
        CloseServiceHandle(manager);
        return error == ERROR_SERVICE_DOES_NOT_EXIST ? ServiceQuery::Missing : ServiceQuery::Error;
    }

    DWORD needed = 0;
    QueryServiceConfigW(handle, nullptr, 0, &needed);
    std::vector<BYTE> buffer(needed ? needed : sizeof(QUERY_SERVICE_CONFIGW));
    QUERY_SERVICE_CONFIGW* config = reinterpret_cast<QUERY_SERVICE_CONFIGW*>(buffer.data());
    bool ok = QueryServiceConfigW(handle, config, static_cast<DWORD>(buffer.size()), &needed);
    if (ok)
        startType = config->dwStartType;
    CloseServiceHandle(handle);
    CloseServiceHandle(manager);
    return ok ? ServiceQuery::Ok : ServiceQuery::Error;
}

bool SetServiceStartType(const wchar_t* service, DWORD startType) {
    SC_HANDLE manager = OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT);
    if (!manager)
        return false;
    SC_HANDLE handle = OpenServiceW(manager, service, SERVICE_CHANGE_CONFIG);
    bool ok = handle && ChangeServiceConfigW(handle, SERVICE_NO_CHANGE, startType,
                                             SERVICE_NO_CHANGE, nullptr, nullptr, nullptr,
                                             nullptr, nullptr, nullptr, nullptr);
    if (handle)
        CloseServiceHandle(handle);
    CloseServiceHandle(manager);
    return ok;
}

bool IsElevated() {
    return IsUserAnAdmin() != FALSE;
}

bool BeginRestorePoint(const wchar_t* description, INT64& sequence) {
    SRSetRestorePointWFn setRestorePoint = LoadRestoreApi();
    if (!setRestorePoint)
        return false;

    RESTOREPOINTINFOW info = {};
    info.dwEventType = BEGIN_SYSTEM_CHANGE;
    info.dwRestorePtType = MODIFY_SETTINGS;
    lstrcpynW(info.szDescription, description, MAX_DESC_W);
    STATEMGRSTATUS status = {};
    if (!setRestorePoint(&info, &status))
        return false;
    sequence = status.llSequenceNumber;
    return true;
}

void EndRestorePoint(INT64 sequence, bool success) {
    SRSetRestorePointWFn setRestorePoint = LoadRestoreApi();
    if (!setRestorePoint)
        return;
    RESTOREPOINTINFOW info = {};
    info.dwEventType = END_SYSTEM_CHANGE;
    info.dwRestorePtType = success ? MODIFY_SETTINGS : CANCELLED_OPERATION;
    info.llSequenceNumber = sequence;
    STATEMGRSTATUS status = {};
    setRestorePoint(&info, &status);
}

std::wstring ToHex(const std::vector<BYTE>& data) {
    static const wchar_t digits[] = L"0123456789abcdef";
    std::wstring text;
    text.reserve(data.size() * 2);
    for (BYTE b : data) {
        text.push_back(digits[b >> 4]);
        text.push_back(digits[b & 0x0f]);
    }
    return text;
}

std::vector<BYTE> FromHex(const std::wstring& text) {
    auto nibble = [](wchar_t c) -> int {
        if (c >= L'0' && c <= L'9')
            return c - L'0';
        if (c >= L'a' && c <= L'f')
            return c - L'a' + 10;
        if (c >= L'A' && c <= L'F')
            return c - L'A' + 10;
        return 0;
    };
    std::vector<BYTE> data;
    for (size_t i = 0; i + 1 < text.size(); i += 2)
        data.push_back(static_cast<BYTE>((nibble(text[i]) << 4) | nibble(text[i + 1])));
    return data;
}

}  // namespace od
