// src/f4staging/f4blk_1423e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>

// @f4 0x1423e8010
namespace f4m_1423e8010 {
// One record of a sorted table: 64 bytes, ordered by the 32-bit key kept at +0x28. Nothing
// else about the record is read here, so the bytes around the key are left as they are (Q5).
struct KeyedRecord
{
    uint8_t opaque00[0x28]; // +0x00
    int32_t key;            // +0x28
    uint8_t opaque2c[0x14]; // +0x2c
};

// The table itself: a block of records and how many there are.
struct KeyedRecordTable
{
    KeyedRecord* records; // +0x00
    size_t count;         // +0x08
};

// The record carrying `key`, or nothing when the table holds no such key. The records are
// ordered by key, so the search is the usual halving one over the record indices: each step
// compares the record in the middle of what is left and keeps the half that can still hold
// the key, and the first index whose key is not less than the one wanted is the only
// candidate left.
KeyedRecord* FUN_1423e8010(KeyedRecordTable* table, int32_t key)
{
    size_t first = 0;
    ptrdiff_t remaining = table->count;

    while (remaining > 0) {
        ptrdiff_t half = remaining >> 1;
        size_t middle = first + half;

        // Ordering is by the difference of the keys, which is what decides the half to keep.
        if (table->records[middle].key - key < 0) {
            first = middle + 1;
            remaining -= half + 1;
        } else {
            remaining = half;
        }
    }

    // Only the record at that index can carry the key, and it does only if its key equals it.
    if (first < table->count && table->records[first].key == key) {
        return &table->records[first];
    }
    return 0;
}
}   // namespace f4m_1423e8010

// @f4 0x1423e8090
namespace f4m_1423e8090 {
// permuter: matched under flags: /O2 /GS /MD /GR

extern void FUN_1423e8220(uint64_t);

uint64_t * FUN_1423e8090(uint64_t argument1,uint64_t * argument2,uint64_t argument3,uint64_t argument4)
{
  *argument2 = argument1;
  *(argument2 + 1) = argument3;
  *(argument2 + 2) = argument4;
  argument2[3] = 0xffffffffffffffff;
  argument2[5] = 0xffffffffffffffff;
  argument2[4u] = 0;
  argument2[6] = 0;
  argument2[7] = 0;
  argument2[8] = 0;
  argument2[9] = 0;
  *(uint8_t *)(argument2 + 10) = 0;
  FUN_1423e8220((uint64_t)(argument2));
  return argument2;
}
}   // namespace f4m_1423e8090

// @f4 0x1423e80e0
namespace f4m_1423e80e0 {
namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;

struct HighlightDesc
{
    HighlightDesc() throw()
        : Id(UPInt(-1)), Flags(0), StartPos(UPInt(-1)), Length(0), Info0(0), Info1(0), Info2(0), Valid(false)
    {
    }
    UPInt Id;           // 0x00
    UPInt Flags;        // 0x08
    UPInt StartPos;     // 0x10
    UPInt Length;       // 0x18
    UPInt Info0;        // 0x20
    UPInt Info1;        // 0x28
    UPInt Info2;        // 0x30
    bool Valid;         // 0x38
};

class Highlighter;

class HighlighterRangeIterator
{
public:
    HighlighterRangeIterator(const Highlighter* pmanager, UPInt startPos, unsigned int flags) throw()
        : pManager(pmanager), CurTextPos(startPos), CurRangeIndex(0), Flags(flags)
    {
        InitCurDesc();
    }

private:
    void InitCurDesc() throw();

    const Highlighter* pManager;    // 0x00
    UPInt CurTextPos;               // 0x08
    UPInt CurRangeIndex;            // 0x10
    HighlightDesc CurDesc;          // 0x18
    unsigned int Flags;             // 0x58
};

class Highlighter
{
public:
    HighlighterRangeIterator GetRangeIterator(UPInt startPos, unsigned int flags) const;
};

// src: PC_PDB_2019 0x1423e80e0
HighlighterRangeIterator Highlighter::GetRangeIterator(UPInt startPos, unsigned int flags) const
{
    return HighlighterRangeIterator(this, startPos, flags);
}

} } }
}   // namespace f4m_1423e80e0

