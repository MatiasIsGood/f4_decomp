// src/f4staging/f4blk_142370000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14237c350
namespace f4m_14237c350 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp, Tessellator::countFanEdges
// src: PC_PDB_2019 0x14237c350

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned short UInt16;

namespace Render {

typedef float CoordType;

class LinearHeap;

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };

    typedef T ValueType;

    UPInt GetSize() const { return Size; }

    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T&       operator [] (UPInt i)       { return Pages[i >> PageShift][i & PageMask]; }

    void FUN_142373f20(const T& val);
    void PushBack(const T& val) { FUN_142373f20(val); }

private:
    ArrayPaged(const ArrayPaged<T,PageSh,PtrPoolInc>& v);
    const ArrayPaged<T,PageSh,PtrPoolInc>& operator = (const ArrayPaged<T,PageSh,PtrPoolInc>& v);

    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
    UInt16    Mesh;
};

class TessBase
{
public:
    virtual ~TessBase();
};

class Tessellator : public TessBase
{
public:
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
        MonoVertexType* next;
    };

    struct BaseLineType;

    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };

    static inline unsigned verIdx(unsigned v) { return v & 0x0FFFFFFF; }

    unsigned countFanEdges(MonotoneType* m);

private:
    char                                    Pad0[0x2c8 - 8];
    ArrayPaged<MonotoneType, 4, 16>         Monotones;
    char                                    Pad1[0x318 - 0x2c8 - 40];
    ArrayPaged<TessVertex, 4, 16>           MeshVertices;
};

unsigned Tessellator::countFanEdges(MonotoneType* m)
{
    unsigned totalEdges = 0;
    MonoVertexType* prevVer = m->start;
    MonoVertexType* thisVer = prevVer ? prevVer->next : 0;
    if (thisVer == 0)
    {
        m->start = 0;
        return 0;
    }
    MonoVertexType* nextVer = thisVer->next;

    while(nextVer)
    {
        unsigned v1 = verIdx(prevVer->srcVer);
        unsigned v2 = verIdx(thisVer->srcVer);
        unsigned v3 = verIdx(nextVer->srcVer);
        if (v1 != v2 && v2 != v3 && v3 != v1)
        {
            m->start = prevVer;
            break;
        }
        prevVer = thisVer;
        thisVer = nextVer;
        nextVer = nextVer->next;
    }

    if (nextVer == 0)
    {
        m->start = 0;
        return 0;
    }

    prevVer = 0;
    thisVer = m->start;
    while(thisVer)
    {
        if(prevVer && verIdx(prevVer->srcVer) == verIdx(thisVer->srcVer))
        {
            if (thisVer->next && thisVer->next->next)
            {
                MonotoneType m2 = *m;
                m2.start = thisVer;
                Monotones.PushBack(m2);
            }
            prevVer->next = 0;
            break;
        }
        MeshVertices[verIdx(thisVer->srcVer)].Mesh += 2;
        totalEdges += 2;
        prevVer = thisVer;
        thisVer = thisVer->next;
    }
    return totalEdges;
}

}
}
}   // namespace f4m_14237c350

// @f4 0x14237c4c0
namespace f4m_14237c4c0 {
extern "C" void FUN_142375fe0(void* self, void* block, uint64_t count);

struct Cls_14237c4c0 {
    uint8_t unk00[8];
    void* data;
};

struct Block_14237c4c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" void* FUN_14237c4c0(Cls_14237c4c0* self, uint64_t index)
{
    Block_14237c4c0* block = reinterpret_cast<Block_14237c4c0*>(
        reinterpret_cast<uint8_t*>(self->data) + (index << 5));
    uint64_t slot = block->unk00 >> 4;
    if (slot >= block->unk08) {
        FUN_142375fe0(self, block, slot);
    }
    uint64_t flags = static_cast<uint32_t>(block->unk00) & 0xF;
    void** table = static_cast<void**>(block->unk18);
    uint8_t* base = static_cast<uint8_t*>(table[slot]);
    return base + flags * 24;
}
}   // namespace f4m_14237c4c0

// @f4 0x14237c510
namespace f4m_14237c510 {
extern "C" void FUN_142376090(void* self, uint64_t index);

struct FUN_14237c510_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void* FUN_14237c510(FUN_14237c510_Struct* self)
{
    uint64_t index = self->unk08 >> 3;
    if (index >= self->unk10) {
        FUN_142376090(self, index);
    }
    uint32_t sub = static_cast<uint32_t>(self->unk08) & 7;
    uint8_t* base = static_cast<uint8_t*>(self->unk20);
    uint8_t* entry = *reinterpret_cast<uint8_t**>(base + index * 8);
    return entry + static_cast<uint64_t>(sub) * 4;
}
}   // namespace f4m_14237c510

