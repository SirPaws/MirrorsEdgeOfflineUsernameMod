#pragma once
#ifndef NAME_HOOK_HEADER
#define NAME_HOOK_HEADER

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

BOOL HookGetUserNameFunctions(void);
BOOL UnhookGetUserNameFunctions(void);

#endif // NAME_HOOK_HEADER
