#include "f4_common.h"
#include <stdio.h>

extern "C" __declspec(dllimport) char* __cdecl _tempnam(const char* dir, const char* prefix);
extern "C" __declspec(dllimport) errno_t __cdecl fopen_s(FILE** stream, const char* filename, const char* mode);

struct TempFileContext_141a16e60 {
    FILE* stream;
};

void* FUN_141a17620();

TempFileContext_141a16e60* FUN_141a16e60()
{
    TempFileContext_141a16e60* context = (TempFileContext_141a16e60*)FUN_141a17620();
    char* name = _tempnam(0, 0);
    fopen_s(&context->stream, name, "wbD+");
    return context;
}
