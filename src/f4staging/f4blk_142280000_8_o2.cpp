// src/f4staging/f4blk_142280000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422885d0
namespace f4m_1422885d0 {
struct Object;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

void FUN_14210ec90(void*);

void FUN_1422885d0(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        FUN_14210ec90(apArg1->m10);
    }
    apArg1->m0 = -2;
}
}   // namespace f4m_1422885d0

// @f4 0x142288610
namespace f4m_142288610 {
// src: PC_PDB_2019 0x142288610
// Scaleform Hash<const Render::Text::TextFormat*, Ptr<FontHandle>>::Get: looks the text format up (identity
// hash) and returns a pointer to its font handle, or null when it is not in the table.

namespace Scaleform
{
namespace Render
{
namespace Text
{
class TextFormat;
class FontHandle;
}
}

template <class C>
class Ptr
{
public:
    C* pObject;
};

// HashSetBase<...TextFormat...>::findIndexCore<const TextFormat*> (not bound to its name in the symbol map)
__int64 FUN_142281b70(const void* apSet, const void* apKey, unsigned __int64 auiHashValue);

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorDH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        __int64 index = FUN_142281b70(this, &key, AltHashF()(key) & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef const Render::Text::TextFormat* MovieDefKey;
typedef Ptr<Render::Text::FontHandle> LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey> > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorDH<MovieDefKey, 74>, LoadedEntry>
    LoadedSet;

template <>
LoadedInfo* Hash<MovieDefKey, LoadedInfo, IdentityHash<MovieDefKey>, AllocatorDH<MovieDefKey, 74>, LoadedNode,
                 LoadedEntry, LoadedSet>::Get(const MovieDefKey& key)
{
    const LoadedNode* p = mHash.GetAlt(key);
    if (p)
        return const_cast<LoadedInfo*>(&p->Second);
    return 0;
}
}
}   // namespace f4m_142288610

// @f4 0x142288660
namespace f4m_142288660 {
extern float DAT_142c54428;
extern float DAT_142c48d60;

struct SubA_142288660
{
    uint8_t unk00[0x46];
    uint16_t unk46;
};

struct SubB_142288660
{
    uint8_t unk00[0x28];
    float unk28;
};

struct SubC_142288660
{
    uint8_t unk00[0x142];
    uint16_t unk142;
    uint8_t unk144[0x14b - 0x144];
    uint8_t unk14b;
};

struct Obj_142288660
{
    SubC_142288660* unk00;
    uint8_t unk08[0x198 - 0x08];
    SubA_142288660* unk198;
    uint8_t unk1a0[0x1a8 - 0x1a0];
    SubB_142288660* unk1a8;
};

float FUN_142288660(Obj_142288660* obj)
{
    float scale = DAT_142c54428;
    float result = (float)(int)obj->unk198->unk46 * scale;
    float factor = obj->unk1a8->unk28;
    if (factor != DAT_142c48d60)
        result *= factor;
    if ((obj->unk00->unk14b & 4) != 0)
        result *= (float)(int)obj->unk00->unk142 * scale;
    return result;
}
}   // namespace f4m_142288660

// @f4 0x1422886c0
namespace f4m_1422886c0 {
// src: PC_PDB_2019 0x1422886c0

namespace Scaleform
{
namespace Render
{
namespace Text
{
class LineBuffer
{
public:
    class GlyphEntry
    {
    public:
        int GetAdvance() const;

        unsigned short Index;
        unsigned short Advance;
        unsigned short LenAndFontSize;
        unsigned short Flags;
    };
};

int LineBuffer::GlyphEntry::GetAdvance() const
{
    bool neg = (Flags >> 6) & 1;
    if (neg)
        return -(int)Advance;
    return Advance;
}
}
}
}
}   // namespace f4m_1422886c0

// @f4 0x1422886e0
namespace f4m_1422886e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x149];
    unsigned char m149; // +0x149
};


int FUN_1422886e0(Object* apArg1)
{
    return apArg1->m149 & 3;
}
}   // namespace f4m_1422886e0

// @f4 0x1422886f0
namespace f4m_1422886f0 {
struct UnkObject_1422886f0 {
    uint32_t flags;  
};

uint32_t FUN_1422886f0(UnkObject_1422886f0* obj)
{
    return (obj->flags >> 0x1b) & 3;
}
}   // namespace f4m_1422886f0

// @f4 0x142288700
namespace f4m_142288700 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void FUN_14227a8c0(void*);

void FUN_142288700(Object* apArg1)
{
    FUN_14227a8c0(apArg1->m10);
}
}   // namespace f4m_142288700

// @f4 0x142288710
namespace f4m_142288710 {
// Scaleform::Render::Font layout (relevant prefix): Ascent is a float at offset 0x10.
struct FontFields
{
    char     _pad[0x10];
    float    Ascent;
};

// Return the Font's ascent metric.
float FUN_142288710(const FontFields* thisPtr)
{
    return thisPtr->Ascent;
}
}   // namespace f4m_142288710

