// src/f4staging/f4blk_140260000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x14026e220
namespace f4m_14026e220 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14026e220(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026e220

// @f4 0x14026e2a0
namespace f4m_14026e2a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14026e2a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026e2a0

// @f4 0x14026e330
namespace f4m_14026e330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14026e330(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14026e330

// @f4 0x14026e380
namespace f4m_14026e380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14026e380(ManagedObject* const& object)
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
}   // namespace f4m_14026e380

// @f4 0x14026e400
namespace f4m_14026e400 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14026e400(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14026e400

// @f4 0x14026e420
namespace f4m_14026e420 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14026e420(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14026e420

// @f4 0x14026e490
namespace f4m_14026e490 {
// src: PC_PDB_2019 0x14026e490
// BSTArray<NVFlex::Simulation::Explosion,BSTArrayHeapAllocator>::ConstructItems<NVFlex::Simulation::Explosion const&>
// (Shared/NVFlex/Simulation.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

namespace NVFlex {
namespace Simulation {
struct Explosion {
    float age;
    float lifetime;
    NiPoint3 position;
    float radius;
    float strengthMin;
    float strengthMax;
    float bias;
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::Simulation::Explosion, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::Simulation::Explosion&>(unsigned int, unsigned int, const NVFlex::Simulation::Explosion&);
}   // namespace f4m_14026e490

// @f4 0x14026e6d0
namespace f4m_14026e6d0 {
// FUN_14026e6d0: placement-copy loop of the NVFlex::Simulation::Instance array (heap allocator)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct NiAVObject {
    void* vtbl;
    unsigned int uiRefCount;
};

struct NiAVObjectPtr {
    NiAVObject* m_pObject;
    NiAVObjectPtr(const NiAVObjectPtr& o) : m_pObject(o.m_pObject)
    {
        NiAVObject* p = o.m_pObject;
        if (p)
            _InterlockedIncrement((long*)&p->uiRefCount);
        m_pObject = p;
    }
};

namespace NVFlex {
struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct DebrisTemplate;
namespace Simulation {
struct Instance {
    Quaternion rotation;
    NiPoint3 translation;
    int group;
    int particleOffset;
    int sleepCounter;
    float lifetime;
    NiAVObjectPtr node;
    DebrisTemplate* debris;
};
}
}

class InstanceArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14026e6d0(unsigned int aiStartIndex, unsigned int aiCount, const NVFlex::Simulation::Instance& aP0);
};

void InstanceArray::FUN_14026e6d0(unsigned int aiStartIndex, unsigned int aiCount, const NVFlex::Simulation::Instance& aP0)
{
    NVFlex::Simulation::Instance* p = static_cast<NVFlex::Simulation::Instance*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) NVFlex::Simulation::Instance(aP0);
        ++p;
    }
}
}   // namespace f4m_14026e6d0

// @f4 0x14026e770
namespace f4m_14026e770 {
struct ValueArray
{
    uint32_t* elements;
};

void FUN_14026e770(ValueArray* object, uint32_t index, uint32_t count, const uint32_t& value)
{
    uint32_t* entry = object->elements + index;
    if (count == 0)
        return;
    uint64_t remaining = count;
    do
    {
        if (entry != NULL)
            *entry = value;
        ++entry;
    } while (--remaining != 0);
}
}   // namespace f4m_14026e770

// @f4 0x14026e7a0
namespace f4m_14026e7a0 {
// A 32-byte block whose first 16 bytes form an aligned 128-bit field.
struct Unk32 {
    __m128i unk00;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
};

// Copies the first 16-byte aligned block from src to dst.
void FUN_14026e7a0(Unk32* dst, const Unk32* src) {
    dst->unk00 = src->unk00;
}
}   // namespace f4m_14026e7a0

// @f4 0x14026e7b0
namespace f4m_14026e7b0 {
// src: reasoned - stores the first component of a packed double vector.
void StoreFirstDouble(const __m128d* value, double* output)
{
    __m128d components = *value;
    _mm_store_sd(output, components);
}
}   // namespace f4m_14026e7b0

// @f4 0x14026e7c0
namespace f4m_14026e7c0 {
// Copies the 16-byte-aligned 128-bit value pointed to by the first argument onto the second.
void FUN_14026e7c0(const __m128i* src, __m128i* dst)
{
    *dst = *src;
}
}   // namespace f4m_14026e7c0

// @f4 0x14026e7d0
namespace f4m_14026e7d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14026e7d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14026e7d0

// @f4 0x14026e7f0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026e7f0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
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
ArrayStorage<NVFlex::PinnedArrayAllocator>* FUN_14026e7f0(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 4);
    return storage;
}
}   // namespace f4m_14026e7f0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026e860
namespace f4m_14026e860 {
void FUN_141b10d00(void*);

void* FUN_14026e860(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026e860

// @f4 0x14026e890
namespace f4m_14026e890 {
void FUN_141b10d00(void*);

void* FUN_14026e890(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026e890

// @f4 0x14026e8c0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026e8c0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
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
ArrayStorage<NVFlex::PinnedArrayAllocator>* FUN_14026e8c0(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14026e8c0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026e930
namespace f4m_14026e930 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14026e930(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14026e930

// @f4 0x14026e950
namespace f4m_14026e950 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14026e950(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14026e950

// @f4 0x14026e970
namespace f4m_14026e970 {
void FUN_141b10d00(void*);

void* FUN_14026e970(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026e970

// @f4 0x14026e9a0
namespace f4m_14026e9a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14026e9a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14026e9a0

// @f4 0x14026e9c0
namespace f4m_14026e9c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14026e9c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14026e9c0

// @f4 0x14026e9e0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026e9e0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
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
ArrayStorage<NVFlex::PinnedArrayAllocator>* FUN_14026e9e0(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14026e9e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026ea50
namespace f4m_14026ea50 {
void FUN_141b10d00(void*);

void* FUN_14026ea50(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026ea50

// @f4 0x14026ea80
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026ea80 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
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
ArrayStorage<NVFlex::PinnedArrayAllocator>* FUN_14026ea80(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 12);
    return storage;
}
}   // namespace f4m_14026ea80
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026eaf0
namespace f4m_14026eaf0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14026eaf0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14026eaf0

// @f4 0x14026eb10
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026eb10 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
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
ArrayStorage<NVFlex::PinnedArrayAllocator>* FUN_14026eb10(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 12);
    return storage;
}
}   // namespace f4m_14026eb10
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026eb80
namespace f4m_14026eb80 {
void FUN_141b10d00(void*);

void* FUN_14026eb80(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_14026eb80

// @f4 0x14026ebb0
namespace f4m_14026ebb0 {
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

// A heap-allocated BSTArray: the allocator block, then the element count.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray* FUN_14026ebb0();
};

// Constructs the allocator, then the element count.
HeapArray* HeapArray::FUN_14026ebb0()
{
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_14026ebb0

// @f4 0x14026ebd0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14026ebd0 {
#ifndef F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
#define F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED
namespace NVFlex {
class PinnedArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};
}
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
ArrayStorage<NVFlex::PinnedArrayAllocator>* FUN_14026ebd0(ArrayStorage<NVFlex::PinnedArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<NVFlex::PinnedArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_14026ebd0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_NVFLEX_PINNED_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14026ef60
namespace f4m_14026ef60 {
void FUN_141b10d00(BSTArrayBase*);
bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern uint32_t DAT_1436de4d0;
extern uint32_t DAT_1436de4d4;
extern uint32_t DAT_1436de4d8;

namespace NVFlex {

class PinnedArrayAllocator : public BSTArrayHeapAllocator {
public:
    PinnedArrayAllocator()
    {
        data = 0;
        capacity = 0;
    }
};

struct HeapArray_14026ef60 {
    HeapArray_14026ef60()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <uint32_t ItemSize, uint32_t Reserve>
struct PinnedArray_14026ef60 {
    PinnedArray_14026ef60()
    {
        FUN_141b10d00(&base);
        BSTArrayAllocatorFunctor<PinnedArrayAllocator> functor(&allocator);
        FUN_141b10d50(&base, functor, Reserve, ItemSize);
    }

    PinnedArrayAllocator allocator;
    BSTArrayBase base;
};

struct MapTable_14026ef60 {
    MapTable_14026ef60() : entries(0) {}

    void* entries;
};

struct HashMap_14026ef60 {
    HashMap_14026ef60(uint32_t* end) : capacity(0), freeCount(0), good(0) { sentinel = end; }

    char pad00[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    uint32_t* sentinel;
    uint64_t pad20;
    MapTable_14026ef60 table;
};

class CollisionGeometryCache {
public:
    CollisionGeometryCache();

    HeapArray_14026ef60 objectInfoArray;
    HashMap_14026ef60 objectMap;
    HashMap_14026ef60 meshMap;
    HashMap_14026ef60 meshUsage;
    PinnedArray_14026ef60<12, 0> triangleIndices;
    PinnedArray_14026ef60<12, 0> triangleVertices;
    PinnedArray_14026ef60<16, 0x8000> shapeGeometries;
    PinnedArray_14026ef60<4, 0x1000> shapeFlags;
    PinnedArray_14026ef60<4, 0x1000> shapeOffsets;
    PinnedArray_14026ef60<16, 0x1000> shapeAabbMins;
    PinnedArray_14026ef60<16, 0x1000> shapeAabbMaxs;
    PinnedArray_14026ef60<16, 0x1000> shapePositions;
    PinnedArray_14026ef60<16, 0x1000> shapeRotations;
    PinnedArray_14026ef60<16, 0x1000> shapePrevPositions;
    PinnedArray_14026ef60<16, 0x1000> shapePrevRotations;
    int updateCounter;
};

// src: PC_PDB_2019 0x14026ef60
CollisionGeometryCache::CollisionGeometryCache()
    : objectMap(&DAT_1436de4d0), meshMap(&DAT_1436de4d4), meshUsage(&DAT_1436de4d8), updateCounter(0)
{
}

}
}   // namespace f4m_14026ef60
