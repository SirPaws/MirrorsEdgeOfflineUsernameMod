#include "name.h"
#include <Lmcons.h>
#include <stdlib.h>

struct GLOBAL_NAME_ { 
    BOOLEAN isWide;
    union {
        STRINGA stra;
        STRINGW strw;
    };
} *GblLoadedName = NULL;

void FreeUserName(void) {
    if (GblLoadedName) free(GblLoadedName);
    GblLoadedName = NULL;
}

void ReadyUserName(void) {
        HMODULE currentModule = NULL;
        GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)ReadyUserName, &currentModule);

        WCHAR moduleFileNameBuffer[MAX_PATH];
        GetModuleFileNameW(currentModule, moduleFileNameBuffer, (sizeof moduleFileNameBuffer)/(sizeof moduleFileNameBuffer[0]));

        WCHAR iniPath[MAX_PATH] = {0};

        if (wcsrchr(moduleFileNameBuffer, L'\\'))
        {
            wcsncpy_s(iniPath, MAX_PATH, moduleFileNameBuffer, (wcsrchr(moduleFileNameBuffer, L'\\') + 1) - moduleFileNameBuffer);
            wcscat_s(iniPath, MAX_PATH, L"user.ini");
        }

        WCHAR userName[UNLEN + 1] = { 0 };
        GetPrivateProfileStringW(L"mirrors-edge", L"name", L"", userName, (sizeof userName)/(sizeof userName[0]), iniPath);

        struct GLOBAL_NAME_* newGlobal = malloc(sizeof * newGlobal + (UNLEN + 1)*sizeof(WCHAR));
        if (!newGlobal) return;

        newGlobal->isWide = TRUE;
        newGlobal->strw.length = wcslen(userName);
        memmove(newGlobal->strw.text, userName, UNLEN*sizeof(WCHAR));
        newGlobal->strw.text[UNLEN] = '\0';
        GblLoadedName = newGlobal;
}

const STRINGA *const GetCurrentNameA(void) {
    if (GblLoadedName == NULL) return NULL;
    if (!GblLoadedName->isWide)
        return &GblLoadedName->stra;

    BOOL usedDefault = FALSE;
    char defaultCharacter[] = "?";
    int multibyteLength = WideCharToMultiByte(0, 0, GblLoadedName->strw.text, GblLoadedName->strw.length, NULL, 0, defaultCharacter, &usedDefault);
    struct GLOBAL_NAME_* newGlobal = malloc(sizeof * newGlobal + multibyteLength + 1);
    if (!newGlobal) return NULL;

    newGlobal->isWide = FALSE;
    newGlobal->stra.length  = multibyteLength + 1;
    WideCharToMultiByte(0, 0, GblLoadedName->strw.text, GblLoadedName->strw.length, newGlobal->stra.text, multibyteLength + 1, defaultCharacter, &usedDefault);
    newGlobal->stra.text[multibyteLength] = '\0';

    free(GblLoadedName);
    GblLoadedName = newGlobal;
    return &GblLoadedName->stra;
}

const STRINGW *const GetCurrentNameW(void) {
    if (GblLoadedName == NULL) return NULL;
    if (GblLoadedName->isWide)
        return &GblLoadedName->strw;

    char defaultCharacter[] = "?";
    BOOL usedDefault = FALSE;
    int wideLength = MultiByteToWideChar(0, 0, GblLoadedName->stra.text, GblLoadedName->stra.length, NULL, 0);
    struct GLOBAL_NAME_* newGlobal = malloc(sizeof * newGlobal + ((wideLength + 1) * sizeof(WCHAR)));
    if (!newGlobal) return NULL;

    newGlobal->isWide = TRUE;
    newGlobal->stra.length = wideLength + 1;
    MultiByteToWideChar(0, 0, GblLoadedName->stra.text, GblLoadedName->stra.length, newGlobal->strw.text, wideLength + 1);
    newGlobal->strw.text[wideLength] = L'\0';

    free(GblLoadedName);
    GblLoadedName = newGlobal;
    return &GblLoadedName->strw;
}