// @f4 0x1423e81c0
namespace f4m_1423e81c0 {
namespace Scaleform { namespace Render {
class Color { public: uint32_t raw; };
namespace Text {
struct HighlightInfo {
    Color background, text, underline;
    unsigned char flags;
};
struct HighlightDesc {
    size_t start, length;
    ptrdiff_t offset;
    size_t adjustedStart, glyphCount;
    unsigned id;
    HighlightInfo info;
};
class Highlighter {
    HighlightDesc* highlights;
    size_t count;
    signed char& UnderlineCache() const {
        return *reinterpret_cast<signed char*>(reinterpret_cast<char*>(const_cast<Highlighter*>(this)) + 0x31);
    }
public:
    bool HasUnderlineHighlight() const;
};

// src: PC_PDB_2019 0x1423e81c0
bool Highlighter::HasUnderlineHighlight() const
{
    if (!UnderlineCache()) {
        UnderlineCache() = -1;
        for (size_t i = 0; i < count; ++i) {
            if (highlights[i].info.flags & 7) {
                UnderlineCache() = 1;
                break;
            }
        }
    }
    return UnderlineCache() == 1;
}
}}}
}   // namespace f4m_1423e81c0

// @f4 0x1423e8210
namespace f4m_1423e8210 {
bool FUN_1423e8210(const void* self)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0xc) & 0x7u) != 0;
}
}   // namespace f4m_1423e8210

// @f4 0x1423e8220
namespace f4m_1423e8220 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e8220
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline Color(UByte red, UByte green, UByte blue, UByte a8=0)              { SetColor(red, green, blue, a8); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline void            SetColor(UByte r, UByte g, UByte b, UByte a=0)      { SetRGBA(r, g, b, a); }
    inline void            SetRGB (UByte r, UByte g, UByte b);
    inline void            SetRGBA(UByte r, UByte g, UByte b, UByte a);
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
    inline const Color&   operator =  (const Color &c)        { Raw = c.Raw; return *this; }
};
inline void        Color::SetRGB(UByte r, UByte g, UByte b)
{
    SetRed(r);
    SetGreen(g);
    SetBlue(b);
}
inline void        Color::SetRGBA(UByte r, UByte g, UByte b, UByte a)
{
    SetRGB(r, g, b);
    SetAlpha(a);
}
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class Highlighter;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    enum UnderlineStyle
    {
        Underline_None   = 0,
        Underline_Single = 1,
        Underline_Thick  = 2,
        Underline_Dotted = 3,
        Underline_DottedThick    = 4,
        Underline_DitheredSingle = 5,
        Underline_DitheredThick  = 6
    };
    enum
    {
        Flag_UnderlineStyle     = 0x7,
        Flag_Background         = 0x8,
        Flag_TextColor          = 0x10,
        Flag_UnderlineColor     = 0x20
    };
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
    HighlightInfo()                  { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
    void Prepend(const HighlightInfo& mergee);
    UnderlineStyle GetUnderlineStyle() const { return UnderlineStyle(Flags & Flag_UnderlineStyle); }
    bool  HasUnderlineStyle() const { return GetUnderlineStyle() != 0; }
    void  ClearUnderlineStyle() { Flags &= ~Flag_UnderlineStyle; }
    void  SetUnderlineStyle(UnderlineStyle us) { ClearUnderlineStyle(); Flags |= (us & Flag_UnderlineStyle); }
    void SetBackgroundColor(const Color& backgr) { Flags |= Flag_Background; BackgroundColor = backgr; }
    Color GetBackgroundColor() const             { return (HasBackgroundColor()) ? BackgroundColor : Color(0, 0, 0, 0); }
    bool HasBackgroundColor() const               { return (Flags & Flag_Background) != 0; }
    void SetTextColor(const Color& color) { Flags |= Flag_TextColor; TextColor = color; }
    Color GetTextColor() const             { return (HasTextColor()) ? TextColor : Color(0, 0, 0, 0); }
    bool HasTextColor() const               { return (Flags & Flag_TextColor) != 0; }
    void SetUnderlineColor(const Color& color) { Flags |= Flag_UnderlineColor; UnderlineColor = color; }
    Color GetUnderlineColor() const            { return (HasUnderlineColor()) ? UnderlineColor : Color(0, 0, 0, 0); }
    bool HasUnderlineColor() const              { return (Flags & Flag_UnderlineColor) != 0; }
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    HighlightDesc():
        StartPos(Scaleform::UInt64(0xFFFFFFFFFFFFFFFF)),Length(0),Offset(-1),AdjStartPos(0),GlyphNum(0),Id(0) {}
    bool ContainsIndex(UPInt index) const
    {
        return (GlyphNum > 0) ? (index >= AdjStartPos && index < AdjStartPos + GlyphNum) : false;
    }
};
class HighlighterPosIterator
{
    const Highlighter*  pManager;
    UPInt               CurAdjStartPos;
    UPInt               NumGlyphs;
    HighlightDesc       CurDesc;
    void InitCurDesc();
public:
    bool IsFinished() const;
};
class Highlighter : public NewOverrideBase<StatRender_Text_Mem>
{
    friend class HighlighterPosIterator;
protected:
    ArrayLH<HighlightDesc>  Highlighters;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
// @f4-second-body 0x1423e87f0
void HighlightInfo::Prepend(const HighlightInfo& mergee)
{
    if (mergee.HasUnderlineStyle())
    {
        SetUnderlineStyle(mergee.GetUnderlineStyle());
    }
    if (mergee.HasBackgroundColor())
        SetBackgroundColor(mergee.GetBackgroundColor());
    if (mergee.HasTextColor())
        SetTextColor(mergee.GetTextColor());
    if (mergee.HasUnderlineColor())
        SetUnderlineColor(mergee.GetUnderlineColor());
}
void HighlighterPosIterator::InitCurDesc()
{
    if (!IsFinished())
    {
        HighlightDesc desc;
        for (UPInt i = 0, n = pManager->Highlighters.GetSize(); i < n; ++i)
        {
            const HighlightDesc& curd = pManager->Highlighters[i];
            if (curd.ContainsIndex(CurAdjStartPos))
                desc.Info.Prepend(curd.Info);
        }
        CurDesc = desc;
        CurDesc.GlyphNum   = 1;
    }
    else
    {
        CurDesc.Info.Reset();
        CurDesc.GlyphNum   = 0;
    }
    CurDesc.AdjStartPos = CurAdjStartPos;
    CurDesc.Id          = 0;
}
bool HighlighterPosIterator::IsFinished() const
{
    return CurAdjStartPos >= NumGlyphs;
}
}}}
}   // namespace f4m_1423e8220

