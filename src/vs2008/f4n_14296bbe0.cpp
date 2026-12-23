#include "f4_common.h"

struct HINSTANCE_14296bbe0;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

extern "C" HINSTANCE_14296bbe0* __cdecl nvLoadLibraryExW(const wchar_t* pszFileName, int bReserved, unsigned long dwFlags);

// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* FUN_14296c930(const char* pszString);

// src: PC_PDB_2019 0x14296bbe0 (ANSI form of nvLoadLibraryExW)
extern "C" HINSTANCE_14296bbe0* __cdecl nvLoadLibraryExA(const char* pszFileName, int bReserved, unsigned long dwFlags)
{
    HINSTANCE_14296bbe0* hResult = 0;
    wchar_t* pszWideFileName = 0;

    if (pszFileName == 0)
    {
        SetLastError(0x57);
        return 0;
    }

    pszWideFileName = FUN_14296c930(pszFileName);
    if (pszWideFileName != 0)
    {
        hResult = nvLoadLibraryExW(pszWideFileName, bReserved, dwFlags);
    }

    LocalFree(pszWideFileName);
    return hResult;
}
