#include "f4_common.h"
extern "C" int __cdecl isalpha(int c);   // the statically linked CRT copy

// src: reasoned name (nvapi secure-load helpers: is the module name a full path?)
int FUN_14296ca70(const wchar_t* pszFileName)
{
    if (pszFileName == 0)
    {
        return 0;
    }

    if (pszFileName[0] == 0x5c || pszFileName[0] == 0x2f)
    {
        return 1;
    }

    if (isalpha(pszFileName[0]) && pszFileName[1] == 0x3a && (pszFileName[2] == 0x5c || pszFileName[2] == 0x2f))
    {
        return 1;
    }

    return 0;
}
