#include "f4_common.h"

struct HINSTANCE_14296c3c0;
struct HWND_14296c3c0;

typedef HINSTANCE_14296c3c0* (__stdcall* ShellExecuteA_14296c3c0)(HWND_14296c3c0* hwnd, const char* lpOperation,
    const char* lpFile, const char* lpParameters, const char* lpDirectory, int nShowCmd);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c3c0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c3c0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int FUN_14296bd20(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* FUN_14296c930(const char* pszString);

extern const wchar_t DAT_1438cc238[];                    // L"shell32.dll"
extern HINSTANCE_14296c3c0* DAT_146736018;               // shell32, loaded on first use
extern ShellExecuteA_14296c3c0 DAT_1467360c8;            // its ShellExecuteA

// src: PC_PDB_2019 0x14296c3c0 (ShellExecuteA after the secure-load checks)
extern "C" HINSTANCE_14296c3c0* __cdecl nvShellExecuteA(HWND_14296c3c0* hwnd, const char* lpOperation, const char* lpFile,
    const char* lpParameters, const char* lpDirectory, int nShowCmd, unsigned long dwSecureFlags)
{
    wchar_t* pszWideApplicationName = 0;
    wchar_t* pszWideCommandLine = 0;

    SetLastError(0);

    if (lpFile)
    {
        pszWideApplicationName = FUN_14296c930(lpFile);
    }
    if (lpParameters)
    {
        pszWideCommandLine = FUN_14296c930(lpParameters);
    }

    if (!FUN_14296bd20(pszWideApplicationName, pszWideCommandLine, dwSecureFlags))
    {
        LocalFree(pszWideApplicationName);
        LocalFree(pszWideCommandLine);
        return 0;
    }

    LocalFree(pszWideApplicationName);
    LocalFree(pszWideCommandLine);

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = nvLoadSystemLibraryExW(DAT_1438cc238, 0);
        if (DAT_146736018 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360c8 == 0)
    {
        DAT_1467360c8 = (ShellExecuteA_14296c3c0)GetProcAddress(DAT_146736018, "ShellExecuteA");
        if (DAT_1467360c8 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360c8(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}