// @f4 0x1423e8320
#pragma push_macro("SF_MAX_UPINT")
namespace f4m_1423e8320 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp, HighlighterRangeIterator::InitCurDesc
// src: PC_PDB_2019 0x1423e8320

namespace Scaleform { namespace Render { namespace Text {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned char UByte;
#define SF_MAX_UPINT (~(UPInt)0)

struct Color
{
    unsigned Raw;
    Color& operator=(unsigned v) { Raw = v; return *this; }
};

namespace Alg
{
    template <typename T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; }
}

struct HighlightInfo
{
    enum
    {
        Flag_UnderlineStyle = 0x7,
        Flag_Background     = 0x8,
        Flag_TextColor      = 0x10,
        Flag_UnderlineColor = 0x20
    };
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UByte Flags;

    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }

    UByte GetUnderlineStyle() const { return Flags & Flag_UnderlineStyle; }
    bool  HasUnderlineStyle() const { return GetUnderlineStyle() != 0; }
    void  SetUnderlineStyle(UByte us) { Flags &= ~Flag_UnderlineStyle; Flags |= (us & Flag_UnderlineStyle); }

    void SetBackgroundColor(const Color& c) { Flags |= Flag_Background; BackgroundColor = c.Raw; }
    bool HasBackgroundColor() const { return (Flags & Flag_Background) != 0; }
    void SetTextColor(const Color& c) { Flags |= Flag_TextColor; TextColor = c.Raw; }
    bool HasTextColor() const { return (Flags & Flag_TextColor) != 0; }
    void SetUnderlineColor(const Color& c) { Flags |= Flag_UnderlineColor; UnderlineColor = c.Raw; }
    bool HasUnderlineColor() const { return (Flags & Flag_UnderlineColor) != 0; }

    void Prepend(const HighlightInfo& mergee)
    {
        if (mergee.HasUnderlineStyle())
            SetUnderlineStyle(mergee.GetUnderlineStyle());
        if (mergee.HasBackgroundColor())
            SetBackgroundColor(mergee.BackgroundColor);
        if (mergee.HasTextColor())
            SetTextColor(mergee.TextColor);
        if (mergee.HasUnderlineColor())
            SetUnderlineColor(mergee.UnderlineColor);
    }
};

struct HighlightDesc
{
    UPInt         StartPos;
    UPInt         Length;
    SPInt         Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;

    HighlightDesc() : StartPos(SF_MAX_UPINT), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}

    bool ContainsIndex(UPInt index) const
    {
        return (GlyphNum > 0) ? (index >= AdjStartPos && index < AdjStartPos + GlyphNum) : false;
    }
    bool IsEmpty() const { return Length == 0; }
    HighlightDesc& operator=(const HighlightDesc& o)
    {
        StartPos = o.StartPos; Length = o.Length; Offset = o.Offset; AdjStartPos = o.AdjStartPos; GlyphNum = o.GlyphNum; Id = o.Id;
        Info.BackgroundColor = o.Info.BackgroundColor; Info.TextColor = o.Info.TextColor; Info.UnderlineColor = o.Info.UnderlineColor; Info.Flags = o.Info.Flags;
        return *this;
    }
};

class Highlighter
{
    friend class HighlighterRangeIterator;
public:
    struct DescArray
    {
        HighlightDesc* Data;
        UPInt          Size;
        UPInt GetSize() const { return Size; }
        HighlightDesc& operator[](UPInt i) { return Data[i]; }
        const HighlightDesc& operator[](UPInt i) const { return Data[i]; }
    };
    DescArray Highlighters;
};

