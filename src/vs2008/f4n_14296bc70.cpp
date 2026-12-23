#include "f4_common.h"

struct SECURITY_ATTRIBUTES_14296bc70;
struct STARTUPINFOW_14296bc70;
struct PROCESS_INFORMATION_14296bc70;

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) int __stdcall CreateProcessW(const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bc70* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bc70* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW_14296bc70* lpStartupInfo, PROCESS_INFORMATION_14296bc70* lpProcessInformation);

// Checks that the executable named by the application name or command line may be started
int FUN_14296bd20(const wchar_t* lpApplicationName, wchar_t* lpCommandLine, unsigned long dwSecureFlags);

// src: PC_PDB_2019 0x14296bc70 (CreateProcessW after the secure-load checks)
extern "C" int __cdecl nvCreateProcessW(const wchar_t* lpApplicationName, wchar_t* lpCommandLine,
    SECURITY_ATTRIBUTES_14296bc70* lpProcessAttributes, SECURITY_ATTRIBUTES_14296bc70* lpThreadAttributes,
    int bInheritHandles, unsigned long dwCreationFlags, void* lpEnvironment, const wchar_t* lpCurrentDirectory,
    STARTUPINFOW_14296bc70* lpStartupInfo, unsigned long dwSecureFlags, PROCESS_INFORMATION_14296bc70* lpProcessInformation)
{
    SetLastError(0);

    if (!FUN_14296bd20(lpApplicationName, lpCommandLine, dwSecureFlags))
    {
        return 0;
    }

    return CreateProcessW(lpApplicationName, lpCommandLine, lpProcessAttributes, lpThreadAttributes, bInheritHandles,
                          dwCreationFlags, lpEnvironment, lpCurrentDirectory, lpStartupInfo, lpProcessInformation);
}
