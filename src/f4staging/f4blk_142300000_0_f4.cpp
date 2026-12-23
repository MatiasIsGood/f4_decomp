// src/f4staging/f4blk_142300000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142300270
namespace f4m_142300270 {
// src: PC_PDB_2019 0x142300270 (Scaleform/GFx/GFx_StaticText.cpp)
// StaticTextSnapshotData::IsSelected: true when any character of [start, end) is highlighted as selected.

namespace Scaleform {
class MemoryHeap;
}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(UPInt size, const void* info);
    virtual void* Alloc(UPInt size, UPInt align, const void* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
};

// src: Scaleform SDK (Memory)
class Memory
{
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

// src: Scaleform SDK (String: the data pointer carries the heap type in its low two bits)
class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }

        UPInt Size;
        volatile long RefCount;
    };

    String();
    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

namespace Render {
namespace Text {
// src: PC_PDB_2019 (Render::Text::Highlighter)
class Highlighter
{
public:
    bool IsAnyCharSelected(UPInt selectStart, UPInt untilIndex);
};
}
}

namespace GFx {

// src: PC_PDB_2019 (StaticTextCharacter, the highlighter at +0x170)
class StaticTextCharacter
{
public:
    Render::Text::Highlighter* GetHighlighter() const { return pHighlight; }

    char cCharacterData[0x170];
    Render::Text::Highlighter* pHighlight;   // 170
};

// src: PC_PDB_2019 (StaticTextSnapshotData)
class StaticTextSnapshotData
{
public:
    struct CharRef
    {
        StaticTextCharacter* pChar;
        UPInt CharCount;
    };

    bool IsSelected(UPInt start, UPInt end) const;

    CharRef* StaticTextCharRefsData;   // 00 (ArrayLH<CharRef>)
    UPInt StaticTextCharRefsSize;      // 08
    UPInt StaticTextCharRefsPolicy;    // 10
    String SnapshotString;             // 18
};

bool StaticTextSnapshotData::IsSelected(UPInt start, UPInt end) const
{
    String text;
    UPInt index = 0;
    for (UPInt i = 0; i < StaticTextCharRefsSize; i++)
    {
        Render::Text::Highlighter* phighlighter = StaticTextCharRefsData[i].pChar->GetHighlighter();
        if (phighlighter)
        {
            if ((start >= index && start < index + StaticTextCharRefsData[i].CharCount) || (index >= start && index < end))
            {
                if (phighlighter->IsAnyCharSelected(start - index, end - index))
                    return true;
            }
            index += StaticTextCharRefsData[i].CharCount;
        }
    }
    return false;
}

}
}
}   // namespace f4m_142300270

// @f4 0x142300550
namespace f4m_142300550 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextDef::Read
// src: PC_PDB_2019 0x142300550
// (the game's body has no prevOffY / negative-Y-offset skip that 4.3.28 has; the listing was followed)

namespace Scaleform {

typedef unsigned char  UByte;
typedef unsigned short UInt16;
typedef short          SInt16;
typedef unsigned int   UInt32;
typedef size_t         UPInt;

namespace Render {

template<class T> class __declspec(align(16)) Rect {
public:
    T c[4];
};
typedef Rect<float> RectF;

template<class T> class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

template<class T> struct Point {
    T x, y;
    Point() {}
    Point(const Point<T>& pt) { SetPoint(pt); }
    void SetPoint(T val) { x = y = val; }
    void SetPoint(T x2, T y2) { x = x2; y = y2; }
    void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
    const Point<T>& operator=(const Point<T>& pt) { SetPoint(pt); return *this; }
};
typedef Point<float> PointF;

} // Render

namespace GFx {

enum TagType { Tag_DefineText = 11, Tag_DefineText2 = 33 };

class Resource {
public:
    void AddRef();
    void Release();
};

template<class T> class LogBase {
public:
    void LogParse(const char* pfmt, ...) const;
};

class Stream : public LogBase<Stream>
{
public:
    char     pad0[0x29];
    UByte    UnusedBits;                 // +0x29
    char     pad1[0x4c - 0x2a];
    unsigned Pos;                        // +0x4c
    unsigned DataSize;                   // +0x50
    char     pad2[8];
    UByte*   pBuffer;                    // +0x60

    void Align() { UnusedBits = 0; }
private:
    bool PopulateBuffer(int size);
    bool PopulateBuffer1();
public:
    bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize - (int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }
    bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }
    UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }
    UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }
    SInt16 ReadS16() { return (SInt16)ReadU16(); }
    void ReadRect(Render::RectF* pr);
    void ReadMatrix(Render::Matrix2F* pm);
    void ReadRgb(Render::Color* pc);
    void ReadRgba(Render::Color* pc);
};

class ResourceId {
    UInt32 Id;
public:
    explicit ResourceId(UInt32 v) { Id = v; }
    ResourceId(const ResourceId& s) { Id = s.Id; }
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
protected:
    HandleType HType;
    union
    {
        unsigned  BindIndex;
        Resource* pResource;
    };
public:
    ResourceHandle()
    {
        HType = RH_Pointer;
        pResource = 0;
    }
    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
};

class FontResource;

