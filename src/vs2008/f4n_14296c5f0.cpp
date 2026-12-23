#include "f4_common.h"
#include <windows.h>
#include <shellapi.h>

typedef BOOL (WINAPI *ShellExecuteExAFn)(SHELLEXECUTEINFOA*);

extern HMODULE DAT_146736018;
extern ShellExecuteExAFn DAT_1467360d8;
extern const wchar_t DAT_1438cc288[];
extern const char DAT_1438cc2a0[];

extern "C" wchar_t* FUN_14296c930(const char* text);
extern "C" BOOL FUN_14296bd20(const wchar_t* commandLine, const wchar_t* applicationName, uint32_t checkSignature);
extern "C" HMODULE FUN_14296b600(const wchar_t* libraryName, void* unused);

// src: PC_PDB_2019 0x14296c5f0
extern "C" BOOL nvShellExecuteExA(SHELLEXECUTEINFOA* pExecInfo, BOOL checkForNvidiaSignature)
{
    wchar_t* unicodeApplicationName = 0;
    wchar_t* unicodeCommandLine = 0;

    SetLastError(0);
    if (pExecInfo == 0)
    {
        SetLastError(0xa0);
        return FALSE;
    }

    if (pExecInfo->lpFile != 0)
        unicodeApplicationName = FUN_14296c930(pExecInfo->lpFile);

    if (pExecInfo->lpParameters != 0)
        unicodeCommandLine = FUN_14296c930(pExecInfo->lpParameters);

    if (!FUN_14296bd20(unicodeApplicationName, unicodeCommandLine, checkForNvidiaSignature))
    {
        LocalFree(unicodeApplicationName);
        LocalFree(unicodeCommandLine);
        return FALSE;
    }

    LocalFree(unicodeApplicationName);
    LocalFree(unicodeCommandLine);

    if (DAT_146736018 == 0)
    {
        DAT_146736018 = FUN_14296b600(DAT_1438cc288, 0);
        if (DAT_146736018 == 0)
            return FALSE;
    }

    if (DAT_1467360d8 == 0)
    {
        DAT_1467360d8 = (ShellExecuteExAFn)GetProcAddress(DAT_146736018, DAT_1438cc2a0);
        if (DAT_1467360d8 == 0)
            return FALSE;
    }

    return DAT_1467360d8(pExecInfo);
}
