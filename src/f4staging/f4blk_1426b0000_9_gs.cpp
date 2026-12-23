// src/f4staging/f4blk_1426b0000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <objbase.h>

// @f4 0x1426b96e0
namespace f4m_1426b96e0 {
extern void (*DAT_1465a34c0)(char*);   // bnet free hook

// Owning character storage of a bnet string (field names inferred, as in 0x1426647d0).
struct CharVector
{
    char* pBegin;
    char* pEnd;
    char* pCapacityEnd;

    CharVector() : pBegin(0), pEnd(0), pCapacityEnd(0) {}
    ~CharVector()
    {
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCapacityEnd = 0;
        }
    }
};

// bnet string with 40 inline characters (its FormatV caps the inline text at 39); name from the symbol map.
struct DynFixedString_1426b9940
{
    CharVector storage;
    size_t uiLength;
    char acInline[40];   // inline string storage including the terminator

    DynFixedString_1426b9940() : uiLength(0)
    {
        acInline[0] = '\0';
        storage.pEnd = storage.pBegin;
    }
};

DynFixedString_1426b9940* FUN_1426b9880(DynFixedString_1426b9940* pString, const char* pFormat, ...);   // printf-style format

// A newly generated GUID written as lowercase hex text (class and member names are guesses).
struct GuidString
{
    DynFixedString_1426b9940 kText;

    GuidString();
};

// src: reasoned name 0x1426b96e0 (constructor: CoCreateGuid, then formats the GUID into its text)
GuidString::GuidString()
{
    GUID kGuid;
    CoCreateGuid(&kGuid);
    FUN_1426b9880(&kText, "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        (unsigned char)(kGuid.Data1 >> 24), (unsigned char)(kGuid.Data1 >> 16),
        (unsigned char)(kGuid.Data1 >> 8), (unsigned char)kGuid.Data1,
        (unsigned char)(kGuid.Data2 >> 8), (unsigned char)kGuid.Data2,
        (unsigned char)(kGuid.Data3 >> 8), (unsigned char)kGuid.Data3,
        kGuid.Data4[0], kGuid.Data4[1], kGuid.Data4[2], kGuid.Data4[3],
        kGuid.Data4[4], kGuid.Data4[5], kGuid.Data4[6], kGuid.Data4[7]);
}
}   // namespace f4m_1426b96e0
