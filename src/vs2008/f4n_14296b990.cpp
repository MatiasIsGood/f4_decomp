#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* FUN_14296c930(const char*);
HMODULE __stdcall FUN_14296b800(const wchar_t*, uint32_t, int);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void*);

HMODULE FUN_14296b990(const char* name, uint32_t flags, int signatureFlags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFileName = FUN_14296c930(name);
    if (!name || unicodeFileName)
        hResult = FUN_14296b800(unicodeFileName, flags, signatureFlags);
    LocalFree(const_cast<wchar_t*>(unicodeFileName));
    return hResult;
}
