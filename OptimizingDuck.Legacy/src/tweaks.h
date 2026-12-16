#pragma once

#include <vector>

#include "strings.h"
#include "system.h"

namespace od {

enum class Risk { Safe, Moderate };

struct RegTarget {
    HKEY root;
    const wchar_t* path;
    const wchar_t* name;
    DWORD type;               // REG_DWORD or REG_SZ
    DWORD dword;              // used for REG_DWORD
    const wchar_t* text;      // used for REG_SZ
};

struct ServiceTarget {
    const wchar_t* name;
    DWORD startType;
};

struct Tweak {
    const wchar_t* id;  // stable key for the backup file; never rename
    unsigned osMask;
    Risk risk;
    bool recommended;
    StrId name;
    StrId description;
    std::vector<RegTarget> registry;
    std::vector<ServiceTarget> services;
};

enum class TweakState { Applied, NotApplied, Unknown };

const std::vector<Tweak>& AllTweaks();

TweakState Probe(const Tweak& tweak);

// Saves the original values once, then writes the targets. Returns false on any failure;
// the backup still allows undoing whatever was written.
bool Apply(const Tweak& tweak);

bool HasBackup(const Tweak& tweak);

// Restores the saved originals and removes the backup when every restore succeeded.
bool Undo(const Tweak& tweak);

}  // namespace od
