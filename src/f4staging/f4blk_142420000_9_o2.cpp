// src/f4staging/f4blk_142420000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142429050
namespace f4m_142429050 {
extern "C" void FUN_142429420(void* self, uint64_t index);

struct Cls_142429050 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    void** unk20;
};

extern "C" void FUN_142429050(Cls_142429050** self, uint32_t value)
{
    Cls_142429050* obj = *self;
    uint64_t idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        FUN_142429420(obj, idx);
    }
    uint32_t off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    uint8_t* base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(value);
    ++obj->unk08;

    uint32_t v = value >> 8;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        FUN_142429420(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;

    v = value >> 16;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        FUN_142429420(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;

    v = value >> 24;
    obj = *self;
    idx = obj->unk08 >> 12;
    if (idx >= obj->unk10) {
        FUN_142429420(obj, idx);
    }
    off = static_cast<uint32_t>(obj->unk08) & 0xfff;
    base = static_cast<uint8_t*>(obj->unk20[idx]);
    base[off] = static_cast<uint8_t>(v);
    ++obj->unk08;
}
}   // namespace f4m_142429050

// @f4 0x1424292e0
namespace f4m_1424292e0 {
extern "C" void FUN_142429420(void* self, uint64_t index);

struct Cls_1424292e0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_1424292e0(Cls_1424292e0* self)
{
    uint64_t index = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) >> 12;
    if (index >= self->unk10) {
        FUN_142429420(self, index);
    }
    uint32_t offset = self->unk08 & 0xFFF;
    return reinterpret_cast<uint8_t*>(self->unk20[index]) + offset;
}
}   // namespace f4m_1424292e0

// @f4 0x142429320
namespace f4m_142429320 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1424294c0(Object* object, uint64_t blockIndex);