// @f4 0x142288720
namespace f4m_142288720 {
struct ValueState_142288720
{
    uint32_t flags;              
    uint8_t unk04[0x1a - 0x04];
    uint16_t valueA;             
    uint8_t unk1c[0x26 - 0x1c];
    uint16_t valueB;             
};

float FUN_142288720(const ValueState_142288720* state)
{
    uint32_t shifted = state->flags >> 31;
    if ((uint8_t)shifted & 1)
        return (float)(int)state->valueA;
    return (float)(int)state->valueB;
}
}   // namespace f4m_142288720

// @f4 0x142288750
namespace f4m_142288750 {
// src: PC_PDB_2019 0x142288750

namespace Scaleform
{
    namespace Render
    {
        // Stand-in for Scaleform::Render::Color: a 32-bit colour whose
        // default constructor clears every channel.
        class Color
        {
        public:
            struct Rgb32
            {
                uint8_t Red;
                uint8_t Green;
                uint8_t Blue;
                uint8_t Alpha;
            };

            union
            {
                Rgb32 Channels;
                uint32_t Raw;
            };

            Color()
            {
                Channels.Green = 0;
                Channels.Blue = 0;
                Channels.Red = 0;
                Channels.Alpha = 0;
            }

            Color(const Color& other) : Raw(other.Raw) {}
        };

        namespace Text
        {
            // Stand-in for Scaleform::Render::Text::HighlightInfo (16 bytes).
            struct HighlightInfo
            {
                Color BackgroundColor;   // +0x00
                Color TextColor;         // +0x04
                Color UnderlineColor;    // +0x08
                uint8_t Flags;           // +0x0c
                uint8_t pad0D[3];

                Color GetBackgroundColor() const;
            };

            Color HighlightInfo::GetBackgroundColor() const
            {
                Color result = (Flags & 8) ? BackgroundColor : Color();
                return result;
            }
        }
    }
}
}   // namespace f4m_142288750

// @f4 0x142288790
namespace f4m_142288790 {
struct ValueState_142288790
{
    uint32_t flags;              
    uint8_t unk04[0x1a - 0x04];
    uint16_t valueA;             
    uint8_t unk1c[0x26 - 0x1c];
    uint16_t valueB;             
};

float FUN_142288790(const ValueState_142288790* state)
{
    uint32_t shifted = state->flags >> 31;
    if ((uint8_t)shifted & 1)
        return (float)(int)state->valueA;
    return (float)(int)state->valueB;
}
}   // namespace f4m_142288790

// @f4 0x1422887c0
namespace f4m_1422887c0 {
struct Rec1422887c0_1422887c0 {
    uint8_t unk00[0x22];   
    uint16_t unk22;        
};

float FUN_1422887c0(Rec1422887c0_1422887c0* self)
{
    return (float)self->unk22;
}
}   // namespace f4m_1422887c0

// @f4 0x1422887d0
namespace f4m_1422887d0 {
struct Rec1422887d0_1422887d0 {
    uint8_t unk00[0x16];   
    uint16_t unk16;        
};

float FUN_1422887d0(Rec1422887d0_1422887d0* self)
{
    return (float)self->unk16;
}
}   // namespace f4m_1422887d0

// @f4 0x1422887e0
namespace f4m_1422887e0 {
float FUN_1422887e0(float* param)
{
	return param[6];
}
}   // namespace f4m_1422887e0

// @f4 0x1422887f0
namespace f4m_1422887f0 {
// Pathing movement parameter block (RTTI: MovementParameters).
class MovementParameters {
public:
    virtual float FUN_1422887f0();

    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    float unk1C;
};

// Read-only accessor for the float stored at +0x1c.
float MovementParameters::FUN_1422887f0() {
    return unk1C;
}
}   // namespace f4m_1422887f0

// @f4 0x142288800
namespace f4m_142288800 {
namespace Scaleform { namespace Render { namespace Text {

class LineBuffer {
public:
    class Line;
    Line** lines;
    size_t count;
    uint8_t pad10[0x10];
    unsigned int firstVisibleLine;
    uint8_t pad24[0x20];
    uint8_t geometryFlags;
    unsigned int GetVScrollOffsetInFixp() const;
    bool IsLineVisible(unsigned int lineIndex, float offset) const;

    class Iterator {
    public:
        Iterator(const LineBuffer* owner, unsigned int n, float dy)
            : buffer(owner), context(0), index(n), offset(dy), isStatic((owner->geometryFlags & 4) != 0) {}
        bool IsFinished() const {
            return !buffer || index >= buffer->count || static_cast<int>(index) < 0;
        }
        bool IsVisible() const { return isStatic || buffer->IsLineVisible(index, offset); }
        Iterator& operator++() {
            if (index < buffer->count) ++index;
            return *this;
        }
        const LineBuffer* buffer;
        const void* context;
        unsigned int index;
        float offset;
        bool isStatic;
    };
    Iterator BeginVisible() const {
        return Iterator(this, firstVisibleLine, -static_cast<float>(GetVScrollOffsetInFixp()));
    }
};

class DocView {
public:
    uint8_t pad00[0x50];
    LineBuffer mLineBuffer;
    bool ForceReformat();
    unsigned int GetBottomVScroll();
};

// src: PC_PDB_2019 0x142288800
unsigned int DocView::GetBottomVScroll()
{
    ForceReformat();
    LineBuffer::Iterator it = mLineBuffer.BeginVisible();
    unsigned int bottom = 0;
    for (; !it.IsFinished() && it.IsVisible(); ++it)
        bottom = it.index;
    return bottom;
}
}}}
}   // namespace f4m_142288800