class HighlighterRangeIterator
{
    const Highlighter* pManager;
    UPInt              CurTextPos;
    UPInt              CurRangeIndex;
    HighlightDesc      CurDesc;
    unsigned           Flags;
public:
    void InitCurDesc();
};

void HighlighterRangeIterator::InitCurDesc()
{
    UPInt nearestNextPos;
    HighlightDesc desc;
    do
    {
        nearestNextPos = SF_MAX_UPINT;
        for (UPInt i = 0, n = pManager->Highlighters.GetSize(); i < n; ++i)
        {
            const HighlightDesc& curd = pManager->Highlighters[i];

            if ((curd.Info.Flags & Flags) != 0)
            {
                if (curd.ContainsIndex(CurTextPos))
                {
                    if (desc.IsEmpty())
                    {
                        desc = curd;
                        desc.GlyphNum -= CurTextPos - desc.AdjStartPos;
                        desc.AdjStartPos = CurTextPos;
                        if (desc.AdjStartPos + desc.GlyphNum > nearestNextPos)
                        {
                            desc.GlyphNum = nearestNextPos - desc.AdjStartPos;
                            nearestNextPos = desc.AdjStartPos + desc.GlyphNum;
                        }
                    }
                    else
                    {
                        if ((curd.Info.Flags & Flags) != Flags)
                        {
                            desc.Info.Prepend(curd.Info);
                            desc.GlyphNum = Alg::PMin(curd.AdjStartPos + curd.GlyphNum, desc.AdjStartPos + desc.GlyphNum) - desc.AdjStartPos;
                            nearestNextPos = desc.AdjStartPos + desc.GlyphNum;
                        }
                    }
                }
                if (curd.AdjStartPos > CurTextPos)
                {
                    nearestNextPos = Alg::PMin(nearestNextPos, curd.AdjStartPos);
                    if (!desc.IsEmpty() && desc.AdjStartPos + desc.GlyphNum > nearestNextPos)
                        desc.GlyphNum = nearestNextPos - desc.AdjStartPos;
                }
            }
        }
        CurDesc = desc;
        CurTextPos = nearestNextPos;
    } while (desc.IsEmpty() && nearestNextPos != SF_MAX_UPINT);
}

}}}
}   // namespace f4m_1423e8320
#pragma pop_macro("SF_MAX_UPINT")

// @f4 0x1423e8530
namespace f4m_1423e8530 {
extern "C" void FUN_1423e8c70(void* self, uint64_t count);
extern "C" void* FUN_142936d6e(void* dest, const void* src, uint64_t count);

struct Elem_1423e8530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38;
    uint8_t unk39[7];
};

struct Cls_1423e8530 {
    Elem_1423e8530* data;
    uint64_t size;
};

extern "C" void FUN_1423e8530(Cls_1423e8530* self, uint64_t index, const Elem_1423e8530* item)
{
    FUN_1423e8c70(self, self->size + 1);
    uint64_t count = self->size;
    if (index < count - 1) {
        uint64_t n = count - index - 1;
        Elem_1423e8530* dest = reinterpret_cast<Elem_1423e8530*>(
            reinterpret_cast<uint8_t*>(self->data) + (index << 6));
        FUN_142936d6e(dest + 1, dest, n << 6);
    }
    Elem_1423e8530* slot = reinterpret_cast<Elem_1423e8530*>(
        reinterpret_cast<uint8_t*>(self->data) + (index << 6));
    if (slot != nullptr) {
        slot->unk00 = item->unk00;
        slot->unk08 = item->unk08;
        slot->unk10 = item->unk10;
        slot->unk18 = item->unk18;
        slot->unk20 = item->unk20;
        slot->unk28 = item->unk28;
        slot->unk2c = item->unk2c;
        slot->unk30 = item->unk30;
        slot->unk34 = item->unk34;
        slot->unk38 = item->unk38;
    }
}
}   // namespace f4m_1423e8530

// @f4 0x1423e85e0
namespace f4m_1423e85e0 {
struct Entry
{
    uint64_t start;
    uint64_t length;
    uint8_t unknown010[0x30];
};

struct Object
{
    Entry* entries;
    uint64_t count;
};

bool FUN_1423e85e0(Object* object, uint64_t position, uint64_t size)
{
    uint64_t count = object->count;
    uint64_t index = 0;
    if (count != 0)
    {
        Entry* entry = object->entries;
        do
        {
            uint64_t start = entry->start;
            if (start > position)
            {
                if (start < size)
                    return true;
            }
            else
            {
                uint64_t end = entry->length + start;
                if (position < end)
                    return true;
                if (start >= position)
                {
                    if (start < size)
                        return true;
                }
            }
            ++index;
            ++entry;
        } while (index < count);
    }
    return false;
}
}   // namespace f4m_1423e85e0

