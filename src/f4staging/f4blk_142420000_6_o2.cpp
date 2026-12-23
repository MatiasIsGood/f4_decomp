// src/f4staging/f4blk_142420000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142426140
namespace f4m_142426140 {
// src: PC_PDB_2019 0x142426140 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Elem, int PageBits, int PoolGrowth, int HeapId>
    class ArrayPagedPOD
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        // the page from the high bits of the index, the slot from the low ones
        Elem& operator[](unsigned __int64 index) { return Pages[index >> PageBits][index & ((1 << PageBits) - 1)]; }

        uint8_t unknown000[0x8];
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Elem** Pages;
    };

    template <class Elem, int PageBits, int PoolGrowth, int HeapId>
    class ArrayPagedLH_POD
    {
    };

    namespace Alg
    {
        template <class Seq, class Pred>
        void QuickSortSliced(Seq& items, unsigned __int64 first, unsigned __int64 last, Pred before);

        // src: PDB 1.10.155 (QuickSort: the whole range)
        template <class Seq, class Pred>
        void QuickSort(Seq& items, Pred before)
        {
            QuickSortSliced(items, 0, items.GetSize(), before);
        }
    }

    namespace GFx
    {
        template <class Store> class PathDataEncoder;

        // src: PDB 1.10.155 (writers)
        template <>
        class PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> >
        {
        public:
            void WriteUInt16fixlen(unsigned int v);
            void WriteSInt16fixlen(int v);
            void WriteUInt32fixlen(unsigned int v);
            unsigned int WriteUInt30(unsigned int v);

            ArrayPagedLH_POD<unsigned char, 12, 256, 261>* Data;
        };

        // src: PDB 1.10.155 (members, GlyphInfoType, KerningPairType, EndFont)
        class FontCompactor
        {
        public:
            struct GlyphInfoType
            {
                unsigned short GlyphCode;
                short AdvanceX;
                unsigned int GlobalOffset;
            };

            struct KerningPairType
            {
                unsigned short Char1;
                unsigned short Char2;
                int Adjustment;
            };

            void EndFont();

            uint8_t unknown000[0x10];
            PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261> > Encoder;
            uint8_t unknown018[0x98];
            ArrayPagedPOD<GlyphInfoType, 6, 64, 261> GlyphInfoTable;
            ArrayPagedPOD<KerningPairType, 6, 64, 261> KerningTable;
            unsigned int FontMetricsPos;
            unsigned int FontNumGlyphs;
            unsigned int FontTotalGlyphBytes;
            unsigned int FontStartGlyphs;
        };

        // the kerning pairs' sort order (the map has no name at this address)
        bool FUN_142429700(const FontCompactor::KerningPairType& a, const FontCompactor::KerningPairType& b);

        void FontCompactor::EndFont()
        {
            unsigned int n;

            for (n = 0; n < GlyphInfoTable.GetSize(); ++n)
            {
                const GlyphInfoType& glyph = GlyphInfoTable[n];
                Encoder.WriteUInt16fixlen(glyph.GlyphCode);
                Encoder.WriteSInt16fixlen(glyph.AdvanceX);
                Encoder.WriteUInt32fixlen(glyph.GlobalOffset);
            }

            // the kerning table goes out sorted, after its length
            Alg::QuickSort(KerningTable, FUN_142429700);
            Encoder.WriteUInt30((unsigned int)KerningTable.GetSize());
            for (n = 0; n < KerningTable.GetSize(); ++n)
            {
                const KerningPairType& pair = KerningTable[n];
                Encoder.WriteUInt16fixlen(pair.Char1);
                Encoder.WriteUInt16fixlen(pair.Char2);
                Encoder.WriteSInt16fixlen(pair.Adjustment);
            }
        }
    }
}
}   // namespace f4m_142426140

// @f4 0x142426270
namespace f4m_142426270 {
struct Object;

struct Object
{
	char pad00[0xb8];
	unsigned int ub8;
};

void FUN_1424262c0(Object*, unsigned int);
void FUN_142425700(Object*, unsigned int, unsigned int, unsigned int);

void FUN_142426270(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	FUN_1424262c0(apThis, (unsigned char)auiArg3);
	FUN_142425700(apThis, apThis->ub8 - 1, (unsigned int)auiArg1, (unsigned int)auiArg2);
}
}   // namespace f4m_142426270

