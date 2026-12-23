// src/f4staging/f4blk_140270000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x14027d060
namespace f4m_14027d060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14027d060(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14027d060

// @f4 0x14027d0b0
namespace f4m_14027d0b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14027d0b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14027d0b0

// @f4 0x14027d130
namespace f4m_14027d130 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14027d130(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14027d130

// @f4 0x14027d150
namespace f4m_14027d150 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14027d150(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14027d150

// @f4 0x14027d3d0
namespace f4m_14027d3d0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_14027d1e0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_14027d3d0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_14027d1e0(range, items, low, high);
        if (split != 0) {
            FUN_14027d3d0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_14027d3d0

// @f4 0x14027d460
namespace f4m_14027d460 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void FUN_141b10740(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t FUN_14027d460(Object* object, uint32_t value)
{
    Handle handle;
    FUN_141b10740(&handle, object, 12, value);
    return handle.value;
}
}   // namespace f4m_14027d460

// @f4 0x14027d490
namespace f4m_14027d490 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// class key unknown (no RTTI)
class NiPoint3;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10740(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<NiPoint3, 12>(NiPoint3& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    FUN_141b10740(result, &data, 12, seed);
    return result;
}
}   // namespace f4m_14027d490

// @f4 0x14027d4f0
namespace f4m_14027d4f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other)
        : x(other.x), y(other.y), z(other.z) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x14027d4f0
void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace f4m_14027d4f0

// @f4 0x14027d6d0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14027d6d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_14027d6d0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 12);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_14027d6d0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14027d790
namespace f4m_14027d790 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_14027d1e0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_14027d3d0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_14027d790(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_14027d1e0(list, key, 0, last);
            if (found != 0) {
                FUN_14027d3d0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_14027d3d0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_14027d790

// @f4 0x14027d9c0
namespace f4m_14027d9c0 {
struct A {
    uint8_t pad0[0x20];
    uint64_t x;
};

void FUN_141b10740(void* dst, uint64_t src, uint32_t size, uint32_t flag);
uint8_t FUN_14027d810(A* a, uint64_t x, uint32_t c, uint64_t d, uint64_t e, uint64_t f);
void FUN_14027f690(A* a);

void FUN_14027d9c0(A* self, uint64_t b, uint64_t c, uint64_t d)
{
    uint32_t v;
    FUN_141b10740(&v, b, 0xc, 0);
    uint32_t n = v;
    while (!FUN_14027d810(self, self->x, n, b, c, d))
    {
        FUN_14027f690(self);
    }
}
}   // namespace f4m_14027d9c0

// @f4 0x14027da50
namespace f4m_14027da50 {
struct Allocator {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void* allocate(int&);
 unsigned char* FUN_14027da50(int& count);
};
// Returns byte storage and the actual allocated capacity.
unsigned char* Allocator::FUN_14027da50(int& count) {
 int bytes=count; void* data=allocate(bytes); count=bytes; return static_cast<unsigned char*>(data);
}
}   // namespace f4m_14027da50

// @f4 0x14027da80
namespace f4m_14027da80 {
typedef __m128 Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* FUN_14027da80(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::FUN_14027da80(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace f4m_14027da80

// @f4 0x14027dc30
namespace f4m_14027dc30 {
struct hkMxVectorf4 { __m128 m_vec[4]; };
namespace hkMxVectorUtil
{
// src: PC_PDB_2019 0x14027dc30
void FUN_14027dc30(const hkMxVectorf4& mat, const hkMxVectorf4& vIn, hkMxVectorf4& vOut)
{
    __m128 m0 = mat.m_vec[0];
    __m128 m1 = mat.m_vec[1];
    __m128 m2 = mat.m_vec[2];
    __m128 v0 = vIn.m_vec[0];
    __m128 v1 = vIn.m_vec[1];
    __m128 v2 = vIn.m_vec[2];
    __m128 v3 = vIn.m_vec[3];
    {
        __m128 x = _mm_shuffle_ps(v0, v0, 0x00);
        __m128 y = _mm_shuffle_ps(v0, v0, 0x55);
        __m128 z = _mm_shuffle_ps(v0, v0, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[0] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v1, v1, 0x00);
        __m128 y = _mm_shuffle_ps(v1, v1, 0x55);
        __m128 z = _mm_shuffle_ps(v1, v1, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[1] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v2, v2, 0x00);
        __m128 y = _mm_shuffle_ps(v2, v2, 0x55);
        __m128 z = _mm_shuffle_ps(v2, v2, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[2] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v3, v3, 0x00);
        __m128 y = _mm_shuffle_ps(v3, v3, 0x55);
        __m128 z = _mm_shuffle_ps(v3, v3, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[3] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
}
}
}   // namespace f4m_14027dc30

// @f4 0x14027dd80
namespace f4m_14027dd80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14027dd80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14027dd80

// @f4 0x14027dda0
namespace f4m_14027dda0 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern "C" bool FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);

struct BSTArrayAllocatorFunctorVtbl_14027dda0 {
    void* entry0;
};

extern "C" BSTArrayAllocatorFunctorVtbl_14027dda0 DAT_142c4a948;

struct BSTArray_14027dda0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" BSTArray_14027dda0* FUN_14027dda0(BSTArray_14027dda0* self, uint32_t capacity, uint32_t newSize)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->size);

    void* vtable = &DAT_142c4a948;

    uint32_t count = (capacity > newSize) ? capacity : newSize;
    self->size = 0;

    struct {
        void* vtable;
        BSTArray_14027dda0* allocator;
    } functor;
    functor.vtable = vtable;
    functor.allocator = self;

    bool ok = FUN_141b10d50(&self->size, &functor, count, 0xc);

    if (ok && newSize != 0) {
        self->size = newSize;
    }
    return self;
}
}   // namespace f4m_14027dda0
