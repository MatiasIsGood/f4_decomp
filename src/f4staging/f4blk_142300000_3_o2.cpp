// src/f4staging/f4blk_142300000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142303650
namespace f4m_142303650 {
void FUN_14210ebf0(void* object);
void FUN_14210ec90(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_142303650(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        FUN_14210ebf0(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        FUN_14210ec90(destinationObject);
    destination->object = source->object;
    return destination;
}
}   // namespace f4m_142303650

// @f4 0x142303a80
namespace f4m_142303a80 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class MsgFormat;

struct StackMemPool {
    MemoryHeap* pHeap;        // +0x000
    char Buff[512];           // +0x008
    char* BuffPtr;            // +0x208
    unsigned __int64 BuffSize; // +0x210

    void* Alloc(unsigned __int64 size) {
        if (BuffSize >= size) {
            void* ptr = BuffPtr;
            BuffPtr = reinterpret_cast<char*>(((reinterpret_cast<unsigned __int64>(BuffPtr + size - 1) & ~7ULL) + 8));
            unsigned __int64 used = static_cast<unsigned __int64>(BuffPtr - Buff);
            BuffSize = (used < 512) ? (512 - used) : 0;
            return ptr;
        }
        if (pHeap) {
            return pHeap->Alloc(size, 8, 0);
        }
        return DAT_146577eb0->Alloc(size, 8, 0);
    }
};

class Formatter {
public:
    char pad00[0x60];
    void* operator new(unsigned __int64 size, StackMemPool& pool) {
        return pool.Alloc(size);
    }
    void operator delete(void*, StackMemPool&) {}
};

class LongFormatter : public Formatter {
public:
    LongFormatter(MsgFormat& f, int v) throw();
};

class MsgFormat {
public:
    char pad00[0x09];
    unsigned char DataSize; // +0x09
    char pad0a[0x1d6];
    StackMemPool MemPool;   // +0x1e0

private:
    bool NextFormatter();
    void Bind(Formatter* f, bool allocated);

public:
    void FormatD1_142303a80(const unsigned short& v);
};

void MsgFormat::FormatD1_142303a80(const unsigned short& v) {
    while (NextFormatter()) {
        Bind(new (MemPool) LongFormatter(*this, v), true);
    }
    ++DataSize;
}

}
}   // namespace f4m_142303a80

// @f4 0x142303b70
namespace f4m_142303b70 {
// src: reasoned name — hash-table lookup returning the payload slot for a 16-bit key.
// Helper resolves a key's stored slot index, or -1 when absent.
int64_t FUN_142305bd0(void* owner, const uint16_t* key, uint64_t hash);

struct LookupTable {
    uint64_t unk00;
    uint64_t mask;  // offset 8: bucket-index mask
};

struct HashOwner {
    LookupTable* table;  // offset 0
};

void* FUN_142303b70(HashOwner* self, const uint16_t* key) {
    LookupTable* tbl = self->table;
    if (tbl) {
        uint64_t hash = tbl->mask & *key;
        int64_t index = FUN_142305bd0(self, key, hash);
        if (index >= 0)
            return (void*)((index << 4) + 0x18 + (uintptr_t)tbl);
    }
    return 0;
}
}   // namespace f4m_142303b70

// @f4 0x142303bb0
namespace f4m_142303bb0 {
struct Entry_142303bb0
{
    char pad00[0x20];
    char value[0x8];            // 0x20
};
static_assert(sizeof(Entry_142303bb0) == 0x28, "");

struct Table_142303bb0
{
    char* data;                 // 0x00 (24-byte records)
    void* FUN_142303bb0();
};

int64_t FUN_142305b30(Table_142303bb0* table);

void* Table_142303bb0::FUN_142303bb0()
{
    int64_t index = FUN_142305b30(this);
    if (index >= 0)
        return data + index * 24 + 0x20;
    return 0;
}
}   // namespace f4m_142303bb0

// @f4 0x142303be0
namespace f4m_142303be0 {
// Scaleform::GFx::Range  // src: PDB 1.10.155
struct Range
{
    unsigned short start;
    unsigned short end;
};

struct RangeLess
{
};

// ArrayDataBase data  // src: PDB 1.10.155
struct RangeArrayData
{
    Range* data;
    uint64_t size;
    uint64_t capacity;
};

// Scaleform::Array<Range,2,ArrayDefaultPolicy>  // src: PDB 1.10.155
struct RangeArray
{
    RangeArrayData data;
};

extern unsigned __int64 DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct Heap
{
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void free(void* ptr) = 0;
};

struct CompactedDataBuffer
{
    unsigned char* data;

    unsigned char valueAt(unsigned int pos) const { return data[pos]; }
};

struct PathDataDecoder
{
    CompactedDataBuffer* Data;

