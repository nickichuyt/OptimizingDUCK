// Windows XP compatibility shims.
//
// GCC 13's static libgcc (gthr-win32.o, pulled in by libstdc++'s exception allocator)
// imports GetThreadId, which only exists from Windows Vista. An import that the XP
// loader cannot resolve stops the whole program from starting, so this file defines
// the import slot itself and forwards to the real function when Windows has it.
#include <windows.h>

namespace {

typedef DWORD(WINAPI* GetThreadIdFn)(HANDLE);

DWORD WINAPI GetThreadIdCompat(HANDLE thread) {
    static GetThreadIdFn real = reinterpret_cast<GetThreadIdFn>(reinterpret_cast<void*>(
        GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadId")));
    if (real)
        return real(thread);
    // XP: this single-threaded app only ever asks about its own thread.
    return thread == GetCurrentThread() ? GetCurrentThreadId() : 0;
}

}  // namespace

extern "C" {
// Linked before libkernel32.a, so the linker uses this slot instead of the DLL import.
void* gGetThreadIdImport __asm__("__imp__GetThreadId@4") =
    reinterpret_cast<void*>(&GetThreadIdCompat);
}
