// src/f4staging/f4blk_1423e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423e9030
namespace f4m_1423e9030 {
extern "C" void* FUN_1423e9030(void* self, int64_t lo, int64_t hi, float* key, int (*cmp)(void*, float));

extern "C" void* FUN_1423e9030(void* self, int64_t lo, int64_t hi, float* key, int (*cmp)(void*, float))
{
    int64_t count = hi - lo;
    int64_t pos = lo;
    if (count > 0) {
        do {
            void** data = *reinterpret_cast<void***>(self);
            float k = *key;
            int64_t half = count >> 1;
            int64_t mid = half + pos;
            if (cmp(data[mid], k)) {
                pos = mid + 1;
                count = count + (-1 - half);
            } else {
                count = half;
            }
        } while (count > 0);
    }
    return reinterpret_cast<void*>(pos);
}
}   // namespace f4m_1423e9030

// @f4 0x1423e9190
namespace f4m_1423e9190 {
// src: PC_PDB_2019 0x1423e9190 (declaration types; members are read and written at byte offsets)

uint64_t FUN_1423e8090(uint64_t, uint8_t*, uint64_t, uint64_t);
void FUN_1423ebe20(uint8_t*);

uint64_t FUN_1423e9190(uint8_t* a0, uint64_t a1, uint32_t a2, uint64_t a3, uint64_t a4, uint64_t a5)
{
    uint64_t l68[12];
    uint64_t r0;
    *(uint64_t*)(a0 + 0x30) = 0xffffffffffffffffull;
    *(uint64_t*)(a0 + 0x40) = 0xffffffffffffffffull;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x48) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x50) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x58) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x60) = (uint64_t)0;
    ((uint8_t*)(a0 + 0x68))[0] = (uint8_t)0x0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x70) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x78) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x80) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x88) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x90) = (uint64_t)0;
    r0 = FUN_1423e8090(a4, ((uint8_t*)l68), a5, 0xffffffffffffffffull);
    *(uint64_t*)(a0 + 0x18) = *(uint64_t*)((uint8_t*)(uint8_t*)r0);
    *(uint64_t*)(a0 + 0x20) = *(uint64_t*)((uint8_t*)(uint8_t*)r0 + 0x8);
    *(uint64_t*)(a0 + 0x28) = *(uint64_t*)((uint8_t*)(uint8_t*)r0 + 0x10);
    *(uint64_t*)(a0 + 0x30) = *(uint64_t*)((uint8_t*)(uint8_t*)r0 + 0x18);
    *(uint64_t*)(a0 + 0x38) = *(uint64_t*)((uint8_t*)(uint8_t*)r0 + 0x20);
    *(uint64_t*)(a0 + 0x40) = *(uint64_t*)((uint8_t*)(uint8_t*)r0 + 0x28);
    *(uint64_t*)(a0 + 0x48) = *(uint64_t*)((uint8_t*)(uint8_t*)r0 + 0x30);
    *(uint64_t*)(a0 + 0x50) = *(uint64_t*)((uint8_t*)(uint8_t*)r0 + 0x38);
    *(uint32_t*)(a0 + 0x58) = *(uint32_t*)((uint8_t*)(uint8_t*)r0 + 0x40);
    *(uint32_t*)(a0 + 0x5c) = *(uint32_t*)((uint8_t*)(uint8_t*)r0 + 0x44);
    *(uint32_t*)(a0 + 0x60) = *(uint32_t*)((uint8_t*)(uint8_t*)r0 + 0x48);
    *(uint32_t*)(a0 + 0x64) = *(uint32_t*)((uint8_t*)(uint8_t*)r0 + 0x4c);
    ((uint8_t*)(a0 + 0x68))[0] = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)r0 + 0x50);
    *(uint64_t*)(a0 + 0x8) = (a1 + ((uint64_t)a2 * (uint64_t)8));
    *(uint64_t*)(a0) = a1;
    *(uint64_t*)(a0 + 0x10) = a3;
    FUN_1423ebe20(a0);
    return (uint64_t)a0;
}
}   // namespace f4m_1423e9190

// @f4 0x1423e92e0
namespace f4m_1423e92e0 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    size_t Capacity;
    ArrayDefaultPolicy() : Capacity(0) {}
};

template <class T, unsigned Stat, class Policy>
class ArrayLH
{
    T* Data;
    size_t Size;
    Policy SizePolicy;

public:
    ArrayLH() : Data(0), Size(0) {}
};

namespace Render {

template <class T>
class Rect
{
    T x1, y1, x2, y2;

public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}

    void SetRect(T x, T y, T width, T height)
    {
        x1 = x;
        y1 = y;
        x2 = x + width;
        y2 = y + height;
    }
};

namespace Text {

class LineBuffer
{
    class Line;

    struct Geometry
    {
        char LayoutState[8];
        unsigned FirstVisibleLine;
        char ScrollState[12];
        Rect<float> VisibleRect;
        unsigned HScrollOffset;
        unsigned char Flags;

