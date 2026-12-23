// src/f4staging/f4blk_1423e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <limits.h>
#include <math.h>
#include <string.h>
#include <new>

// @f4 0x1423ea7d0
namespace f4m_1423ea7d0 {
// src: PC_PDB_2019 0x1423ea7d0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace Alg
    {
        // a binary search for the first element of [start, end) that is not less than the value
        template <class List, class Item, class Compare>
        unsigned __int64 LowerBoundSliced(const List& list, unsigned __int64 start, unsigned __int64 end,
                                          const Item& value, Compare less)
        {
            __int64 first = static_cast<__int64>(start);
            __int64 count = static_cast<__int64>(end - start);
            while (count > 0)
            {
                __int64 half = count >> 1;
                __int64 middle = first + half;
                if (less(list[middle], value))
                {
                    first = middle + 1;
                    count = count - half - 1;
                }
                else
                {
                    count = half;
                }
            }
            return static_cast<unsigned __int64>(first);
        }

        // the same search over the whole list
        template <class List, class Item, class Compare>
        unsigned __int64 LowerBound(const List& list, const Item& value, Compare less)
        {
            return LowerBoundSliced(list, 0, list.GetSize(), value, less);
        }
    }

    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        namespace Text
        {
            class Highlighter;

            // src: PDB 1.10.155 (members, IsStaticText)
            struct LineBufferGeometry
            {
                bool IsStaticText() const { return (Flags & 4) != 0; }   // the static-text bit

                unsigned int FirstVisibleLinePos;
                uint8_t unknown004[0x20];
                unsigned char Flags;
                uint8_t unknown025[0xb];
            };

            // src: PDB 1.10.155 (members, nested types, helpers)
            class LineBuffer
            {
            public:
                // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetOffsetX, GetOffsetY, GetLeading)
                struct LineData32
                {
                    int GetLeading() const { return int(Leading); }
                    int GetWidth() const { return int(Width); }
                    int GetHeight() const { return int(Height); }
                    int GetOffsetX() const { return OffsetX; }
                    int GetOffsetY() const { return OffsetY; }

                    unsigned long GlyphsCount;
                    unsigned long TextPos;
                    long OffsetX;
                    long OffsetY;
                    unsigned long Width;
                    unsigned long Height;
                    unsigned long ParagraphId;
                    unsigned long TextLength;
                    unsigned short ParagraphModId;
                    unsigned short BaseLineOffset;
                    short Leading;
                };

                // src: PDB 1.10.155 (members, GetWidth, GetHeight, GetOffsetX, GetOffsetY, GetLeading)
                struct LineData8
                {
                    int GetLeading() const { return int(Leading); }
                    int GetWidth() const { return int(Width); }
                    int GetHeight() const { return int(Height); }
                    int GetOffsetX() const { return OffsetX; }
                    int GetOffsetY() const { return OffsetY; }

                    unsigned long ParagraphId;
                    unsigned long TextPosAndLength;
                    long OffsetX;
                    long OffsetY;
                    unsigned short Width;
                    unsigned short Height;
                    unsigned short ParagraphModId;
                    unsigned short BaseLineOffset;
                    unsigned char GlyphsCount;
                    char Leading;
                };

                // src: PDB 1.10.155 (members, IsData8 and the getters that pick the line's format)
                class Line
                {
                public:
                    bool IsData8() const { return (MemSize & 0x80000000u) != 0; }   // the short-format bit

                    int GetLeading() const { return IsData8() ? Data8.GetLeading() : Data32.GetLeading(); }
                    int GetWidth() const { return IsData8() ? Data8.GetWidth() : Data32.GetWidth(); }
                    int GetHeight() const { return IsData8() ? Data8.GetHeight() : Data32.GetHeight(); }
                    int GetOffsetX() const { return IsData8() ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
                    int GetOffsetY() const { return IsData8() ? Data8.GetOffsetY() : Data32.GetOffsetY(); }

                    unsigned long MemSize;
                    union
                    {
                        LineData32 Data32;
                        LineData8 Data8;
                        uint8_t unknown000[0x28];
                    };
                };

                // src: PDB 1.10.155 (Compare, Less)
                struct LineYOffsetComparator
                {
                    static int Compare(const Line* line, float offsetY)
                    {
                        float top = (float)line->GetOffsetY();
                        if (offsetY >= top && offsetY < top + line->GetHeight() + line->GetLeading())
                        {
                            return 0;
                        }
                        return int(top - offsetY);
                    }
                    static int Less(const Line* line, float offsetY)
                    {
                        return Compare(line, offsetY) < 0;
                    }
                };

                // src: PDB 1.10.155 (members, constructors)
                class Iterator
                {
                    friend class LineBuffer;

                    Iterator(LineBuffer& buffer, unsigned int pos, float offsetY = 0)
                        : pLineBuffer(&buffer), pHighlight(0), CurrentPos(pos), YOffset(offsetY),
                          StaticText(buffer.IsStaticText())
                    {
                    }

                public:
                    Iterator() : pLineBuffer(0), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
                    Iterator(const Iterator& other)
                        : pLineBuffer(other.pLineBuffer), pHighlight(other.pHighlight), CurrentPos(other.CurrentPos),
                          YOffset(other.YOffset), StaticText(other.StaticText)
                    {
                    }

                private:
                    LineBuffer* pLineBuffer;
                    const Highlighter* pHighlight;
                    unsigned int CurrentPos;
                    float YOffset;
                    bool StaticText;
                };

                bool IsStaticText() const { return Geom.IsStaticText(); }

                Iterator FindLineAtOffset(const Point<float>& p);

                ArrayLH<Line*, 2, ArrayDefaultPolicy> Lines;
                uint8_t unknown018[0x8];
                LineBufferGeometry Geom;
                uint8_t unknown050[0x10];
            };

            LineBuffer::Iterator LineBuffer::FindLineAtOffset(const Point<float>& p)
            {
                if (Lines.GetSize() > 0)
                {
                    unsigned __int64 i = Alg::LowerBound(Lines, p.y, LineYOffsetComparator::Less);
                    if (i == Lines.GetSize())
                    {
                        --i;
                    }
                    Line* line = Lines[(unsigned int)i];
                    int firstOffsetY = line->GetOffsetY();
                    while (line)
                    {
                        if (p.y >= line->GetOffsetY() &&
                            p.y < line->GetOffsetY() + line->GetHeight() + line->GetLeading())
                        {
                            if (p.x >= line->GetOffsetX() && p.x < line->GetOffsetX() + line->GetWidth())
                            {
                                return Iterator(*this, (unsigned int)i);
                            }
                            if (++i == Lines.GetSize())
                            {
                                break;
                            }
                            line = Lines[(unsigned int)i];
                            if (line->GetOffsetY() != firstOffsetY)
                            {
                                break;
                            }
                        }
                        else
                        {
                            break;
                        }
                    }
                }
                return Iterator();
            }
        }
    }
}
}   // namespace f4m_1423ea7d0

