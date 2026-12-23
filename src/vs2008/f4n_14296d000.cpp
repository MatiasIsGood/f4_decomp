#include "f4_common.h"

// strsafe.h StringValidateDestW
long FUN_14296cfb0(const wchar_t* pszDest, size_t cchDest, size_t cchMax);
// strsafe.h StringLengthWorkerW
long FUN_14296d070(const wchar_t* psz, size_t cchMax, size_t* pcchLength);

// src: reasoned name unknown; kept as the placeholder (strsafe.h's StringValidateDestAndLengthW)
long FUN_14296d000(const wchar_t* pszDest, size_t cchDest, size_t* pcchDestLength, size_t cchMax)
{
    long hr;

    hr = FUN_14296cfb0(pszDest, cchDest, cchMax);

    if (hr >= 0)
    {
        hr = FUN_14296d070(pszDest, cchDest, pcchDestLength);
    }
    else
    {
        *pcchDestLength = 0;
    }

    return hr;
}
