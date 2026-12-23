#include "f4_common.h"

struct HINSTANCE_14296d220;

typedef long (__stdcall* LdrLockLoaderLock_14296d220)(unsigned long Flags, unsigned long* Disposition, unsigned __int64* Cookie);
typedef long (__stdcall* LdrUnlockLoaderLock_14296d220)(unsigned long Flags, unsigned __int64 Cookie);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296d220* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) HINSTANCE_14296d220* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE_14296d220* hLibModule);
extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(HINSTANCE_14296d220* hModule, wchar_t* lpFilename, unsigned long nSize);
extern "C" HINSTANCE_14296d220* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

extern const wchar_t DAT_1438cc310[];                        // L"ntdll.dll"
extern HINSTANCE_14296d220* DAT_146736028;                   // ntdll, loaded on first use
extern LdrLockLoaderLock_14296d220 DAT_146736030;            // its LdrLockLoaderLock
extern LdrUnlockLoaderLock_14296d220 DAT_146736038;          // its LdrUnlockLoaderLock

// src: reasoned name (nvapi secure-load helpers: the LocalAlloc'd full path LoadLibraryEx would load for a module name)
wchar_t* FUN_14296d220(const wchar_t* pszFileName, unsigned long dwFlags)
{
    unsigned __int64 ulCookie = 0;
    HINSTANCE_14296d220* hModule = 0;
    wchar_t* pszPath = 0;
    long status;

    if (DAT_146736028 == 0)
    {
        DAT_146736028 = nvLoadSystemLibraryExW(DAT_1438cc310, 0);
        if (DAT_146736028 != 0)
        {
            DAT_146736030 = (LdrLockLoaderLock_14296d220)GetProcAddress(DAT_146736028, "LdrLockLoaderLock");
            DAT_146736038 = (LdrUnlockLoaderLock_14296d220)GetProcAddress(DAT_146736028, "LdrUnlockLoaderLock");
        }
    }

    if (DAT_146736030 == 0 || DAT_146736038 == 0)
    {
        return 0;
    }

    status = DAT_146736030(0, 0, &ulCookie);
    if (status == 0)
    {
        hModule = LoadLibraryExW(pszFileName, 0, dwFlags | 1);
        if (hModule != 0)
        {
            unsigned int cchMax = 0x1000;
            unsigned int cch = 0x80;

            while (pszPath == 0 && cch < cchMax)
            {
                unsigned int cchCopied;

                cch <<= 1;
                pszPath = (wchar_t*)LocalAlloc(0x40, cch * sizeof(wchar_t));
                if (pszPath == 0)
                {
                    break;
                }

                cchCopied = GetModuleFileNameW(hModule, pszPath, cch);
                if (cchCopied == cch || GetLastError() == 0x7a)
                {
                    SetLastError(0);
                    LocalFree(pszPath);
                    pszPath = 0;
                }
            }

            FreeLibrary(hModule);
        }

        status = DAT_146736038(0, ulCookie);
    }

    return pszPath;
}
