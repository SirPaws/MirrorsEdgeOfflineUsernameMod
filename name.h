#pragma once
#ifndef NAME_HEADER
#define NAME_HEADER

#define WIN32_LEAN_AND_MEAN 
#include <windows.h>

typedef struct STRINGA_ {
    DWORD length; // including the NULL byte
    CHAR text[];
} STRINGA;

typedef struct STRINGW_ {
    DWORD length;
    WCHAR text[];
} STRINGW;

void ReadyUserName(void);
void FreeUserName(void);
const STRINGA *const GetCurrentNameA(void);
const STRINGW *const GetCurrentNameW(void);

#endif // NAME_HEADER