// @f4 0x1423ea9b0
namespace f4m_1423ea9b0 {
namespace Scaleform
{
    typedef ptrdiff_t SPInt;
    typedef size_t UPInt;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID, class SizePolicy>
    class ArrayLH
    {
    public:
        T* Data;
        UPInt Size;
        SizePolicy Policy;
        UPInt AllocatorPad;

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }
        const T& operator[](UPInt index) const { return Data[index]; }
    };

    namespace Render
    {
        namespace Text
        {
            class Highlighter;

            struct LineBufferGeometry
            {
                uint64_t field00;
                uint64_t field08;
                uint64_t field10;
                uint64_t field18;
                uint32_t field20;
                uint8_t Flags; // +0x24 -> +0x44 in LineBuffer
                uint8_t pad25;
                uint16_t pad26;
                uint64_t field28;
            };

            class LineBuffer
            {
            public:
                struct LineData8
                {
                    uint32_t MemSize;       // +0x00
                    uint32_t field04;       // +0x04
                    uint64_t field08;       // +0x08
                    int32_t OffsetY;        // +0x10
                    uint16_t Width;         // +0x14
                    uint16_t Height;        // +0x16
                    uint32_t TextPos;       // +0x18
                    uint8_t TextLength;     // +0x1c
                    int8_t Leading;         // +0x1d
                };

                struct LineData32
                {
                    uint32_t MemSize;       // +0x00
                    uint32_t field04;       // +0x04
                    uint64_t field08;       // +0x08
                    int32_t OffsetY;        // +0x10
                    uint32_t Width;         // +0x14
                    uint32_t Height;        // +0x18
                    uint32_t TextPos;       // +0x1c
                    uint32_t TextLength;    // +0x20
                    uint32_t BaseLineOffset;// +0x24
                    int16_t Leading;        // +0x28
                };

