// src/f4staging/f4blk_140370000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x14037c020
namespace f4m_14037c020 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14037c020 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14037c020* FUN_14037c020();
};

extern void FUN_141b10d00(void*);

Cls14037c020* Cls14037c020::FUN_14037c020()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14037c020

// @f4 0x14037c050
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14037c050 {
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
ArrayStorage<BSScrapArrayAllocator>* FUN_14037c050(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14037c050
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14037c0c0
namespace f4m_14037c0c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14037c0c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14037c0c0* FUN_14037c0c0();
};

extern void FUN_141b10d00(void*);

Cls14037c0c0* Cls14037c0c0::FUN_14037c0c0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14037c0c0

// @f4 0x14037c220
namespace f4m_14037c220 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	float f18;
};

void FUN_1402f7bf0(void*, unsigned __int64);

Object* FUN_14037c220(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2, float afArg3)
{
	apThis->u0 = apArg1->u0;
	FUN_1402f7bf0(&apThis->k8, auiArg2);
	apThis->f18 = afArg3;
	return apThis;
}
}   // namespace f4m_14037c220

// @f4 0x14037c2b0
namespace f4m_14037c2b0 {
struct LoadedReferenceMap;  // LoadedReferenceMap
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>
struct LoadedReferenceMapPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14037c2b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void LoadedReferenceMapPtrArrayScrap::FUN_14037c2b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14037c2b0

// @f4 0x14037c2f0
namespace f4m_14037c2f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14037c2f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14037c2f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14037c2f0

// @f4 0x14037c320
namespace f4m_14037c320 {
class RefCounted_14037c320
{
public:
    virtual void Destroy(uint32_t flags);
    uint32_t refCount;              // 0x08
};

struct Entry_14037c320
{
    char pad00[0x10];
    RefCounted_14037c320* object;   // 0x10
    char pad18[8];
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct Owner_14037c320
{
    void* unknown00;                // 0x00
    Entry_14037c320* data;          // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

void FUN_141b114b0(Owner_14037c320* owner) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

void FUN_14037c320(Owner_14037c320* owner)
{
    Entry_14037c320* entry = owner->data;
    if (entry)
    {
        uint32_t count = owner->base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefCounted_14037c320* object = entry[i].object;
            if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
                object->Destroy(1);
        }
        FUN_141b114b0(owner);
        owner->base.size = 0;
    }
    FUN_141b10fc0(&owner->base);
}
}   // namespace f4m_14037c320

// @f4 0x14037c3f0
namespace f4m_14037c3f0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_14037ce50(void* key, void* val);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_14037c3f0(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                FUN_14037ce50(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_14037c3f0

// @f4 0x14037c800
namespace f4m_14037c800 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry {
    uint32_t key;
    uint32_t value;
    UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* FUN_14037c800(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry* UintBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Entry::FUN_14037c800(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14037c800

// @f4 0x14037c850
namespace f4m_14037c850 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14037a020(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14037c850(void* object, uint32_t flags)
{
    FUN_14037a020(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14037c850

// @f4 0x14037c8b0
namespace f4m_14037c8b0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_14037c8b0 {
    void** vtable;
    volatile long refCount;
};

struct Cls_14037c8b0 {
    uint8_t unk00[0x10];
    RefCounted_14037c8b0* ref;
};

extern "C" Cls_14037c8b0* FUN_14037c8b0(Cls_14037c8b0* self, uint32_t flags)
{
    RefCounted_14037c8b0* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(RefCounted_14037c8b0*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14037c8b0

// @f4 0x14037c920
namespace f4m_14037c920 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_14037c920(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_14037c920

// @f4 0x14037c980
namespace f4m_14037c980 {
struct LoadedReferenceMap;  // LoadedReferenceMap
class ScrapHeap;

// BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>
struct LoadedReferenceMapPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedReferenceMapPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(LoadedReferenceMap*));
}
}   // namespace f4m_14037c980

// @f4 0x14037c9c0
namespace f4m_14037c9c0 {
struct FindObjectIterator_ObjectData;  // FindObjectIterator::ObjectData
class ScrapHeap;

// BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>
struct FindObjectIterator_ObjectDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FindObjectIterator_ObjectDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(FindObjectIterator::ObjectData) */);
}
}   // namespace f4m_14037c9c0

// @f4 0x14037ca00
namespace f4m_14037ca00 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_14037ca00(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_14037ca00

// @f4 0x14037ca90
namespace f4m_14037ca90 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14037ca90(bool enable);
};

void NiCamera::FUN_14037ca90(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14037ca90

// @f4 0x14037cac0
namespace f4m_14037cac0 {
struct RefCounted
{
    virtual ~RefCounted();
    long references;
};

struct Entry
{
    uint64_t key;
    uint64_t state;
    RefCounted* object;
    uint64_t metadata;

    void Release() const
    {
        RefCounted* reference = object;
        if (reference && !_InterlockedDecrement(&reference->references))
            delete reference;
    }
};

struct ScratchAllocator;
struct EntryStorage
{
    ScratchAllocator* allocator;
    Entry* entries;
    uint32_t capacity;
};

struct EntryArray : EntryStorage
{
    uint32_t count;
};

void FUN_141b114b0(EntryStorage* storage);

void FUN_14037cac0(EntryArray* array, bool releaseStorage)
{
    Entry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            FUN_141b114b0(array);
        array->count = 0;
    }
}
}   // namespace f4m_14037cac0

// @f4 0x14037cb90
namespace f4m_14037cb90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14037cb90(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14037cb90

// @f4 0x14037cbf0
namespace f4m_14037cbf0 {
// src: reasoned name. Destroys a run of 32-byte entries of a scrap-allocator array (data at +8): each entry's
// intrusive smart pointer (+0x10) drops its reference, and the last reference deletes the object through its
// virtual destructor.

class SharedObject
{
public:
    virtual ~SharedObject();

    long refCount;   // 08
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct SmartEntry20
{
    void* unk00;                            // 00
    void* unk08;                            // 08
    BSTSmartPointer<SharedObject> object;   // 10
    void* unk18;                            // 18
};

struct SmartEntry20ScrapArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    void* heap;     // 00
    SmartEntry20* data;    // 08
};

void SmartEntry20ScrapArray::DestroyItems(uint32_t index, uint32_t count)
{
    SmartEntry20* item = data + index;
    for (uint32_t i = 0; i < count; ++i) {
        item->~SmartEntry20();
        ++item;
    }
}
}   // namespace f4m_14037cbf0

// @f4 0x14037ccb0
namespace f4m_14037ccb0 {
struct HashEntry_14037ccb0
{
    uint64_t value;     // 00
    HashEntry_14037ccb0* next;    // 08
};

struct HashTable_14037ccb0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14037ccb0* FUN_14037ccb0(HashTable_14037ccb0* table, HashEntry_14037ccb0* entries)
{
    HashEntry_14037ccb0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14037ccb0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14037ccb0

// @f4 0x14037cd00
namespace f4m_14037cd00 {
struct Record_14037cd00
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14037cd00(const Record_14037cd00* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 25);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14037cd00

// @f4 0x14037cd10
namespace f4m_14037cd10 {
// FUN_14037cd10: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14037cd10 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14037cd10(const Entry_14037cd10* a_it, const Entry_14037cd10* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14037cd10* FUN_14037cd10(Entry_14037cd10* a_begin, Entry_14037cd10* a_end)
{
    while (IsEmpty_14037cd10(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14037cd10

// @f4 0x14037cd30
namespace f4m_14037cd30 {
extern "C" uint64_t FUN_14037cd30(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14037cd30

// @f4 0x14037cd50
namespace f4m_14037cd50 {
class DecrementAndMask {
public:
    uint32_t FUN_14037cd50(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::FUN_14037cd50(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace f4m_14037cd50

// @f4 0x14037cd60
namespace f4m_14037cd60 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14037cd60 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14037cd60(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14037cd60::FUN_14037cd60(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14037cd60

// @f4 0x14037ce50
namespace f4m_14037ce50 {
void FUN_14037ce50()
{
}
}   // namespace f4m_14037ce50

// @f4 0x14037ce60
namespace f4m_14037ce60 {
// Returns the object itself.
void* FUN_14037ce60(void* self) { return self; }
}   // namespace f4m_14037ce60

// @f4 0x14037ce70
namespace f4m_14037ce70 {
// Returns the object itself.
void* FUN_14037ce70(void* self) { return self; }
}   // namespace f4m_14037ce70

// @f4 0x14037ce80
namespace f4m_14037ce80 {
// src: reasoned name

extern unsigned char DAT_1436e8c70[];

void* FUN_14037ce80()
{
    return DAT_1436e8c70;
}
}   // namespace f4m_14037ce80

// @f4 0x14037ce90
namespace f4m_14037ce90 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_14037ce90(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14037ce90

// @f4 0x14037cea0
namespace f4m_14037cea0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_14037cea0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14037cea0

// @f4 0x14037ceb0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14037ceb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14037d090(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14037ceb0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14037d090(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14037ceb0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14037cfc0
namespace f4m_14037cfc0 {
struct Bucket
{
    uint32_t key;
    Bucket* next;
};

struct FormIdSet
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    Bucket* chainEnd;
    void* allocator;
    Bucket* buckets;
};

struct FormIdCollection
{
    void* vtable;
    FormIdSet ids;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_14037b4c0(FormIdSet* set, Bucket* buckets, uint32_t hash, const uint32_t* key, bool* removed);

bool FUN_14037cfc0(FormIdCollection* collection, const uint32_t* key)
{
    FormIdSet* ids = &collection->ids;
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    bool removed;
    return FUN_14037b4c0(ids, ids->buckets, hash, key, &removed);
}
}   // namespace f4m_14037cfc0