// @f4 0x142288e30
namespace f4m_142288e30 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.cpp, DocView::GetCursorPosAtPoint
// src: PC_PDB_2019 0x142288e30

namespace Scaleform { namespace Render { namespace Text {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;

template<class T>
struct RectData
{
    T x1, y1, x2, y2;
};

template<>
struct __declspec(align(16)) RectData<float>
{
    float x1, y1, x2, y2;
};

typedef RectData<float> RectF;

class Line;
class LineBuffer;

class LineBufferIterator
{
    friend class LineBuffer;
    LineBuffer*         pLineBuffer;
    const void*         pHighlight;
    unsigned            CurrentPos;
    float               YOffset;
    bool                StaticText;
public:
    inline LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset = 0);
    LineBufferIterator() : pLineBuffer(0), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
    LineBufferIterator(const LineBufferIterator& it) :
        pLineBuffer(it.pLineBuffer), pHighlight(it.pHighlight), CurrentPos(it.CurrentPos), YOffset(it.YOffset),
        StaticText(it.StaticText) {}
    inline bool IsFinished() const;
    unsigned GetIndex() const { return ((int)CurrentPos >= 0) ? unsigned(CurrentPos) : ~0u; }
    LineBufferIterator operator+(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos + delta, YOffset); }
    LineBufferIterator operator-(unsigned delta) const { return LineBufferIterator(*pLineBuffer, CurrentPos - delta, YOffset); }
};

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum { Flag_StaticText = 0x04 };
    unsigned char Flags;
    bool IsStaticText() const { return (Flags & Flag_StaticText) != 0; }
};

template<class T>
class ArrayLH
{
public:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
};

class LineBuffer
{
public:
    ArrayLH<Line*>      Lines;
    LineBufferGeometry  Geom;
    char                pad[8];
    unsigned            LastHScrollOffset;

    LineBufferIterator Begin() { return LineBufferIterator(*this, 0); }
    LineBufferIterator FUN_1423ea9b0(float yoff);
    unsigned GetVScrollOffsetInFixp() const;
    unsigned FUN_1423eadc0() const;
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }
    bool IsStaticText() const { return Geom.IsStaticText(); }
};

inline LineBufferIterator::LineBufferIterator(LineBuffer& lb, unsigned pos, float yoffset) :
    pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
inline bool LineBufferIterator::IsFinished() const
{
    return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0;
}

class DocView
{
public:
    UPInt GetCursorPosAtPoint(float x, float y);
    void FUN_1422861a0();
    UPInt FUN_142288fd0(unsigned lineIndex, float relativeOffsetX);
    void ForceReformat() { if (RTFlags & 3) { FUN_1422861a0(); RTFlags &= ~3; } }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
    RectF       ViewRect;
    char        pad2[331 - 192];
    unsigned char RTFlags;
};

UPInt DocView::GetCursorPosAtPoint(float x, float y)
{
    ForceReformat();
    x -= mLineBuffer.Geom.VisibleRect.x1 - ViewRect.x1;
    y -= mLineBuffer.Geom.VisibleRect.y1 - ViewRect.y1;
    LineBufferIterator it = mLineBuffer.FUN_1423ea9b0(y + mLineBuffer.FUN_1423eadc0());
    if (it.IsFinished())
    {
        if (y <= 0)
            it = mLineBuffer.Begin();
        else
            it = mLineBuffer.Begin() + mLineBuffer.GetSize() - 1;
    }
    if (!it.IsFinished())
    {
        return FUN_142288fd0(it.GetIndex(), x);
    }
    return (mLineBuffer.GetSize() == 0) ? 0 : (UPInt)-1;
}

}}}
}   // namespace f4m_142288e30

// @f4 0x142288f60
namespace f4m_142288f60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace Render { namespace Text {
class DocView;
} } }

unsigned __int64 FUN_142288f60(Scaleform::Render::Text::DocView* object, unsigned int offset, float scale);

namespace Scaleform { namespace Render { namespace Text {

class DocView
{
public:
    void Format();
    uint8_t unknown000[0x58];
    uint32_t unknown058;
    uint8_t unknown05c[0xef];
    uint8_t unknown14b;

protected:
    unsigned __int64 GetCursorPosInLineByOffset(unsigned int offset, float scale);

    friend unsigned __int64 f4m_142288f60::FUN_142288f60(DocView* object, unsigned int offset, float scale);
};

} } }

unsigned __int64 FUN_142288f60(Scaleform::Render::Text::DocView* object, unsigned int offset, float scale)
{
    if (offset >= object->unknown058)
        return -1;
    if ((object->unknown14b & 3) != 0)
    {
        object->Format();
        object->unknown14b &= 0xfc;
    }
    return object->GetCursorPosInLineByOffset(offset, scale);
}
}   // namespace f4m_142288f60
