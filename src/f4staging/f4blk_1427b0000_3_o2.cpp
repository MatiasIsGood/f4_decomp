// src/f4staging/f4blk_1427b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x1427b30f0
namespace f4m_1427b30f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_140005de0(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_1427b30f0(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_140005de0(sink->target, node, index);
    }
}
}   // namespace f4m_1427b30f0

// @f4 0x1427b31e0
namespace f4m_1427b31e0 {
struct ScatterEntry_1427b31e0 {
    uint64_t key;
    ScatterEntry_1427b31e0* next;

    ScatterEntry_1427b31e0(const uint64_t& newKey, ScatterEntry_1427b31e0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1427b31e0;
extern ScatterEntry_1427b31e0* FUN_1427b56f0(ScatterTable_1427b31e0* table, ScatterEntry_1427b31e0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1427b31e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427b31e0* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_1427b31e0* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_1427b31e0::InsertEntry(ScatterEntry_1427b31e0* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427b31e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427b31e0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427b31e0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1427b31e0* freeEntry = FUN_1427b56f0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1427b31e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1427b31e0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427b31e0), entry, sizeof(ScatterEntry_1427b31e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1427b31e0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427b31e0

// @f4 0x1427b3310
namespace f4m_1427b3310 {
struct HashPolicy;
struct EqualityPolicy;

struct HashEntry
{
    uintptr_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* result, uintptr_t key, uint32_t seed);
bool FUN_1427b31e0(HashTable* table, HashEntry* entries, uint32_t hash, const uintptr_t& key,
                   const HashPolicy* hashPolicy, const EqualityPolicy* equalityPolicy);
void FUN_1427b5ba0(HashTable* table);

void FUN_1427b3310(HashTable* table, const uintptr_t& key, const HashPolicy* hashPolicy,
                   const EqualityPolicy* equalityPolicy)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    while (!FUN_1427b31e0(table, table->entries, hash, key, hashPolicy, equalityPolicy))
        FUN_1427b5ba0(table);
}
}   // namespace f4m_1427b3310

// @f4 0x1427b3660
namespace f4m_1427b3660 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* FUN_1427b3660();
};

void FUN_141b10d00(Member* member);

// Starts empty and constructs the member.
Holder* Holder::FUN_1427b3660()
{
    first = 0;
    second = 0;
    count = 0;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_1427b3660

// @f4 0x1427b3690
namespace f4m_1427b3690 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<Umbra::Vector3>: a BSTArray<Umbra::Vector3, BSScrapArrayAllocator>.
class Umbra_Vector3ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Umbra_Vector3ScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Umbra_Vector3ScrapArray* Umbra_Vector3ScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 12  /* sizeof(Umbra::Vector3) */);
    return this;
}
}   // namespace f4m_1427b3690

// @f4 0x1427b3700
namespace f4m_1427b3700 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1427b3700(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1427b3700

// @f4 0x1427b3730
namespace f4m_1427b3730 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427b3730: construct the array allocator and base, then return it.
void* FUN_1427b3730(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427b3730

// @f4 0x1427b3750
namespace f4m_1427b3750 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1427b3750: construct the array allocator and base, then return it.
void* FUN_1427b3750(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1427b3750

// @f4 0x1427b3770
namespace f4m_1427b3770 {
extern const void* const DAT_142c49db8[];
extern void FUN_141b10d00(BSTArrayBase*);
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayForCByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c49db8, fields};
    FUN_141b10d50(entries, callback, count, 0xc);
    return fields;
}
}   // namespace f4m_1427b3770

// @f4 0x1427b3990
namespace f4m_1427b3990 {
struct Object;

struct Member19000_Object
{
	char data[0x200];
};

struct Object
{
	char pad00[0x19000];
	Member19000_Object k19000;
	unsigned __int64 u19200;
	unsigned __int64 u19208;
	char pad19210[0x8];
	unsigned int u19218;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1428a8350();
void FUN_1428a7050(void*);
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_1428a7fc0(unsigned __int64);

Object* FUN_1427b3990(Object* apThis)
{
	FUN_1428a8350();
	FUN_1428a7050(&apThis->k19000);
	apThis->u19200 = 0;
	apThis->u19218 = 0;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r3 = (unsigned __int64)DAT_1438cc980.Allocate(0x10800, 0, false);
	if (r3)
	{
	unsigned __int64 r4 = FUN_1428a7fc0(r3);
	apThis->u19208 = r4;
	return apThis;
	}
	apThis->u19208 = 0;
	return apThis;
}
}   // namespace f4m_1427b3990

// @f4 0x1427b3a30
namespace f4m_1427b3a30 {
struct Member19008
{
	char data[0x20];
};

struct Object
{
	char pad00[0x19000];
	unsigned __int64 u19000;
	Member19008 k19008;
	unsigned __int64 u19028;
	unsigned int u19030;
	unsigned int u19034;
};
void FUN_1428a8350(Object* apThis);
void FUN_1428a7b60(void* apThis);

Object* FUN_1427b3a30(Object* apThis)
{
	FUN_1428a8350(apThis);
	apThis->u19000 = 0;
	FUN_1428a7b60(&apThis->k19008);
	apThis->u19028 = 0;
	apThis->u19030 = 0;
	apThis->u19034 = 0xffffffff;
	return apThis;
}
}   // namespace f4m_1427b3a30

// @f4 0x1427b3b40
namespace f4m_1427b3b40 {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_LOW = 3
};

class IOTask {
public:
    IOTask(IO_TASK_PRIORITY priority, bool init);
    virtual void GenerateKey();
    char pad[0x38];
};

struct CellArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
    CellArray() {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

namespace BSPrecomputedVisibility {
namespace MultiCellVisibilityData {

class TomeCollectionBuildTask : public IOTask {
public:
    void* spTomeCollection;
    void* spPreviousTomeCollection;
    CellArray cell;
    TomeCollectionBuildTask();
    virtual void GenerateKey() {}
};

// src: PC_PDB_2019 0x1427b3b40
TomeCollectionBuildTask::TomeCollectionBuildTask()
    : IOTask(IO_TASK_PRIORITY_LOW, false), spTomeCollection(0), spPreviousTomeCollection(0) {
}

} // namespace MultiCellVisibilityData
} // namespace BSPrecomputedVisibility
}   // namespace f4m_1427b3b40

// @f4 0x1427b3b90
namespace f4m_1427b3b90 {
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

    void FUN_1427b3b90();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1427b3b90()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1427b3b90

// @f4 0x1427b3bc0
namespace f4m_1427b3bc0 {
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

    void FUN_1427b3bc0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1427b3bc0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1427b3bc0

// @f4 0x1427b3bf0
namespace f4m_1427b3bf0 {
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

    void FUN_1427b3bf0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1427b3bf0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1427b3bf0

// @f4 0x1427b3c20
namespace f4m_1427b3c20 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_1427b5400(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_1427b3c20(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_1427b5400(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_1427b3c20

// @f4 0x1427b3c60
namespace f4m_1427b3c60 {
struct RefBase_1427b3c60 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_1427b3c60 { RefBase_1427b3c60* obj; uint64_t unk08; };

struct ScrapArr_1427b3c60 {
    Elem_1427b3c60* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_1427b3c60();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_1427b3c60::FUN_1427b3c60() {
    Elem_1427b3c60* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_1427b3c60

// @f4 0x1427b3cd0
namespace f4m_1427b3cd0 {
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

    void FUN_1427b3cd0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1427b3cd0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1427b3cd0

// @f4 0x1427b3d50
namespace f4m_1427b3d50 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_1427b5920(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1427b3d50(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1427b5920(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1427b3d50

// @f4 0x1427b3ea0
namespace f4m_1427b3ea0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_1427ad340(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_1427b3ea0(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_1427ad340(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1427b3ea0

// @f4 0x1427b3f20
namespace f4m_1427b3f20 {
struct Object;

struct Object
{
	char pad00[0x19200];
	unsigned __int64 u19200;
	unsigned __int64 u19208;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_1428a8a70(Object*);

void FUN_1427b3f20(Object* apThis)
{
	unsigned __int64 v0 = apThis->u19208;
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)(apThis->u19200), true);
	FUN_1428a8a70(apThis);
}
}   // namespace f4m_1427b3f20

// @f4 0x1427b3fb0
namespace f4m_1427b3fb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

struct Object_1427b3a30 {
    char pad00[0x19000];
    void* pointer;   // 19000
    char member[0x20];  // 19008
    void* other;     // 19028
    uint32_t count;  // 19030
    int32_t index;   // 19034
};
void FUN_1428a8a70(Object_1427b3a30* object);

// Frees the block at +0x19028 on the engine heap, then destroys the rest (FUN_1428a8a70).
void FUN_1427b3fb0(Object_1427b3a30* object)
{
    if (object->other) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object->other, true);
    }
    FUN_1428a8a70(object);
}
}   // namespace f4m_1427b3fb0
