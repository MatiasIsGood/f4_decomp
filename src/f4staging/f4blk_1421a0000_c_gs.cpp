// src/f4staging/f4blk_1421a0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1421ac840
namespace f4m_1421ac840 {
// The C runtime entry points this unit uses are declared here, so the calls
// bind to the executable's own thunks.
extern "C" size_t strlen(const char* pszText);
extern "C" int    wcscoll(const wchar_t* pstr1, const wchar_t* pstr2);
extern "C" int    _wcsicoll(const wchar_t* pstr1, const wchar_t* pstr2);

// ---------------------------------------------------------------------------
// Scaleform string types this function touches (stand-ins: the shared headers
// do not carry the Scaleform string unit yet).
// ---------------------------------------------------------------------------

namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;

// The global heap: allocation takes a size and an alignment, release a pointer.
class MemoryHeap
{
public:
    virtual void  vf000(); virtual void  vf001(); virtual void  vf002(); virtual void  vf003();
    virtual void  vf004(); virtual void  vf005(); virtual void  vf006(); virtual void  vf007();
    virtual void  vf008(); virtual void  vf009();
    virtual void* Alloc(UPInt size, UPInt alignment);   // 50
    virtual void* Realloc(void* pValue, UPInt size);    // 58
    virtual void  Free(void* pValue);                   // 60
};

extern MemoryHeap* DAT_146577eb0;

namespace UTF8Util
{
    __int64  GetLength(const char* pstr, __int64 length);
    UPInt    DecodeString(wchar_t* pdest, const char* psrc, __int64 len);
}

namespace GFx
{

// One reference-counted text buffer: the manager keeps the UTF8 bytes, their
// byte count and a flag word beside them.
class ASStringNode
{
public:
    enum FlagConstants
    {
        Flag_CharLengthKnown = 0x08000000
    };

    const char* pData;              // 00
    char        pad08[0x14];        // 08
    UInt32      Flags;              // 1c
    UInt32      Length;             // 20
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;            // 00
};

class ASConstString : public ASStringNodeHolder
{
public:
    int LocaleCompare_CaseCheck(const char* pstr, UPInt len, bool caseSensitive) const;
};

// The width of the stack buffers both UTF8 strings are decoded into; a longer
// string gets a heap buffer instead.
enum { LocaleStackBufSize = 250 };

// src: PC_PDB_2019 0x1421ac840
// Collates this string against pstr through wide-character collation, either
// case sensitively or not. Both UTF8 strings are decoded into wide buffers
// first: the stack buffers when they fit, the global heap otherwise.
int ASConstString::LocaleCompare_CaseCheck(const char* pstr, UPInt len, bool caseSensitive) const
{
    if (len == UPInt(-1))
        len = strlen(pstr);

    UInt32 charLen = pNode->Length;
    if (!(pNode->Flags & ASStringNode::Flag_CharLengthKnown))
    {
        UInt32 knownLen = (UInt32)UTF8Util::GetLength(pNode->pData, charLen);
        if (knownLen == charLen)
            pNode->Flags |= ASStringNode::Flag_CharLengthKnown;
        charLen = knownLen;
    }

    UPInt wlen1 = charLen;

    wchar_t  buf1[LocaleStackBufSize];
    wchar_t  buf2[LocaleStackBufSize];

    wchar_t* pw1 = (wlen1 >= LocaleStackBufSize) ? (wchar_t*)DAT_146577eb0->Alloc(wlen1 * 2 + 2, 0) : buf1;
    wchar_t* pw2 = (len >= LocaleStackBufSize) ? (wchar_t*)DAT_146577eb0->Alloc(len * 2 + 2, 0) : buf2;

    UTF8Util::DecodeString(pw1, pNode->pData, pNode->Length);
    UTF8Util::DecodeString(pw2, pstr, len);

    int result = caseSensitive ? wcscoll(pw1, pw2) : _wcsicoll(pw1, pw2);

    if (pw1 != buf1)
        DAT_146577eb0->Free(pw1);
    if (pw2 != buf2)
        DAT_146577eb0->Free(pw2);

    return result;
}

}
}
}   // namespace f4m_1421ac840