                class Line
                {
                public:
                    union
                    {
                        LineData8 Data8;
                        LineData32 Data32;
                    };

                    bool IsData8() const { return (Data8.MemSize & 0x80000000u) != 0; }
                    int32_t GetOffsetY() const { return IsData8() ? Data8.OffsetY : Data32.OffsetY; }
                    int32_t GetHeight() const { return IsData8() ? static_cast<int32_t>(Data8.Height) : static_cast<int32_t>(Data32.Height); }
                    int32_t GetLeading() const { return IsData8() ? static_cast<int32_t>(Data8.Leading) : static_cast<int32_t>(Data32.Leading); }
                };

                struct TextLineAllocator
                {
                    uint32_t AllocatorData;
                };

                class Iterator
                {
                public:
                    LineBuffer* pLineBuffer;        // +0x00
                    const Highlighter* pHighlight;  // +0x08
                    unsigned int CurrentPos;        // +0x10
                    float YOffset;                  // +0x14
                    bool StaticText;                // +0x18

                    Iterator()
                        : pLineBuffer(0)
                        , pHighlight(0)
                        , CurrentPos(0)
                        , YOffset(0.0f)
                        , StaticText(false)
                    {
                    }

                    Iterator(LineBuffer& lineBuffer, unsigned int pos, float yOffset)
                        : pLineBuffer(&lineBuffer)
                        , pHighlight(0)
                        , CurrentPos(pos)
                        , YOffset(yOffset)
                        , StaticText(lineBuffer.IsStaticText())
                    {
                    }
                };

                ArrayLH<Line*, 2, ArrayDefaultPolicy> Lines; // +0x00
                LineBufferGeometry Geom;                     // +0x20
                TextLineAllocator LineAllocator;             // +0x50
                unsigned int LastHScrollOffset;              // +0x54

                bool IsStaticText() const { return (Geom.Flags & 4) != 0; }

                Iterator FindLineAtYOffset(float yoff);
            };

            struct LineYOffsetComparator
            {
                static int Compare(const LineBuffer::Line* p1, float yoff)
                {
                    float y = static_cast<float>(p1->GetOffsetY());
                    if (yoff >= y && yoff < y + static_cast<float>(p1->GetHeight()) + static_cast<float>(p1->GetLeading()))
                    {
                        return 0;
                    }
                    return static_cast<int>(y - yoff);
                }

                static bool Less(const LineBuffer::Line* p1, float yoff)
                {
                    return Compare(p1, yoff) < 0;
                }
            };

            // src: PC_PDB_2019 0x1423ea9b0
            LineBuffer::Iterator LineBuffer::FindLineAtYOffset(float yoff)
            {
                if (Lines.GetSize() > 0)
                {
                    SPInt len = static_cast<SPInt>(Lines.GetSize());
                    UPInt first = 0;
                    while (len > 0)
                    {
                        SPInt half = len >> 1;
                        UPInt middle = first + half;
                        if (LineYOffsetComparator::Less(Lines[middle], yoff))
                        {
                            first = middle + 1;
                            len = len - half - 1;
                        }
                        else
                        {
                            len = half;
                        }
                    }

                    if (first == Lines.GetSize())
                    {
                        --first;
                    }

                    Line* pline = Lines[static_cast<unsigned int>(first)];
                    if (yoff >= static_cast<float>(pline->GetOffsetY()) &&
                        yoff < static_cast<float>(pline->GetOffsetY() + pline->GetHeight() + pline->GetLeading()))
                    {
                        return Iterator(*this, static_cast<unsigned int>(first), 0.0f);
                    }
                }
                return Iterator();
            }
        }
    }
}
}   // namespace f4m_1423ea9b0

// @f4 0x1423eab20
namespace f4m_1423eab20 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp, LineBuffer::FindLineByTextPos
// src: PC_PDB_2019 0x1423eab20

namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned int UInt32;
typedef int SInt32;
typedef unsigned short UInt16;
typedef short SInt16;
typedef unsigned char UInt8;
typedef signed char SInt8;

namespace Alg
{
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}

namespace Render {

template<class T> class __declspec(align(16)) Rect
{
public:
    T c[4];
};
typedef Rect<float> RectF;

namespace Text {

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04
    };
    UInt8    Flags;

