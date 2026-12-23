#include "f4_common.h"

// strsafe.h StringValidateDestW
long FUN_14296cfb0(const wchar_t* pszDest, size_t cchDest, size_t cchMax);
// strsafe.h StringCopyWorkerW
long FUN_14296d120(wchar_t* pszDest, size_t cchDest, size_t* pcchNewDestLength, const wchar_t* pszSrc, size_t cchToCopy);

// src: PC_PDB_2019 0x14296e570 (strsafe.h: copies a string into a sized buffer)
extern "C" long __stdcall StringCchCopyW(wchar_t* pszDest, size_t cchDest, const wchar_t* pszSrc)
{
    long hr;

    hr = FUN_14296cfb0(pszDest, cchDest, 2147483647);

    if (hr >= 0)
    {
        hr = FUN_14296d120(pszDest, cchDest, 0, pszSrc, 2147483646);
    }

    return hr;
}