// @f4 0x1424262c0
namespace f4m_1424262c0 {
namespace Scaleform {
extern void FUN_142429550(void *, size_t);
template <class T, unsigned Shift> struct PagedArray {
    void *heap;
    size_t Size, NumPages, MaxPages;
    T **Pages;
    void pushBack(const T &item) {
        size_t page = Size >> Shift;
        if (page >= NumPages)
            FUN_142429550(this, page);
        Pages[page][Size & ((1u << Shift) - 1)] = item;
        ++Size;
    }
    T &operator[](size_t i) const { return Pages[i >> Shift][i & ((1u << Shift) - 1)]; }
};

template <class T, unsigned Shift, unsigned PageCount, unsigned Stat>
class ArrayPagedLH_POD : public PagedArray<T, Shift> {};

namespace GFx {
template <class Buffer> class PathDataEncoder {
public:
    Buffer *bytes;
    unsigned WriteSInt15(int v);
    unsigned WriteUInt15(unsigned v);
    unsigned WriteUInt30(unsigned v);
    unsigned WriteQuad(int cx, int cy, int ax, int ay);
    unsigned WriteVLine(int y);
    unsigned WriteHLine(int x);
    unsigned WriteLine(int x, int y);

    void cutAt(size_t pos) {
        if (pos < bytes->Size)
            bytes->Size = pos;
    }
    void updateUInt32(unsigned pos, unsigned value) {
        (*bytes)[pos] = static_cast<unsigned char>(value);
        (*bytes)[pos + 1] = static_cast<unsigned char>(value >> 8);
        (*bytes)[pos + 2] = static_cast<unsigned char>(value >> 16);
        (*bytes)[pos + 3] = static_cast<unsigned char>(value >> 24);
    }
};

class FontCompactor {
    // The low bit of x marks a quadratic control point.
    struct VertexType {
        short x, y;
        int getX() const { return x >> 1; }
        bool isControl() const { return (x & 1) != 0; }
    };
    struct ContourType {
        unsigned Start, Count;
    };
    struct GlyphInfoType {
        unsigned short GlyphCode;
        short Advance;
        unsigned GlobalOffset;
    };
    struct Key {
        const FontCompactor *font;
        unsigned hash, pos;
    };
    struct Entry {
        ptrdiff_t next;
        size_t bucket;
        Key key;
    };
    struct Table {
        size_t count, mask;
        Entry entries[1];
    };
    struct Hash {
        Table *table;
    };
    virtual ~FontCompactor();
    unsigned RefCount;
    PathDataEncoder<ArrayPagedLH_POD<unsigned char, 12, 256, 261>> Encoder;
    const void *Decoder;
    Hash ContourHash, GlyphHash;
    PagedArray<VertexType, 6> TmpVertices;
    PagedArray<ContourType, 6> TmpContours;
    PagedArray<VertexType, 6> TmpContour;
    void *GlyphCodes;
    PagedArray<GlyphInfoType, 6> GlyphInfoTable;
    struct KerningPairType;
    PagedArray<KerningPairType, 6> KerningTable;
    unsigned FontMetricsPos, FontNumGlyphs, FontTotalGlyphBytes, FontStartGlyphs;