// @f4 0x1423e8650
namespace f4m_1423e8650 {
// src: PC_PDB_2019 0x1423e8650

namespace Scaleform {
namespace Render {

// Four packed channels compared as one 32-bit word.
struct Color
{
    Color() { G = 0; B = 0; R = 0; A = 0; }
    unsigned int Value() const { return *(const unsigned int*)this; }
    bool operator==(Color c) const { return Value() == c.Value(); }
    bool operator!=(Color c) const { return Value() != c.Value(); }

    unsigned char R;
    unsigned char G;
    unsigned char B;
    unsigned char A;
};

namespace Text {

struct HighlightInfo
{
    bool IsEqualWithFlags(const HighlightInfo& right, unsigned int flags);

    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Flags;
};

bool HighlightInfo::IsEqualWithFlags(const HighlightInfo& right, unsigned int flags)
{
    // The three colour presence bits are compared as a group.
    if (flags & 7)
    {
        if (((Flags ^ right.Flags) & 7) != 0)
            return false;
    }

    if (flags & 8)
    {
        unsigned char theirs = (right.Flags >> 3) & 1;
        unsigned char mine = (Flags >> 3) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.BackgroundColor : Color();
        if ((mine ? BackgroundColor : Color()) != rc)
            return false;
    }

    if (flags & 0x10)
    {
        unsigned char theirs = (right.Flags >> 4) & 1;
        unsigned char mine = (Flags >> 4) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.TextColor : Color();
        if ((mine ? TextColor : Color()) != rc)
            return false;
    }

    if (flags & 0x20)
    {
        unsigned char theirs = (right.Flags >> 5) & 1;
        unsigned char mine = (Flags >> 5) & 1;
        if (mine != theirs)
            return false;
        Color rc = theirs ? right.UnderlineColor : Color();
        if ((mine ? UnderlineColor : Color()) != rc)
            return false;
    }

    return true;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423e8650

// @f4 0x1423e87a0
namespace f4m_1423e87a0 {
// Reasoned: whether the cursor (0x08) has reached the end (0x10).
struct FUN_1423e87a0_Reader
{
    bool FUN_1423e87a0() const;

    uint64_t       unk00;
    const uint8_t* cursor; // 0x08
    const uint8_t* end;    // 0x10
};

bool FUN_1423e87a0_Reader::FUN_1423e87a0() const
{
    return cursor >= end;
}
}   // namespace f4m_1423e87a0

// @f4 0x1423e87b0
namespace f4m_1423e87b0 {
struct FUN_1423e87b0_Data
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether the position (0x10) is at the end of the data, or nothing is pending (0x38).
struct FUN_1423e87b0_Reader
{
    bool FUN_1423e87b0() const;

    FUN_1423e87b0_Data* data;     // 0x00
    uint64_t            unk08;
    uint64_t            position; // 0x10
    uint8_t             unk18[0x20];
    void*               pending;  // 0x38
};

bool FUN_1423e87b0_Reader::FUN_1423e87b0() const
{
    if (position >= data->size || !pending)
        return true;
    return false;
}
}   // namespace f4m_1423e87b0

// @f4 0x1423e87d0
namespace f4m_1423e87d0 {
// Always true (a trivial override).
bool FUN_1423e87d0()
{
    return true;
}
}   // namespace f4m_1423e87d0

// @f4 0x1423e87e0
namespace f4m_1423e87e0 {
// Reasoned: whether the stamp at 0x28 is before the given one (wrap-around compare).
struct FUN_1423e87e0_Object
{
    int32_t FUN_1423e87e0(int32_t stamp) const;

    uint8_t unk00[0x28];
    int32_t current; // 0x28
};

int32_t FUN_1423e87e0_Object::FUN_1423e87e0(int32_t stamp) const
{
    return current - stamp < 0;
}
}   // namespace f4m_1423e87e0

// @f4 0x1423e87f0
namespace f4m_1423e87f0 {
namespace Scaleform {

template <int Stat>
class NewOverrideBase
{
};

namespace Render {

class Color
{
public:
    Color(const Color& c) : Raw(c.Raw) {}
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
    unsigned int Raw;
};

namespace Text {

struct HighlightInfo : public NewOverrideBase<74>
{
    enum
    {
        Flag_UnderlineStyle_Mask = 0x7,
        Flag_Background          = 0x8,
        Flag_TextColor           = 0x10,
        Flag_UnderlineColor      = 0x20
    };
    enum UnderlineStyle
    {
        Underline_None = 0,
        Underline_Single = 1,
        Underline_Thick = 2,
        Underline_Dotted = 3,
        Underline_DitheredSingle = 4,
        Underline_DitheredThick = 5
    };

    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Flags;

    UnderlineStyle GetUnderlineStyle() const { return (UnderlineStyle)(Flags & Flag_UnderlineStyle_Mask); }
    bool HasUnderlineStyle() const { return (Flags & Flag_UnderlineStyle_Mask) != 0; }
    Color GetBackgroundColor() const { return BackgroundColor; }
    bool HasBackgroundColor() const { return (Flags & Flag_Background) != 0; }
    Color GetTextColor() const { return TextColor; }
    bool HasTextColor() const { return (Flags & Flag_TextColor) != 0; }
    Color GetUnderlineColor() const { return UnderlineColor; }
    bool HasUnderlineColor() const { return (Flags & Flag_UnderlineColor) != 0; }
    void SetUnderlineStyle(UnderlineStyle us) { Flags &= ~Flag_UnderlineStyle_Mask; Flags |= (us & Flag_UnderlineStyle_Mask); }
    void SetBackgroundColor(const Color& c) { Flags |= Flag_Background; BackgroundColor = c; }
    void SetTextColor(const Color& c) { Flags |= Flag_TextColor; TextColor = c; }
    void SetUnderlineColor(const Color& c) { Flags |= Flag_UnderlineColor; UnderlineColor = c; }

    void Prepend(const HighlightInfo& mergee);
};

// src: PC_PDB_2019 0x1423e87f0
void HighlightInfo::Prepend(const HighlightInfo& mergee)
{
    if (mergee.HasUnderlineStyle())
        SetUnderlineStyle(mergee.GetUnderlineStyle());
    if (mergee.HasBackgroundColor())
        SetBackgroundColor(mergee.GetBackgroundColor());
    if (mergee.HasTextColor())
        SetTextColor(mergee.GetTextColor());
    if (mergee.HasUnderlineColor())
        SetUnderlineColor(mergee.GetUnderlineColor());
}

}}}
}   // namespace f4m_1423e87f0

// @f4 0x1423e8840
namespace f4m_1423e8840 {
void FUN_1423e8850();

void FUN_1423e8840(void)
{
    FUN_1423e8850();
    return;
}
}   // namespace f4m_1423e8840

// @f4 0x1423e8850
namespace f4m_1423e8850 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h) for text highlight descriptors.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
class Color
{
public:
    Color() : Raw(0) {}
    Color(const Color& c) : Raw(c.Raw) {}

