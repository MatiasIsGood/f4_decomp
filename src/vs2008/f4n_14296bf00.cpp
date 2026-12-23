#include "f4_common.h"

extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" int __cdecl nvVerifyFileSignatureW(const wchar_t* pszFileName, int* pbSignedByNvidia);

// Second chance for a file whose signature check failed (given the failure code)
int FUN_14296dff0(const wchar_t* pszFileName, unsigned long dwError);

// src: reasoned name (nvapi secure-load helpers: is the file signed, optionally by NVIDIA?)
int FUN_14296bf00(const wchar_t* pszFileName, int bRequireNvidiaSigner)
{
    int ret;
    int nvSigned;

    nvSigned = 0;
    ret = 0;

    ret = nvVerifyFileSignatureW(pszFileName, bRequireNvidiaSigner ? &nvSigned : 0);
    if (ret && bRequireNvidiaSigner && !nvSigned)
    {
        SetLastError(0x80092009);
        ret = 0;
    }

    if (!ret && !FUN_14296dff0(pszFileName, GetLastError()))
    {
        return 0;
    }
    return 1;
}