    bool IsStaticText() const       { return (Flags & Flag_StaticText) != 0; }
};

class LineBuffer
{
public:
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        UInt32                  ParagraphId;
        UInt32                  TextLength;
        UInt16                  ParagraphModId;
        UInt16                  BaseLineOffset;
        SInt16                  Leading;

        unsigned GetTextPos() const         { return TextPos; }
        unsigned GetTextLength() const { return TextLength; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        UInt8   GlyphsCount;
        SInt8   Leading;
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,

            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };
        unsigned GetTextPos() const
        {
            unsigned v = (TextPosAndLength >> Shift_TextPos) & Mask_TextPos;
            return (v == Mask_TextPos) ? ~0u : v;
        }
        unsigned GetTextLength() const { return (TextPosAndLength >> Shift_TextLength) & Mask_TextLength; }
    };

    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,

            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,

            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        inline bool IsData32() const { return !IsData8(); }

        unsigned GetTextPos() const
        {
            return IsData8() ? Data8.GetTextPos() : Data32.GetTextPos();
        }
        unsigned GetTextLength() const
        {
            return IsData8() ? Data8.GetTextLength() : Data32.GetTextLength();
        }
    };

    template<class T> class ArrayLH
    {
    public:
        T*    Data;
        UPInt Size;
        UPInt Policy;
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) const { return Data[index]; }
    };

    class Iterator
    {
        friend class LineBuffer;

        LineBuffer*         pLineBuffer;
        const void*         pHighlight;
        unsigned            CurrentPos;
        float               YOffset;
        bool                StaticText;

        Iterator(LineBuffer& lb, unsigned pos, float yoffset = 0):
            pLineBuffer(&lb), pHighlight(0), CurrentPos(pos), YOffset(yoffset), StaticText(lb.IsStaticText()) {}
    public:
        Iterator():pLineBuffer(0), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
        Iterator(const Iterator& it):
            pLineBuffer(it.pLineBuffer), pHighlight(it.pHighlight), CurrentPos(it.CurrentPos), YOffset(it.YOffset),
            StaticText(it.StaticText) {}
    };

    struct LineIndexComparator
    {
        static int Compare(const Line* p1, int index)
        {
            int si1 = p1->GetTextPos();
            if (index >= si1 && index < (int)(si1 + p1->GetTextLength()))
                return 0;
            return si1 - index;
        }
        static int Less(const Line* p1, int index)
        {
            return Compare(p1, index) < 0;
        }
    };

    ArrayLH<Line*>      Lines;
    char                pad[8];
    LineBufferGeometry  Geom;
    UInt32              LineAllocator;
    UInt32              LastHScrollOffset;

    bool IsStaticText() const { return Geom.IsStaticText(); }

    Iterator FindLineByTextPos(UPInt textPos);
};

LineBuffer::Iterator LineBuffer::FindLineByTextPos(UPInt textPos)
{
    if (Lines.GetSize() > 0)
    {
        UPInt i = Alg::LowerBound(Lines, (unsigned)textPos, LineIndexComparator::Less);
        if (i == Lines.GetSize())
            --i;
        Line* pline = Lines[(unsigned)i];
        unsigned lineTextPos = pline->GetTextPos();
        if (textPos >= lineTextPos && textPos <= lineTextPos + pline->GetTextLength())
            return Iterator(*this, (unsigned)i);
    }
    return Iterator();
}

}}}
}   // namespace f4m_1423eab20

// @f4 0x1423eac70
namespace f4m_1423eac70 {
struct Allocator_1423eac70
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_1423eac70* DAT_146577eb0;

void FUN_1423eb4e0(void* block);

struct Owner_1423eac70
{
    void FUN_1423eac70(void* block);
};

// Destroys the block, then returns it to the allocator.
void Owner_1423eac70::FUN_1423eac70(void* block)
{
    if (block)
    {
        FUN_1423eb4e0(block);
        DAT_146577eb0->Free(block);
    }
}
}   // namespace f4m_1423eac70

