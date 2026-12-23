// src/f4staging/f4blk_1400d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x1400d1050
namespace f4m_1400d1050 {
// Scrap-heap allocator of the array: heap pointer, entry pointer, capacity.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;
    void* entries;
    uint32_t capacity;

    void Initialize()
    {
        scrapHeap = 0;
        entries = 0;
        capacity = 0;
    }
};

// The array: the scrap allocator followed by the element count.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

void FUN_141b10d00(uint32_t* count);
bool FUN_141b10d50(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Clears the array, then reserves room for capacity elements of 0x118 bytes.
ScrapArray* FUN_1400d1050(ScrapArray* array, uint32_t capacity)
{
    array->Initialize();
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> reserve(array);
    FUN_141b10d50(&array->size, &reserve, capacity, 0x118);
    return array;
}
}   // namespace f4m_1400d1050

// @f4 0x1400d10c0
namespace f4m_1400d10c0 {
class BSScrapArrayAllocator {};
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, uint32_t, uint32_t);
struct Obj {
    uint64_t f0;
    uint64_t f8;
    uint32_t f10;
    uint32_t pad14;
    BSTArrayBase base;
};
Obj* FUN_1400d10c0(Obj* self, uint32_t count)
{
    uint64_t z = 0;
    self->f0 = z;
    self->f8 = z;
    self->f10 = 0;
    FUN_141b10d00(&self->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    FUN_141b10d50(&self->base, &functor, count, 1);
    return self;
}
}   // namespace f4m_1400d10c0

// @f4 0x1400d1180
namespace f4m_1400d1180 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1180(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1180

// @f4 0x1400d11a0
namespace f4m_1400d11a0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, uint32_t, uint32_t);
struct Obj {
    uint64_t f0;
    uint64_t f8;
    BSTArrayBase base;
};
Obj* FUN_1400d11a0(Obj* self, uint32_t count)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    FUN_141b10d50(&self->base, &functor, count, 8);
    return self;
}
}   // namespace f4m_1400d11a0

// @f4 0x1400d1200
namespace f4m_1400d1200 {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndFlags;
    union
    {
        void* heapStorage;
        uint64_t inlineStorage[InlineBytes / sizeof(uint64_t)];
    };
};

template <class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    virtual bool Reserve(uint32_t capacity, uint32_t elementSize);
    Allocator* allocator;
};

struct ArraySize
{
    uint32_t count;
};

ArraySize* FUN_141b10d00(ArraySize* size);
bool FUN_141b10d50(ArraySize* size,
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> >* allocator,
    uint32_t capacity, uint32_t elementSize);

struct SmallPointerArray
{
    BSTSmallArrayHeapAllocator<40> allocator;
    ArraySize size;
};

SmallPointerArray* FUN_1400d1200(SmallPointerArray* array,
    uint32_t capacity, uint32_t count)
{
    array->allocator.capacityAndFlags = 0x80000000u;
    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > reserve;
    const uint32_t requiredCapacity = capacity > count ? capacity : count;
    array->size.count = 0;
    reserve.allocator = &array->allocator;
    if (FUN_141b10d50(&array->size, &reserve, requiredCapacity, sizeof(void*)) && count)
        array->size.count = count;
    return array;
}
}   // namespace f4m_1400d1200

