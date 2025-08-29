#include "name_hook.h"
#include "name.h"
#include "MinHook.h"

typedef BOOL (WINAPI GETUSERNAMEA)(LPSTR   lpBuffer, LPDWORD pcbBuffer);
typedef BOOL (WINAPI GETUSERNAMEW)(LPWSTR  lpBuffer, LPDWORD pcbBuffer);

GETUSERNAMEA* OrigGetUserNameA = NULL;
GETUSERNAMEW* OrigGetUserNameW = NULL;

BOOL WINAPI HookedGetUserNameA(LPSTR   lpBuffer, LPDWORD pcbBuffer) {
    const STRINGA* const stra = GetCurrentNameA();
    if (!stra)
        return OrigGetUserNameA(lpBuffer, pcbBuffer);

    if (*pcbBuffer < stra->length) {
        if (MessageBox(NULL, TEXT("GetUserNameA failed!"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST)) {
            (void)0;
        }
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        return FALSE;
    }

    memcpy(lpBuffer, stra->text, stra->length * sizeof(CHAR));
    *pcbBuffer = stra->length;
    return TRUE;
}

BOOL WINAPI HookedGetUserNameW(LPWSTR  lpBuffer, LPDWORD pcbBuffer) {
    const STRINGW *const strw = GetCurrentNameW();
    if (!strw)
        return OrigGetUserNameW(lpBuffer, pcbBuffer);
    

    if (*pcbBuffer < strw->length) {
        SetLastError(ERROR_INSUFFICIENT_BUFFER);
        if (MessageBox(NULL, TEXT("GetUserNameW failed!"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST)) {
            (void)0;
        }
        return FALSE;
    }

    memcpy(lpBuffer, strw->text, strw->length * sizeof(WCHAR));
    *pcbBuffer = strw->length;
    return TRUE;

    // if (OrigGetUserNameW)
    //     return OrigGetUserNameW(lpBuffer, pcbBuffer);
    // else return FALSE;
}

BOOL HookGetUserNameFunctions(void) {
    // Using MinHook because fuck writing this from scratch
    if (MH_Initialize() != MH_OK)
    {
        MessageBox(NULL, TEXT("Unable initialize MinHook"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST);
        return FALSE;
    }
    
    if (MH_CreateHook(&GetUserNameA, &HookedGetUserNameA, &OrigGetUserNameA) != MH_OK) {
        MessageBox(NULL, TEXT("Unable to create hook for GetUserNameA"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST);
        return FALSE;
    }
    if (MH_CreateHook(&GetUserNameW, &HookedGetUserNameW, &OrigGetUserNameW) != MH_OK) {
        MessageBox(NULL, TEXT("Unable to create hook for GetUserNameW"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST);
        return FALSE;
    }
    if (MH_EnableHook(&GetUserNameA) != MH_OK) {
        MessageBox(NULL, TEXT("Unable to enable hook for GetUserNameA"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST);
        return FALSE;
    }
    if (MH_EnableHook(&GetUserNameW) != MH_OK) {
        MessageBox(NULL, TEXT("Unable to enable hook for GetUserNameW"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST);
        return FALSE;
    }
    return TRUE;
}

BOOL UnhookGetUserNameFunctions(void) {
    if (MH_DisableHook(&GetUserNameW) != MH_OK) {
        MessageBox(NULL, TEXT("Unable to disable hook for GetUserNameW"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST);
        return FALSE;
    }
    if (MH_DisableHook(&GetUserNameA) != MH_OK) {
        MessageBox(NULL, TEXT("Unable to disable hook for GetUserNameA"), TEXT("Hook Error!"), MB_ICONERROR | MB_OK | MB_TOPMOST);
        return FALSE;
    }
    MH_Uninitialize();
    return TRUE;
}