        Geometry() : FirstVisibleLine(0), HScrollOffset(0), Flags(0) {}
    };

    ArrayLH<Line*, 2, ArrayDefaultPolicy> Lines;
    Geometry Geom;
    char TextLayoutState[12];
    unsigned LastVisibleLine;

public:
    LineBuffer();
};
// src: PC_PDB_2019 0x1423e92e0
LineBuffer::LineBuffer()
{
    Geom.VisibleRect.SetRect(0, 0, 0, 0);
    LastVisibleLine = ~0u;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423e92e0

// @f4 0x1423e9320
namespace f4m_1423e9320 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And10And18And20And24(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
    fields[36] = 0;
    return fields;
}
}   // namespace f4m_1423e9320

// @f4 0x1423e9340
namespace f4m_1423e9340 {
class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t value);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1423e9340(const uint64_t& source)
{
    uint64_t value = source;
    DAT_146577eb0->unknown060(value);
}
}   // namespace f4m_1423e9340

// @f4 0x1423e9360
namespace f4m_1423e9360 {
class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t value);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1423e9360(const uint64_t& source)
{
    uint64_t value = source;
    DAT_146577eb0->unknown060(value);
}
}   // namespace f4m_1423e9360

// @f4 0x1423e9380
namespace f4m_1423e9380 {
class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t value);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1423e9380(const uint64_t& source)
{
    uint64_t value = source;
    DAT_146577eb0->unknown060(value);
}
}   // namespace f4m_1423e9380

// @f4 0x1423e93a0
namespace f4m_1423e93a0 {
class VirtualObject
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(uint64_t value);
};

extern VirtualObject* DAT_146577eb0;

void FUN_1423e93a0(const uint64_t& source)
{
    uint64_t value = source;
    DAT_146577eb0->unknown060(value);
}
}   // namespace f4m_1423e93a0

// @f4 0x1423e93c0
namespace f4m_1423e93c0 {
extern "C" void FUN_1423eb5f0(void* self, uint32_t a, uint32_t b);
extern "C" void* DAT_146577eb0;

struct Flags_1423e93c0 {
    uint8_t value;
    void Set(uint8_t mask) { value |= mask; }
};

struct Cls_1423e93c0 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[0x38];
    Flags_1423e93c0 unk44;
};

extern "C" void FUN_1423e93c0(Cls_1423e93c0* self)
{
    self->unk44.Set(1);
    uint32_t count = self->unk08;
    FUN_1423eb5f0(self, 0, count);
    void* global = DAT_146577eb0;
    void** vtbl = *reinterpret_cast<void***>(global);
    void* arg = self->unk00;
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(global, arg);
}
}   // namespace f4m_1423e93c0

// @f4 0x1423e94d0
namespace f4m_1423e94d0 {
extern "C" bool FUN_1423e87a0(void* self);
extern "C" void FUN_1423e7950(void* self, uint32_t count);
extern "C" void FUN_1423ebe20(void* self);

struct Cls_1423e94d0 {
    uint8_t* unk00;
    uint8_t* unk08;
    uint8_t unk10[8];
    uint8_t unk18[0x7c];
    uint32_t unk94;
};

extern "C" void FUN_1423e94d0(Cls_1423e94d0* self)
{
    uint8_t* rcx = self->unk00;
    if (rcx != nullptr && rcx < self->unk08) {
        if (self->unk94 == 0) {
            self->unk94 = static_cast<uint32_t>(*reinterpret_cast<uint16_t*>(rcx + 4)) >> 0xc;
        }
        uint8_t* rax = rcx + 8;
        self->unk00 = rax;
        if ((*reinterpret_cast<uint16_t*>(rax + 4) & 0xf000U) > 0 && self->unk94 > 0) {
            if (!FUN_1423e87a0(&self->unk18)) {
                FUN_1423e7950(&self->unk18, self->unk94);
                self->unk94 = 0;
            }
        }
        FUN_1423ebe20(self);
    }
}
}   // namespace f4m_1423e94d0

// @f4 0x1423e95e0
namespace f4m_1423e95e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_LineBuffer.cpp (AllocLine), Text_LineBuffer.h (Line, LineData8, LineData32)
// Scaleform licence: Use of this software is subject to the Autodesk license agreement supplied with the SDK.

