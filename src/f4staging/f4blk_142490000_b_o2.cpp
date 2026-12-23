// src/f4staging/f4blk_142490000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x14249b010
namespace f4m_14249b010 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14249b010(bool enable);
};

void NiCamera::FUN_14249b010(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b010

// @f4 0x14249b040
namespace f4m_14249b040 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14249b040(bool enable);
};

void NiCamera::FUN_14249b040(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b040

// @f4 0x14249b070
namespace f4m_14249b070 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14249b070(bool enable);
};

void NiCamera::FUN_14249b070(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b070

// @f4 0x14249b0a0
namespace f4m_14249b0a0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14249b0a0(bool enable);
};

void NiCamera::FUN_14249b0a0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b0a0

// @f4 0x14249b0d0
namespace f4m_14249b0d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b11960(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14249b0d0(bool enable);
};

void NiCamera::FUN_14249b0d0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b11960(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b0d0

// @f4 0x14249b100
namespace f4m_14249b100 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b11960(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14249b100(bool enable);
};

void NiCamera::FUN_14249b100(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b11960(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14249b100

// @f4 0x14249b130
namespace f4m_14249b130 {
// One 0x90-byte element of the array.  src: reasoned name
struct Element {
    char bytes[0x90];
};

// The array whose elements are destroyed here.  src: reasoned name
struct ElementArray {
    void* allocator;     // +0x00
    Element* base;       // +0x08
    uint32_t capacity;   // +0x10
    char pad14[0x04];
    uint32_t count;      // +0x18
};

void FUN_142499aa0(Element* element);
void FUN_141b114b0(ElementArray* array);

// Destroys every element and optionally releases the storage.  src: reasoned name
void FUN_14249b130(ElementArray* self, bool release)
{
    Element* element = self->base;
    if (element != NULL) {
        uint32_t count = self->count;
        for (uint32_t i = 0; i < count; ++i) {
            FUN_142499aa0(element);
            ++element;
        }

        if (release)
            FUN_141b114b0(self);

        self->count = 0;
    }
}
}   // namespace f4m_14249b130

// @f4 0x14249b2d0
namespace f4m_14249b2d0 {
class PinnedArrayAllocator;
void FUN_141b11960(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_14249b2d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_14249b2d0()
{
    FUN_141b11960(allocator);
}
}   // namespace f4m_14249b2d0

// @f4 0x14249b2e0
namespace f4m_14249b2e0 {
// Does nothing (an empty override or callback).
void FUN_14249b2e0()
{
}
}   // namespace f4m_14249b2e0

// @f4 0x14249b2f0
namespace f4m_14249b2f0 {
// Does nothing (an empty override or callback).
void FUN_14249b2f0()
{
}
}   // namespace f4m_14249b2f0

// @f4 0x14249b300
namespace f4m_14249b300 {
// Does nothing (an empty override or callback).
void FUN_14249b300()
{
}
}   // namespace f4m_14249b300

// @f4 0x14249b310
namespace f4m_14249b310 {
// Does nothing (an empty override or callback).
void FUN_14249b310()
{
}
}   // namespace f4m_14249b310

// @f4 0x14249b320
namespace f4m_14249b320 {
// Does nothing (an empty override or callback).
void FUN_14249b320()
{
}
}   // namespace f4m_14249b320

// @f4 0x14249b330
namespace f4m_14249b330 {
// Does nothing (an empty override or callback).
void FUN_14249b330()
{
}
}   // namespace f4m_14249b330

// @f4 0x14249b340
namespace f4m_14249b340 {
// Does nothing (an empty override or callback).
void FUN_14249b340()
{
}
}   // namespace f4m_14249b340

// @f4 0x14249b350
namespace f4m_14249b350 {
void FUN_142499aa0(void* element);

struct Element144_14249b350
{
    uint8_t unk00[0x90];
};

struct ElementOwner_14249b350
{
    void* unk00;
    Element144_14249b350* elements;
};

void FUN_14249b350(ElementOwner_14249b350* owner, uint32_t index, uint32_t count)
{
    Element144_14249b350* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_142499aa0(element);
        ++element;
    }
}
}   // namespace f4m_14249b350

// @f4 0x14249b390
namespace f4m_14249b390 {
// A 2D point of floats.
struct Point2 {
    Point2(const Point2& other) : x(other.x), y(other.y) {}
    float x;
    float y;
};

void FUN_1424c6ea0(Point2 a, Point2 b, Point2 c, Point2 d);

// Forwards four points to FUN_1424c6ea0 by value.
void FUN_14249b390(const Point2& a, const Point2& b, const Point2& c, const Point2& d) {
    FUN_1424c6ea0(a, b, c, d);
}
}   // namespace f4m_14249b390

// @f4 0x14249b4c0
namespace f4m_14249b4c0 {
// src: PC_PDB_2019 0x14249b4c0

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

class BSIntrusiveRefCounted
{
public:
    volatile long RefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class P>
class BSTSmartPointer
{
public:
    T* ptr;

    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->RefCount) == 0)
        {
            delete p;
        }
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return ((T*)data)[i]; }
    const T& operator[](unsigned int i) const { return ((const T*)data)[i]; }
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    bool GetMatchingTri(
        unsigned short ausTri,
        int aiEdge,
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspOtherMesh,
        unsigned short& ausOtherTri) throw();

    BSTArray<unsigned char, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

__declspec(noalias) bool TraversalFlagsAreCompatible(unsigned char aucFlags1, unsigned char aucFlags2) throw();

namespace
{
    bool GatherOpenOrWaterEdges(
        BSNavmesh* apNavmesh,
        unsigned short ausTri,
        int aiEdge,
        BSNavmeshTriangle const& arTriangle,
        unsigned char aucActorTraversalFlags)
    {
        bool bResult = (arTriangle.Triangles[aiEdge] == 0xffff);
        if (!bResult)
        {
            bResult = true;
            BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
            unsigned short usotherTri;
            if (apNavmesh->GetMatchingTri(ausTri, aiEdge, spotherMesh, usotherTri))
            {
                const BSNavmeshTriangle* pOtherTri = &spotherMesh.ptr->Triangles[usotherTri];
                if (pOtherTri)
                {
                    unsigned char ucOtherFlags = pOtherTri->ucTraversalFlags;
                    if (TraversalFlagsAreCompatible(aucActorTraversalFlags, ucOtherFlags) &&
                        ((arTriangle.ucTraversalFlags ^ ucOtherFlags) & 4) == 0)
                    {
                        bResult = false;
                    }
                    else
                    {
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }
}
}   // namespace f4m_14249b4c0

// @f4 0x14249b5c0
namespace f4m_14249b5c0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14249b5c0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14249b5c0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14249b5c0

// @f4 0x14249b630
namespace f4m_14249b630 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_14249b630(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_14249b630

// @f4 0x14249b720
namespace f4m_14249b720 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_14249b720 { uint32_t key; void* value; ScatterEntry_14249b720* next; };

struct ScatterTable_14249b720 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14249b720* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_14249b720* entries;

    __forceinline ScatterEntry_14249b720* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        ScatterEntry_14249b720* result = 0;
        if (entries) {
            ScatterEntry_14249b720* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14249b720 {
    uint8_t pad0[0x8];
    ScatterTable_14249b720 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14249b720(Owner_14249b720* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_14249b720* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14249b720

// @f4 0x14249b8e0
namespace f4m_14249b8e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14249b8e0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14249b8e0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 40);
}
}   // namespace f4m_14249b8e0

// @f4 0x14249b920
namespace f4m_14249b920 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14249b920 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14249b920(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14249b920::FUN_14249b920(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14249b920

// @f4 0x14249b960
namespace f4m_14249b960 {
extern const void* const DAT_14302e0d8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor40ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_14302e0d8, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x40);
}
}   // namespace f4m_14249b960

// @f4 0x14249b9a0
namespace f4m_14249b9a0 {
extern const void* const DAT_14302e0d8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveAlignedScrapArrayFor20ByteEntries(uint8_t* fields, uint32_t count) {
    const void* callback[] = {DAT_14302e0d8, fields};
    return FUN_141b10d50(reinterpret_cast<BSTArrayBase*>(fields + 0x18), callback, count, 0x20);
}
}   // namespace f4m_14249b9a0

// @f4 0x14249b9e0
namespace f4m_14249b9e0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14249b9e0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14249b9e0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 144);
}
}   // namespace f4m_14249b9e0

// @f4 0x14249ba20
namespace f4m_14249ba20 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14249ba20 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14249ba20(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14249ba20::FUN_14249ba20(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14249ba20

// @f4 0x14249ba60
namespace f4m_14249ba60 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14249ba60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14249ba60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 72);
}
}   // namespace f4m_14249ba60

// @f4 0x14249baa0
namespace f4m_14249baa0 {
extern const void* const DAT_142c49db8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries_14249baa0(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {DAT_142c49db8, fields};
    if (FUN_141b10d50(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace f4m_14249baa0

// @f4 0x14249bb00
namespace f4m_14249bb00 {
extern "C" void* DAT_142c49db8;
extern "C" void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void FUN_14249b1f0(void* self, uint32_t index, uint32_t count);

struct BSTArray_14249bb00 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    void* allocator;
};

extern "C" bool FUN_14249bb00(BSTArray_14249bb00* self, uint32_t count, uint32_t required)
{
    uint32_t cap = (count > required) ? count : required;
    self->pad18 = 0;
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = self;
    bool ok = reinterpret_cast<bool(*)(void*, void*, uint32_t, uint32_t)>(FUN_141b10d50)(&self->pad18, &functor, cap, 0x90);
    if (ok && required != 0) {
        FUN_14249b1f0(self, 0, required);
        self->pad18 = required;
    }
    return ok;
}
}   // namespace f4m_14249bb00

// @f4 0x14249bb90
namespace f4m_14249bb90 {
class ScrapArray_14249bb90 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Makes room for one 0x28-byte element at the index without constructing it.
bool FUN_14249bb90(ScrapArray_14249bb90* array, uint32_t index)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return FUN_141b10e10(&array->base, functor, data, capacity, index, 0x28);
}
}   // namespace f4m_14249bb90

// @f4 0x14249bbf0
namespace f4m_14249bbf0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize18_14249bbf0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x18);
}
}   // namespace f4m_14249bbf0

// @f4 0x14249bc20
namespace f4m_14249bc20 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void FUN_14249bc20(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rdx_dest = *(void**)((uint8_t*)param_rcx + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)param_rcx + 0x18);

    FUN_141b10d10(param_rcx_adj, param_rdx_dest, param_rdx, param_r8, param_r9, 0x20);
}
}   // namespace f4m_14249bc20