template<class C> class ResourcePtr : public ResourceHandle
{
public:
    ResourcePtr() : ResourceHandle() {}
    ResourcePtr<C>& operator=(const ResourcePtr<C>& other)
    {
        *((ResourceHandle*)this) = (const ResourceHandle&)other;
        return *this;
    }
    void SetFromHandle(const ResourceHandle& src)
    {
        *((ResourceHandle*)this) = src;
    }
};

struct ArrayDefaultPolicy {};
template<class T, int Stat = 2, class Policy = ArrayDefaultPolicy> class ArrayLH {
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Data[i]; }
};

class StaticTextRecord
{
public:
    class GlyphEntry
    {
    public:
        unsigned GlyphIndex;
        float    GlyphAdvance;
    };

    ArrayLH<GlyphEntry>        Glyphs;
    ResourcePtr<FontResource>  pFont;
    Render::Color              ColorV;
    Render::PointF             Offset;
    float                      TextHeight;
    UInt16                     FontId;

    void  Read(Stream* in, int glyphCount, int glyphBits, int advanceBits);

    float GetCumulativeAdvance() const
    {
        float advance = 0;
        for (UPInt i = 0, glyphCount = Glyphs.GetSize(); i < glyphCount; i++)
            advance += Glyphs[i].GlyphAdvance;
        return advance;
    }
};

class StaticTextRecordList
{
public:
    ArrayLH<StaticTextRecord*> Records;
    StaticTextRecord* AddRecord();
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
};

class LoadProcess
{
public:
    char     pad0[0x38];
    MovieDataDef::LoadTaskData* pLoadData;     // +0x38
    char     pad1[0x50 - 0x40];
    char     ProcessInfoStream[0x418 - 0x50];  // Stream at +0x50
    Stream*  pAltStream;                       // +0x418

    Stream* GetStream() { return !pAltStream ? reinterpret_cast<Stream*>(ProcessInfoStream) : pAltStream; }
    bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) { return pLoadData->GetResourceHandle(phandle, rid); }
};

class CharacterDef
{
public:
    virtual ~CharacterDef();
    char pad[0x18];
};

class StaticTextDef : public CharacterDef
{
public:
    Render::RectF         TextRect;      // +0x20
    Render::Matrix2F      MatrixPriv;    // +0x30
    StaticTextRecordList  TextRecords;   // +0x50
    UByte                 Flags;

    void Read(LoadProcess* p, TagType tagType);
};

void StaticTextDef::Read(LoadProcess* p, TagType tagType)
{
    Stream* in = p->GetStream();

    in->ReadRect(&TextRect);

    in->LogParse("  TextRect = { l: %f, t: %f, r: %f, b: %f }\n",
        (float)TextRect.c[0], (float)TextRect.c[1], (float)TextRect.c[2], (float)TextRect.c[3]);

    in->ReadMatrix(&MatrixPriv);

    in->LogParse("  mat:\n");

    int GlyphBits = in->ReadU8();
    int AdvanceBits = in->ReadU8();

    in->LogParse("begin text records\n");

    bool lastRecordWasStyleChange = false;

    Render::PointF offset;
    Render::Color color;
    float textHeight = 0;
    UInt16 fontId = 0;
    ResourcePtr<FontResource> pfont;

    offset.SetPoint(0.0f);

    for (;;)
    {
        int FirstByte = in->ReadU8();

        if (FirstByte == 0)
        {
            in->LogParse("end text records\n");
            break;
        }

        if (lastRecordWasStyleChange == false)
        {
            lastRecordWasStyleChange = true;

            bool hasFont    = (FirstByte >> 3) & 1;
            bool hasColor   = (FirstByte >> 2) & 1;
            bool hasYOffset = (FirstByte >> 1) & 1;
            bool hasXOffset = (FirstByte >> 0) & 1;

            in->LogParse("  text style change\n");

            if (hasFont)
            {
                fontId = in->ReadU16();
                in->LogParse("  HasFont: font id = %d\n", fontId);
                ResourceHandle hres;
                p->GetResourceHandle(&hres, ResourceId(fontId));
                pfont.SetFromHandle(hres);
            }
            if (hasColor)
            {
                if (tagType == 11)
                {
                    in->ReadRgb(&color);
                }
                else
                {
                    in->ReadRgba(&color);
                }
                in->LogParse("  HasColor\n");
            }
            if (hasXOffset)
            {
                offset.x = in->ReadS16();
                in->LogParse("  XOffset = %g\n", offset.x);
            }
            if (hasYOffset)
            {
                offset.y = in->ReadS16();
                in->LogParse("  YOffset = %g\n", offset.y);
            }
            if (hasFont)
            {
                textHeight = in->ReadU16();
                in->LogParse("  TextHeight = %g\n", textHeight);
            }
        }
        else
        {
            lastRecordWasStyleChange = false;

            int GlyphCount = FirstByte;

            StaticTextRecord* precord = TextRecords.AddRecord();
            if (precord)
            {
                precord->Offset     = offset;
                precord->pFont      = pfont;
                precord->TextHeight = textHeight;
                precord->ColorV     = color;
                precord->FontId     = fontId;
                precord->Read(in, GlyphCount, GlyphBits, AdvanceBits);

                offset.x += precord->GetCumulativeAdvance();
            }

            in->LogParse("  GlyphRecords: count = %d\n", GlyphCount);
        }
    }
}

}}
}   // namespace f4m_142300550
