// hkClassMember::getSubtypeOf
// src: PC_PDB_2019 0x1417c4f60
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Returns the first occurrence of needle in haystack, or null.
const char* __cdecl FUN_141654bf0(const char* haystack, int needle);

hkClassMember::Type hkClassMember::getSubtypeOf(const char* text)
{
    if (hkString::strNcmp(text, "hkArray<", 8) == 0) {
        hkStringBuf type(text + 8, hkString::strLen(text + 8) - 1);
        return getTypeOf(type);
    } else if (hkString::strNcmp(text, "hkRelArray<", 11) == 0) {
        hkStringBuf type(text + 11, hkString::strLen(text + 11) - 1);
        return getTypeOf(type);
    } else if (hkString::strNcmp(text, "hkSimpleArray<", 14) == 0) {
        hkStringBuf type(text + 14, hkString::strLen(text + 14) - 1);
        return getTypeOf(type);
    } else if (const char* open = FUN_141654bf0(text, '[')) {
        const char* close = FUN_141654bf0(text, ']');
        hkStringBuf size(open + 1, int(close - open) - 1);
        return static_cast<hkClassMember::Type>(hkString::atoi(size, 0));
    }
    return TYPE_VOID;
}