    unsigned int readUInt16fixlen(unsigned int pos) const
    {
        return Data->valueAt(pos) | (Data->valueAt(pos + 1) << 8);
    }
};

struct CompactedFontValue
{
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;
    unsigned int KerningTableSize;
    unsigned int KerningTablePos;

    unsigned int getGlyphCode(unsigned int glyphIndex) const
    {
        unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4);
        return Decoder.readUInt16fixlen(pos);
    }
};

struct FontDataVtable
{
    char reserved[0x90];
    unsigned int (__fastcall *GetGlyphShapeCount)(void* self);
};

struct FontDataCompactedGfx
{
    FontDataVtable* vftable;
    char reserved[0x58];
    CompactedFontValue compactedFont;
};

extern "C" {
void FUN_142304dd0(RangeArray* array, unsigned int start, uint64_t end, RangeLess comparator);
void FUN_1423092c0(void* result, RangeArray* ranges);
void FUN_142310530(RangeArrayData* array, const void* heapAddr, uint64_t newSize);
}

// src: PC_PDB_2019 0x142303be0
void* FUN_142303be0(void* result, FontDataCompactedGfx* font)
{
    uint64_t count = 0;
    RangeArray ranges;
    ranges.data.data = nullptr;
    ranges.data.size = 0;
    uint64_t capacity = 0;
    ranges.data.capacity = 0;
    unsigned short rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    for (unsigned int i = 0; i < font->vftable->GetGlyphShapeCount(font); )
    {
        if (!rangeStarted)
        {
            rangeStart = (unsigned short)font->compactedFont.getGlyphCode(i);
            rangeStarted = true;
        }
        else
        {
            if (prevValue != (unsigned short)font->compactedFont.getGlyphCode(i) - 1)
            {
                uint64_t nextCount = count + 1;
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                if (nextCount < count)
                {
                    if (nextCount < (capacity >> 1))
                    {
                        FUN_142310530(&ranges.data, &ranges, nextCount);
                        capacity = ranges.data.capacity;
                    }
                }
                else
                {
                    if (nextCount > capacity)
                    {
                        uint64_t wanted = nextCount + (nextCount >> 2);
                        FUN_142310530(&ranges.data, &ranges, wanted);
                        capacity = ranges.data.capacity;
                    }
                }
                count = nextCount;
                ranges.data.size = nextCount;
                Range* slot = &ranges.data.data[nextCount - 1];
                if (slot != nullptr)
                    *slot = range;
                rangeStarted = false;
                continue;
            }
        }
        prevValue = (unsigned short)font->compactedFont.getGlyphCode(i);
        ++i;
    }
    if (rangeStarted)
    {
        uint64_t nextCount = count + 1;
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        if (nextCount < count)
        {
            if (nextCount < (capacity >> 1))
            {
                FUN_142310530(&ranges.data, &ranges, nextCount);
                capacity = ranges.data.capacity;
            }
        }
        else
        {
            if (nextCount > capacity)
            {
                uint64_t wanted = nextCount + (nextCount >> 2);
                FUN_142310530(&ranges.data, &ranges, wanted);
                capacity = ranges.data.capacity;
            }
        }
        count = nextCount;
        ranges.data.size = nextCount;
        Range* slot = &ranges.data.data[nextCount - 1];
        if (slot != nullptr)
            *slot = range;
    }
    FUN_142304dd0(&ranges, 0, count, RangeLess());
    FUN_1423092c0(result, &ranges);
    if (ranges.data.data != nullptr)
    {
        Heap* heap = (Heap*)DAT_146577eb0;
        heap->free(ranges.data.data);
    }
    return result;
}
}   // namespace f4m_142303be0

// @f4 0x142303e00
namespace f4m_142303e00 {
// Scaleform::GFx::Range  // src: PDB 1.10.155
struct Range
{
    unsigned short start;
    unsigned short end;
};

struct RangeLess
{
};

// Scaleform::ArrayDataBase<Range, AllocatorGH<Range,2>, ArrayDefaultPolicy>::data  // src: PDB 1.10.155
struct RangeArrayData
{
    Range* data;
    uint64_t size;
    uint64_t capacity;
};

// Scaleform::Array<Range,2,ArrayDefaultPolicy>  // src: PDB 1.10.155
struct RangeArray
{
    RangeArrayData data;
};

extern unsigned __int64 DAT_146577eb0;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct Heap
{
    virtual void* slot0() = 0;
    virtual void* slot1() = 0;
    virtual void* slot2() = 0;
    virtual void* slot3() = 0;
    virtual void* slot4() = 0;
    virtual void* slot5() = 0;
    virtual void* slot6() = 0;
    virtual void* slot7() = 0;
    virtual void* slot8() = 0;
    virtual void* slot9() = 0;
    virtual void* slot10() = 0;
    virtual void* slot11() = 0;
    virtual void free(void* ptr) = 0;
};

// Paged compacted data buffer: byte at absolute position pos lives in
// pages[pos >> 12][pos & 0xFFF].  // src: PDB 1.10.155
struct PagedFontData
{
    char reserved[0x20];
    unsigned char** pages;