    unsigned Raw;
};

namespace Text {
struct HighlightInfo
{
    HighlightInfo() : Flags(0), Style(0) {}

    unsigned Flags;   // field names not known
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Style;
};

struct HighlightDesc
{
    HighlightDesc() : StartPos(~UPInt(0)), Length(0), Offset(~UPInt(0)), AdjStartPos(0), AdjLength(0) {}

    UPInt StartPos;
    UPInt Length;
    UPInt Offset;
    UPInt AdjStartPos;
    UPInt AdjLength;
    HighlightInfo Info;
};
} }

// src: PC_PDB_2019 0x1423e8850
template void ArrayData<Render::Text::HighlightDesc, AllocatorGH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::PushBack(const Render::Text::HighlightDesc& val);

}
}   // namespace f4m_1423e8850

// @f4 0x1423e8ae0
namespace f4m_1423e8ae0 {
extern "C" void* FUN_142936d6e(void* dest, const void* src, size_t count);
extern "C" void FUN_1423e8c70(void* self, uint32_t index);

struct FUN_1423e8ae0_Struct {
    uint8_t* data;
    uint64_t count;
};

extern "C" void FUN_1423e8ae0(FUN_1423e8ae0_Struct* self, uint64_t index)
{
    uint64_t count = self->count;
    if (count == 1) {
        FUN_1423e8c70(self, 0);
        return;
    }
    uint8_t* dest = self->data + (index << 6);
    uint64_t remaining = count - index - 1;
    FUN_142936d6e(dest, dest + 0x40, remaining << 6);
    --self->count;
}
}   // namespace f4m_1423e8ae0

// @f4 0x1423e8b30
namespace f4m_1423e8b30 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* DAT_146577eb0; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
		static void Free(void* p) { DAT_146577eb0->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
		static bool IsMovable() { return true; }
	};

	namespace Render { namespace Text { struct HighlightDesc { char data[64]; }; } }

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1423e8b30
	template <>
	void ArrayDataBase<Render::Text::HighlightDesc, AllocatorGH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorGH<Render::Text::HighlightDesc, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			newCapacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (Render::Text::HighlightDesc*)AllocatorGH<Render::Text::HighlightDesc, 2>::Realloc(Data, sizeof(Render::Text::HighlightDesc) * newCapacity);
			else
				Data = (Render::Text::HighlightDesc*)AllocatorGH<Render::Text::HighlightDesc, 2>::Alloc(pheapAddr, sizeof(Render::Text::HighlightDesc) * newCapacity);
			Policy.SetCapacity(newCapacity);
		}
	}
}
}   // namespace f4m_1423e8b30

