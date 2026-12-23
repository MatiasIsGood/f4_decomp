#include <stddef.h>

__declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, size_t uBytes);
size_t __cdecl strlen(const char* psz);

/* src: reasoned name (nvapi secure-load helpers: LocalAlloc'd wide copy of an ANSI string, null for a null input) */
wchar_t* FUN_14296c930(const char* pszString)
{
    unsigned int i;
    wchar_t* pszWideString = 0;

    if (pszString)
    {
        pszWideString = (wchar_t*)LocalAlloc(0x40, (strlen(pszString) + 1) * sizeof(wchar_t));
        if (pszWideString)
        {
            for (i = 0; i < strlen(pszString); i++)
            {
                pszWideString[i] = pszString[i];
            }
        }
    }

    return pszWideString;
}