    unsigned char valueAt(unsigned int pos) const
    {
        return pages[pos >> 12][pos & 0xFFF];
    }
};

struct PathDataDecoder
{
    PagedFontData* Data;

    unsigned int readUInt16fixlen(unsigned int pos) const
    {
        return Data->valueAt(pos) | (Data->valueAt(pos + 1) << 8);
    }
};

struct CompactedFontValue
{
    PathDataDecoder Decoder;
    unsigned int NumGlyphs;
    unsigned int GlyphInfoTablePos;

    unsigned int getGlyphCode(unsigned int glyphIndex) const
    {
        unsigned int pos = GlyphInfoTablePos + glyphIndex * (2 + 2 + 4);
        return Decoder.readUInt16fixlen(pos);
    }
};

struct FontDataVtable
{
    char reserved[0x90];
    unsigned int (__fastcall *GetGlyphShapeCount)(void* self);
};

struct FontDataCompactedSwf
{
    FontDataVtable* vftable;
    char reserved[0x68];
    CompactedFontValue compactedFont;
};

extern "C" {
void FUN_142304dd0(RangeArray* array, unsigned int start, uint64_t end, RangeLess comparator);
void FUN_1423092c0(void* result, RangeArray* ranges);
void FUN_142310530(RangeArrayData* array, const void* heapAddr, uint64_t newSize);
}

// Scaleform::GFx::GetCharRanges<Scaleform::GFx::FontDataCompactedSwf>  // src: PC_PDB_2019 0x142303e00
void* FUN_142303e00(void* result, FontDataCompactedSwf* font)
{
    uint64_t count = 0;
    RangeArray ranges;
    ranges.data.data = nullptr;
    ranges.data.size = 0;
    uint64_t capacity = 0;
    ranges.data.capacity = 0;
    unsigned short rangeStart = 0, prevValue = 0;
    bool rangeStarted = false;
    for (unsigned int i = 0; i < font->vftable->GetGlyphShapeCount(font); )
    {
        if (!rangeStarted)
        {
            rangeStart = (unsigned short)font->compactedFont.getGlyphCode(i);
            rangeStarted = true;
        }
        else
        {
            if (prevValue != (unsigned short)font->compactedFont.getGlyphCode(i) - 1)
            {
                uint64_t nextCount = count + 1;
                Range range;
                range.start = rangeStart;
                range.end = prevValue;
                if (nextCount < count)
                {
                    if (nextCount < (capacity >> 1))
                    {
                        FUN_142310530(&ranges.data, &ranges, nextCount);
                        capacity = ranges.data.capacity;
                    }
                }
                else
                {
                    if (nextCount > capacity)
                    {
                        uint64_t wanted = nextCount + (nextCount >> 2);
                        FUN_142310530(&ranges.data, &ranges, wanted);
                        capacity = ranges.data.capacity;
                    }
                }
                count = nextCount;
                ranges.data.size = nextCount;
                Range* slot = &ranges.data.data[nextCount - 1];
                if (slot != nullptr)
                    *slot = range;
                rangeStarted = false;
                continue;
            }
        }
        prevValue = (unsigned short)font->compactedFont.getGlyphCode(i);
        ++i;
    }
    if (rangeStarted)
    {
        uint64_t nextCount = count + 1;
        Range range;
        range.start = rangeStart;
        range.end = prevValue;
        if (nextCount < count)
        {
            if (nextCount < (capacity >> 1))
            {
                FUN_142310530(&ranges.data, &ranges, nextCount);
                capacity = ranges.data.capacity;
            }
        }
        else
        {
            if (nextCount > capacity)
            {
                uint64_t wanted = nextCount + (nextCount >> 2);
                FUN_142310530(&ranges.data, &ranges, wanted);
                capacity = ranges.data.capacity;
            }
        }
        count = nextCount;
        ranges.data.size = nextCount;
        Range* slot = &ranges.data.data[nextCount - 1];
        if (slot != nullptr)
            *slot = range;
    }
    FUN_142304dd0(&ranges, 0, count, RangeLess());
    FUN_1423092c0(result, &ranges);
    if (ranges.data.data != nullptr)
    {
        Heap* heap = (Heap*)DAT_146577eb0;
        heap->free(ranges.data.data);
    }
    return result;
}
}   // namespace f4m_142303e00
