#include <Windows.h>

static_assert(_WIN32); // BZR is 32 bit

BOOL APIENTRY DllMain(HMODULE,
    DWORD  ul_reason_for_call,
    LPVOID
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        // No DisableThreadLibraryCalls: the static CRT (/MT) needs the thread
        // notifications to set up and free its per-thread data.
        break;
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}