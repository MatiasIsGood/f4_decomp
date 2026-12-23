#include "f4_common.h"

struct HINSTANCE_14296b520;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) HINSTANCE_14296b520* __stdcall GetModuleHandleW(const wchar_t* lpModuleName);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

// True when a path contains a backslash or slash
int FUN_14296c9f0(const wchar_t* pszPath);
// Builds the LocalAlloc'd full path of a module in the system directory
wchar_t* FUN_14296c800(const wchar_t* pszModuleName);

// src: PC_PDB_2019 0x14296b520 (handle of an already loaded system-directory module)
extern "C" HINSTANCE_14296b520* __cdecl nvGetSystemModuleHandleW(const wchar_t* pszModuleName)
{
    HINSTANCE_14296b520* hModule = 0;

    SetLastError(0);

    if (FUN_14296c9f0(pszModuleName))
    {
        SetLastError(0xa0);
    }
    else
    {
        wchar_t* pszFullPath = FUN_14296c800(pszModuleName);

        if (!pszModuleName || pszFullPath)
        {
            hModule = GetModuleHandleW(pszFullPath);
        }

        LocalFree(pszFullPath);
    }

    return hModule;
}