// @f4 0x1423eacb0
namespace f4m_1423eacb0 {
// Record header: the top bit of the first word selects the short layout
// (byte count at +0x1c, items from +0x1e) or the long one (dword count at +0x04, items from +0x2a).
struct PackedRecord {
    uint32_t unk00 : 31;
    uint32_t isShort : 1;  // bit 31
    uint32_t longCount;    // +0x04
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t shortCount;    // +0x1c
    uint8_t unk1D;
    uint8_t shortItems[12];  // +0x1e
    uint8_t longItems[6];    // +0x2a

    bool IsShort() const { return isShort; }
    uint8_t* GetItems() { return IsShort() ? shortItems : longItems; }
    static void* AlignUp(uintptr_t address) { return reinterpret_cast<void*>((address + 7) & ~static_cast<uintptr_t>(7)); }
    void* FUN_1423eacb0();
};

// Returns the 8-byte aligned end of the record's item table.
void* PackedRecord::FUN_1423eacb0() {
    uint8_t* start = GetItems();
    if (IsShort())
        return AlignUp(reinterpret_cast<uintptr_t>(reinterpret_cast<uint64_t*>(start) + shortCount));
    return AlignUp(reinterpret_cast<uintptr_t>(reinterpret_cast<uint64_t*>(start) + longCount));
}
}   // namespace f4m_1423eacb0

// @f4 0x1423eacf0
namespace f4m_1423eacf0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10[0x34];
    uint8_t unk44;
};

extern "C" uint64_t FUN_1423eacf0(TargetStruct* self, uint32_t index)
{
    if (index >= self->unk08)
    {
        return 0;
    }

    uint64_t* array = (uint64_t*)self->unk00;
    uint64_t value = array[index];
    self->unk44 |= 1;
    return value;
}
}   // namespace f4m_1423eacf0

// @f4 0x1423ead10
namespace f4m_1423ead10 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" uint64_t FUN_1423ead10(TargetStruct* self, uint32_t index)
{
    if (index >= self->unk08)
    {
        return 0;
    }

    uint64_t* array = (uint64_t*)self->unk00;
    return array[index];
}
}   // namespace f4m_1423ead10

// @f4 0x1423ead30
namespace f4m_1423ead30 {
namespace Scaleform {
namespace Render {
namespace Text {
class LineBuffer {
public:
    class Line {
    public:
        uint32_t sizeAndFlags;
        union {
            struct { uint8_t pad04[0x12]; uint16_t height; } compactLine;
            struct { uint8_t pad04[0x14]; int height; } fullLine;
        };
        enum { Compact = 1 };
        uint8_t HeaderFlags() const { return static_cast<uint8_t>(sizeAndFlags >> 31); }
        bool IsCompact() const { return (HeaderFlags() & Compact) != 0; }
        int GetHeight() const { return IsCompact() ? compactLine.height : fullLine.height; }
    };

    struct LineArray {
        Line** data;
        size_t size;
        size_t GetSize() const { return size; }
        Line* operator[](size_t index) const { return data[index]; }
    } Lines;
    uint8_t pad10[0x34];
    uint8_t geometryFlags;

    class Iterator {
    public:
        Iterator(const LineBuffer* buffer, unsigned int index)
            : buffer(buffer), context(0), index(index), offset(0), isStatic((buffer->geometryFlags & 4) != 0)
        {}
        bool IsFinished() const {
            return !buffer || index >= buffer->Lines.GetSize() || static_cast<int>(index) < 0;
        }
        Line* operator->() const { return buffer->Lines[index]; }
        Iterator& operator++() {
            if (index < buffer->Lines.size)
                ++index;
            return *this;
        }
        const LineBuffer* buffer;
        const void* context;
        unsigned int index;
        float offset;
        bool isStatic;
    };
    Iterator Begin() const { return Iterator(this, 0); }
    unsigned int GetSize() const { return static_cast<unsigned int>(Lines.GetSize()); }
    int GetMinLineHeight() const;
};

template<class T>
inline T Minimum(T candidate, const T& current)
{
    if (candidate < current)
        return candidate;
    return current;
}

// src: PC_PDB_2019 0x1423ead30
int LineBuffer::GetMinLineHeight() const
{
    if (GetSize() == 0)
        return 0;
    int minHeight = INT_MAX;
    for (Iterator it = Begin(); !it.IsFinished(); ++it) {
        minHeight = Minimum(it->GetHeight(), minHeight);
    }
    return minHeight;
}
}}}
}   // namespace f4m_1423ead30

