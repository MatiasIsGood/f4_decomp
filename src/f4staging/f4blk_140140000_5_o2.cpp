// src/f4staging/f4blk_140140000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x140145060
namespace f4m_140145060 {
// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;
};

// BSTScatterTableKernel for keys TESObjectREFR* and values bool: the counts of a hash table.
struct TESObjectREFRBoolEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* FUN_140145060(TESObjectREFRBoolEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntryKernel::FUN_140145060(TESObjectREFRBoolEntry* entries)
{
    TESObjectREFRBoolEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140145060

// @f4 0x1401450d0
namespace f4m_1401450d0 {
struct Bucket_1401450d0
{
    uint64_t key;                 
    uint8_t flag;                 
    uint8_t unk09[7];             
    Bucket_1401450d0* next;       
};

extern uint8_t DAT_1458d3538;
extern Bucket_1401450d0* DAT_1436d5ff8;
extern uint32_t DAT_1436d5fdc;
extern Bucket_1401450d0* DAT_1436d5fe8;

void FUN_141b10930(void* lock);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b10bf0(void* lock);

bool FUN_1401450d0(uint64_t key, int* out)
{
    FUN_141b10930(&DAT_1458d3538);

    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    Bucket_1401450d0* buckets = DAT_1436d5ff8;
    Bucket_1401450d0* found = nullptr;
    if (buckets != nullptr)
    {
        Bucket_1401450d0* bucket = &buckets[hash & (DAT_1436d5fdc - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != DAT_1436d5fe8);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->flag != 0 ? 2 : 4;

    FUN_141b10bf0(&DAT_1458d3538);

    return any;
}
}   // namespace f4m_1401450d0

// @f4 0x140145190
namespace f4m_140145190 {
class NiObject;
class NiRTTI;

extern "C" NiRTTI DAT_1458d3528;

// src: RTTI and class-name string, BSAutoCloseController::GetRTTI, slot 2.
extern "C" const NiRTTI* FUN_140145190(const NiObject*)
{
    return &DAT_1458d3528;
}
}   // namespace f4m_140145190

// @f4 0x1401451a0
namespace f4m_1401451a0 {
// FUN_1401451a0: returns entry a_index of the pointer array whose data is at +0x50.
// src: reasoned (name unknown)
struct Object_1401451a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    void**   data;  // 50

    void* FUN_1401451a0(uint32_t a_index);
};

void* Object_1401451a0::FUN_1401451a0(uint32_t a_index)
{
    return data[a_index];
}
}   // namespace f4m_1401451a0

// @f4 0x1401451b0
namespace f4m_1401451b0 {
struct Holder
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    unsigned short unk58;
    unsigned short unk5a;
};

unsigned short FUN_1401451b0(Holder* self)
{
    return self->unk5a;
}
}   // namespace f4m_1401451b0

// @f4 0x1401451c0
namespace f4m_1401451c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int FUN_1401451c0(UnkObject* self) {
    return self->unk12;
}
}   // namespace f4m_1401451c0

// @f4 0x1401451d0
namespace f4m_1401451d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401451d0 {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int FUN_1401451d0(Owner_1401451d0* p) { return p->value; }
}   // namespace f4m_1401451d0

// @f4 0x1401451e0
namespace f4m_1401451e0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1401451e0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1401451e0

// @f4 0x140145270
namespace f4m_140145270 {
// Always true (a trivial override).
bool FUN_140145270()
{
    return true;
}
}   // namespace f4m_140145270

// @f4 0x140145280
namespace f4m_140145280 {
// Always false (a trivial override).
bool FUN_140145280()
{
    return false;
}
}   // namespace f4m_140145280

// @f4 0x140145290
namespace f4m_140145290 {
// Always false (a trivial override).
bool FUN_140145290()
{
    return false;
}
}   // namespace f4m_140145290

// @f4 0x1401452a0
namespace f4m_1401452a0 {
// FUN_1401452a0: does nothing.

void FUN_1401452a0()
{
}
}   // namespace f4m_1401452a0

// @f4 0x1401452b0
namespace f4m_1401452b0 {
// src: reasoned name

extern unsigned char DAT_1458d4ea0[];

void* FUN_1401452b0()
{
    return DAT_1458d4ea0;
}
}   // namespace f4m_1401452b0

// @f4 0x1401452c0
namespace f4m_1401452c0 {
extern "C" const float DAT_145aa4260;

// src: reasoned — return the float constant stored at DAT_145aa4260
float FUN_1401452c0()
{
    return DAT_145aa4260;
}
}   // namespace f4m_1401452c0

// @f4 0x1401452d0
namespace f4m_1401452d0 {
// Returns the object itself.
void* FUN_1401452d0(void* self) { return self; }
}   // namespace f4m_1401452d0

// @f4 0x1401452e0
namespace f4m_1401452e0 {
// Returns the object itself.
void* FUN_1401452e0(void* self) { return self; }
}   // namespace f4m_1401452e0

// @f4 0x1401452f0
namespace f4m_1401452f0 {
// src: reasoned name

extern unsigned char DAT_1458d4e98[];

void* FUN_1401452f0()
{
    return DAT_1458d4e98;
}
}   // namespace f4m_1401452f0

// @f4 0x140145300
namespace f4m_140145300 {
// An object with packed flags at +0x130.  src: reasoned name
struct Flags {
    char unknown000[0x130];
    uint8_t bits;

    uint32_t FUN_140145300() const;
};

// The 1-bit field at bit 4.
uint32_t Flags::FUN_140145300() const
{
    return (bits >> 4) & 1;
}
}   // namespace f4m_140145300

// @f4 0x140145310
namespace f4m_140145310 {
// src: reasoned name

extern unsigned char DAT_1436d6000[];

void* FUN_140145310()
{
    return DAT_1436d6000;
}
}   // namespace f4m_140145310

// @f4 0x140145320
namespace f4m_140145320 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140145320(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140145320

// @f4 0x140145330
namespace f4m_140145330 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140145330(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140145330

// @f4 0x140145340
namespace f4m_140145340 {
class TESObjectREFR;

struct BSReadWriteLock
{
    uint32_t uiThreadID;
    uint32_t uiLockCount;

    void LockForWrite();
    void UnlockWrite();
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiData, unsigned int auiSize);
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiAllocatorHeader;
    Entry* pEntries;

    Entry* Allocate(uint32_t auiCount);
    void Deallocate(Entry* apEntries);
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    static const unsigned int kMinSize = MinSize;
};

template <class Traits>
struct BSTScatterTableKernel
{
    struct NoOpPreviousValueFunctor
    {
        void operator()(const typename Traits::mapped_type&) const {}
    };

    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::entry_type entry_type;

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    entry_type* GetFreeEntry(entry_type* apEntries);

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;

        entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
        if (pBucket->pNext == 0)
        {
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
            --uiFreeCount;
            return true;
        }

        for (entry_type* pCur = pBucket; pCur != pSentinel; pCur = pCur->pNext)
        {
            if (pCur->key == arKey)
            {
                arFunctor(pCur->value);
                pCur->value = arValue;
                return true;
            }
        }

        entry_type* pFree = GetFreeEntry(apEntries);
        if (!pFree)
            return false;

        unsigned int uiExistingHash = hash_policy()(pBucket->key);
        entry_type* pHome = &apEntries[uiExistingHash & (uiSize - 1)];
        if (pHome == pBucket)
        {
            pFree->key = arKey;
            pFree->value = arValue;
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;

            memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
            pHome->pNext = pFree;
            pBucket->key = arKey;
            pBucket->value = arValue;
            pBucket->pNext = pSentinel;
        }

        return true;
    }
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    allocator_type kAllocator;

    void SetAt(const key_type& arKey, const mapped_type& arValue)
    {
        unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
        {
            Rehash();
        }
    }

private:
    void Rehash()
    {
        uint32_t uiOldSize = this->uiSize;
        entry_type* pOldEntries = kAllocator.pEntries;
        uint32_t uiNewSize = uiOldSize ? (uiOldSize * 2) : Traits::kMinSize;
        entry_type* pNewEntries = kAllocator.Allocate(uiNewSize);
        if (!pNewEntries)
            return;

        for (uint32_t i = 0; i < uiNewSize; ++i)
            pNewEntries[i].pNext = 0;

        this->uiSize = uiNewSize;
        this->uiFreeCount = uiNewSize;
        this->uiLastFree = uiNewSize;
        kAllocator.pEntries = pNewEntries;

        if (pOldEntries)
        {
            NoOpPreviousValueFunctor kNoOp;
            for (uint32_t i = 0; i < uiOldSize; ++i)
            {
                if (pOldEntries[i].pNext != 0)
                {
                    unsigned int uiHash = hash_policy()(pOldEntries[i].key);
                    BSTScatterTableKernel<Traits>::SetAt(pNewEntries, uiHash, pOldEntries[i].key, pOldEntries[i].value, kNoOp);
                }
            }
            kAllocator.Deallocate(pOldEntries);
        }
    }
};

typedef BSTScatterTableTraits<
    const TESObjectREFR*,
    bool,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const TESObjectREFR*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectREFR*, bool, BSTScatterTableDefaultKVStorage> >,
    8>
    QueuedStateTableTraits;

typedef BSTScatterTableBase<QueuedStateTableTraits> QueuedStateTable;

class TaskQueueInterface
{
public:
    void QueueSetOpenState(TESObjectREFR* apRef, bool abOpening, bool abSnap);
};

extern BSReadWriteLock DAT_1458d3538;
extern QueuedStateTable DAT_1436d5fd8;
extern TaskQueueInterface* DAT_145ac64f0;

// src: PC_PDB_2019 0x140145340
void QueueStateChange(TESObjectREFR& arRef, bool abOpening, bool abSnap)
{
    DAT_1458d3538.LockForWrite();
    DAT_1436d5fd8.SetAt(&arRef, abOpening);
    DAT_145ac64f0->QueueSetOpenState(&arRef, abOpening, abSnap);
    DAT_1458d3538.UnlockWrite();
}
}   // namespace f4m_140145340

// @f4 0x140145420
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140145420 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140145630(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_140145420(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                FUN_141b10830(&hash, slot->key, 0);
                FUN_140145630(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140145420
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140145550
namespace f4m_140145550 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct EntryTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_1401444d0(Entry* storage, uint32_t hash, const void* const& key, bool* removed);
};

struct EntryCollection
{
    const void* dispatch;
    EntryTable table;

    bool FUN_140145550(const void* const& key);
};

bool EntryCollection::FUN_140145550(const void* const& key)
{
    EntryTable& entries = table;
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    bool removed;
    return entries.FUN_1401444d0(entries.entries, hash, key, &removed);
}
}   // namespace f4m_140145550

// @f4 0x1401455a0
namespace f4m_1401455a0 {
uintptr_t FUN_1401444d0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1401455a0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1401444d0(self, a, b, c, scratch);
}
}   // namespace f4m_1401455a0

// @f4 0x1401455c0
namespace f4m_1401455c0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1401444d0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1401455c0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1401444d0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_1401455c0

// @f4 0x140145630
namespace f4m_140145630 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140145060(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140145630(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140145060(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140145630

// @f4 0x140145780
namespace f4m_140145780 {
struct HashMap_140145780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1401446d0(HashMap_140145780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140145420(HashMap_140145780* map);

void FUN_140145780(HashMap_140145780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401446d0(map, map->entries, keyHash, key, value, &result))
        FUN_140145420(map);
}
}   // namespace f4m_140145780

// @f4 0x1401458a0
namespace f4m_1401458a0 {
class Node;

extern "C" void FUN_141b97b70(Node* a, Node* b);

class Node {
public:
    virtual void Slot0();
    virtual void Destroy();

    void Attach(Node* other);

    long refCount;
    uint8_t padc[0xc];
    Node* first;
    uint8_t pad20[0x18];
    Node* target;
    Node* next;
};

void Node::Attach(Node* other)
{
    if (!other) {
        return;
    }
    if (target == other) {
        return;
    }
    _InterlockedIncrement(&refCount);
    target = other;
    Node* n = other->first;
    if (n) {
        Node* last = 0;
        for (; n; n = n->next) {
            if (n == this) {
                goto done;
            }
            last = n;
        }
        if (last) {
            Node* old = last->next;
            if (old != this) {
                _InterlockedIncrement(&refCount);
                last->next = this;
                if (old) {
                    if (_InterlockedDecrement(&old->refCount) == 0) {
                        old->Destroy();
                    }
                }
            }
        }
    } else {
        FUN_141b97b70(other, this);
    }
done:
    if (_InterlockedDecrement(&refCount) == 0) {
        Destroy();
    }
}
}   // namespace f4m_1401458a0

// @f4 0x140145950
namespace f4m_140145950 {
struct Node;

struct Child
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
};

struct Object
{
    uint8_t unknown000[0x38];
    Child* unknown038;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node DAT_145c08ec0;

bool FUN_140145950(Object* object)
{
    Child* child = object->unknown038;
    if (child == nullptr)
        return false;
    Node* node = child->unknown010();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &DAT_145c08ec0)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace f4m_140145950

// @f4 0x140145a20
namespace f4m_140145a20 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
};
extern void* DAT_142c586e8[];

Object* FUN_140145a20(Object* apThis)
{
	apThis->pVtable = DAT_142c586e8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_140145a20

// @f4 0x140145a50
namespace f4m_140145a50 {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const DAT_142c4bf38[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140145a50(BaseFormComponent* object)
{
    object->vtable = DAT_142c4bf38;
}
}   // namespace f4m_140145a50

// @f4 0x140145a70
namespace f4m_140145a70 {
// Sets an override package collection component's data to its defaults: no override package lists.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class BGSListForm;

// src: RTTI (BGSOverridePackCollection)
class BGSOverridePackCollection
{
public:
    virtual ~BGSOverridePackCollection();

    void FUN_140145a70();

    BGSListForm* spectatorOverRidePackList;
    BGSListForm* observeCorpseOverRidePackList;
    BGSListForm* guardWarnOverRidePackList;
    BGSListForm* enterCombatOverRidePackList;
    BGSListForm* followerCommandPackList;
    BGSListForm* elevatorOverRidePackList;
};

void BGSOverridePackCollection::FUN_140145a70()
{
    spectatorOverRidePackList = 0;
    observeCorpseOverRidePackList = 0;
    guardWarnOverRidePackList = 0;
    enterCombatOverRidePackList = 0;
    followerCommandPackList = 0;
    elevatorOverRidePackList = 0;
}
}   // namespace f4m_140145a70

// @f4 0x140145aa0
namespace f4m_140145aa0 {
// Does nothing (an empty override or callback).
void FUN_140145aa0()
{
}
}   // namespace f4m_140145aa0

// @f4 0x140145ab0
namespace f4m_140145ab0 {
// Copies the six override package lists of another override package collection.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;
class BGSListForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (BGSOverridePackCollection), members after CommonLibF4 FormComponents.h
class BGSOverridePackCollection : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    BGSListForm* spectatorOverRidePackList;       // 08
    BGSListForm* observeCorpseOverRidePackList;   // 10
    BGSListForm* guardWarnOverRidePackList;       // 18
    BGSListForm* enterCombatOverRidePackList;     // 20
    BGSListForm* followerCommandPackList;         // 28
    BGSListForm* elevatorOverRidePackList;        // 30
};

void BGSOverridePackCollection::CopyComponent(BaseFormComponent* copy)
{
    BGSOverridePackCollection* other = dynamic_cast<BGSOverridePackCollection*>(copy);
    if (other)
    {
        spectatorOverRidePackList = other->spectatorOverRidePackList;
        observeCorpseOverRidePackList = other->observeCorpseOverRidePackList;
        guardWarnOverRidePackList = other->guardWarnOverRidePackList;
        enterCombatOverRidePackList = other->enterCombatOverRidePackList;
        followerCommandPackList = other->followerCommandPackList;
        elevatorOverRidePackList = other->elevatorOverRidePackList;
    }
}
}   // namespace f4m_140145ab0

// @f4 0x140145cb0
namespace f4m_140145cb0 {
class TESForm {
public:
  virtual ~TESForm();
};
class BGSListForm : public TESForm {
public:
  char formData[24];
  TESForm **items;
  unsigned capacity;
  unsigned allocatorState;
  unsigned size;
  bool empty() const { return size == 0; }
  TESForm **begin() const { return empty() ? 0 : items; }
  TESForm **end() const { return empty() ? 0 : items + size; }
};
struct TESFile;
extern TESFile *FUN_140153690(TESForm *, int);
extern void FUN_1401549f0(unsigned &, TESFile *);
extern TESForm *FUN_140152c90(unsigned);
extern bool FUN_1404b0960(BGSListForm *, unsigned);
extern void FUN_140718fa0(TESForm *);
struct FormIterator {
  TESForm **p;
  FormIterator(TESForm **start) : p(start) {}
  TESForm *operator*() const { return *p; }
  void operator++() { ++p; }
  bool operator!=(const FormIterator &other) const { return p != other.p; }
};
inline void linkList(BGSListForm *&list, TESForm *owner, unsigned &id) {
  id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(list));
  if (id && owner) {
    FUN_1401549f0(id, FUN_140153690(owner, -1));
    list = dynamic_cast<BGSListForm *>(FUN_140152c90(id));
  }
}
inline void validateList(BGSListForm *&list) {
  if (list && !FUN_1404b0960(list, 82))
    list = 0;
}
struct BGSOverridePackCollection {
  virtual ~BGSOverridePackCollection();
  BGSListForm *lists[6];
  void InitComponent(TESForm *owner);
};
// src: RTTI BGSOverridePackCollection and the component initialization slot.
void BGSOverridePackCollection::InitComponent(TESForm *owner) {
  unsigned id;
  linkList(lists[0], owner, id);
  linkList(lists[1], owner, id);
  linkList(lists[2], owner, id);
  linkList(lists[3], owner, id);
  linkList(lists[4], owner, id);
  linkList(lists[5], owner, id);
  validateList(lists[0]);
  validateList(lists[1]);
  validateList(lists[2]);
  validateList(lists[3]);
  if (BGSListForm *list = lists[3]) {
    FormIterator first(list->begin()), last(list->end());
    for (; first != last; ++first)
      FUN_140718fa0(*first);
  }
  validateList(lists[4]);
  validateList(lists[5]);
}
}   // namespace f4m_140145cb0

// @f4 0x140145fb0
namespace f4m_140145fb0 {
// src: PC_PDB_2019 0x140145fb0
// static bool BGSOverridePackCollection::ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest)
// (Shared/FormComponents/BGSOverridePackCollection.cpp): every entry of the form list must be a package
// whose owner quest, when it has one, is the given quest.

class TESFile;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    enum { kInitialized = 1 << 3 };   // reasoned name: bit 3 of iFormFlags (references resolved)

    TESFile* GetFile(int aiIndex) const;
    bool GetInitialized() const { return (iFormFlags >> 3) & 1; }   // reasoned name
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);

    void* vtable;                     // 00
    void* SourceFiles;                // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

enum FORM_TYPE
{
    PACK_ID = 0x52,
    FLST_ID = 0x5e
};

// src: PC_PDB_2019 (BSTArray<TESForm*>, reduced)
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* begin() { T* p = 0; if (size) p = (T*)data; return p; }
    T* end() { T* p = 0; if (size) p = (T*)data + size; return p; }
};

// src: PC_PDB_2019 (BGSListForm, reduced)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> arrayOfForms;   // 20
};

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage : public TESForm
{
public:
    char m_unk20[0x70 - 0x20];
    union
    {
        TESForm* pOwnerQuest;           // 70, once the form is initialized
        unsigned int iOwnerQuestID;     // 70, while loading
    };
};

// src: PC_PDB_2019
class BGSOverridePackCollection
{
public:
    static bool ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest);
};

bool BGSOverridePackCollection::ValidPackListForQuestFilter(TESForm* apForm, __int64 apQuest)
{
    if (apForm) {
        if (apForm->cFormType == FLST_ID) {
            TESForm* pQuest = (TESForm*)apQuest;
            BGSListForm* pList = (BGSListForm*)apForm;
            bool bValid = true;
            for (TESForm** it = pList->arrayOfForms.begin(), **last = pList->arrayOfForms.end(); it != last; ++it) {
                TESForm* pForm = *it;
                if (!pForm || pForm->cFormType != PACK_ID) {
                    bValid = false;
                    break;
                }
                TESPackage* pPackage = (TESPackage*)pForm;
                if (pPackage->pOwnerQuest) {
                    if (pPackage->GetInitialized()) {
                        if (pPackage->pOwnerQuest->iFormID != pQuest->iFormID) {
                            bValid = false;
                            break;
                        }
                    } else {
                        unsigned int iQuestID = pPackage->iOwnerQuestID;
                        TESForm::AddCompileIndex(iQuestID, pPackage->GetFile(-1));
                        if (iQuestID != pQuest->iFormID) {
                            bValid = false;
                            break;
                        }
                    }
                }
            }
            return bValid;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140145fb0