// @f4 0x1400d1290
namespace f4m_1400d1290 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1290(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1290

// @f4 0x1400d12b0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d12b0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d12b0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400d12b0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1320
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d1320 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d1320(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400d1320
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1390
namespace f4m_1400d1390 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1390(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1390

// @f4 0x1400d13b0
namespace f4m_1400d13b0 {
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, uint32_t, uint32_t);
struct Obj {
    uint64_t f0;
    uint64_t f8;
    BSTArrayBase base;
};
Obj* FUN_1400d13b0(Obj* self, uint32_t count)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    FUN_141b10d50(&self->base, &functor, count, 0x10);
    return self;
}
}   // namespace f4m_1400d13b0

// @f4 0x1400d1410
namespace f4m_1400d1410 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1410(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1410

// @f4 0x1400d1430
namespace f4m_1400d1430 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1430(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1430

// @f4 0x1400d1450
namespace f4m_1400d1450 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1450(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1450

// @f4 0x1400d1470
namespace f4m_1400d1470 {
extern unsigned char DAT_142c4a948[];
extern bool DAT_142c496c8;

void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_141b10d50(void*, void*, int, int);
uint32_t FUN_141b10d80(void*, void*, int, int);

struct FACTION_RANK {
    uint64_t a;
    int64_t b;
};

class RankArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    FACTION_RANK* begin() const { return empty() ? 0 : static_cast<FACTION_RANK*>(data); }
    FACTION_RANK* end() const { return empty() ? 0 : static_cast<FACTION_RANK*>(data) + size; }
};

struct Functor {
    void* vtable;
    RankArray* array;
};

RankArray* FUN_1400d1470(RankArray* thisArray, const RankArray* aCopy)
{
    FUN_141b10fd0(thisArray);
    FUN_141b10d00(((uint8_t*)thisArray) + 0x10);

    Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.array = thisArray;
    FUN_141b10d50((uint8_t*)thisArray + 0x10, &functor, aCopy->size, 0x10);

    uint32_t count = aCopy->size;
    FACTION_RANK* last = 0;
    FACTION_RANK* first = 0;
    if (count != 0) {
        first = (FACTION_RANK*)aCopy->data;
        last = count + first;
    }

    for (FACTION_RANK* it = first; it != last; ++it) {
        functor.vtable = DAT_142c4a948;
        functor.array = thisArray;
        uint32_t index = FUN_141b10d80((uint8_t*)thisArray + 0x10, &functor, (thisArray->capacity), 0x10);
        functor.vtable = &DAT_142c496c8;
        if (0xffffffff != index) {
            FACTION_RANK* dest = (FACTION_RANK*)thisArray->data + index;
            if (dest) {
                dest->a = it->a;
                dest->b = it->b;
            }
        }
    }
    return thisArray;
}
}   // namespace f4m_1400d1470

// @f4 0x1400d1560
namespace f4m_1400d1560 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1560(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1560

// @f4 0x1400d1580
namespace f4m_1400d1580 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1580(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1580

// @f4 0x1400d15a0
namespace f4m_1400d15a0 {
void FUN_141b10d00(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x14];
    uint8_t unknown018;
};

Object* FUN_1400d15a0(Object* object)
{
    object->unknown000 = 0x80000000;
    FUN_141b10d00(&object->unknown018);
    return object;
}
}   // namespace f4m_1400d15a0

// @f4 0x1400d15d0
namespace f4m_1400d15d0 {
extern "C" void FUN_141b10d00(void* p);

struct S { uint32_t f0; char pad[0x14]; };

S* FUN_1400d15d0(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d15d0

// @f4 0x1400d1600
namespace f4m_1400d1600 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d1600(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d1600

// @f4 0x1400d1620
namespace f4m_1400d1620 {
extern "C" void FUN_141b10d00(void* p);

struct S { uint32_t f0; char pad[0x14]; };

S* FUN_1400d1620(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1620

// @f4 0x1400d1650
namespace f4m_1400d1650 {
extern "C" void FUN_141b10d00(void* p);

struct S { uint32_t f0; char pad[0x14]; };

S* FUN_1400d1650(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1650

// @f4 0x1400d1680
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d1680 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d1680(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400d1680
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d16f0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d16f0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d16f0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 280);
    return storage;
}
}   // namespace f4m_1400d16f0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1760
namespace f4m_1400d1760 {
void FUN_1400da600(void*, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_1400d1760(void* apArg1, int apArg2, int apArg3)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    FUN_1400da600(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_1400d1760

// @f4 0x1400d17b0
namespace f4m_1400d17b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d17b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d17b0

// @f4 0x1400d17d0
namespace f4m_1400d17d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d17d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d17d0

// @f4 0x1400d17f0
namespace f4m_1400d17f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1400d17f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1400d17f0

// @f4 0x1400d1810
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400d1810 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400d1810(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 1);
    return storage;
}
}   // namespace f4m_1400d1810
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1ae0
namespace f4m_1400d1ae0 {
void FUN_1400d1c00(void* apThis);

void* FUN_1400d1ae0(void* apThis)
{
	FUN_1400d1c00(apThis);
	return apThis;
}
}   // namespace f4m_1400d1ae0

// @f4 0x1400d1b20
namespace f4m_1400d1b20 {
extern "C" void FUN_1400d1c00(void* p);

struct S { char pad[8]; };

S* FUN_1400d1b20(S* self)
{
    FUN_1400d1c00((char*)self + 8);
    return self;
}
}   // namespace f4m_1400d1b20

// @f4 0x1400d1b60
namespace f4m_1400d1b60 {
void FUN_1400d1c00(void*);

void* FUN_1400d1b60(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1400d1c00(ptr);
    return apArg1;
}
}   // namespace f4m_1400d1b60

// @f4 0x1400d1bc0
namespace f4m_1400d1bc0 {
void FUN_1400d1c00(void* apThis);

void* FUN_1400d1bc0(void* apThis)
{
	FUN_1400d1c00(apThis);
	return apThis;
}
}   // namespace f4m_1400d1bc0

// @f4 0x1400d1c00
namespace f4m_1400d1c00 {
extern char DAT_1436d2f14;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_1400d1c00(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d2f14;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1400d1c00

// @f4 0x1400d1d30
namespace f4m_1400d1d30 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_1400d1d30(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1400d1d30

// @f4 0x1400d1d90
namespace f4m_1400d1d90 {
extern "C" void FUN_141b41d70(void* destination, const void* source);

// src: reasoned name; initializes three fields and retains the shared reference.
void* InitializeWithSharedReference(void** destination, void* context,
                                    const void* source, long* const* reference)
{
    FUN_141b41d70(destination, source);
    destination[1] = *reference;
    long* count = *reference;
    if (count)
        _InterlockedIncrement(count);
    destination[2] = context;
    return destination;
}
}   // namespace f4m_1400d1d90

// @f4 0x1400d1e70
namespace f4m_1400d1e70 {
void FUN_1400d1200(void* apThis);

void* FUN_1400d1e70(void* apThis)
{
	FUN_1400d1200(apThis);
	return apThis;
}
}   // namespace f4m_1400d1e70

// @f4 0x1400d1e90
namespace f4m_1400d1e90 {
void FUN_141b10d00(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* FUN_1400d1e90(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1e90

// @f4 0x1400d1ec0
namespace f4m_1400d1ec0 {
void FUN_141b10d00(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* FUN_1400d1ec0(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1ec0

// @f4 0x1400d1ef0
namespace f4m_1400d1ef0 {
void FUN_141b10d00(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* FUN_1400d1ef0(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1ef0

// @f4 0x1400d1f20
namespace f4m_1400d1f20 {
void FUN_141b10d00(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* FUN_1400d1f20(S* self)
{
    self->f0 = 0x80000000;
    FUN_141b10d00((char*)self + 0x18);
    return self;
}
}   // namespace f4m_1400d1f20
