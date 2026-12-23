#include "f4_common.h"

struct HINSTANCE_14296c210;
struct SECURITY_ATTRIBUTES_14296c210;
struct STARTUPINFOA_14296c210;
struct PROCESS_INFORMATION_14296c210;

typedef int (__stdcall* CreateProcessAsUserA_14296c210)(void* hToken, const char* lpApplicationName,
    char* lpCommandLine, SECURITY_ATTRIBUTES_14296c210* lpProcessAttributes,
    SECURITY_ATTRIBUTES_14296c210* lpThreadAttributes, int bInheritHandles, unsigned long dwCreationFlags,
    void* lpEnvironment, const char* lpCurrentDirectory, STARTUPINFOA_14296c210* lpStartupInfo,
    PROCESS_INFORMATION_14296c210* lpProcessInformation);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296c210* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296c210* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

// Checks that the executable named by the application name or command line may be started
int FUN_14296bd20(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* FUN_14296c930(const char* pszString);

extern const wchar_t DAT_1438cc200[];                       // L"advapi32.dll"
extern HINSTANCE_14296c210* DAT_146736088;                  // advapi32, loaded on first use
extern CreateProcessAsUserA_14296c210 DAT_1467360c0;        // its CreateProcessAsUserA

// src: PC_PDB_2019 0x14296c210 (CreateProcessAsUserA after the secure-load checks)
extern "C" int __cdecl nvCreateProcessAsUserA(void* hToken, const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES_14296c210* lpProcessAttributes, SECURITY_ATTRIBUTES_14296c210* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA_14296c210* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296c210* lpProcessInformation)
{
    wchar_t* pszWideApplicationName = 0;
    wchar_t* pszWideCommandLine = 0;

    SetLastError(0);

    if (lpApplicationName)
    {
        pszWideApplicationName = FUN_14296c930(lpApplicationName);
    }
    if (lpCommandLine)
    {
        pszWideCommandLine = FUN_14296c930(lpCommandLine);
    }

    if (!FUN_14296bd20(pszWideApplicationName, pszWideCommandLine, dwSecureFlags))
    {
        LocalFree(pszWideApplicationName);
        LocalFree(pszWideCommandLine);
        return 0;
    }

    LocalFree(pszWideApplicationName);
    LocalFree(pszWideCommandLine);

    if (DAT_146736088 == 0)
    {
        DAT_146736088 = nvLoadSystemLibraryExW(DAT_1438cc200, 0);
        if (DAT_146736088 == 0)
        {
            return 0;
        }
    }

    if (DAT_1467360c0 == 0)
    {
        DAT_1467360c0 = (CreateProcessAsUserA_14296c210)GetProcAddress(DAT_146736088, "CreateProcessAsUserA");
        if (DAT_1467360c0 == 0)
        {
            return 0;
        }
    }

    return DAT_1467360c0(hToken, lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes,
                         bInheritHandles, dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo,
                         lpProcessInformation);
}
