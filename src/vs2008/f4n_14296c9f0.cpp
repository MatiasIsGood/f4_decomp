#include "f4_common.h"
#include <string.h>

// src: reasoned name unknown; kept as the placeholder (true when a path contains a backslash or slash)
int FUN_14296c9f0(const wchar_t* pszPath)
{
    if (pszPath)
    {
        for (unsigned int i = 0; i < wcslen(pszPath); i++)
        {
            if (pszPath[i] == L'\\' || pszPath[i] == L'/')
                return 1;
        }
    }
    return 0;
}