Element* FUN_142429320(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        FUN_1424294c0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142429320

// @f4 0x142429360
namespace f4m_142429360 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142429550(Object* object, uint64_t blockIndex);

Element* FUN_142429360(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        FUN_142429550(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142429360

// @f4 0x1424293a0
namespace f4m_1424293a0 {
struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1424295e0(Object* object, uint64_t blockIndex);

Element* FUN_1424293a0(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        FUN_1424295e0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0x3f;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_1424293a0

// @f4 0x1424293e0
namespace f4m_1424293e0 {
struct Element
{
    uint32_t unknown000;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142429670(Object* object, uint64_t blockIndex);

Element* FUN_1424293e0(Object* object)
{
    uint64_t blockIndex = object->count >> 6;
    if (blockIndex >= object->capacity)
    {
        FUN_142429670(object, blockIndex);
    }
    uint32_t count = (uint32_t)object->count;
    Element* block = object->blocks[blockIndex];
    return &block[count & 0x3f];
}
}   // namespace f4m_1424293e0

// @f4 0x1424294c0
namespace f4m_1424294c0 {
struct Allocator {
    virtual ~Allocator();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern Allocator* DAT_146577eb0;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return DAT_146577eb0->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void FUN_1424294c0(BlockTable* table, size_t index)
{
    if (index >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(DAT_146577eb0->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[index] = AllocateBlock();
    ++table->count;
}
}   // namespace f4m_1424294c0

// @f4 0x142429550
namespace f4m_142429550 {
struct Allocator {
    virtual ~Allocator();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern Allocator* DAT_146577eb0;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return DAT_146577eb0->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void FUN_142429550(BlockTable* table, size_t index)
{
    if (index >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(DAT_146577eb0->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[index] = AllocateBlock();
    ++table->count;
}
}   // namespace f4m_142429550

// @f4 0x1424295e0
namespace f4m_1424295e0 {
struct Allocator {
    virtual ~Allocator();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(size_t size, uint32_t* flags);
    virtual void* Reallocate(void* block, size_t size);
};
struct BlockTable {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t count;
    uint64_t capacity;
    void** blocks;
};

extern Allocator* DAT_146577eb0;

static inline void* AllocateBlock()
{
    uint32_t flags = 0x105;
    return DAT_146577eb0->Allocate(0x200, &flags);
}

// Appends a freshly allocated block at the given index, growing the table first when needed.
void FUN_1424295e0(BlockTable* table, size_t index)
{
    if (index >= table->capacity) {
        void** grown;
        if (table->blocks) {
            grown = static_cast<void**>(DAT_146577eb0->Reallocate(table->blocks, table->capacity * 8 + 0x200));
        } else {
            grown = static_cast<void**>(AllocateBlock());
        }
        table->capacity += 0x40;
        table->blocks = grown;
    }
    table->blocks[index] = AllocateBlock();
    ++table->count;
}
}   // namespace f4m_1424295e0

// @f4 0x142429670
namespace f4m_142429670 {
// Stand-in for the Scaleform global heap and its vtable layout.
struct ScaleformHeap
{
    virtual void reserved0() = 0;
    virtual void reserved1() = 0;
    virtual void reserved2() = 0;
    virtual void reserved3() = 0;
    virtual void reserved4() = 0;
    virtual void reserved5() = 0;
    virtual void reserved6() = 0;
    virtual void reserved7() = 0;
    virtual void reserved8() = 0;
    virtual void reserved9() = 0;
    virtual void* Alloc(size_t bytes, const uint32_t* category) = 0;   // src: PDB 1.10.155
    virtual void* Realloc(void* ptr, size_t bytes) = 0;                // src: PDB 1.10.155
};

extern unsigned __int64 DAT_146577eb0;

// Layout of the paged array object.
struct PageArray
{
    size_t field0;
    size_t field1;
    size_t numPages;   // src: PDB 1.10.155
    size_t maxPages;   // src: PDB 1.10.155
    void** pages;      // src: PDB 1.10.155
};

// Scaleform::ArrayPagedBase<Scaleform::GFx::FontCompactor::VertexType,6,64,
//     Scaleform::AllocatorPagedGH_POD<Scaleform::GFx::FontCompactor::VertexType,261>>::allocatePage
// src: PDB 1.10.155
void FUN_142429670(PageArray* array, size_t pageIndex)
{
    uint32_t category;
    if (pageIndex >= array->maxPages)
    {
        void** newPages;
        if (array->pages)
            newPages = static_cast<void**>(((ScaleformHeap*)DAT_146577eb0)->Realloc(array->pages, (array->maxPages + 64) * sizeof(void*)));
        else
        {
            category = 261;
            newPages = static_cast<void**>(((ScaleformHeap*)DAT_146577eb0)->Alloc(64 * sizeof(void*), &category));
        }
        array->maxPages += 64;
        array->pages = newPages;
    }
    category = 261;
    array->pages[pageIndex] = static_cast<void*>(((ScaleformHeap*)DAT_146577eb0)->Alloc(256, &category));
    ++array->numPages;
}
}   // namespace f4m_142429670

// @f4 0x142429700
namespace f4m_142429700 {
namespace Scaleform { namespace GFx {

class FontCompactor
{
public:
    struct KerningPairType
    {
        uint16_t char1;
        uint16_t char2;
        int16_t adjustment;
    };
};

// src: reasoned name (the order in which FontCompactor::EndFont sorts the kerning pairs)
bool KerningPairLess(const FontCompactor::KerningPairType& a, const FontCompactor::KerningPairType& b)
{
    if (a.char1 != b.char1)
        return a.char1 < b.char1;
    return a.char2 < b.char2;
}

} }
}   // namespace f4m_142429700

// @f4 0x142429720
namespace f4m_142429720 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontCompactor.cpp, FontCompactor::computeBounds
// src: PC_PDB_2019 0x142429720

extern "C" float floorf(float);

namespace Scaleform {
typedef size_t UPInt;
typedef short SInt16;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e { PageShift = PageSh, PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
private:
    void*       pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

namespace Render { namespace Math2D {
typedef float CoordType;
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y)
{
    CoordType x12  = x1  + t*(x2  - x1);
    CoordType y12  = y1  + t*(y2  - y1);
    CoordType x23  = x2  + t*(x3  - x2);
    CoordType y23  = y2  + t*(y3  - y2);
                *x = x12 + t*(x23 - x12);
                *y = y12 + t*(y23 - y12);
}
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3)
{
    CoordType dx = 2 * x2 - x1 - x3;
    return (dx == 0) ? -1 : (x2 - x1) / dx;
}
}}

namespace GFx {

class FontCompactor
{
public:
    void computeBounds(int* x1, int* y1, int* x2, int* y2) const;
private:
    struct VertexType { SInt16 x, y; };
    struct ContourType { unsigned DataStart; unsigned DataSize; };
    static inline void extendBounds(int* x1, int* y1, int* x2, int* y2, int x, int y);

    char pad0[48];
    ArrayPaged<VertexType, 6, 64>  TmpVertices;
    ArrayPaged<ContourType, 6, 64> TmpContours;
    ArrayPaged<VertexType, 6, 64>  TmpContour;
    char pad1[144];
};

inline void FontCompactor::extendBounds(int* x1, int* y1, int* x2, int* y2,
                                        int x, int y)
{
    if (x < *x1) *x1 = x;
    if (y < *y1) *y1 = y;
    if (x > *x2) *x2 = x;
    if (y > *y2) *y2 = y;
}

void FontCompactor::computeBounds(int* x1, int* y1, int* x2, int* y2) const
{
    *x1 =  16383;
    *y1 =  16383;
    *x2 = -16383;
    *y2 = -16383;

    unsigned i, j;
    for (i = 0; i < TmpContours.GetSize(); ++i)
    {
        const ContourType& c = TmpContours[i];
        VertexType v1 = TmpVertices[c.DataStart];
        v1.x >>= 1;
        extendBounds(x1, y1, x2, y2, v1.x, v1.y);
        for (j = 1; j < c.DataSize; ++j)
        {
            const VertexType& v2 = TmpVertices[c.DataStart + j];
            if(v2.x & 1)
            {
                const VertexType& v3 = TmpVertices[++j + c.DataStart];

                float t, x, y;
                t = Render::Math2D::QuadCurveExtremum(float(v1.x), float(v2.x >> 1), float(v3.x >> 1));
                if (t > 0 && t < 1)
                {
                    Render::Math2D::PointOnQuadCurve(float(v1.x),      float(v1.y),
                                                  float(v2.x >> 1), float(v2.y),
                                                  float(v3.x >> 1), float(v3.y),
                                                  t, &x, &y);
                    extendBounds(x1, y1, x2, y2, int(floorf(x) + 0.5f), int(floorf(y) + 0.5f));
                }
                t = Render::Math2D::QuadCurveExtremum(float(v1.y), float(v2.y), float(v3.y));
                if (t > 0 && t < 1)
                {
                    Render::Math2D::PointOnQuadCurve(float(v1.x),      float(v1.y),
                                                  float(v2.x >> 1), float(v2.y),
                                                  float(v3.x >> 1), float(v3.y),
                                                  t, &x, &y);
                    extendBounds(x1, y1, x2, y2, int(floorf(x) + 0.5f), int(floorf(y) + 0.5f));
                }
                v1 = v3;
            }
            else
                v1 = v2;

            v1.x >>= 1;
            extendBounds(x1, y1, x2, y2, v1.x, v1.y);
        }
    }
}
}}
}   // namespace f4m_142429720

// @f4 0x142429e50
namespace f4m_142429e50 {
namespace Scaleform {
namespace Render {

struct AllocInfo {
    uint32_t StatId;
    explicit AllocInfo(uint32_t statId) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void vfunc2() = 0;
    virtual void vfunc3() = 0;
    virtual void vfunc4() = 0;
    virtual void vfunc5() = 0;
    virtual void vfunc6() = 0;
    virtual void vfunc7() = 0;
    virtual void vfunc8() = 0;
    virtual void vfunc9() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
    virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
};

struct PackedVertex {
    int16_t x;
    int16_t y;

    bool operator==(const PackedVertex& other) const {
        return x == other.x && y == other.y;
    }
};

struct PackedContour {
    uint32_t StartVertex;
    uint32_t NumVertices;
};

template <class T>
struct PagedArray64;

}  // namespace Render
}  // namespace Scaleform

extern Scaleform::Render::MemoryHeap* DAT_146577eb0;
extern void FUN_142429670(Scaleform::Render::PagedArray64<Scaleform::Render::PackedVertex>* arr, size_t pageIdx);

namespace Scaleform {
namespace Render {

// Paged array with 64 elements per page (PageShift = 6) and pointer-pool growth of 64 pages.
template <class T>
struct PagedArray64 {
    void* Allocator;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

    const T& operator[](size_t i) const {
        return Pages[i >> 6][i & 0x3f];
    }

    T& operator[](size_t i) {
        return Pages[i >> 6][i & 0x3f];
    }

    const T& Last() const {
        return (*this)[Size - 1];
    }

    T& Last() {
        return (*this)[Size - 1];
    }

    void CutAt(size_t size) {
        if (size < Size) {
            Size = size;
        }
    }

    void PopBack() {
        if (Size) {
            --Size;
        }
    }

    void Clear() {
        Size = 0;
    }

    void WriteAtEnd(size_t pageIdx, const T& val) {
        Pages[pageIdx][Size & 0x3f] = val;
        ++Size;
    }

    void PushBack(const T& val) {
        size_t pageIdx = Size >> 6;
        if (pageIdx >= NumPages) {
            FUN_142429670(this, pageIdx);
        }
        WriteAtEnd(pageIdx, val);
    }

    // Inlined page allocation used when appending normalized vertices back into the contour buffer.
    void AllocPageInline(size_t pageIdx) {
        if (pageIdx >= MaxPages) {
            if (Pages) {
                Pages = (T**)DAT_146577eb0->Realloc(Pages, (MaxPages + 64) * sizeof(T*));
            } else {
                AllocInfo info(0x105);
                Pages = (T**)DAT_146577eb0->Alloc(64 * sizeof(T*), &info);
            }
            MaxPages += 64;
        }
        AllocInfo info(0x105);
        Pages[pageIdx] = (T*)DAT_146577eb0->Alloc(64 * sizeof(T), &info);
        ++NumPages;
    }

    void PushBackDirect(const T& val) {
        size_t pageIdx = Size >> 6;
        if (pageIdx >= NumPages) {
            AllocPageInline(pageIdx);
        }
        WriteAtEnd(pageIdx, val);
    }
};

class ShapePathPacker {
public:
    size_t unk00;
    size_t unk08;
    size_t unk10;
    size_t unk18;
    size_t unk20;
    size_t unk28;
    PagedArray64<PackedVertex> Vertices;
    PagedArray64<PackedContour> Contours;
    PagedArray64<PackedVertex> TempVertices;

    void CloseLastContour();
};

// Close and normalize the current contour: drop a duplicate closing vertex, discard contours
// with fewer than 3 vertices, or rotate so the contour begins at its lexicographically minimum vertex.
void ShapePathPacker::CloseLastContour() {  // src: reasoned
    PackedVertex v;
    PackedContour& contour = Contours.Last();
    PackedVertex lastVertex = Vertices.Last();
    if ((lastVertex.x & 1) == 0) {
        v = Vertices[contour.StartVertex];
        if (v == lastVertex) {
            --contour.NumVertices;
            Vertices.PopBack();
        }
    }

    if (contour.NumVertices < 3) {
        Vertices.CutAt(contour.StartVertex);
        Contours.PopBack();
        return;
    }

    int minX = Vertices[contour.StartVertex].x >> 1;
    int minY = Vertices[contour.StartVertex].y;
    uint32_t minIdx = 0;

    for (uint32_t i = 1; i < contour.NumVertices; ++i) {
        v = Vertices[contour.StartVertex + i];
        if (v.x & 1) {
            ++i;
            continue;
        }
        if (v.y < minY) {
            minY = v.y;
            minIdx = i;
        } else if (v.y == minY) {
            if ((v.x >> 1) < minX) {
                minX = v.x;
                minIdx = i;
            }
        }
    }

    if (minIdx == 0) {
        return;
    }

    TempVertices.Clear();
    v = Vertices[contour.StartVertex + minIdx];
    v.x &= ~1;
    TempVertices.PushBack(v);

    uint32_t pos = minIdx;
    for (uint32_t i = 1; i < contour.NumVertices; ++i) {
        ++pos;
        v = Vertices[contour.StartVertex + (pos % contour.NumVertices)];
        if (v.x & 1) {
            ++i;
            ++pos;
            PackedVertex vNext = Vertices[contour.StartVertex + (pos % contour.NumVertices)];
            TempVertices.PushBack(v);
            TempVertices.PushBack(vNext);
        } else {
            if ((TempVertices.Last().x >> 1) != (v.x >> 1) || v.y != TempVertices.Last().y) {
                TempVertices.PushBack(v);
            }
        }
    }

    Vertices.CutAt(contour.StartVertex);
    for (uint32_t i = 0; i < TempVertices.Size; ++i) {
        Vertices.PushBackDirect(TempVertices[i]);
    }
    contour.NumVertices = (uint32_t)TempVertices.Size;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142429e50
