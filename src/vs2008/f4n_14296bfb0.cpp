#include "f4_common.h"

struct SECURITY_ATTRIBUTES_14296bfb0;
struct STARTUPINFOA_14296bfb0;
struct PROCESS_INFORMATION_14296bfb0;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall CreateProcessA(const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bfb0* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bfb0* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA_14296bfb0* lpStartupInfo, PROCESS_INFORMATION_14296bfb0* lpProcessInformation);

// Checks that the executable named by the application name or command line may be started
int FUN_14296bd20(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);
// Converts an ANSI string to a LocalAlloc'd wide string
wchar_t* FUN_14296c930(const char* pszString);

// src: PC_PDB_2019 0x14296bfb0 (CreateProcessA after the secure-load checks)
extern "C" int __cdecl nvCreateProcessA(const char* lpApplicationName, char* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bfb0* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bfb0* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const char* lpCurrentDirectory,
    STARTUPINFOA_14296bfb0* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296bfb0* lpProcessInformation)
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

    return CreateProcessA(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles,
                          dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
}