// @f4 0x14249bd10
namespace f4m_14249bd10 {
bool FUN_141b11850(void* a1, unsigned char a2, uint32_t a3, uint32_t a4,
                   uint32_t a5, uint32_t a6, uint32_t a7);

bool FUN_14249bd10(void* a1, uint32_t a2, uint32_t a3, uint32_t a4,
                   uint32_t a5, uint32_t a6)
{
    return FUN_141b11850(a1, 0x10, a2, a3, a4, a5, a6);
}
}   // namespace f4m_14249bd10

// @f4 0x14249bd40
namespace f4m_14249bd40 {
struct Object {
    uint8_t unknown000[8];
    void* target;
};

void FUN_141b11850(void* object, uint8_t flag, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth);

void FUN_14249bd40(Object* object, uint32_t first, uint32_t second, uint32_t third, uint32_t fourth, uint32_t fifth)
{
    FUN_141b11850(object->target, 0x10, first, second, third, fourth, fifth);
}
}   // namespace f4m_14249bd40

// @f4 0x14249bd70
namespace f4m_14249bd70 {
void FUN_14249bd70(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x18);
        base->size -= count;
    }
}
}   // namespace f4m_14249bd70

// @f4 0x14249bde0
namespace f4m_14249bde0 {
void FUN_14249bde0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x20);
        base->size -= count;
    }
}
}   // namespace f4m_14249bde0

