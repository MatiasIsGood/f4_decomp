// src/f4staging/f4blk_1422d0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1422df580
namespace f4m_1422df580 {
// src: reasoned name, 0x1422df580 (Scaleform/GFx/GFx_FontManager.cpp)
// A debug-dump helper of the font manager: appends one line to a text buffer, indented by three spaces per level.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform GFx SDK (MemoryHeap virtual interface; only the slot used here is named)
class MemoryHeap
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* ptr);
};

// Scaleform::Memory::pGlobalHeap
extern MemoryHeap* DAT_146577eb0;

// src: Scaleform GFx SDK (AtomicOps<SInt32>::ExchangeAdd_NoSync)
inline long ExchangeAdd_NoSync(long* p, long val)
{
    long old = _InterlockedExchangeAdd(p, val);
    return old;
}

const UPInt String_LengthIsSize = (UPInt)1 << 63;

// src: Scaleform GFx SDK (String, reduced)
class String
{
public:
    enum HeapType
    {
        HT_Mask = 3
    };

    struct DataDesc
    {
        UPInt Size;
        long RefCount;
        char Data[1];

        UPInt GetSize() const { return Size & ~String_LengthIsSize; }
        void Release()
        {
            if (ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                DAT_146577eb0->Free(this);
        }
    };

    String(const char* data);
    ~String() { GetData()->Release(); }

    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

protected:
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)HT_Mask); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

// src: Scaleform GFx SDK (StringBuffer, reduced)
class StringBuffer
{
public:
    void AppendString(const char* putf8str, SPInt utf8StrSz = -1);

    char* pData;    // 00
};

namespace GFx {

// The indentation level and text of a font manager dump.  Reasoned names.
struct FontDumpBuffer
{
    int Level;              // 00
    StringBuffer Buffer;    // 08
};

void AppendFontDumpLine(FontDumpBuffer* pdump, const char* pline)
{
    if (!pdump)
        return;

    String indent("   ");
    for (int i = 0; i < pdump->Level; ++i)
        pdump->Buffer.AppendString(indent.ToCStr(), indent.GetSize());
    pdump->Buffer.AppendString(pline);
    pdump->Buffer.AppendString("\n");
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422df580
