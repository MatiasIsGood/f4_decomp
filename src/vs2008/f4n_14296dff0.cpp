#include <string.h>

struct HINSTANCE_14296dff0;
struct HKEY_14296dff0;

// The "0x00000000" + newline template the error code is written into
struct ErrorText_14296dff0 {
    wchar_t sz[12];
};

struct GUID_14296dff0 {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

typedef long (__stdcall* RegOpenKeyExW_14296dff0)(HKEY_14296dff0* hKey, const wchar_t* lpSubKey, unsigned long ulOptions, unsigned long samDesired,
    HKEY_14296dff0** phkResult);
typedef long (__stdcall* RegEnumValueW_14296dff0)(HKEY_14296dff0* hKey, unsigned long dwIndex, wchar_t* lpValueName, unsigned long* lpcchValueName,
    unsigned long* lpReserved, unsigned long* lpType, unsigned char* lpData, unsigned long* lpcbData);
typedef long (__stdcall* RegCloseKey_14296dff0)(HKEY_14296dff0* hKey);
typedef int (__stdcall* StringFromGUID2_14296dff0)(const GUID_14296dff0* rguid, wchar_t* lpsz, int cchMax);

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringW(const wchar_t* lpOutputString);
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent();
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE_14296dff0* hModule, const char* lpProcName);
extern "C" HINSTANCE_14296dff0* __cdecl nvLoadSystemLibraryExW(const wchar_t* pszFileName, unsigned long dwFlags);

extern const ErrorText_14296dff0 DAT_1438cc4e0;   // the error text template
extern int DAT_1438cc30c;   // 1 until the registry override has been looked up
extern int DAT_1438cc324;   // 1: break into an attached debugger when a signature check fails
extern int DAT_14673620c;   // the cached registry override
extern HINSTANCE_14296dff0* DAT_146736088;   // Advapi32.dll
extern RegOpenKeyExW_14296dff0 DAT_146736090;
extern RegEnumValueW_14296dff0 DAT_146736098;
extern RegCloseKey_14296dff0 DAT_1467360a0;
extern HINSTANCE_14296dff0* DAT_1467360a8;   // Ole32.dll
extern StringFromGUID2_14296dff0 DAT_1467360b0;

// src: reasoned name (nvapi secure-load helpers: reports a failed signature check; returns 1 when the registry overrides it)
int FUN_14296dff0(const wchar_t* pszFileName, unsigned long dwError)
{
    int bOverride = DAT_14673620c;
    ErrorText_14296dff0 szErr = DAT_1438cc4e0;
    int i;

    OutputDebugStringW(L"*** WARNING - PE SIGNATURE VERIFICATION FAILED !!!\n*** Filename: ");
    OutputDebugStringW(pszFileName);
    OutputDebugStringW(L"\n*** Error: ");

    for (i = 0; i < 8; i++)
    {
        szErr.sz[i + 2] = (wchar_t)((dwError >> ((7 - i) * 4)) & 0xf);
        szErr.sz[i + 2] += (szErr.sz[i + 2] < 10) ? 0x30 : 0x37;
    }

    OutputDebugStringW(szErr.sz);

    if (!bOverride && DAT_1438cc30c)
    {
        unsigned short rgViews[] = { 0x100, 0x200, 0 };   // KEY_WOW64_64KEY, KEY_WOW64_32KEY
        GUID_14296dff0 guid = { 0x41fcc608, 0x8496, 0x4def, { 0xb4, 0x3e, 0x7d, 0x9b, 0xd6, 0x75, 0xa6, 0xff } };
        wchar_t szGuid[39];

        DAT_1438cc30c = 0;

        if (DAT_146736088 == 0)
        {
            DAT_146736088 = nvLoadSystemLibraryExW(L"Advapi32.dll", 0);
            if (DAT_146736088 != 0)
            {
                DAT_146736090 = (RegOpenKeyExW_14296dff0)GetProcAddress(DAT_146736088, "RegOpenKeyExW");
                DAT_146736098 = (RegEnumValueW_14296dff0)GetProcAddress(DAT_146736088, "RegEnumValueW");
                DAT_1467360a0 = (RegCloseKey_14296dff0)GetProcAddress(DAT_146736088, "RegCloseKey");
            }
        }

        if (!DAT_146736090 || !DAT_146736098 || !DAT_1467360a0)
        {
            return 0;
        }

        if (DAT_1467360a8 == 0)
        {
            DAT_1467360a8 = nvLoadSystemLibraryExW(L"Ole32.dll", 0);
            if (DAT_1467360a8 != 0)
            {
                DAT_1467360b0 = (StringFromGUID2_14296dff0)GetProcAddress(DAT_1467360a8, "StringFromGUID2");
            }
        }

        if (!DAT_1467360b0)
        {
            return 0;
        }

        memset(szGuid, 0, sizeof(szGuid));
        if (DAT_1467360b0(&guid, szGuid, sizeof(szGuid) / sizeof(szGuid[0])) != sizeof(szGuid) / sizeof(szGuid[0]))
        {
            return 0;
        }

        for (i = 0; !bOverride && rgViews[i]; i++)
        {
            HKEY_14296dff0* hKey = 0;
            long lResult = DAT_146736090((HKEY_14296dff0*)(long long)(long)0x80000002, L"SOFTWARE\\NVIDIA Corporation\\Global", 0,
                                         rgViews[i] | 0x20019, &hKey);
            if (lResult == 0)
            {
                unsigned long dwIndex = 0;
                unsigned long fFound = 0;

                do
                {
                    unsigned long cchValueName = 0x80;
                    unsigned long dwSize = 4;
                    wchar_t szValue[128];
                    unsigned long dwValue;

                    memset(szValue, 0, sizeof(szValue));
                    lResult = DAT_146736098(hKey, dwIndex++, szValue, &cchValueName, 0, 0, (unsigned char*)&dwValue, &dwSize);
                    if (lResult == 0 && wcslen(szGuid) == cchValueName && wcscmp(szGuid, szValue) == 0)
                    {
                        fFound |= dwValue ? 1 : 0;
                    }
                } while (lResult != 0x103);   // ERROR_NO_MORE_ITEMS

                DAT_1467360a0(hKey);
                DAT_14673620c = fFound ? 1 : 0;
                bOverride = DAT_14673620c;
            }
        }
    }

    if (!bOverride && DAT_1438cc324 && IsDebuggerPresent())
    {
        __debugbreak();
    }

    if (bOverride || DAT_14673620c)
    {
        OutputDebugStringW(L"*** Signature override detected...\n");
        dwError = 0;
        SetLastError(dwError);
        return 1;
    }

    SetLastError(dwError);
    return 0;
}