    void normalizeLastContour();
    void computeBounds(int *, int *, int *, int *) const;

public:
    unsigned long ComputePathHash(unsigned) const;
    unsigned long ComputeGlyphHash(unsigned) const;
    bool PathsEqual(unsigned, const FontCompactor &, unsigned) const;
    void EndGlyph(bool mergeContours);

private:
    __forceinline const Key *findPath(unsigned hash, unsigned pos) const {
        if (!ContourHash.table)
            return 0;
        size_t bucket = hash & ContourHash.table->mask;
        ptrdiff_t index = bucket;
        const Entry *entry = &ContourHash.table->entries[index];
        if (entry->next == -2 || entry->bucket != bucket)
            return 0;
        for (;;) {
            if (entry->bucket == bucket && entry->key.font->PathsEqual(entry->key.pos, *this, pos))
                break;
            index = entry->next;
            if (index == -1)
                return 0;
            entry = &ContourHash.table->entries[index];
        }
        return index < 0 ? 0 : &ContourHash.table->entries[index].key;
    }
};

extern ptrdiff_t FUN_1424249a0(void *self, void *key, size_t hashValue);
extern void FUN_1424244e0(void *self, void *pmemAddr, void *key, size_t hashValue);
extern void FUN_142424660(void *self, void *pmemAddr, void *key, size_t hashValue);

// src: PC_PDB_2019 0x1424262c0
void FontCompactor::EndGlyph(bool mergeContours) {
    GlyphInfoType glyphInfo;
    glyphInfo.GlyphCode = static_cast<unsigned short>(FontNumGlyphs);
    glyphInfo.Advance = 0;
    unsigned start = static_cast<unsigned>(Encoder.bytes->Size);
    glyphInfo.GlobalOffset = start;
    if (TmpContours.Size)
        normalizeLastContour();
    {
        int x1, y1, x2, y2;
        computeBounds(&x1, &y1, &x2, &y2);
        Encoder.WriteSInt15(x1);
        Encoder.WriteSInt15(y1);
        Encoder.WriteSInt15(x2);
        Encoder.WriteSInt15(y2);
    }
    Encoder.WriteUInt15(static_cast<unsigned>(TmpContours.Size));

    bool newContour = false;
    if (TmpContours.Size) {
        for (unsigned i = 0; i < TmpContours.Size; ++i) {
            const ContourType &contour = TmpContours[i];
            unsigned edges = 0;
            for (unsigned j = 1; j < contour.Count; ++j) {
                ++edges;
                if (TmpVertices[contour.Start + j].isControl())
                    ++j;
            }
            const VertexType &first = TmpVertices[contour.Start];
            int x = first.getX(), y = first.y;
            Encoder.WriteSInt15(x);
            Encoder.WriteSInt15(y);
            unsigned pos = static_cast<unsigned>(Encoder.bytes->Size);
            Encoder.WriteUInt30(edges << 1);
            for (unsigned j = 1; j < contour.Count; ++j) {
                const VertexType &vertex = TmpVertices[contour.Start + j];
                const short encodedX = vertex.x;
                if (encodedX & 1) {
                    const VertexType &anchor = TmpVertices[contour.Start + ++j];
                    int cx = encodedX >> 1;
                    int cy = vertex.y;
                    int ax = anchor.getX();
                    int ay = anchor.y;
                    Encoder.WriteQuad(cx - x, cy - y, ax - cx, ay - cy);
                    x = ax;
                    y = ay;
                } else {
                    int ax = encodedX >> 1, ay = vertex.y;
                    if (ax == x)
                        Encoder.WriteVLine(ay - y);
                    else if (ay == y)
                        Encoder.WriteHLine(ax - x);
                    else
                        Encoder.WriteLine(ax - x, ay - y);
                    x = ax;
                    y = ay;
                }
            }
            if (mergeContours) {
                Key key;
                key.font = this;
                unsigned hash = ComputePathHash(pos);
                key.hash = hash;
                key.pos = pos;
                const Key *found = findPath(hash, pos);
                if (found) {
                    Encoder.cutAt(pos);
                    Encoder.WriteUInt30((found->pos << 1) | 1);
                } else {
                    FUN_1424244e0(&ContourHash, &ContourHash, &key, hash);
                    newContour = true;
                }
            }
        }
    }

    ++FontNumGlyphs;
    if (mergeContours && !newContour) {
        Key key;
        key.font = this;
        unsigned hash = ComputeGlyphHash(start);
        key.hash = hash;
        key.pos = start;
        ptrdiff_t index =
            GlyphHash.table ? FUN_1424249a0(&GlyphHash, &key, hash & GlyphHash.table->mask) : -1;
        const Key *found = index < 0 ? 0 : &GlyphHash.table->entries[index].key;
        if (found) {
            Encoder.cutAt(start);
            glyphInfo.GlobalOffset = found->pos;
        } else
            FUN_142424660(&GlyphHash, &GlyphHash, &key, hash);
    }

    FontTotalGlyphBytes += static_cast<unsigned>(Encoder.bytes->Size) - start;
    Encoder.updateUInt32(FontStartGlyphs, FontNumGlyphs);
    Encoder.updateUInt32(FontStartGlyphs + 4, FontTotalGlyphBytes);
    GlyphInfoTable.pushBack(glyphInfo);
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1424262c0

// @f4 0x1424269a0
namespace f4m_1424269a0 {
namespace Scaleform {
namespace GFx {

class FontCompactor
{
public:
    bool GlyphsEqual(unsigned int pos, const FontCompactor& cmpFont, unsigned int cmpPos) const;

private:
    unsigned int navigateToEndGlyph(unsigned int pos) const;

    struct PathDataStorage
    {
        size_t Size;
        size_t NumPages;
        size_t MaxPages;
        void* Heap;
        unsigned char** Pages;
    };

    struct PathDataDecoder
    {
        PathDataStorage* Data;

        unsigned char ReadByte(unsigned int index) const
        {
            return Data->Pages[index >> 12][index & 0xFFF];
        }
    };

    void* Vtable;
    int32_t RefCount;
    void* Encoder;
    PathDataDecoder Decoder;
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1424269a0
bool Scaleform::GFx::FontCompactor::GlyphsEqual(
    unsigned int pos,
    const Scaleform::GFx::FontCompactor& cmpFont,
    unsigned int cmpPos) const
{
    unsigned int endPos = navigateToEndGlyph(pos);
    unsigned int cmpEndPos = cmpFont.navigateToEndGlyph(cmpPos);

    if (endPos - pos != cmpEndPos - cmpPos)
    {
        return false;
    }

    if (pos < endPos)
    {
        const PathDataStorage* const& data = Decoder.Data;

        while (pos < endPos)
        {
            unsigned char cmpByte = cmpFont.Decoder.Data->Pages[cmpPos >> 12][cmpPos & 0xFFF];
            if (data->Pages[pos >> 12][pos & 0xFFF] != cmpByte)
            {
                return false;
            }
            ++pos;
            ++cmpPos;
        }
    }

    return true;
}
}   // namespace f4m_1424269a0

// @f4 0x142426a90
namespace f4m_142426a90 {
// src: PC_PDB_2019 0x142426a90

extern "C" void FUN_142429670(void* array, uint64_t page);

namespace Scaleform
{

// Paged array of POD elements: PageSize elements per page, pages allocated on demand.
template <class T, int PageShift, int PageSize>
class ArrayPagedPOD
{
public:
    T& operator[](uint64_t index)
    {
        return pPages[index >> PageShift][index & (PageSize - 1)];
    }

    uint64_t GetSize() const { return Size; }

    T& Back() { return (*this)[Size - 1]; }

    void PushBack(const T& value)
    {
        uint64_t page = Size >> PageShift;
        if (page >= PageCount)
            FUN_142429670(this, page);
        pPages[page][Size & (PageSize - 1)] = value;
        Size++;
    }

private:
    void*    pAllocator;   // 0x00
    uint64_t Size;         // 0x08
    uint64_t PageCount;    // 0x10
    uint64_t Reserved;     // 0x18
    T**      pPages;       // 0x20
};

namespace GFx
{

struct VertexType
{
    short x;
    short y;
};

struct ContourType
{
    unsigned int DataStart;
    unsigned int DataSize;
};

class FontCompactor
{
public:
    void LineTo(short x, short y);

private:
    uint8_t Base[16];                                  // 0x00 RefCountBaseNTS state
    void*   Encoder;                                   // 0x10
    void*   Decoder;                                   // 0x18
    void*   ContourHash;                               // 0x20
    void*   GlyphHash;                                 // 0x28
    ArrayPagedPOD<VertexType, 6, 64>  TmpVertices;     // 0x30
    ArrayPagedPOD<ContourType, 6, 64> TmpContours;     // 0x58
};

// Appends the vertex of a line segment to the contour being built. A segment
// that repeats the previous vertex is dropped.
void FontCompactor::LineTo(short x, short y)
{
    VertexType v;
    if (TmpContours.Back().DataSize != 0)
    {
        v = TmpVertices.Back();
        if (x == (v.x >> 1) && y == v.y)
            return;
    }
    v.y = y;
    v.x = (short)(x * 2);
    TmpVertices.PushBack(v);
    TmpContours.Back().DataSize++;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142426a90

// @f4 0x142426b70
namespace f4m_142426b70 {
// A deque of 64-element blocks: a block table and an element count.
template <class T>
struct BlockQueue {
    uint64_t unk00;
    size_t count;
    size_t blockCapacity;
    uint64_t unk18;
    T** blocks;
};

struct DrawRange {
    uint32_t start;
    uint32_t count;
};

struct DrawCommand {
    uint16_t offset;
    uint16_t value;
};

void FUN_1424294c0(BlockQueue<DrawRange>* queue, size_t block);
void FUN_142429670(BlockQueue<DrawCommand>* queue, size_t block);

inline void PushBack(BlockQueue<DrawRange>* queue, const DrawRange& item) {
    size_t block = queue->count >> 6;
    if (block >= queue->blockCapacity) {
        FUN_1424294c0(queue, block);
    }
    queue->blocks[block][queue->count & 0x3f] = item;
    ++queue->count;
}

inline void PushBack(BlockQueue<DrawCommand>* queue, const DrawCommand& item) {
    size_t block = queue->count >> 6;
    if (block >= queue->blockCapacity) {
        FUN_142429670(queue, block);
    }
    queue->blocks[block][queue->count & 0x3f] = item;
    ++queue->count;
}

struct DrawList {
    uint8_t unk00[0x30];
    BlockQueue<DrawCommand> commands;
    BlockQueue<DrawRange> ranges;
};

void FUN_142429e50(DrawList* list);

// Starts a new range at the current command and appends the command (offset doubled).
void FUN_142426b70(DrawList* list, uint16_t offset, uint16_t value) {
    if (list->ranges.count) {
        FUN_142429e50(list);
    }
    DrawRange range;
    range.start = static_cast<uint32_t>(list->commands.count);
    range.count = 1;
    PushBack(&list->ranges, range);
    DrawCommand command;
    command.offset = offset * 2;
    command.value = value;
    PushBack(&list->commands, command);
}
}   // namespace f4m_142426b70

// @f4 0x142426e10
namespace f4m_142426e10 {
// Paged byte sink: cursor at +0x08, page count at +0x10, page table at +0x20.
// Each page is 4096 bytes.  src: reasoned from the page index (cursor >> 12) and the byte store.
class PagedByteSink {
public:
    void* unk00;
    uint64_t cursor;
    uint64_t pageCount;
    void* unk18;
    uint8_t** pages;

    void FUN_142426e10(const uint8_t* byte);
};

void FUN_142429420(PagedByteSink* self, uint64_t page);

void PagedByteSink::FUN_142426e10(const uint8_t* byte) {
    uint64_t page = cursor >> 12;
    if (page >= pageCount)
        FUN_142429420(this, page);
    pages[page][cursor & 0xFFFu] = *byte;
    ++cursor;
}
}   // namespace f4m_142426e10

// @f4 0x142426e70
namespace f4m_142426e70 {
extern "C" void FUN_1424294c0(void* self, uint64_t index);

struct Container_142426e70 {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void FUN_142426e70(Container_142426e70* self, uint64_t* value)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        FUN_1424294c0(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142426e70

// @f4 0x142426ed0
namespace f4m_142426ed0 {
extern "C" void FUN_142429550(void* self, uint64_t index);

struct Container_142426e70 {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void FUN_142426ed0(Container_142426e70* self, uint64_t* value)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        FUN_142429550(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142426ed0

// @f4 0x142426f30
namespace f4m_142426f30 {
extern "C" void FUN_1424295e0(void* self, uint64_t index);

struct Container_142426e70 {
    uint64_t unk00;
    uint64_t count;
    uint64_t capacity;
    uint64_t unk18;
    uint64_t* blocks;
};

extern "C" void FUN_142426f30(Container_142426e70* self, uint64_t* value)
{
    uint64_t index = self->count >> 6;
    if (index >= self->capacity) {
        FUN_1424295e0(self, index);
    }
    uint64_t offset = self->count & 0x3f;
    uint64_t* block = reinterpret_cast<uint64_t*>(self->blocks[index]);
    block[offset] = *value;
    ++self->count;
}
}   // namespace f4m_142426f30

// @f4 0x142426f90
namespace f4m_142426f90 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    uint32_t** blocks;
};

void FUN_142429670(Object* object, uint64_t blockIndex);

void FUN_142426f90(Object* object, const uint32_t* value)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->blockCount)
        FUN_142429670(object, blockIndex);
    uint32_t slot = (uint32_t)object->count & 0x3f;
    object->blocks[blockIndex][slot] = *value;
    object->count++;
}
}   // namespace f4m_142426f90

// @f4 0x142426ff0
namespace f4m_142426ff0 {
// src: PC_PDB_2019 0x142426ff0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    template <int Id>
    class AllocatorBaseGH
    {
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    class ConstructorPOD
    {
    public:
        static void Construct(void* place, const T& value) { *static_cast<T*>(place) = value; }
    };

    template <class T>
    class ConstructorPagedPOD : public ConstructorPOD<T>
    {
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorPagedGH_POD : AllocatorBaseGH<Id>, ConstructorPagedPOD<T>
    {
    };

    // src: PDB 1.10.155 (base, members, PushBack, Back, acquireDataPtr, allocatePage)
    template <class T, int Shift, int PoolGrowth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        void PushBack(const T& value)
        {
            Allocation::Construct(acquireDataPtr(), value);
            ++Size;
        }

        T& Back()
        {
            unsigned __int64 last = Size - 1;
            return Pages[last >> Shift][last & ((1 << Shift) - 1)];
        }

    private:
        // the slot for the next element, adding a page when the last one is full
        T* acquireDataPtr()
        {
            unsigned __int64 page = Size >> Shift;
            if (page >= NumPages)
            {
                allocatePage(page);
            }
            return Pages[page] + (Size & ((1 << Shift) - 1));
        }

        void allocatePage(unsigned __int64 page);

        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        T** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Shift, int PoolGrowth, int Id>
    class ArrayPagedPOD : public ArrayPagedBase<T, Shift, PoolGrowth, AllocatorPagedGH_POD<T, Id> >
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members used here; the reference-count base, encoder, decoder and hash sets as an offset gap)
        class FontCompactor
        {
        public:
            struct VertexType
            {
                short x;
                short y;
            };

            struct ContourType
            {
                unsigned int DataStart;
                unsigned int DataSize;
            };

            void LineTo(short x, short y);
            void QuadTo(short cx, short cy, short ax, short ay);

            uint8_t unknown000[0x30];
            ArrayPagedPOD<VertexType, 6, 64, 261> TmpVertices;
            ArrayPagedPOD<ContourType, 6, 64, 261> TmpContours;
        };

        void FontCompactor::QuadTo(short cx, short cy, short ax, short ay)
        {
            ContourType& contour = TmpContours.Back();
            VertexType v;
            if (contour.DataSize)
            {
                // a curve whose control point is almost on the chord from the last point is stored as a line
                v = TmpVertices.Back();
                v.x >>= 1;
                int cross = int(cx - ax) * int(ay - v.y) - int(cy - ay) * int(ax - v.x);
                if (cross < 0)
                    cross = -cross;
                if (cross <= 5)
                {
                    LineTo(ax, ay);
                    return;
                }
            }
            // curve points carry a set low bit in x
            v.x = (cx << 1) | 1;
            v.y = cy;
            TmpVertices.PushBack(v);
            v.x = (ax << 1) | 1;
            v.y = ay;
            TmpVertices.PushBack(v);
            TmpContours.Back().DataSize += 2;
        }
    }
}
}   // namespace f4m_142426ff0
