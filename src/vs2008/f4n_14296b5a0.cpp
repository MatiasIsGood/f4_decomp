#include "f4_common.h"

struct HINSTANCE_14296b5a0;

extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" HINSTANCE_14296b5a0* __cdecl nvGetSystemModuleHandleW(const wchar_t* pszModuleName);

// Converts an ANSI string to a LocalAlloc'd wide string (null for a null input or on failure)
wchar_t* FUN_14296c930(const char* pszString);

// src: PC_PDB_2019 0x14296b5a0 (ANSI form of nvGetSystemModuleHandleW)
extern "C" HINSTANCE_14296b5a0* __cdecl nvGetSystemModuleHandleA(const char* pszModuleName)
{
    HINSTANCE_14296b5a0* hResult = 0;
    wchar_t* pszWideFileName = FUN_14296c930(pszModuleName);

    if (!pszModuleName || pszWideFileName)
    {
        hResult = nvGetSystemModuleHandleW(pszWideFileName);
    }

    LocalFree(pszWideFileName);
    return hResult;
}
