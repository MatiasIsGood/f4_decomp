#include "f4_common.h"

struct HINSTANCE_14296b600;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) HINSTANCE_14296b600* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);

// Does the name contain a path separator?
int FUN_14296c9f0(const wchar_t* pszPath);
// Builds the LocalAlloc'd full path of a module in the system directory
wchar_t* FUN_14296c800(const wchar_t* pszModuleName);

// src: PC_PDB_2019 0x14296b600 (loads a module by bare name from the system directory only)
extern "C" HINSTANCE_14296b600* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags)
{
    HINSTANCE_14296b600* hResult = 0;
    wchar_t* pszWideFileName;

    SetLastError(0);

    if (FUN_14296c9f0(pszFileName))
    {
        SetLastError(0xa0);
    }
    else
    {
        pszWideFileName = FUN_14296c800(pszFileName);
        if (!pszFileName || pszWideFileName)
        {
            hResult = LoadLibraryExW(pszWideFileName, 0, dwFlags & 0xffffe0f7);
        }

        LocalFree(pszWideFileName);
    }

    return hResult;
}