// @f4 0x1423ead90
namespace f4m_1423ead90 {
// A four-byte value returned through memory.
struct Value_1423ead90
{
    Value_1423ead90(const Value_1423ead90& other) : value(other.value) {}

    uint32_t value;
};

struct Object_1423ead90
{
    Value_1423ead90 FUN_1423ead90() const;

    uint8_t unk00[0x7C];
    Value_1423ead90 value; // 0x7C
};

// Returns a copy of the value.
Value_1423ead90 Object_1423ead90::FUN_1423ead90() const
{
    return value;
}
}   // namespace f4m_1423ead90

// @f4 0x1423eada0
namespace f4m_1423eada0 {
// A four-byte value returned through memory.
struct Value_1423eada0
{
    Value_1423eada0(const Value_1423eada0& other) : value(other.value) {}

    uint32_t value;
};

struct Object_1423eada0
{
    Value_1423eada0 FUN_1423eada0() const;

    uint8_t unk00[0x78];
    Value_1423eada0 value; // 0x78
};

// Returns a copy of the value.
Value_1423eada0 Object_1423eada0::FUN_1423eada0() const
{
    return value;
}
}   // namespace f4m_1423eada0

// @f4 0x1423eadb0
namespace f4m_1423eadb0 {
struct Obj {
    char m_pad[0x90];
    int m_value;
};

int FUN_1423eadb0(Obj* self) { return self->m_value; }
}   // namespace f4m_1423eadb0

// @f4 0x1423eadc0
namespace f4m_1423eadc0 {
namespace Scaleform {
namespace Render {
namespace Text {
class LineBuffer {
    enum { Data8Flag = 0x80000000u };

    struct LineData8 {
        unsigned ParagraphId;
        unsigned TextPos : 24;
        unsigned TextLength : 8;
        int OffsetX;
        int OffsetY;
    };

    struct LineData32 {
        unsigned NumGlyphs;
        unsigned TextPos;
        int OffsetX;
        int OffsetY;
    };

    class Line {
        unsigned MemSizeAndFlags;
        union {
            LineData8 Data8;
            LineData32 Data32;
        };

    public:
        bool IsData8() const { return (MemSizeAndFlags & Data8Flag) != 0; }
        int GetOffsetY() const { return IsData8() ? Data8.OffsetY : Data32.OffsetY; }
    };

    struct {
        Line** Data;
        size_t Size;
        size_t Capacity;
    } Lines;

    unsigned GetFirstVisibleLine() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x20);
    }

    class ConstIterator {
        const LineBuffer* Buffer;
        unsigned Index;

    public:
        ConstIterator(const LineBuffer* buffer, unsigned index) : Buffer(buffer), Index(index) {}

        bool IsFinished() const
        {
            return !Buffer || Index >= Buffer->Lines.Size || static_cast<int>(Index) < 0;
        }

        const Line* operator->() const { return Buffer->Lines.Data[Index]; }
    };

public:
    unsigned GetVScrollOffsetInFixp() const;
};

// src: PC_PDB_2019 0x1423eadc0
unsigned LineBuffer::GetVScrollOffsetInFixp() const
{
    const unsigned firstVisible = GetFirstVisibleLine();
    if (firstVisible == 0 || firstVisible >= Lines.Size)
        return 0;

    const ConstIterator visible(this, firstVisible);
    const ConstIterator first(this, 0);
    if (visible.IsFinished() || first.IsFinished())
        return 0;

    const unsigned visibleY = visible->GetOffsetY();
    const unsigned firstY = first->GetOffsetY();
    return visibleY - firstY;
}
}
}
}
}   // namespace f4m_1423eadc0

// @f4 0x1423eae00
namespace f4m_1423eae00 {
// Reasoned: the length of a 2D vector made of the floats at 0x30 and 0x40.
struct FUN_1423eae00_Object
{
    float FUN_1423eae00() const;

    uint8_t unk00[0x30];
    float   a;  // 0x30
    uint8_t pad[0x40 - 0x30 - 4];
    float   b;  // 0x40
};

float FUN_1423eae00_Object::FUN_1423eae00() const
{
    return sqrtf(a * a + b * b);
}
}   // namespace f4m_1423eae00

// @f4 0x1423eae20
namespace f4m_1423eae20 {
// Reasoned: the length of a 2D vector made of the floats at 0x34 and 0x44.
struct FUN_1423eae20_Object
{
    float FUN_1423eae20() const;

