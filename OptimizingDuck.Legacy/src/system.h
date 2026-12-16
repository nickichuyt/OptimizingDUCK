// Low-level Windows access for the legacy edition. Uses only APIs that exist on
// Windows XP SP2 and later so the same 32-bit binary runs on XP, Vista and 7.
#pragma once

#include <windows.h>

#include <string>
#include <vector>

namespace od {

enum OsMask : unsigned {
    OS_XP = 1u << 0,     // 5.1 and 5.2 (XP x64 / Server 2003)
    OS_VISTA = 1u << 1,  // 6.0
    OS_7 = 1u << 2,      // 6.1
    OS_ALL = OS_XP | OS_VISTA | OS_7,
};

struct OsInfo {
    DWORD major = 0;
    DWORD minor = 0;
    DWORD build = 0;
    WORD servicePack = 0;
    bool is64BitWindows = false;
    unsigned mask = 0;  // 0 = not a supported legacy Windows
    std::wstring displayName;
};

OsInfo DetectOs();

// A raw registry value as stored, used for exact backups and restores.
struct RawValue {
    bool exists = false;
    DWORD type = REG_NONE;
    std::vector<BYTE> data;
};

// All registry access opens the native view: on 64-bit Windows 7 a 32-bit
// process would otherwise be redirected to WOW6432Node and change nothing.
bool ReadRaw(HKEY root, const wchar_t* path, const wchar_t* name, RawValue& out);
bool WriteRaw(HKEY root, const wchar_t* path, const wchar_t* name, const RawValue& value);
bool WriteDword(HKEY root, const wchar_t* path, const wchar_t* name, DWORD value);
bool WriteString(HKEY root, const wchar_t* path, const wchar_t* name, const wchar_t* value);

enum class ServiceQuery { Ok, Missing, Error };
ServiceQuery GetServiceStartType(const wchar_t* service, DWORD& startType);
bool SetServiceStartType(const wchar_t* service, DWORD startType);

bool IsElevated();

// Creates a System Restore point. Returns false when System Restore is off or fails.
bool BeginRestorePoint(const wchar_t* description, INT64& sequence);
void EndRestorePoint(INT64 sequence, bool success);

std::wstring ToHex(const std::vector<BYTE>& data);
std::vector<BYTE> FromHex(const std::wstring& text);

}  // namespace od
