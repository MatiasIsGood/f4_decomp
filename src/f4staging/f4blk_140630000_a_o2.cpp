// src/f4staging/f4blk_140630000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14063a070
namespace f4m_14063a070 {
class hkClass;

class hkReferencedObject14063a070 {
public:
    virtual ~hkReferencedObject14063a070();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14063a070 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14063a070 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14063a070(hkReferencedObject14063a070*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14063a070* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14063a070

// @f4 0x14063a0e0
namespace f4m_14063a0e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* FUN_14063a0e0(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14063a0e0

// @f4 0x14063a110
namespace f4m_14063a110 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14063a110(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_14063a110

// @f4 0x14063a150
namespace f4m_14063a150 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_14063a150(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14063a150

// @f4 0x14063a280
namespace f4m_14063a280 {
// MemoryManager globals // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance::`2'::cbuffer // src: PDB 1.10.155
extern unsigned int DAT_1438cce00;    // MemoryManager::Instance::`2'::uiinitFence // src: PDB 1.10.155

void FUN_141b0f450(unsigned char* pInitialized, unsigned int* puiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void FUN_141b0f2e0(void* pBuffer, void* pObject, bool bUnknown); // MemoryManager::Deallocate // src: PDB 1.10.155

struct BSTScatterTableEntry // src: PDB 1.10.155
{
    void* pPrev;       // offset 0
    void* pNext;       // offset 8
};

BSTScatterTableEntry* FUN_14063a280(BSTScatterTableEntry* thisptr, char a2) // src: PDB 1.10.155
{
    thisptr->pNext = nullptr;
    if (a2 & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, thisptr, false);
    }
    return thisptr;
}
}   // namespace f4m_14063a280

// @f4 0x14063a2d0
namespace f4m_14063a2d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1406365e0(void*, int);
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);

void* FUN_14063a2d0(void* apArg1, int apArg2)
{
    FUN_1406365e0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14063a2d0

// @f4 0x14063a330
namespace f4m_14063a330 {
// BSTTuple<hknpBodyId,hknpBodyId>
struct BSTTupleHknpBodyIdHknpBodyId {
    BSTTupleHknpBodyIdHknpBodyId(const BSTTupleHknpBodyIdHknpBodyId& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleHknpBodyIdHknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::Add(BSTTupleHknpBodyIdHknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleHknpBodyIdHknpBodyId));
    new (&static_cast<BSTTupleHknpBodyIdHknpBodyId*>(data)[index]) BSTTupleHknpBodyIdHknpBodyId(static_cast<BSTTupleHknpBodyIdHknpBodyId&&>(item));
    return index;
}
}   // namespace f4m_14063a330

// @f4 0x14063a3a0
namespace f4m_14063a3a0 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<hknpBodyId,hknpBodyId>) */);
}
}   // namespace f4m_14063a3a0

// @f4 0x14063a3e0
namespace f4m_14063a3e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14063a3e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14063a3e0

// @f4 0x14063a470
namespace f4m_14063a470 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleHknpBodyIdHknpBodyIdArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14063a470

// @f4 0x14063a4f0
namespace f4m_14063a4f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14063a4f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14063a4f0

// @f4 0x14063a540
namespace f4m_14063a540 {
// Does nothing (an empty override or callback).
void FUN_14063a540()
{
}
}   // namespace f4m_14063a540

// @f4 0x14063a550
namespace f4m_14063a550 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* items;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* FUN_14063a550(Object* object, OutputRange* result)
{
    if (object->items != nullptr)
    {
        Item* item = &object->items[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_14063a550

// @f4 0x14063a580
namespace f4m_14063a580 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x2d8];
	unsigned int u2d8;
	unsigned int u2dc;
	unsigned int u2e0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Arg1* FUN_14063a580(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u2d8;
	apArg1->u4 = apThis->u2dc;
	apArg1->u8 = apThis->u2e0;
	return apArg1;
}
}   // namespace f4m_14063a580

// @f4 0x14063a5a0
namespace f4m_14063a5a0 {
struct HashEntry_14063a5a0
{
    uint64_t value;     // 00
    HashEntry_14063a5a0* next;    // 08
};

struct HashTable_14063a5a0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14063a5a0* FUN_14063a5a0(HashTable_14063a5a0* table, HashEntry_14063a5a0* entries)
{
    HashEntry_14063a5a0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14063a5a0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14063a5a0

// @f4 0x14063a5f0
namespace f4m_14063a5f0 {
// One entry of the array.  src: reasoned name
struct Entry
{
    uint8_t m_auGap00[8];
    void* m_pField08;    // 0x08
};

// src: reasoned name — skips the entries whose 0x08 field is set.
Entry* FUN_14063a5f0(Entry* position, Entry* end)
{
    for (;;)
    {
        bool stop = position >= end || position->m_pField08 != NULL;
        if (stop)
            break;

        ++position;
    }

    return position;
}
}   // namespace f4m_14063a5f0

// @f4 0x14063a610
namespace f4m_14063a610 {
uint64_t FUN_14063a610(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    return (((static_cast<uint64_t>((value1 - 1)) & static_cast<uint64_t>(static_cast<uint32_t>(arg3))) << 4) + arg2);
}
}   // namespace f4m_14063a610

// @f4 0x14063a630
namespace f4m_14063a630 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14063a630(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14063a630

// @f4 0x14063a640
namespace f4m_14063a640 {
// FUN_14063a640: passes a count to the BSTArrayBase operation FUN_141b10d50 for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t FUN_141b10d50(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_14063a640 {
    void FUN_14063a640(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_14063a640::FUN_14063a640(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, a_count, 8);
}
}   // namespace f4m_14063a640

// @f4 0x14063a6a0
namespace f4m_14063a6a0 {
// Does nothing (an empty override or callback).
void FUN_14063a6a0()
{
}
}   // namespace f4m_14063a6a0

// @f4 0x14063a6b0
namespace f4m_14063a6b0 {
// Returns the object itself.
void* FUN_14063a6b0(void* self) { return self; }
}   // namespace f4m_14063a6b0

// @f4 0x14063a6c0
namespace f4m_14063a6c0 {
// Returns the object itself.
void* FUN_14063a6c0(void* self) { return self; }
}   // namespace f4m_14063a6c0

// @f4 0x14063a6d0
namespace f4m_14063a6d0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_14063a6d0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14063a6d0

// @f4 0x14063a6e0
namespace f4m_14063a6e0 {
struct Record_14063a6e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_14063a6e0(const Record_14063a6e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14063a6e0

// @f4 0x14063a6f0
namespace f4m_14063a6f0 {
extern void* DAT_1437187b8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437187b8.
void* FUN_14063a6f0()
{
    return &DAT_1437187b8;
}
}   // namespace f4m_14063a6f0

// @f4 0x14063a700
namespace f4m_14063a700 {
// Returns the object itself.
void* FUN_14063a700(void* self) { return self; }
}   // namespace f4m_14063a700

// @f4 0x14063a710
namespace f4m_14063a710 {
// Returns the object itself.
void* FUN_14063a710(void* self) { return self; }
}   // namespace f4m_14063a710

// @f4 0x14063a720
namespace f4m_14063a720 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14063a720
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_14063a720* next;
};

struct Table_FUN_14063a720
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14063a720* entries;
};

void FUN_14063a840(Table_FUN_14063a720* table, Entry_FUN_14063a720* entries, unsigned int hash, Entry_FUN_14063a720* source);

void FUN_14063a720(Table_FUN_14063a720* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14063a720* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14063a720* entries = (Entry_FUN_14063a720*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14063a720), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14063a720* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14063a840(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14063a720

// @f4 0x14063a840
namespace f4m_14063a840 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14063a840(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b107a0(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14063a840

// @f4 0x14063a9d0
namespace f4m_14063a9d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14063a9d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140639a70(HashMap_14063a9d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14063a720(HashMap_14063a9d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14063a9d0(HashMap_14063a9d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140639a70(map, map->entries, hash, key, value, &existed))
    {
        FUN_14063a720(map);
    }
}
}   // namespace f4m_14063a9d0

// @f4 0x14063aa90
namespace f4m_14063aa90 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_14063aa90(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hknpBodyId>::_append_14063aa90(hkMemoryAllocator& alloc, const hknpBodyId* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hknpBodyId* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hknpBodyId(t[i]);
    }
    m_size = newSize;
}
}   // namespace f4m_14063aa90

// @f4 0x14063ab30
namespace f4m_14063ab30 {
struct ArrayAllocator;

struct ReserveResult
{
    int32_t code;
};

struct IndexArray
{
    int32_t* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

ReserveResult* FUN_1414d7140(ReserveResult* result, ArrayAllocator* allocator,
                           IndexArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* FUN_14063ab30(IndexArray* array, ReserveResult* result,
                            ArrayAllocator* allocator, int32_t requested)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffffu;
    if (capacity < requested)
    {
        const int32_t doubled = capacity * 2;
        const int32_t grown = requested < doubled ? doubled : requested;
        FUN_1414d7140(result, allocator, array, grown, sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace f4m_14063ab30

// @f4 0x14063ab90
namespace f4m_14063ab90 {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody_14005b500 {
    char pad[0x90];
};

struct hknpBodyId_14005b500 {
    int32_t value;
};

struct hknpThreadSafetyCheck_14005b500 {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void FUN_1414b2700(hknpThreadSafetyCheck_14005b500* check) throw();
// releaseReadAccess
void FUN_1414b28c0(hknpThreadSafetyCheck_14005b500* check) throw();
}

struct ReadAccessGuard_14005b500 {
    hknpThreadSafetyCheck_14005b500& check;

    ReadAccessGuard_14005b500(hknpThreadSafetyCheck_14005b500& c) : check(c)
    {
        FUN_1414b2700(&check);
    }

    ~ReadAccessGuard_14005b500()
    {
        FUN_1414b28c0(&check);
    }

private:
    ReadAccessGuard_14005b500& operator=(const ReadAccessGuard_14005b500&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody_14005b500* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck_14005b500 safetyCheck;

    const hknpBody_14005b500& FUN_14063ab90(hknpBodyId_14005b500 bodyId) const;
};

const hknpBody_14005b500& hknpWorld_14005b500::FUN_14063ab90(hknpBodyId_14005b500 bodyId) const
{
    ReadAccessGuard_14005b500 guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace f4m_14063ab90

// @f4 0x14063ae80
namespace f4m_14063ae80 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_14063ae80(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14063ae80

// @f4 0x14063af40
namespace f4m_14063af40 {
// RagdollFurnitureModifier::manifoldProcessCallback: for the non-ragdoll body of a contact, flags the manifold's
// collision cache as "resting" (0x200) unless the body is dynamic and still moving.
// src: symbol map (?manifoldProcessCallback@RagdollFurnitureModifier@@UEAAX...@Z)

class hknpSimulationThreadContext;
class hknpModifierSharedData;

struct hknpMotion14063af40
{
    uint8_t unk00[0x40];
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;
};

struct hknpBody14063af40
{
    uint8_t unk00[0x40];
    uint32_t m_flags;
};

struct hknpCdBody
{
    const hknpBody14063af40* m_body;
    void* unk08;
    const hknpMotion14063af40* m_motion;
};

struct hknpCollisionCache14063af40
{
    uint8_t unk00[0x24];
    uint32_t m_flags;
};

struct hknpManifold
{
    uint8_t unk00[0xa8];
    hknpCollisionCache14063af40* m_collisionCache;
};

extern const __m128 DAT_143828470;   // the zero vector
extern const __m128 DAT_142c66ac0;   // linear velocity tolerance
extern const __m128 DAT_142cbef80;   // angular velocity tolerance

// True when x, y and z of a and b differ by at most eps.
inline bool AllEqual3_14063af40(__m128 a, __m128 b, __m128 eps)
{
    __m128i d = _mm_castps_si128(_mm_sub_ps(a, b));
    __m128 absDiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(d, 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(absDiff, eps)) & 7) == 7;
}

class RagdollFurnitureModifier
{
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                         const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

void RagdollFurnitureModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl,
                                                       const hknpModifierSharedData& sharedData,
                                                       const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
                                                       hknpManifold* __restrict manifold)
{
    const hknpCdBody* body = &cdBodyA;
    if (cdBodyA.m_body->m_flags & 0x20000)
        body = &cdBodyB;
    uint32_t flags = body->m_body->m_flags;
    if (~(flags >> 17) & 1)
    {
        if ((flags & 8) && !(AllEqual3_14063af40(body->m_motion->m_linearVelocity, DAT_143828470, DAT_142c66ac0) &&
                             AllEqual3_14063af40(body->m_motion->m_angularVelocity, DAT_143828470, DAT_142cbef80)))
            manifold->m_collisionCache->m_flags &= ~0x200u;
        else
            manifold->m_collisionCache->m_flags |= 0x200;
    }
}
}   // namespace f4m_14063af40

// @f4 0x14063aff0
namespace f4m_14063aff0 {
void FUN_14063b0a0(void* b, const bool* flag);

void FUN_14063aff0(void* unused, void* b, bool flag)
{
    bool copy = flag;
    FUN_14063b0a0(b, &copy);
}
}   // namespace f4m_14063aff0