    uint8_t unk00[0x34];
    float   a;  // 0x34
    uint8_t pad[0x44 - 0x34 - 4];
    float   b;  // 0x44
};

float FUN_1423eae20_Object::FUN_1423eae20() const
{
    return sqrtf(a * a + b * b);
}
}   // namespace f4m_1423eae20

// @f4 0x1423eae40
namespace f4m_1423eae40 {
// An object with packed flags at +0x6.  src: reasoned name
struct Flags {
    char unknown000[0x6];
    uint16_t bits;

    uint32_t FUN_1423eae40() const;
};

// The 1-bit field at bit 12.
uint32_t Flags::FUN_1423eae40() const
{
    return (bits >> 12) & 1;
}
}   // namespace f4m_1423eae40

// @f4 0x1423eae50
namespace f4m_1423eae50 {
// An object with packed flags at +0x6.  src: reasoned name
struct Flags {
    char unknown000[0x6];
    uint16_t bits;

    uint32_t FUN_1423eae50() const;
};

// The 1-bit field at bit 13.
uint32_t Flags::FUN_1423eae50() const
{
    return (bits >> 13) & 1;
}
}   // namespace f4m_1423eae50

// @f4 0x1423eae60
namespace f4m_1423eae60 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

bool FUN_1423eae60(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_1423eae60

// @f4 0x1423eae70
namespace f4m_1423eae70 {
namespace Scaleform { namespace Render { namespace Text {

#pragma pack(push, 1)

class LineBuffer
{
public:
    struct Element
    {
        unsigned int   Char;
        unsigned short StyleFlags;
        unsigned char  Pad;
        unsigned char  Flags;
    };

    struct LineData32
    {
        unsigned int  TextLength;
        unsigned char Gap[0x22];
        Element       Data[1];
    };

    struct LineData8
    {
        unsigned char Gap[0x18];
        unsigned char TextLength;
        unsigned char Pad;
        Element       Data[1];
    };

    class Line
    {
    public:
        unsigned int MemSize : 31;
        unsigned int Use8Bit : 1;

        union
        {
            LineData32 Data32;
            LineData8  Data8;
        };

        bool HasNewLine() const;
    };
};

#pragma pack(pop)

// src: PC_PDB_2019 0x1423eae70
bool LineBuffer::Line::HasNewLine() const
{
    const bool use8 = Use8Bit != 0;
    unsigned int length = use8 ? Data8.TextLength : Data32.TextLength;
    if (length != 0)
    {
        const Element* data = use8 ? Data8.Data : Data32.Data;
        const unsigned int last = length - 1;
        return (data[last].Flags & 1) && (data[last].StyleFlags & 0xf000);
    }
    return false;
}

}}}
}   // namespace f4m_1423eae70

// @f4 0x1423eaec0
namespace f4m_1423eaec0 {
void FUN_1423eaec0(void* ptr)
{
    *(int32_t*)((uint8_t*)ptr + 0x16) = 0;
    memset((uint8_t*)ptr + 4, 0, 16);
}
}   // namespace f4m_1423eaec0

// @f4 0x1423eaee0
namespace f4m_1423eaee0 {
namespace Scaleform
{
namespace Render
{
namespace Text
{

// Stand-ins for the Scaleform::Render::Text types not published in the shared
// headers (Q5 debt).  Layouts follow the 2019-10-20 symbols: Line is 44 bytes
// with MemSize at 0 and both data records at 4.
class LineBuffer
{
public:
    struct LineData32 // 38 bytes
    {
        unsigned long GlyphsCount;
        unsigned long TextPos;
        long OffsetX, OffsetY;
        unsigned long Width, Height;
        unsigned long ParagraphId;
        unsigned long TextLength;
        unsigned short ParagraphModId;
        unsigned short BaseLineOffset;
        short Leading;
    };

    struct LineData8 // 26 bytes
    {
        unsigned long ParagraphId;
        unsigned long TextPosAndLength; // index of the first char / length in the top octet
        long OffsetX, OffsetY;
        unsigned short Width, Height;
        unsigned short ParagraphModId;
        unsigned short BaseLineOffset;
        unsigned char GlyphsCount;
        signed char Leading;

        void Init()
        {
            GlyphsCount = 0;
            TextPosAndLength = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
        }
    };

    class Line
    {
        unsigned long MemSize;

        enum Flags
        {
            Flags_Data8 = 0x80000000,       // if set, Data8 is in use
            Flags_Initialized = 0x40000000,
            Flags_RightToLeft = 0x20000000,

            Mask_MemSize = 0x07FFFFFF,
            Shift_MemSize = 0
        };

        union
        {
            LineData32 Data32;
            LineData8 Data8;
        };

    public:
        void InitLine8();
    };
};

// src: PC_PDB_2019 0x1423eaee0
void LineBuffer::Line::InitLine8()
{
    MemSize &= Mask_MemSize;
    MemSize |= Flags_Data8;
    MemSize |= Flags_Initialized;

    Data8.Init();
}

}}}
}   // namespace f4m_1423eaee0

// @f4 0x1423eaf00
namespace f4m_1423eaf00 {
struct Buffer
{
    void** items;
    uint64_t count;
};

extern "C" void FUN_1423eb8b0(Buffer* object, uint64_t count);
extern "C" void FUN_142936d6e(void* destination, const void* source, uint64_t size);

void FUN_1423eaf00(Buffer* object, uint64_t index, void* const& source)
{
    FUN_1423eb8b0(object, object->count + 1);
    uint64_t count = object->count;
    if (index < count - 1)
    {
        void** items = object->items;
        FUN_142936d6e(&items[index + 1], &items[index], (count - index - 1) * 8);
    }
    void** slot = &object->items[index];
    if (slot != NULL)
        *slot = source;
}
}   // namespace f4m_1423eaf00

// @f4 0x1423eaf70
namespace f4m_1423eaf70 {
// src: PC_PDB_2019 0x1423eaf70
namespace Scaleform { namespace Render { namespace Text {

class LineBuffer
{
public:
    enum LineType { Line8, Line32 };

    // A line header; the top bit of the first word says whether the compact 8-bit layout is used.
    struct Line
    {
        unsigned MemSize : 31;
        unsigned Data8 : 1;
        unsigned NumGlyphs32;        // 0x04
        uint8_t unknown08[0x14];
        uint8_t NumGlyphs8;          // 0x1c

        bool IsData8() const { return Data8 != 0; }
        void SetNumGlyphs(unsigned numGlyphs)
        {
            if (IsData8())
                NumGlyphs8 = (uint8_t)numGlyphs;
            else
                NumGlyphs32 = numGlyphs;
        }
    };

    struct TextLineAllocator
    {
        uint8_t unknown00[8];
    };

    struct LineArray
    {
        Line** Data;     // 0x00
        size_t Size;     // 0x08
        size_t Policy;   // 0x10
    };

    static unsigned CalcLineSize(unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType)
    {
        unsigned size = (lineType == Line8) ? 0x1a : 0x26;
        size += glyphCount * 8 + 4;
        size = (size + 7) & ~7u;
        size += formatDataElementsCount * 8;
        return size;
    }

    Line* InsertNewLine(unsigned lineIdx, unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType);

    LineArray Lines;                     // 0x00
    uint8_t unknown18[0x38];
    TextLineAllocator LineAllocator;     // 0x50
};

}}}

using Scaleform::Render::Text::LineBuffer;

LineBuffer::Line* FUN_1423e95e0(LineBuffer::TextLineAllocator* allocator, unsigned size, LineBuffer::LineType lineType);  // AllocLine
void FUN_1423eb8b0(LineBuffer::LineArray* lines, size_t newSize);  // ArrayData::Resize
void* FUN_142936d6e(void* destination, const void* source, size_t count);  // memmove (CRT thunk)

namespace Scaleform { namespace Render { namespace Text {

LineBuffer::Line* LineBuffer::InsertNewLine(unsigned lineIdx, unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType)
{
    unsigned size = CalcLineSize(glyphCount, formatDataElementsCount, lineType);
    Line* line = FUN_1423e95e0(&LineAllocator, size, lineType);
    if (!line)
        return 0;
    line->SetNumGlyphs(glyphCount);

    size_t index = lineIdx;
    FUN_1423eb8b0(&Lines, Lines.Size + 1);
    if (index < Lines.Size - 1)
        FUN_142936d6e(Lines.Data + index + 1, Lines.Data + index, (Lines.Size - 1 - index) * sizeof(Line*));
    new (Lines.Data + index) Line*(line);
    return line;
}

}}}
}   // namespace f4m_1423eaf70