// @f4 0x14237c550
namespace f4m_14237c550 {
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

void FUN_142376130(Object* object, uint64_t blockIndex);

Element* FUN_14237c550(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142376130(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c550

// @f4 0x14237c590
namespace f4m_14237c590 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_1423761d0(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14237c590(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_1423761d0(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c590

// @f4 0x14237c5d0
namespace f4m_14237c5d0 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_142376270(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14237c5d0(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_142376270(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c5d0

// @f4 0x14237c610
namespace f4m_14237c610 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_142376310(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14237c610(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_142376310(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c610

// @f4 0x14237c650
namespace f4m_14237c650 {
extern "C" void FUN_1423763b0(void* self, uint64_t index);

struct FUN_14237c650_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_14237c650(FUN_14237c650_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        FUN_1423763b0(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* base = self->unk20;
    return reinterpret_cast<void*>(base[index] + static_cast<uint64_t>(low) * 0x1C);
}
}   // namespace f4m_14237c650

// @f4 0x14237c690
namespace f4m_14237c690 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_142376450(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14237c690(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_142376450(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c690

// @f4 0x14237c6d0
namespace f4m_14237c6d0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1423764f0(Object* object, uint64_t blockIndex);

Element* FUN_14237c6d0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        FUN_1423764f0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c6d0

// @f4 0x14237c710
namespace f4m_14237c710 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142376590(Object* object, uint64_t blockIndex);

Element* FUN_14237c710(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142376590(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c710

// @f4 0x14237c760
namespace f4m_14237c760 {
extern "C" void FUN_142376630(void* self, uint64_t count);

struct Cls_14237c760 {
    uint8_t unk00[8];
    uint64_t field08;
    uint64_t field10;
    uint8_t unk18[8];
    void** field20;
};

extern "C" void* FUN_14237c760(Cls_14237c760* self)
{
    uint64_t rbx = self->field08;
    rbx >>= 4;
    if (rbx >= self->field10) {
        FUN_142376630(self, rbx);
    }
    uint32_t eax = static_cast<uint32_t>(self->field08) & 0xf;
    uint64_t offset = static_cast<uint64_t>(eax) * 0x2c;
    return reinterpret_cast<uint8_t*>(self->field20[rbx]) + offset;
}
}   // namespace f4m_14237c760

// @f4 0x14237c7a0
namespace f4m_14237c7a0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1423766d0(Object* object, uint64_t blockIndex);

Element* FUN_14237c7a0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        FUN_1423766d0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c7a0

// @f4 0x14237c7e0
namespace f4m_14237c7e0 {
extern "C" void FUN_142376770(void* self, uint64_t index);

struct Cls_14237c7e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_14237c7e0(Cls_14237c7e0* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        FUN_142376770(self, index);
    }
    uint64_t offset = (self->unk08 & 0xF) << 5;
    return reinterpret_cast<void*>(offset + self->unk20[index]);
}
}   // namespace f4m_14237c7e0

// @f4 0x14237c820
namespace f4m_14237c820 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142376810(Object* object, uint64_t blockIndex);

Element* FUN_14237c820(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        FUN_142376810(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c820

// @f4 0x14237c860
namespace f4m_14237c860 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t blockCount;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1423768b0(Object* object, uint64_t blockIndex);

Element* FUN_14237c860(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->blockCount)
    {
        FUN_1423768b0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c860

// @f4 0x14237c8a0
namespace f4m_14237c8a0 {
// FUN_14237c8a0: returns the slot for the next element of a paged array (16 entries of 16
// bytes per page), adding a page when needed.

struct PagedEntry
{
    unsigned char data[0x10];
};

struct PagedArray
{
    PagedEntry* FUN_14237c8a0();
    void FUN_142376950(unsigned long long a_page);

    void* unk00;
    unsigned long long size;
    unsigned long long pageCount;
    void* unk18;
    PagedEntry** pages;
};

PagedEntry* PagedArray::FUN_14237c8a0()
{
    unsigned long long page = size >> 4;
    if (page >= pageCount) {
        FUN_142376950(page);
    }
    return &pages[page][static_cast<unsigned int>(size) & 0xf];
}
}   // namespace f4m_14237c8a0

// @f4 0x14237c8e0
namespace f4m_14237c8e0 {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_1423769f0(Object* object, uint64_t blockIndex);

Element* FUN_14237c8e0(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_1423769f0(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_14237c8e0

// @f4 0x14237c930
namespace f4m_14237c930 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_142376a90(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14237c930(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_142376a90(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c930

// @f4 0x14237c970
namespace f4m_14237c970 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_142376b30(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14237c970(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_142376b30(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c970

// @f4 0x14237c9b0
namespace f4m_14237c9b0 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_142376bd0(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_14237c9b0(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_142376bd0(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_14237c9b0

// @f4 0x14237c9f0
namespace f4m_14237c9f0 {
extern "C" void FUN_142376c70(void* self, uint64_t index);

struct FUN_14237c650_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_14237c9f0(FUN_14237c650_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        FUN_142376c70(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* base = self->unk20;
    return reinterpret_cast<void*>(base[index] + static_cast<uint64_t>(low) * 0x1C);
}
}   // namespace f4m_14237c9f0

// @f4 0x14237ca30
namespace f4m_14237ca30 {
extern "C" void FUN_142376d10(void* self, uint64_t index);

struct FUN_14237ca30_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" void* FUN_14237ca30(FUN_14237ca30_Struct* self)
{
    uint64_t index = self->unk08 >> 4;
    if (index >= self->unk10) {
        FUN_142376d10(self, index);
    }
    uint32_t low = static_cast<uint32_t>(self->unk08) & 0xF;
    uint64_t* table = self->unk20;
    uint64_t base = table[index];
    return reinterpret_cast<void*>(base + static_cast<uint64_t>(low) * 20);
}
}   // namespace f4m_14237ca30

// @f4 0x14237ca80
namespace f4m_14237ca80 {
extern "C" void FUN_142376db0(void* self, uint64_t index);

struct Cls_14237ca80 {
    uint8_t unk00[8];
    uint32_t flags;
    uint32_t unk0c;
    uint64_t count;
    uint8_t unk18[8];
    void** table;
};

extern "C" void* FUN_14237ca80(Cls_14237ca80* self)
{
    uint64_t index = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) >> 3;
    if (index >= self->count) {
        FUN_142376db0(self, index);
    }
    uint32_t slot = self->flags & 7;
    uint64_t offset = static_cast<uint64_t>(slot) * 3;
    uint8_t* base = static_cast<uint8_t*>(self->table[index]);
    return base + offset * 8;
}
}   // namespace f4m_14237ca80

// @f4 0x14237cad0
namespace f4m_14237cad0 {
// src: PC_PDB_2019 0x14237cad0
// Scaleform::Render::Tessellator::decomposePath(const PathType&), from
// Scaleform/Render/Render_Tessellator.cpp.

namespace Scaleform {
namespace Render {

typedef float    CoordType;
typedef int16_t  SInt16;
typedef uint16_t UInt16;

class LinearHeap;

// Page-based array used by the tessellator. Pages are fixed-size blocks of
// 1 << PageSh elements.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
{
public:
    T& operator[](size_t i)
    {
        return Pages[i >> PageSh][i & ((1u << PageSh) - 1)];
    }
    const T& operator[](size_t i) const
    {
        return Pages[i >> PageSh][i & ((1u << PageSh) - 1)];
    }

private:
    LinearHeap* pHeap;
    size_t      Size;
    size_t      NumPages;
    size_t      MaxPages;
    T**         Pages;
};

template<class T>
class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    size_t      Size;
    T*          Array;
};

// The tessellator's polymorphic base; only the vfptr slot matters for layout.
class TessBase
{
protected:
    void* vfptr;
};

class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };

    struct SrcVertexType
    {
        CoordType x, y;
    };

private:
    struct PathType
    {
        unsigned start;
        unsigned end;
        unsigned leftStyle;
        unsigned rightStyle;
    };

    struct EdgeType;
    struct MonoChainType;
    struct IntersectionType;
    struct ScanChainType;
    struct BaseLineType;
    struct PendingEndType;
    struct MonotoneType;
    struct MonoVertexType;
    struct TmpEdgeAAType;
    struct EdgeAAType;
    struct OuterEdgeType;
    struct StrokerEdgeType;
    struct InnerQuadType;
    struct StarVertexType;
    struct TriangleType;
    struct TessMesh;
    struct TessVertex;

    __forceinline bool forwardMin(int idx, int start) const
    {
        CoordType y = SrcVertices[idx].y;
        if (idx <= start) return SrcVertices[idx + 1].y > y;
        return SrcVertices[idx - 1].y >= y && SrcVertices[idx + 1].y > y;
    }

    __forceinline bool reverseMin(int idx, int end) const
    {
        CoordType y = SrcVertices[idx].y;
        if (idx >= end) return SrcVertices[idx - 1].y > y;
        return SrcVertices[idx - 1].y > y && SrcVertices[idx + 1].y >= y;
    }

    __forceinline bool forwardMax(int idx, int end) const
    {
        if (idx >= end) return true;
        return SrcVertices[idx + 1].y <= SrcVertices[idx].y;
    }

    __forceinline bool reverseMax(int idx, int start) const
    {
        if (idx <= start) return true;
        return SrcVertices[idx - 1].y <= SrcVertices[idx].y;
    }

    void buildEdgeList(unsigned start, unsigned numEdges, int step,
                       unsigned leftStyle, unsigned rightStyle);

    void decomposePath(const PathType& path);

    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    bool                                        StrokerMode;
    bool                                        InvasiveMerge;
    bool                                        HasComplexFill;
    unsigned                                    VertexLimit;

    ArrayUnsafe<unsigned long>                  ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    ArrayPaged<SrcVertexType, 4, 16>            SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;

    ArrayPaged<MonoChainType*, 4, 8>            ActiveChains;
    ArrayPaged<MonoChainType*, 4, 8>            InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;

    ArrayUnsafe<int>                            StyleCounts;

    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;

    ArrayPaged<ScanChainType, 4, 8>             ChainsBelow;
    ArrayPaged<ScanChainType, 4, 8>             ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    ArrayPaged<PendingEndType, 4, 4>            PendingEnds;

    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    ArrayPaged<TessVertex, 4, 16>               MeshVertices;

    ArrayUnsafe<unsigned short>                 StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    ArrayPaged<TriangleType, 4, 16>             MeshTriangles;

    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;

    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    CoordType                                   IntersectionEpsilon;
    ArrayPaged<MonoVertexType*, 4, 8>           LeftChain;
    ArrayPaged<MonoVertexType*, 4, 8>           RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    ArrayUnsafe<EdgeAAType>                     EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;

    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;

    ArrayPaged<StarVertexType, 4, 16>           StarVertices;

    int                                         FakeVar;
};

void Tessellator::decomposePath(const PathType& path)
{
    int min, max;
    int numEdges;

    // Do the path forward pass
    for (min = path.start; min < (int)path.end; ++min)
    {
        // If a forward local minimum...
        if (forwardMin(min, path.start))
        {
            // Search for the next local maximum...
            numEdges = 1;
            max = min + 1;
            while (!forwardMax(max, path.end))
            {
                ++numEdges;
                ++max;
            }

            // Build the next edge list
            buildEdgeList(min, numEdges, +1, path.leftStyle, path.rightStyle);
            min += numEdges - 1;
        }
    }

    // Do the path reverse pass
    for (min = path.end; min > (int)path.start; --min)
    {
        // If a reverse local minimum...
        if (reverseMin(min, path.end))
        {
            // Search for the previous local maximum...
            numEdges = 1;
            max = min - 1;
            while (!reverseMax(max, path.start))
            {
                ++numEdges;
                --max;
            }

            // Build the previous edge list
            buildEdgeList(min, numEdges, -1, path.leftStyle, path.rightStyle);
            min -= numEdges - 1;
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14237cad0

// @f4 0x14237cd50
namespace f4m_14237cd50 {
// src: PC_PDB_2019 0x14237cd50 (function name, class names)
// src: PDB 1.10.155 (members, parameter, local and helper names, layouts, base classes, template arguments, slot 0)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, nested array type, PushBack, dataPtr, allocPage)
        template <class T, int Shift, int PoolGrowth>
        class ArrayJagged
        {
            struct ArrayType
            {
                unsigned __int64 Size;
                unsigned __int64 NumPages;
                unsigned __int64 MaxPages;
                T** Pages;
            };

        public:
            void PushBack(unsigned __int64 index, const T& item)
            {
                *dataPtr(index) = item;
                ++Arrays[index].Size;
            }

        private:
            // the slot for the given array's next element, adding a page when its last one is full
            T* dataPtr(unsigned __int64 index)
            {
                ArrayType* arr = &Arrays[index];
                unsigned __int64 page = arr->Size >> Shift;
                if (page >= arr->NumPages)
                {
                    allocPage(arr, page);
                }
                return arr->Pages[page] + (arr->Size & ((1 << Shift) - 1));
            }

            void allocPage(ArrayType* arr, unsigned __int64 count);

            LinearHeap* pHeap;
            ArrayType* Arrays;
            unsigned __int64 NumArrays;
            unsigned __int64 MaxArrays;
        };

        // src: PDB 1.10.155 (slot 0)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, nested types, verIdx, emitStrokerTrapezoid)
        class Tessellator : public TessBase
        {
        public:
            // src: PDB 1.10.155 (member with its used union member and a gap at the union's size)
            struct TriangleType
            {
                union
                {
                    struct
                    {
                        unsigned int v1;
                        unsigned int v2;
                        unsigned int v3;
                    } t;
                    uint64_t unknown000[0x3];
                } d;
            };

            // src: PDB 1.10.155 (members)
            struct StrokerEdgeType
            {
                unsigned int node1;
                unsigned int node2;
            };

            // the vertex index without the flag bits above it
            static unsigned int verIdx(unsigned int v) { return v & 0x0fffffff; }

            void emitStrokerTrapezoid(const StrokerEdgeType* edge, unsigned int v1, unsigned int v2);

            uint8_t unknown008[0x378];
            ArrayJagged<TriangleType, 4, 16> MeshTriangles;
            uint8_t unknown3a0[0x1c8];
        };

        // two triangles over the edge's ends and the two given vertices
        void Tessellator::emitStrokerTrapezoid(const StrokerEdgeType* edge, unsigned int v1, unsigned int v2)
        {
            TriangleType tri;
            tri.d.t.v1 = verIdx(edge->node1);
            tri.d.t.v2 = v1;
            tri.d.t.v3 = v2;
            MeshTriangles.PushBack(0, tri);
            tri.d.t.v1 = verIdx(edge->node2);
            tri.d.t.v2 = verIdx(edge->node1);
            tri.d.t.v3 = v2;
            MeshTriangles.PushBack(0, tri);
        }
    }
}
}   // namespace f4m_14237cd50

// @f4 0x14237ce70
namespace f4m_14237ce70 {
struct Elem_14237ce70
{
    float a;
    float b;
    int32_t id;
    uint16_t s1;
    uint16_t s2;
    int32_t z;
};

void InsertArenaPointerTableBlockOfSize140(uint64_t* table, uint64_t block);

struct Deque_14237ce70
{
    uint64_t pad00;
    uint64_t offset;        // 0x08
    uint64_t mapSize;       // 0x10
    uint64_t pad18;
    Elem_14237ce70** map;   // 0x20

    void PushBack(const Elem_14237ce70& e)
    {
        uint64_t block = offset >> 4;
        if (block >= mapSize)
            InsertArenaPointerTableBlockOfSize140((uint64_t*)this, block);
        map[block][offset & 0xf] = e;
        ++offset;
    }
};

struct Owner_14237ce70
{
    char pad00[0x318];
    Deque_14237ce70 queue;  // 0x318

    void FUN_14237ce70(float a, float b);
};

void InsertArenaPointerTableBlockOfSize140(uint64_t* table, uint64_t block);

void Owner_14237ce70::FUN_14237ce70(float a, float b)
{
    Elem_14237ce70 e;
    e.a = a;
    e.b = b;
    e.id = -1;
    e.s1 = 1;
    e.s2 = 1;
    e.z = 0;
    queue.PushBack(e);
}
}   // namespace f4m_14237ce70

// @f4 0x14237cf20
namespace f4m_14237cf20 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Tessellator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14237cf20
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less);
template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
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
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayJagged
{
    struct ArrayType
    {
        UPInt   Size;
        UPInt   NumPages;
        UPInt   MaxPages;
        T**     Pages;
    };
public:
    enum PageScale_e
    {
        ArrayInc  = 16,
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    void PushBack(UPInt i, const T& val)
    {
        *dataPtr(i) = val;
        ++Arrays[i].Size;
    }
    T& At(UPInt i, UPInt j)
    {
        return Arrays[i].Pages[j >> PageShift][j & PageMask];
    }
private:
    void allocPage(ArrayType* a, UPInt nb);
    T* dataPtr(UPInt i)
    {
        ArrayType* a = &Arrays[i];
        UPInt nb = a->Size >> PageShift;
        if(nb >= a->NumPages)
        {
            allocPage(a, nb);
        }
        return a->Pages[nb] + (a->Size & PageMask);
    }
    LinearHeap* pHeap;
    ArrayType*  Arrays;
    UPInt       NumArrays;
    UPInt       MaxArrays;
};
template<class T> class ArrayUnsafe
{
public:
    const T& operator [] (UPInt i) const { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
template<class T> class ArrayMatrix
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
enum TessStyleFlags
{
    TessStyleTranslucent = 0x0001,
    TessStyleOpaque      = 0x0002,
    TessStyleFactorHalf  = 0x0004,
    TessStyleFactorOne   = 0x0008,
    TessStyleMixColors   = 0x0010,
    TessStyleUseColor2   = 0x0020,
    TessStyleComplex     = 0x8000
};
inline unsigned TessStyleIsComplex(unsigned flags)   { return (flags & TessStyleComplex); }
struct TessMesh
{
    unsigned MeshIdx;
    unsigned Style1;
    unsigned Style2;
    unsigned Flags1;
    unsigned Flags2;
    unsigned StartVertex;
    unsigned VertexCount;
};
struct TessVertex
{
    CoordType x, y;
    unsigned  Idx;
    UInt16    Styles[2];
    UInt16    Flags;
};
class TessBase
{
public:
    virtual unsigned    GetVertices(TessMesh* mesh, TessVertex* vertices, unsigned num) const = 0;
};
}}
namespace Scaleform { namespace Render {
class Tessellator : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd,
        FillStroker
    };
    struct SrcVertexType
    {
    };
    struct MonoVertexType
    {
        unsigned        srcVer;
        unsigned        aaVer;
    };
    struct TriangleType
    {
        union
        {
            struct { MonoVertexType *v1, *v2, *v3; } m;
            struct { unsigned v1, v2, v3; } t;
        } d;
    };
private:
    enum
    {
        LeftFlag    = 0x80000000U,
        VisitedFlag = 0x40000000U
    };
    static inline unsigned verIdx(unsigned v)        { return v & 0x0FFFFFFF; }
    static inline UInt16   styleIdx(unsigned v)      { return UInt16(v & 0x7FFFU); }
    struct PathType
    {
    };
    struct EdgeType
    {
    };
    struct MonoChainType
    {
    };
    struct IntersectionType
    {
    };
    struct BaseLineType
    {
    };
    struct MonotoneType
    {
        MonoVertexType* start;
        union
        {
            struct
            {
                unsigned    lastIdx;
                unsigned    prevIdx1;
                unsigned    prevIdx2;
            } m;
            struct
            {
                unsigned    startTriangle;
                unsigned    numTriangles;
                unsigned    meshIdx;
            } t;
        }               d;
        unsigned        style;
        BaseLineType*   lowerBase;
    };
    struct ScanChainType
    {
    };
    struct PendingEndType
    {
    };
    struct EdgeAAType
    {
        MonoVertexType* cntVer;
        MonoVertexType* rayVer;
        UInt16          style;
        UInt16          slope;
    };
    struct TmpEdgeAAType
    {
    };
    struct InnerQuadType
    {
        EdgeAAType* e1;
        EdgeAAType* e2;
    };
    struct OuterEdgeType
    {
        EdgeAAType* edge;
        unsigned    outVer;
    };
    struct StrokerEdgeType
    {
    };
    struct StarVertexType
    {
        unsigned cntVer;
        unsigned starVer;
    };
private:
    typedef ArrayPaged<SrcVertexType, 4, 16>   SrcVertexArray;
    typedef ArrayPaged<TessVertex, 4, 16>      MeshVertexArray;
    typedef ArrayPaged<MonoChainType*, 4, 8>   ChainPtrArray;
    typedef ArrayPaged<ScanChainType, 4, 8>    ScanChainArray;
    typedef ArrayPaged<PendingEndType, 4, 4>   PendingEndArray;
    typedef ArrayPaged<MonoVertexType*, 4, 8>  ChainVertexArray;
    typedef ArrayJagged<TriangleType, 4, 16>   TriangleArray;
    typedef ArrayUnsafe<EdgeAAType>            EdgeFanArray;
    unsigned setMesh(unsigned style);
    unsigned setMesh(unsigned style1, unsigned style2);
    unsigned emitVertex(unsigned meshIdx, unsigned ver, unsigned style, unsigned flags);
    static bool cmpOuterEdges(const OuterEdgeType& a, const OuterEdgeType& b);
    unsigned emitVertex(unsigned meshIdx, unsigned ver, unsigned style1, unsigned style2,
                        unsigned flags, bool strictStyle=false);
    void emitTriangles();
    LinearHeap*                                 pHeap1;
    LinearHeap*                                 pHeap2;
    FillRuleType                                FillRule;
    CoordType                                   Epsilon;
    bool                                        HasEpsilon;
    ArrayUnsafe<UInt32>                         ComplexFlags;
    unsigned                                    MaxStyle;
    ArrayPaged<PathType, 4, 4>                  Paths;
    SrcVertexArray                              SrcVertices;
    unsigned                                    LastVertex;
    ArrayPaged<EdgeType, 4, 16>                 Edges;
    ArrayPaged<MonoChainType, 4, 16>            MonoChains;
    ArrayUnsafe<MonoChainType*>                 MonoChainsSorted;
    ArrayPaged<unsigned, 4, 16>                 Scanbeams;
    ChainPtrArray                               ActiveChains;
    ChainPtrArray                               InteriorChains;
    ArrayPaged<unsigned, 4, 16>                 ValidChains;
    ArrayPaged<unsigned, 4, 16>                 InteriorOrder;
    ArrayPaged<IntersectionType, 4, 4>          Intersections;
    ArrayUnsafe<int>                            StyleCounts;
    CoordType                                   LastX;
    CoordType                                   MinX;
    CoordType                                   MinY;
    CoordType                                   MaxX;
    CoordType                                   MaxY;
    ScanChainArray                              ChainsBelow;
    ScanChainArray                              ChainsAbove;
    ArrayPaged<BaseLineType, 4, 4>              BaseLines;
    PendingEndArray                             PendingEnds;
    ArrayPaged<MonotoneType, 4, 16>             Monotones;
    ArrayPaged<MonoVertexType, 4, 16>           MonoVertices;
    MeshVertexArray                             MeshVertices;
    ArrayMatrix<UInt16>                         StyleMatrix;
    ArrayPaged<TessMesh, 4, 4>                  Meshes;
    TriangleArray                               MeshTriangles;
    unsigned                                    MonoStyle;
    unsigned                                    MeshIdx;
    unsigned                                    FactorOneFlag;
    CoordType                                   EdgeAAWidth;
    bool                                        EdgeAAFlag;
    ChainVertexArray                            LeftChain;
    ChainVertexArray                            RightChain;
    ArrayPaged<TmpEdgeAAType, 3, 4>             TmpEdgeFan;
    EdgeFanArray                                EdgeFans;
    ArrayPaged<unsigned, 3, 4>                  StartFan;
    ArrayPaged<unsigned, 3, 4>                  EndFan;
    ArrayPaged<OuterEdgeType, 4, 16>            OuterEdges;
    ArrayPaged<StrokerEdgeType, 4, 16>          StrokerEdges;
    ArrayPaged<MonoVertexType*, 4, 2>           MonoStack;
    ArrayPaged<InnerQuadType, 4, 16>            InnerQuads;
    ArrayPaged<StarVertexType, 4, 16>           StarVertices;
};
}}
namespace Scaleform { namespace Render {
inline bool
Tessellator::cmpOuterEdges(const OuterEdgeType& a, const OuterEdgeType& b)
{
    if (a.edge->cntVer != b.edge->cntVer) return a.edge->cntVer < b.edge->cntVer;
    return a.edge->rayVer < b.edge->rayVer;
}
void Tessellator::emitTriangles()
{
    unsigned i;
    TriangleType tri;
    unsigned meshIdx;
    unsigned style;
    unsigned flags;
    unsigned s1=0, s2=0, s3=0, m1=0, m2=0, m3=0, f1=0, f2=0, f3=0;
    for (i = 0; i < Monotones.GetSize(); ++i)
    {
        const MonotoneType& m = Monotones[i];
        if (m.d.t.numTriangles)
        {
            meshIdx = m.d.t.meshIdx;
            flags = TessStyleOpaque |
                ((m.style == Meshes[meshIdx].Style1) ? TessStyleFactorOne : 0);
            for (unsigned j = 0; j < m.d.t.numTriangles; ++j)
            {
                TriangleType& tri = MeshTriangles.At(meshIdx, m.d.t.startTriangle+j);
                tri.d.m.v1->aaVer = emitVertex(meshIdx, tri.d.m.v1->aaVer, m.style, flags);
                tri.d.m.v2->aaVer = emitVertex(meshIdx, tri.d.m.v2->aaVer, m.style, flags);
                tri.d.m.v3->aaVer = emitVertex(meshIdx, tri.d.m.v3->aaVer, m.style, flags);
                tri.d.t.v1 = verIdx(tri.d.m.v1->aaVer);
                tri.d.t.v2 = verIdx(tri.d.m.v2->aaVer);
                tri.d.t.v3 = verIdx(tri.d.m.v3->aaVer);
            }
        }
    }
    for (i = 0; i < InnerQuads.GetSize(); ++i)
    {
        EdgeAAType* e1  = InnerQuads[i].e1;
        EdgeAAType* e2  = InnerQuads[i].e2;
        s1 = styleIdx(e1->style);
        s2 = styleIdx(e2->style);
        meshIdx = setMesh(s1, s2);
        const TessMesh& mesh = Meshes[meshIdx];
        if (mesh.Style1 && s1 != mesh.Style1)
        {
            Alg::Swap(e1, e2);
            Alg::Swap(s1, s2);
        }
        MonoVertexType* v1 = e1->cntVer;
        MonoVertexType* v2 = e1->rayVer;
        MonoVertexType* v3 = e2->cntVer;
        MonoVertexType* v4 = e2->rayVer;
        unsigned s3 = s1;
        unsigned f3 = 0;
        if (TessStyleIsComplex(mesh.Flags1 ^ mesh.Flags2))
        {
            s3 = s2;
            f3 = TessStyleUseColor2;
        }
        v1->aaVer = emitVertex(meshIdx, v1->aaVer, s1, s3, TessStyleOpaque | TessStyleFactorOne | f3);
        v2->aaVer = emitVertex(meshIdx, v2->aaVer, s1, s3, TessStyleOpaque | TessStyleFactorOne | f3);
        v3->aaVer = emitVertex(meshIdx, v3->aaVer, s2, TessStyleOpaque);
        v4->aaVer = emitVertex(meshIdx, v4->aaVer, s2, TessStyleOpaque);
        tri.d.t.v1 = verIdx(v1->aaVer);
        tri.d.t.v2 = verIdx(v2->aaVer);
        tri.d.t.v3 = verIdx(v3->aaVer);
        MeshTriangles.PushBack(meshIdx, tri);
        tri.d.t.v1 = verIdx(v4->aaVer);
        tri.d.t.v2 = verIdx(v3->aaVer);
        tri.d.t.v3 = verIdx(v2->aaVer);
        MeshTriangles.PushBack(meshIdx, tri);
    }
    Alg::QuickSort(OuterEdges, cmpOuterEdges);
    for (i = 0; i < OuterEdges.GetSize(); ++i)
    {
        OuterEdgeType* e1 = &OuterEdges[i];
        if ((e1->outVer & VisitedFlag) == 0)
        {
            EdgeAAType edgeAA;
            edgeAA.cntVer = e1->edge->rayVer;
            edgeAA.rayVer = e1->edge->cntVer;
            edgeAA.slope  = 0;
            edgeAA.style  = 0;
            OuterEdgeType oppos;
            oppos.edge = &edgeAA;
            oppos.outVer = ~0U;
            unsigned idx = (unsigned)Alg::LowerBound(OuterEdges, oppos, cmpOuterEdges);
            if (idx < OuterEdges.GetSize())
            {
                OuterEdgeType* e2 = &OuterEdges[idx];
                if (e2->edge->cntVer == e1->edge->rayVer)
                {
                    meshIdx = setMesh(style = styleIdx(e1->edge->style));
                    flags   = (style == Meshes[meshIdx].Style1) ? TessStyleFactorOne : 0;
                    MonoVertexType* mv1 = e1->edge->cntVer;
                    MonoVertexType* mv2 = e1->edge->rayVer;
                    unsigned i1 = emitVertex(meshIdx, mv1->aaVer, style, flags | TessStyleOpaque);
                    unsigned i2 = emitVertex(meshIdx, mv2->aaVer, style, flags | TessStyleOpaque);
                    e1->outVer  = emitVertex(meshIdx, e1->outVer, style, flags) | VisitedFlag;
                    e2->outVer  = emitVertex(meshIdx, e2->outVer, style, flags) | VisitedFlag;
                    unsigned i3 = verIdx(e1->outVer);
                    unsigned i4 = verIdx(e2->outVer);
                    tri.d.t.v1 = i1;
                    tri.d.t.v2 = i2;
                    tri.d.t.v3 = i3;
                    MeshTriangles.PushBack(meshIdx, tri);
                    tri.d.t.v1 = i4;
                    tri.d.t.v2 = i3;
                    tri.d.t.v3 = i2;
                    MeshTriangles.PushBack(meshIdx, tri);
                }
            }
        }
    }
    for(i = 0; i < StarVertices.GetSize(); )
    {
        unsigned cntVer = StarVertices[i].cntVer;
        unsigned endStar = i;
        while(++endStar < StarVertices.GetSize() &&
              cntVer == StarVertices[endStar].cntVer) {}
        meshIdx = ~0U;
        if(i+3 == endStar)
        {
            m1 = StarVertices[i+0].starVer;
            m2 = StarVertices[i+1].starVer;
            m3 = StarVertices[i+2].starVer;
            s1 = MeshVertices[m1].Styles[0];
            s2 = MeshVertices[m2].Styles[0];
            s3 = MeshVertices[m3].Styles[0];
            f1 = MeshVertices[m1].Flags;
            f2 = MeshVertices[m2].Flags;
            f3 = MeshVertices[m3].Flags;
            m1 = setMesh(s1, s2);
            m2 = setMesh(s2, s3);
            m3 = setMesh(s3, s1);
            if (m1 == m2 || m1 == m3)
            {
                meshIdx = m1;
            }
            else
            if (m2 == m3)
            {
                meshIdx = m2;
            }
        }
        if (meshIdx != ~0U)
        {
            m1 = StarVertices[i+0].starVer;
            m2 = StarVertices[i+1].starVer;
            m3 = StarVertices[i+2].starVer;
            tri.d.t.v1 = tri.d.t.v2 = tri.d.t.v3 = ~0U;
            if (TessStyleIsComplex(Meshes[meshIdx].Flags1 ^ Meshes[meshIdx].Flags2))
            {
                unsigned c1 = ComplexFlags[s1 >> 5] & (1 << (s1 & 31));
                unsigned c2 = ComplexFlags[s2 >> 5] & (1 << (s2 & 31));
                unsigned c3 = ComplexFlags[s3 >> 5] & (1 << (s3 & 31));
                if (c1) tri.d.t.v1 = emitVertex(meshIdx, m1, s1, c2 ? s3 : s2, f1 | TessStyleUseColor2);
                if (c2) tri.d.t.v2 = emitVertex(meshIdx, m2, s2, c3 ? s1 : s3, f2 | TessStyleUseColor2);
                if (c3) tri.d.t.v3 = emitVertex(meshIdx, m3, s3, c1 ? s2 : s1, f3 | TessStyleUseColor2);
            }
            if (tri.d.t.v1 == ~0U) tri.d.t.v1 = emitVertex(meshIdx, m1, s1, f1);
            if (tri.d.t.v2 == ~0U) tri.d.t.v2 = emitVertex(meshIdx, m2, s2, f2);
            if (tri.d.t.v3 == ~0U) tri.d.t.v3 = emitVertex(meshIdx, m3, s3, f3);
            MeshTriangles.PushBack(meshIdx, tri);
        }
        else
        {
            unsigned i1 = endStar - 1;
            unsigned i2 = i;
            for (; i2 < endStar; ++i2)
            {
                m1 = StarVertices[i1].starVer;
                m2 = StarVertices[i2].starVer;
                s1 = MeshVertices[m1].Styles[0];
                s2 = MeshVertices[m2].Styles[0];
                f1 = MeshVertices[m1].Flags & TessStyleOpaque;
                f2 = MeshVertices[m2].Flags & TessStyleOpaque;
                meshIdx = setMesh(s1, s2);
                const TessMesh& mesh = Meshes[meshIdx];
                if (mesh.Style1 && s1 != mesh.Style1)
                {
                    Alg::Swap(m1, m2);
                    Alg::Swap(s1, s2);
                    Alg::Swap(f1, f2);
                }
                s3 = s1;
                f3 = f1 | TessStyleFactorOne;
                if (TessStyleIsComplex(mesh.Flags1 ^ mesh.Flags2))
                {
                    s3  = s2;
                    f3 |= TessStyleUseColor2;
                }
                tri.d.t.v1 = emitVertex(meshIdx, m1, s1, s3, f3);
                tri.d.t.v2 = emitVertex(meshIdx, m2, s2, f2);
                f3 = ((f1 & f2) & TessStyleOpaque) ? TessStyleOpaque : TessStyleTranslucent;
                if (!TessStyleIsComplex(mesh.Flags1 | mesh.Flags2))
                {
                    s3  = s2;
                    f3 |= TessStyleMixColors;
                }
                else
                {
                    f3 |=  TessStyleFactorHalf | TessStyleUseColor2;
                    f3 &= ~TessStyleFactorOne;
                }
                tri.d.t.v3 = emitVertex(meshIdx, cntVer, s1, s3, f3, true);
                MeshTriangles.PushBack(meshIdx, tri);
                i1 = i2;
            }
        }
        i = endStar;
    }
}
}}
}   // namespace f4m_14237cf20
