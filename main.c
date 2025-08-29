
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "name.h"
#include "name_hook.h"
#include "faked_dll.h"

HMODULE powrprof_dll;

BOOL WINAPI DllMain(HANDLE procHandle, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        // we're using a rather obscure library to hopefully not clash with any other, 
        // side loaded dlls, namely dxwrapper is one we're trying to avoid colliding with
        powrprof_dll = LoadLibrary(TEXT("C:\\Windows\\SysWOW64\\powrprof.dll"));
        if (powrprof_dll == NULL) {
            powrprof_dll = LoadLibrary(TEXT("C:\\Windows\\System32\\powrprof.dll"));
            if (powrprof_dll == NULL) {
                MessageBoxA(NULL, "unable to find host powrprof.dll", "Name Changer Error!", MB_ICONERROR | MB_OK | MB_TOPMOST);
                return FALSE;
            }
        }
        DLL_FUNCTIONS(INITIALIZE_DLL, powrprof_dll);

        ReadyUserName();
        if (HookGetUserNameFunctions() == FALSE) return FALSE;
    }
    else if (reason == DLL_PROCESS_DETACH) {
        FreeUserName();
        UnhookGetUserNameFunctions();
        FreeLibrary(powrprof_dll);
    }

    return TRUE;
}


