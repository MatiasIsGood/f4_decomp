#include "f4_common.h"

struct HINSTANCE_14296b710;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) HINSTANCE_14296b710* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);

// Checks that the module name is a full path
int FUN_14296ca70(const wchar_t* pszFileName);
// Checks that the module lies in a trusted location
int FUN_14296cb90(const wchar_t* pszFileName);

// src: PC_PDB_2019 0x14296b710 (loads a module only from a full path in a trusted location)
extern "C" HINSTANCE_14296b710* __cdecl nvLoadLibraryFromTrustedLocationExW(const wchar_t* pszFileName, unsigned long dwFlags)
{
    SetLastError(0);

    if (!FUN_14296ca70(pszFileName))
    {
        SetLastError(0xa0);
        return 0;
    }

    if (!FUN_14296cb90(pszFileName))
    {
        SetLastError(0xa1);
        return 0;
    }

    return LoadLibraryExW(pszFileName, 0, dwFlags & 0xffffe0f7);
}
