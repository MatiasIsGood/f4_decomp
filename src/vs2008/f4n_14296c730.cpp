#include "f4_common.h"

struct HINSTANCE_14296c730;

struct SHELLEXECUTEINFOW_14296c730 {
    unsigned long cbSize;
    unsigned long fMask;
    void* hwnd;
    const wchar_t* lpVerb;
    const wchar_t* lpFile;          // 0x18
    const wchar_t* lpParameters;    // 0x20
};

typedef int (__stdcall* ShellExecuteExW_14296c730)(SHELLEXECUTEINFOW_14296c730* pExecInfo);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c730* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c730* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int FUN_14296bd20(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t DAT_1438cc2b0[];                    // L"shell32.dll"
extern HINSTANCE_14296c730* DAT_146736018;               // shell32, loaded on first use
extern ShellExecuteExW_14296c730 DAT_1467360e0;          // its ShellExecuteExW

// src: PC_PDB_2019 0x14296c730 (ShellExecuteExW after the secure-load checks)
extern "C" int __cdecl nvShellExecuteExW(SHELLEXECUTEINFOW_14296c730* pExecInfo, unsigned long dwSecureFlags)
{
    SetLastError(0);

    if (pExecInfo == 0)
    {
        SetLastError(0xa0);
        return 0;
    }

    if (!FUN_14296bd20(pExecInfo->lpFile, pExecInfo->lpParameters, dwSecureFlags))
    {
        return 0;
    }

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = nvLoadSystemLibraryExW(DAT_1438cc2b0, 0);
        if (DAT_146736018 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360e0 == 0)
    {
        DAT_1467360e0 = (ShellExecuteExW_14296c730)GetProcAddress(DAT_146736018, "ShellExecuteExW");
        if (DAT_1467360e0 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360e0(pExecInfo);
}
