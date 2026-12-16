#include "tweaks.h"

#include <shlobj.h>

#include <cstdio>
#include <cwchar>
#include <string>

namespace od {
namespace {

const wchar_t* const kAdvanced = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
const wchar_t* const kExplorerPolicies =
    L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\Explorer";
const wchar_t* const kFileSystem = L"SYSTEM\\CurrentControlSet\\Control\\FileSystem";

RegTarget Dword(HKEY root, const wchar_t* path, const wchar_t* name, DWORD value) {
    return RegTarget{root, path, name, REG_DWORD, value, nullptr};
}

RegTarget Text(HKEY root, const wchar_t* path, const wchar_t* name, const wchar_t* value) {
    return RegTarget{root, path, name, REG_SZ, 0, value};
}

std::vector<Tweak> BuildTweaks() {
    std::vector<Tweak> t;

    t.push_back({L"ShowFileExtensions", OS_ALL, Risk::Safe, true, T_FILE_EXT_NAME,
                 T_FILE_EXT_DESC, {Dword(HKEY_CURRENT_USER, kAdvanced, L"HideFileExt", 0)}, {}});

    t.push_back({L"ShowHiddenFiles", OS_ALL, Risk::Safe, false, T_HIDDEN_NAME, T_HIDDEN_DESC,
                 {Dword(HKEY_CURRENT_USER, kAdvanced, L"Hidden", 1)}, {}});

    t.push_back({L"ShowFullPath", OS_ALL, Risk::Safe, false, T_FULL_PATH_NAME,
                 T_FULL_PATH_DESC,
                 {Dword(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\CabinetState",
                        L"FullPath", 1)},
                 {}});

    // 0xFF covers every drive type. On XP the full effect needs update KB967715.
    t.push_back({L"DisableAutoRun", OS_ALL, Risk::Safe, true, T_AUTORUN_NAME, T_AUTORUN_DESC,
                 {Dword(HKEY_LOCAL_MACHINE, kExplorerPolicies, L"NoDriveTypeAutoRun", 0xFF),
                  Dword(HKEY_LOCAL_MACHINE, kExplorerPolicies, L"NoAutorun", 1)},
                 {}});

    t.push_back({L"FasterMenus", OS_ALL, Risk::Safe, true, T_MENU_DELAY_NAME,
                 T_MENU_DELAY_DESC,
                 {Text(HKEY_CURRENT_USER, L"Control Panel\\Desktop", L"MenuShowDelay", L"100")},
                 {}});

    // 2 = "Adjust for best performance" in System Properties.
    t.push_back({L"BestPerformanceVisuals", OS_ALL, Risk::Safe, false, T_VISUAL_FX_NAME,
                 T_VISUAL_FX_DESC,
                 {Dword(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\VisualEffects",
                        L"VisualFXSetting", 2)},
                 {}});

    t.push_back({L"DisableErrorReportingXp", OS_XP, Risk::Safe, true, T_ERROR_REPORTING_NAME,
                 T_ERROR_REPORTING_DESC,
                 {Dword(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\PCHealth\\ErrorReporting",
                        L"DoReport", 0),
                  Dword(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\PCHealth\\ErrorReporting",
                        L"ShowUI", 0)},
                 {}});

    t.push_back({L"DisableErrorReporting", OS_VISTA | OS_7, Risk::Safe, true,
                 T_ERROR_REPORTING_NAME, T_ERROR_REPORTING_DESC,
                 {Dword(HKEY_LOCAL_MACHINE,
                        L"SOFTWARE\\Microsoft\\Windows\\Windows Error Reporting", L"Disabled", 1)},
                 {}});

    t.push_back({L"DisableCeip", OS_VISTA | OS_7, Risk::Safe, true, T_CEIP_NAME, T_CEIP_DESC,
                 {Dword(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Policies\\Microsoft\\SQMClient\\Windows",
                        L"CEIPEnable", 0)},
                 {}});

    t.push_back({L"DisableRemoteAssistance", OS_ALL, Risk::Safe, true, T_REMOTE_ASSIST_NAME,
                 T_REMOTE_ASSIST_DESC,
                 {Dword(HKEY_LOCAL_MACHINE,
                        L"SYSTEM\\CurrentControlSet\\Control\\Remote Assistance",
                        L"fAllowToGetHelp", 0)},
                 {}});

    t.push_back({L"DisableRemoteRegistry", OS_ALL, Risk::Safe, true, T_REMOTE_REGISTRY_NAME,
                 T_REMOTE_REGISTRY_DESC, {}, {{L"RemoteRegistry", SERVICE_DISABLED}}});

    // XP ships the Indexing Service (CiSvc); Vista and 7 use Windows Search (WSearch).
    t.push_back({L"DisableIndexing", OS_ALL, Risk::Moderate, false, T_INDEXING_NAME,
                 T_INDEXING_DESC, {},
                 {{L"CiSvc", SERVICE_DISABLED}, {L"WSearch", SERVICE_DISABLED}}});

    t.push_back({L"DisableLastAccess", OS_ALL, Risk::Safe, true, T_LAST_ACCESS_NAME,
                 T_LAST_ACCESS_DESC,
                 {Dword(HKEY_LOCAL_MACHINE, kFileSystem, L"NtfsDisableLastAccessUpdate", 1)},
                 {}});

    t.push_back({L"Disable8dot3", OS_ALL, Risk::Moderate, false, T_8DOT3_NAME, T_8DOT3_DESC,
                 {Dword(HKEY_LOCAL_MACHINE, kFileSystem, L"NtfsDisable8dot3NameCreation", 1)},
                 {}});

    t.push_back({L"NoAutoRebootForUpdates", OS_ALL, Risk::Safe, true, T_UPDATE_REBOOT_NAME,
                 T_UPDATE_REBOOT_DESC,
                 {Dword(HKEY_LOCAL_MACHINE,
                        L"SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsUpdate\\AU",
                        L"NoAutoRebootWithLoggedOnUsers", 1)},
                 {}});

    t.push_back({L"DisableBalloonTips", OS_ALL, Risk::Safe, false, T_BALLOON_NAME,
                 T_BALLOON_DESC, {Dword(HKEY_CURRENT_USER, kAdvanced, L"EnableBalloonTips", 0)},
                 {}});

    t.push_back({L"DisableWindowsMessenger", OS_XP, Risk::Safe, true, T_MESSENGER_NAME,
                 T_MESSENGER_DESC,
                 {Dword(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Policies\\Microsoft\\Messenger\\Client",
                        L"PreventRun", 1),
                  Dword(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Policies\\Microsoft\\Messenger\\Client",
                        L"PreventAutoRun", 1)},
                 {}});

    t.push_back({L"DisableDesktopCleanupWizard", OS_XP, Risk::Safe, true, T_CLEANUP_WIZ_NAME,
                 T_CLEANUP_WIZ_DESC,
                 {Dword(HKEY_CURRENT_USER,
                        L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Desktop\\CleanupWiz",
                        L"NoRun", 1)},
                 {}});

    t.push_back({L"DisableAeroShake", OS_7, Risk::Safe, false, T_AERO_SHAKE_NAME,
                 T_AERO_SHAKE_DESC,
                 {Dword(HKEY_CURRENT_USER, L"Software\\Policies\\Microsoft\\Windows\\Explorer",
                        L"NoWindowMinimizingShortcuts", 1)},
                 {}});

    t.push_back({L"DisablePagingExecutive", OS_ALL, Risk::Moderate, false, T_PAGING_EXEC_NAME,
                 T_PAGING_EXEC_DESC,
                 {Dword(HKEY_LOCAL_MACHINE,
                        L"SYSTEM\\CurrentControlSet\\Control\\Session Manager\\Memory Management",
                        L"DisablePagingExecutive", 1)},
                 {}});

    return t;
}

RawValue TargetToRaw(const RegTarget& target) {
    RawValue raw;
    raw.exists = true;
    raw.type = target.type;
    if (target.type == REG_DWORD) {
        const BYTE* bytes = reinterpret_cast<const BYTE*>(&target.dword);
        raw.data.assign(bytes, bytes + sizeof(DWORD));
    } else {
        const BYTE* bytes = reinterpret_cast<const BYTE*>(target.text);
        raw.data.assign(bytes, bytes + (wcslen(target.text) + 1) * sizeof(wchar_t));
    }
    return raw;
}

std::wstring AsString(const RawValue& value) {
    std::wstring text(reinterpret_cast<const wchar_t*>(value.data.data()),
                      value.data.size() / sizeof(wchar_t));
    while (!text.empty() && text.back() == L'\0')
        text.pop_back();
    return text;
}

bool Matches(const RawValue& actual, const RegTarget& target) {
    if (!actual.exists)
        return false;
    if (target.type == REG_DWORD)
        return actual.type == REG_DWORD && actual.data.size() == sizeof(DWORD) &&
               *reinterpret_cast<const DWORD*>(actual.data.data()) == target.dword;
    return (actual.type == REG_SZ || actual.type == REG_EXPAND_SZ) &&
           AsString(actual) == target.text;
}

// Backups live machine-wide because most tweaks change HKLM.
const std::wstring& BackupFile() {
    static std::wstring path;
    if (path.empty()) {
        wchar_t base[MAX_PATH] = {};
        if (FAILED(SHGetFolderPathW(nullptr, CSIDL_COMMON_APPDATA | CSIDL_FLAG_CREATE, nullptr,
                                    0, base)))
            GetTempPathW(MAX_PATH, base);
        std::wstring dir = std::wstring(base) + L"\\OptimizingDuck";
        CreateDirectoryW(dir.c_str(), nullptr);
        dir += L"\\Legacy";
        CreateDirectoryW(dir.c_str(), nullptr);
        path = dir + L"\\backup.ini";
    }
    return path;
}

std::wstring ReadIni(const wchar_t* section, const std::wstring& key) {
    std::vector<wchar_t> buffer(32768);
    GetPrivateProfileStringW(section, key.c_str(), L"", buffer.data(),
                             static_cast<DWORD>(buffer.size()), BackupFile().c_str());
    return buffer.data();
}

bool WriteIni(const wchar_t* section, const std::wstring& key, const std::wstring& value) {
    return WritePrivateProfileStringW(section, key.c_str(), value.c_str(),
                                      BackupFile().c_str()) != FALSE;
}

std::wstring Key(wchar_t prefix, size_t index) {
    wchar_t buffer[16];
    swprintf(buffer, 16, L"%lc%u", prefix, static_cast<unsigned>(index));
    return buffer;
}

std::wstring EncodeRaw(const RawValue& value) {
    if (!value.exists)
        return L"absent";
    wchar_t prefix[16];
    swprintf(prefix, 16, L"%lu:", value.type);
    return prefix + ToHex(value.data);
}

bool DecodeRaw(const std::wstring& text, RawValue& value) {
    value = RawValue();
    if (text == L"absent")
        return true;
    size_t colon = text.find(L':');
    if (colon == std::wstring::npos)
        return false;
    value.exists = true;
    value.type = wcstoul(text.substr(0, colon).c_str(), nullptr, 10);
    value.data = FromHex(text.substr(colon + 1));
    return true;
}

bool SaveBackup(const Tweak& tweak) {
    // Read everything first: a tweak is never applied without a complete backup.
    std::vector<std::wstring> registry;
    for (const RegTarget& target : tweak.registry) {
        RawValue original;
        if (!ReadRaw(target.root, target.path, target.name, original))
            return false;
        registry.push_back(EncodeRaw(original));
    }
    std::vector<std::wstring> services;
    for (const ServiceTarget& service : tweak.services) {
        DWORD startType = 0;
        ServiceQuery query = GetServiceStartType(service.name, startType);
        if (query == ServiceQuery::Error)
            return false;
        services.push_back(query == ServiceQuery::Missing ? std::wstring(L"missing")
                                                          : std::to_wstring(startType));
    }

    bool ok = true;
    for (size_t i = 0; i < registry.size(); ++i)
        ok &= WriteIni(tweak.id, Key(L'r', i), registry[i]);
    for (size_t i = 0; i < services.size(); ++i)
        ok &= WriteIni(tweak.id, Key(L's', i), services[i]);
    // The marker goes last so a half-written backup is never mistaken for a complete one.
    return ok && WriteIni(tweak.id, L"saved", L"1");
}

}  // namespace

const std::vector<Tweak>& AllTweaks() {
    static const std::vector<Tweak> tweaks = BuildTweaks();
    return tweaks;
}

TweakState Probe(const Tweak& tweak) {
    bool all = true;
    for (const RegTarget& target : tweak.registry) {
        RawValue actual;
        if (!ReadRaw(target.root, target.path, target.name, actual))
            return TweakState::Unknown;
        all &= Matches(actual, target);
    }
    for (const ServiceTarget& service : tweak.services) {
        DWORD startType = 0;
        ServiceQuery query = GetServiceStartType(service.name, startType);
        if (query == ServiceQuery::Error)
            return TweakState::Unknown;
        if (query == ServiceQuery::Ok)
            all &= startType == service.startType;
    }
    return all ? TweakState::Applied : TweakState::NotApplied;
}

bool HasBackup(const Tweak& tweak) {
    return ReadIni(tweak.id, L"saved") == L"1";
}

bool Apply(const Tweak& tweak) {
    // Keep the first backup: re-applying must not overwrite the true originals.
    if (!HasBackup(tweak) && !SaveBackup(tweak))
        return false;

    bool ok = true;
    for (const RegTarget& target : tweak.registry)
        ok &= WriteRaw(target.root, target.path, target.name, TargetToRaw(target));
    for (const ServiceTarget& service : tweak.services) {
        DWORD current = 0;
        if (GetServiceStartType(service.name, current) == ServiceQuery::Ok &&
            current != service.startType)
            ok &= SetServiceStartType(service.name, service.startType);
    }
    return ok;
}

bool Undo(const Tweak& tweak) {
    if (!HasBackup(tweak))
        return false;

    bool ok = true;
    for (size_t i = 0; i < tweak.registry.size(); ++i) {
        const RegTarget& target = tweak.registry[i];
        RawValue original;
        if (!DecodeRaw(ReadIni(tweak.id, Key(L'r', i)), original)) {
            ok = false;
            continue;
        }
        ok &= WriteRaw(target.root, target.path, target.name, original);
    }
    for (size_t i = 0; i < tweak.services.size(); ++i) {
        std::wstring saved = ReadIni(tweak.id, Key(L's', i));
        if (saved == L"missing")
            continue;
        if (saved.empty()) {
            ok = false;
            continue;
        }
        ok &= SetServiceStartType(tweak.services[i].name, wcstoul(saved.c_str(), nullptr, 10));
    }

    // A failed restore keeps the backup so the user can try again.
    if (ok)
        WritePrivateProfileStringW(tweak.id, nullptr, nullptr, BackupFile().c_str());
    return ok;
}

}  // namespace od
