#include "f4_common.h"

typedef void* HMODULE;

const wchar_t* FUN_14296c930(const char* name);
HMODULE __stdcall FUN_14296b710(const wchar_t* name, uint32_t flags);
extern void* (__stdcall *DAT_142c17558)(void* hMem);

HMODULE FUN_14296b790(const char* name, uint32_t flags)
{
    HMODULE hResult = 0;
    const wchar_t* unicodeFilePath = FUN_14296c930(name);
    if (!name || unicodeFilePath)
        hResult = FUN_14296b710(unicodeFilePath, flags);
    DAT_142c17558((void*)unicodeFilePath);
    return hResult;
}
