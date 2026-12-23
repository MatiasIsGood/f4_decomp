#include "f4_common.h"

struct HINSTANCE_14296c510;
struct HWND_14296c510;

typedef HINSTANCE_14296c510* (__stdcall* ShellExecuteW_14296c510)(HWND_14296c510* hwnd, const wchar_t* lpOperation,
    const wchar_t* lpFile, const wchar_t* lpParameters, const wchar_t* lpDirectory, int nShowCmd);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c510* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c510* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the file name or command line may be started
int FUN_14296bd20(const wchar_t* lpApplicationName, const wchar_t* lpCommandLine, unsigned long dwSecureFlags);

extern const wchar_t DAT_1438cc260[];                    // L"shell32.dll"
extern HINSTANCE_14296c510* DAT_146736018;               // shell32, loaded on first use
extern ShellExecuteW_14296c510 DAT_1467360d0;            // its ShellExecuteW

// src: PC_PDB_2019 0x14296c510 (ShellExecuteW after the secure-load checks)
extern "C" HINSTANCE_14296c510* __cdecl nvShellExecuteW(HWND_14296c510* hwnd, const wchar_t* lpOperation, const wchar_t* lpFile,
    const wchar_t* lpParameters, const wchar_t* lpDirectory, int nShowCmd, unsigned long dwSecureFlags)
{
    SetLastError(0);

    if (!FUN_14296bd20(lpFile, lpParameters, dwSecureFlags))
    {
        return 0;
    }

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = nvLoadSystemLibraryExW(DAT_1438cc260, 0);
        if (DAT_146736018 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360d0 == 0)
    {
        DAT_1467360d0 = (ShellExecuteW_14296c510)GetProcAddress(DAT_146736018, "ShellExecuteW");
        if (DAT_1467360d0 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360d0(hwnd, lpOperation, lpFile, lpParameters, lpDirectory, nShowCmd);
}