// @f4 0x14249be50
namespace f4m_14249be50 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_14249be50(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14249be50(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_14249be50

// @f4 0x14249be90
namespace f4m_14249be90 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_14249be90(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14249be90(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14249be90

// @f4 0x14249bf10
namespace f4m_14249bf10 {
class BSTAlignedScrapArrayAllocatorBase {
public:
    bool Allocate(uint8_t alignment, uint32_t count, uint32_t itemSize);
    bool Reallocate(uint8_t alignment, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    void* heap;
    void* data;
    uint32_t capacity;
};

struct AlignedScrapArray16 : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase {
    void Clear() {
        if (this->data != 0) {
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 0x14249bf10
extern "C" bool FUN_14249bf10(AlignedScrapArray16* self, unsigned int aiNewSize) {
    bool result = true;
    if (aiNewSize == 0) {
        self->Clear();
    } else if (aiNewSize == self->size) {
        result = true;
    } else {
        if (aiNewSize > self->capacity) {
            if (self->capacity == 0) {
                result = self->Allocate(16, aiNewSize, 0x40);
            } else {
                result = self->Reallocate(16, aiNewSize, self->size, 0, 0, 0x40);
            }
        }
    }
    if (result) {
        self->size = aiNewSize;
    }
    return result;
}
}   // namespace f4m_14249bf10

// @f4 0x14249bfb0
namespace f4m_14249bfb0 {
class ScrapHeap;

class BSTAlignedScrapArrayAllocatorBase
{
public:
    bool Allocate(unsigned char alignment, unsigned int count, unsigned int elementSize);
    bool Reallocate(unsigned char alignment, unsigned int count, unsigned int frontCount,
                    unsigned int shiftCount, unsigned int backCount, unsigned int elementSize);

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

class TangentDataArray : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase
{
public:
    bool FUN_14249bfb0(unsigned int aiNewSize);

private:
    void Clear()
    {
        size = 0;
    }
};

// src: PC_PDB_2019 0x14249bfb0
bool TangentDataArray::FUN_14249bfb0(unsigned int aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            Clear();
    }
    else
    {
        const unsigned int oldSize = size;
        if (aiNewSize == oldSize)
        {
            success = true;
            goto commitSize;
        }

        const unsigned int oldCapacity = capacity;
        if (aiNewSize > oldCapacity)
        {
            if (oldCapacity == 0)
                success = Allocate(16, aiNewSize, oldCapacity + 32);
            else
                success = Reallocate(16, aiNewSize, oldSize, 0, 0, 32);
        }
    }
    if (success)
    {
    commitSize:
        size = aiNewSize;
    }
    return success;
}
}   // namespace f4m_14249bfb0