// @f4 0x1423e8bd0
namespace f4m_1423e8bd0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int SID = 2>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

}

namespace Scaleform { namespace Render { namespace Text { struct HighlightDesc { char pad[64]; }; }}}
namespace Scaleform {

// src: PC_PDB_2019 0x1423e8bd0
template void ArrayDataBase<Render::Text::HighlightDesc, AllocatorLH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity);

}
}   // namespace f4m_1423e8bd0

// @f4 0x1423e8c70
namespace f4m_1423e8c70 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h) for text highlight descriptors.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace Render {
class Color
{
public:
    Color() : Raw(0) {}
    Color(const Color& c) : Raw(c.Raw) {}

    unsigned Raw;
};

namespace Text {
struct HighlightInfo
{
    HighlightInfo() : Flags(0), Style(0) {}

    unsigned Flags;   // field names not known
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    unsigned char Style;
};

struct HighlightDesc
{
    HighlightDesc() : StartPos(~UPInt(0)), Length(0), Offset(~UPInt(0)), AdjStartPos(0), AdjLength(0) {}

    UPInt StartPos;
    UPInt Length;
    UPInt Offset;
    UPInt AdjStartPos;
    UPInt AdjLength;
    HighlightInfo Info;
};
} }

// src: PC_PDB_2019 0x1423e8c70
template void ArrayData<Render::Text::HighlightDesc, AllocatorLH<Render::Text::HighlightDesc, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);

}
}   // namespace f4m_1423e8c70