namespace Scaleform {
namespace Render {
namespace Text {

struct HeapAllocInfo {
    int32_t flags;
};

class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* Slot68();
    virtual void* AllocAutoHeap(const void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* DAT_146577eb0;

class LineBuffer
{
public:
    enum LineType
    {
        Line8,
        Line32
    };

    struct LineData32
    {
        uint32_t GlyphsCount;
        uint32_t TextPos;
        int32_t OffsetX, OffsetY;
        uint32_t Width, Height;
        uint32_t ParagraphId;
        uint32_t TextLength;
        uint16_t ParagraphModId;
        uint16_t BaseLineOffset;
        int16_t Leading;

        void Init()
        {
            GlyphsCount = 0;
            TextPos = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
            TextLength = 0;
        }
    };

    struct LineData8
    {
        uint32_t ParagraphId;
        uint32_t TextPosAndLength;
        int32_t OffsetX, OffsetY;
        uint16_t Width, Height;
        uint16_t ParagraphModId;
        uint16_t BaseLineOffset;
        uint8_t GlyphsCount;
        int8_t Leading;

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
        uint32_t MemSize;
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
        void InitLine8()  { MemSize &= Mask_MemSize; MemSize |= Flags_Data8; MemSize |= Flags_Initialized;  Data8.Init(); }
        void InitLine32() { MemSize &= Mask_MemSize; MemSize |= Flags_Initialized; Data32.Init(); }
        void SetMemSize(unsigned len)
        {
            MemSize =
                (MemSize & (~(Mask_MemSize << Shift_MemSize))) |
                ((len & Mask_MemSize) << Shift_MemSize);
        }
    };

    class TextLineAllocator
    {
    public:
        Line* AllocLine(unsigned size, LineBuffer::LineType lineType);
    };
};

LineBuffer::Line* LineBuffer::TextLineAllocator::AllocLine(unsigned size, LineBuffer::LineType lineType)
{
    Line* pline = (Line*)DAT_146577eb0->AllocAutoHeap(this, size, 0);
    pline->SetMemSize(size);
    if (lineType == Line8)
        pline->InitLine8();
    else
        pline->InitLine32();
    return pline;
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423e95e0

// @f4 0x1423e9670
namespace f4m_1423e9670 {
namespace Scaleform {
namespace Render {
namespace Text {

class Highlighter {};

class LineBuffer {
public:
    union FormatDataEntry {
        unsigned long long raw;
    };

    class GlyphIterator {
    public:
        unsigned char pad[0x40];
        GlyphIterator(void* pglyphs, unsigned int numGlyphs, FormatDataEntry* pfmtData);
        GlyphIterator(void* pglyphs, unsigned int numGlyphs, FormatDataEntry* pfmtData, const Highlighter& highlighter, unsigned long long lineStartPos);
    };

    struct LineData8 {
        unsigned int Pad0 : 31;
        unsigned int IsData8Flag : 1;
        unsigned int Pad4;
        unsigned int TextPos;
        unsigned char PadC[0x10];
        unsigned char NumGlyphs; // +0x1c
        unsigned char Pad1D;
        unsigned char Glyphs[1]; // +0x1e
    };

    struct LineData32 {
        unsigned int Pad0 : 31;
        unsigned int IsData8Flag : 1;
        unsigned int NumGlyphs;  // +0x04
        unsigned int TextPos;    // +0x08
        unsigned char PadC[0x1e];
        unsigned char Glyphs[1]; // +0x2a
    };

    class Line {
    public:
        union {
            LineData8 Data8;
            LineData32 Data32;
        };

        bool IsData8() const { return Data8.IsData8Flag != 0; }

        unsigned int GetNumGlyphs() const {
            return IsData8() ? static_cast<unsigned int>(Data8.NumGlyphs) : Data32.NumGlyphs;
        }

        void* GetGlyphs() const {
            return IsData8() ? const_cast<unsigned char*>(Data8.Glyphs) : const_cast<unsigned char*>(Data32.Glyphs);
        }

        unsigned int GetTextPos() const {
            if (IsData8()) {
                unsigned int pos = Data8.TextPos & 0xffffffu;
                return (pos == 0xffffffu) ? ~0u : pos;
            }
            return Data32.TextPos;
        }

        FormatDataEntry* GetFormatData() const {
            unsigned char* p = static_cast<unsigned char*>(GetGlyphs()) + static_cast<unsigned long long>(GetNumGlyphs()) * 8;
            unsigned long long aligned = (reinterpret_cast<unsigned long long>(p) + 7) & ~7ull;
            unsigned long long delta = aligned - reinterpret_cast<unsigned long long>(p);
            return reinterpret_cast<FormatDataEntry*>(p + delta);
        }

        GlyphIterator Begin(const Highlighter* phighlighter) const;
    };
};

LineBuffer::GlyphIterator LineBuffer::Line::Begin(const Highlighter* phighlighter) const {
    if (phighlighter)
        return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData(), *phighlighter, GetTextPos());
    return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData());
}

} // namespace Text
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423e9670

// @f4 0x1423e97d0
namespace f4m_1423e97d0 {
// Byte offset of the index's slot past a header.
uint64_t FUN_1423e97d0(uint32_t count, uint32_t index, int wide)
{
    uint32_t size = count * 8 + 0xb + (wide == 0 ? 0x1a : 0x26);
    return ((uint64_t)size & ~7u) + (uint64_t)index * 8;
}
}   // namespace f4m_1423e97d0

// @f4 0x1423e9800
namespace f4m_1423e9800 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1423e9800(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1423e9800