// @f4 0x1423e8d20
namespace f4m_1423e8d20 {
extern "C" void FUN_1423e8b30(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_1423e8d20(void* alloc, size_t newSize);
};
void GArr::FUN_1423e8d20(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_1423e8b30(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_1423e8b30(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1423e8d20

// @f4 0x1423e8d80
namespace f4m_1423e8d80 {
extern "C" void FUN_1423e8bd0(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_1423e8d80(void* alloc, size_t newSize);
};
void GArr::FUN_1423e8d80(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_1423e8bd0(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_1423e8bd0(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_1423e8d80

// @f4 0x1423e8de0
namespace f4m_1423e8de0 {
// rewrite: w16 (insights R1880)

// src: PC_PDB_2019 0x1423e8de0 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_1423e8010(uint8_t*, uint32_t);

bool FUN_1423e8de0(uint8_t* self, uint32_t a1, uint8_t* a2)
{
    uint8_t* r0;
    r0 = FUN_1423e8010(self, a1);
    if (((uint64_t)r0 != (uint64_t)0)) {
        *(uint32_t*)(r0 + 0x2c) = *(uint32_t*)(a2);
        *(uint32_t*)(r0 + 0x30) = *(uint32_t*)(a2 + 0x4);
        *(uint32_t*)(r0 + 0x34) = *(uint32_t*)(a2 + 0x8);
        *(uint8_t*)(r0 + 0x38) = (uint8_t)*(uint8_t*)(a2 + 0xc);
        *(uint8_t*)(self + 0x30) = (uint8_t)0x0; *(uint8_t*)((self + 0x30) + 1) = (uint8_t)0x0;
        return true;
    } else {
        return false;
    }
}
}   // namespace f4m_1423e8de0

// @f4 0x1423e8e30
namespace f4m_1423e8e30 {
// 64-byte record; the dword at +0x2C is set for every record at once.
struct Record {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2C;
    uint64_t unk30;
    uint64_t unk38;
};

// Array of records with two state bytes after it.
struct RecordList {
    void FUN_1423e8e30(const uint32_t& value);

    Record* records;
    size_t count;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    uint8_t unk31;
};

// Stores value into every record, then clears both state bytes.
void RecordList::FUN_1423e8e30(const uint32_t& value)
{
    size_t total = count;
    for (size_t i = 0; i < total; ++i)
        records[i].unk2C = value;
    unk30 = 0;
    unk31 = 0;
}
}   // namespace f4m_1423e8e30

// @f4 0x1423e8e60
namespace f4m_1423e8e60 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
};

struct Arg1
{
	unsigned int u0;
};



void FUN_1423e8e60(Object* apThis, Arg1* apArg1)
{
	apThis->uc = apThis->uc | 0x20;
	unsigned int v0 = apArg1->u0;
	apThis->u8 = v0;
}
}   // namespace f4m_1423e8e60

// @f4 0x1423e8e70
namespace f4m_1423e8e70 {
// Reasoned: a 3-bit field in the low bits of the byte at 0x0c.
struct FUN_1423e8e70_Object
{
    void FUN_1423e8e70(uint8_t value);

    uint8_t unk00[0xc];
    uint8_t mode : 3; // 0x0c
    uint8_t unkHigh : 5;
};

void FUN_1423e8e70_Object::FUN_1423e8e70(uint8_t value)
{
    mode = value;
}
}   // namespace f4m_1423e8e70

// @f4 0x1423e8e80
namespace f4m_1423e8e80 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423e8e80
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef char                SInt8;
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase;
struct HighlightInfo : public NewOverrideBase<StatRender_Text_Mem>
{
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;
};
struct HighlightDesc
{
    UPInt                   StartPos;
    UPInt                   Length;
    SPInt                   Offset;
    UPInt                   AdjStartPos;
    UPInt                   GlyphNum;
    unsigned                Id;
    HighlightInfo           Info;
    bool ContainsPos(UPInt pos) const
    {
        return (Length > 0) ? (pos >= StartPos && pos < StartPos + Length) : false;
    }
};
class Highlighter : public NewOverrideBase<StatRender_Text_Mem>
{
protected:
    ArrayLH<HighlightDesc>  Highlighters;
    unsigned                        LastId;
    UPInt                           CorrectionPos;
    UPInt                           CorrectionLen;
    bool                            Valid;
    mutable SInt8                   HasUnderline;
public:
    void UpdateGlyphIndices(const CompositionStringBase* pcs);
    void Invalidate() { Valid = false; HasUnderline = 0; }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
public:
	virtual UPInt GetPosition() const =0;
	virtual UPInt GetLength() const   =0;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
void Highlighter::UpdateGlyphIndices(const CompositionStringBase* pcs)
{
    CorrectionPos = CorrectionLen = 0;
    if (pcs)
    {
        CorrectionPos = pcs->GetPosition();
        CorrectionLen = pcs->GetLength();
    }
    Invalidate();
    for(UPInt i = 0, n = Highlighters.GetSize(); i < n; ++i)
    {
        HighlightDesc& desc = Highlighters[i];
        desc.AdjStartPos = desc.StartPos;
        desc.GlyphNum   = desc.Length;
        if (CorrectionLen > 0)
        {
            if (desc.ContainsPos(CorrectionPos))
            {
                if (desc.Offset >= 0)
                    desc.AdjStartPos += desc.Offset;
                else
                    desc.GlyphNum += CorrectionLen;
            }
            else if (desc.StartPos > CorrectionPos)
            {
                desc.AdjStartPos += CorrectionLen;
            }
        }
    }
}
}}}
}   // namespace f4m_1423e8e80

// @f4 0x1423e8f50
namespace f4m_1423e8f50 {
void FUN_1423e8f90(void* apThis, int aiA, void* apB, void* apC, void* apD);

void FUN_1423e8f50(void** apThis, void* apA, void* apB)
{
	FUN_1423e8f90(apThis, 0, apThis[1], apA, apB);
}
}   // namespace f4m_1423e8f50

// @f4 0x1423e8f70
namespace f4m_1423e8f70 {
class Obj_1423e8f70
{
public:
    uint64_t FUN_1423e9030(int zero, void* field, void* a, void* b);
    uint64_t FUN_1423e8f70(void* a, void* b);

    void* pad;
    void* field;
};

uint64_t Obj_1423e8f70::FUN_1423e8f70(void* a, void* b)
{
    return FUN_1423e9030(0, field, a, b);
}
}   // namespace f4m_1423e8f70

// @f4 0x1423e8f90
namespace f4m_1423e8f90 {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

template <class T, int Stat>
struct AllocatorLH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class Data>
class ArrayBase : public Data
{
public:
};

template <class T, int Stat, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Stat>, SizePolicy> >
{
public:
    const T& operator[](UPInt index) const { return this->Data[index]; }
};

namespace Render { namespace Text {
class LineBuffer { public: class Line; };
} }

namespace Alg {

// src: PC_PDB_2019 0x1423e8f90
template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt len = end - start;
    SPInt half;
    SPInt middle;
    while (len > 0)
    {
        half = len >> 1;
        middle = start + half;
        if (less(arr[middle], val))
        {
            start = middle + 1;
            len = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return start;
}

template UPInt LowerBoundSliced<ArrayLH<Render::Text::LineBuffer::Line*, 2, ArrayDefaultPolicy>, unsigned int, int (*)(const Render::Text::LineBuffer::Line*, int)>(const ArrayLH<Render::Text::LineBuffer::Line*, 2, ArrayDefaultPolicy>&, UPInt, UPInt, const unsigned int&, int (*)(const Render::Text::LineBuffer::Line*, int));

} }
}   // namespace f4m_1423e8f90
