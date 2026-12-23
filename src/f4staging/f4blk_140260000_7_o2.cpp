// src/f4staging/f4blk_140260000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140267170
namespace f4m_140267170 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

extern Object2* DAT_145b5be58;
extern __declspec(thread) int DAT_146a8c9c0;
extern unsigned char DAT_142c556f0[];
void FUN_14010a0a0();

Object* FUN_140267170(Object* apID, void* abValue, unsigned char apArg1)
{
    apID->m10 = abValue;
    apID->m8 = 0;
    (*(unsigned char*)&apID->m8) = apArg1;
    apID->m0 = DAT_142c556f0;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->vf1(apID);
    DAT_146a8c9c0 = value;
    return apID;
}
}   // namespace f4m_140267170

// @f4 0x140267230
namespace f4m_140267230 {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class RefObj_140364e60
{
public:
    virtual ~RefObj_140364e60();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry_140364e60
{
    void* key;
    RefObj_140364e60* value;
    Entry_140364e60* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table_140364e60
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry_140364e60* pTable;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_140267860(Entry_140364e60* apEntry, RefObj_140364e60** apValue);
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);
void FUN_141b0f2e0(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void FUN_140267230(Table_140364e60* apThis)
{
    if (apThis->pTable)
    {
        Entry_140364e60* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                FUN_140267860(pEntry, &pEntry->value);
                RefObj_140364e60* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace f4m_140267230

// @f4 0x140267390
namespace f4m_140267390 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_140267390(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_140267390

// @f4 0x1402673d0
namespace f4m_1402673d0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1402673d0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1402673d0

// @f4 0x140267450
namespace f4m_140267450 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);
void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned);

class TESObjectCELL;

namespace NVFlex {
struct DebrisNode {
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // offset 8
};
} // namespace NVFlex

template <class T>
struct NiPointer {
    T* m_pObject;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
};

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : TStorage<TKey, TValue> {
    BSTScatterTableEntry* pNext;
};

typedef NiPointer<NVFlex::DebrisNode> DebrisNodePointer;
typedef BSTScatterTableDefaultKVStorage<TESObjectCELL*, DebrisNodePointer> DebrisNodeStorage;
typedef BSTScatterTableEntry<TESObjectCELL*, DebrisNodePointer, BSTScatterTableDefaultKVStorage> DebrisNodeEntry;

// BSTScatterTableEntry<TESObjectCELL *,NiPointer<NVFlex::DebrisNode>,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
DebrisNodeEntry* FUN_140267450(DebrisNodeEntry* entry, int flags)
{
    entry->pNext = nullptr;

    NVFlex::DebrisNode* object = entry->Value.m_pObject;
    if (object != nullptr && _InterlockedDecrement(&object->m_uiRefCount) == 0)
        object->DeleteThis();

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entry, false);
    }

    return entry;
}
}   // namespace f4m_140267450

// @f4 0x1402674c0
namespace f4m_1402674c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140266210(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1402674c0(void* object, uint32_t flags)
{
    FUN_140266210(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1402674c0

// @f4 0x140267530
namespace f4m_140267530 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>>
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140267530(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryAllocator::FUN_140267530(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry), 0, false);
}
}   // namespace f4m_140267530

// @f4 0x1402675b0
namespace f4m_1402675b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402675b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402675b0

// @f4 0x140267610
namespace f4m_140267610 {
uint64_t FUN_1403b30f0();

uint64_t FUN_140267610()
{
    const uint64_t callResult1 = FUN_1403b30f0();
    if (!(callResult1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x132);
        if (!(static_cast<uint16_t>(4) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x20);
            return value4;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140267610

// @f4 0x140267650
namespace f4m_140267650 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_140266b50(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_140266b50(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_140267650(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140267650

// @f4 0x1402676b0
namespace f4m_1402676b0 {
struct Entry_1402676b0
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry_1402676b0* next;            // 0x10: null when the slot is empty
};

struct Table_1402676b0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_1402676b0* sentinel;        // 0x10
};

// Finds the entry for the key in the hashed bucket chain, or null.
Entry_1402676b0* FUN_1402676b0(Table_1402676b0* table, Entry_1402676b0* entries, uint32_t hash, const uint64_t* key)
{
    Entry_1402676b0* result = 0;
    if (entries)
    {
        Entry_1402676b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1402676b0

// @f4 0x140267710
namespace f4m_140267710 {
struct MapEntry;
struct MapValue;

// Checksum of a 64-bit key.
void FUN_141b10830(uint32_t* checksum, uint64_t key, uint32_t seed);

// Hash map keyed by 64-bit values.
struct KeyedMap
{
    uint64_t reserved00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t reserved14;
    MapEntry* sentinel;
    MapEntry* entries;

    bool FUN_140266b50(MapEntry* table, uint32_t hash, const uint64_t& key, MapValue* value);
    bool FUN_140267710(const uint64_t& key, MapValue* value);
};

// Inserts or replaces the value stored under key.
bool KeyedMap::FUN_140267710(const uint64_t& key, MapValue* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return FUN_140266b50(entries, hash, key, value);
}
}   // namespace f4m_140267710

// @f4 0x140267770
namespace f4m_140267770 {
// BSTScatterTableEntry<TESObjectCELL*, NiPointer<NVFlex::DebrisNode>>: one slot of the hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntry {
    void* key;
    void* value;
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* next;
};

// BSTScatterTableKernel for keys TESObjectCELL* and values NiPointer<NVFlex::DebrisNode>: the counts of a hash table.
struct TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* FUN_140267770(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* TESObjectCELLNiPointerNVFlex_DebrisNodeEntryKernel::FUN_140267770(TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entries)
{
    TESObjectCELLNiPointerNVFlex_DebrisNodeEntry* entry = nullptr;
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
}   // namespace f4m_140267770

// @f4 0x1402677d0
namespace f4m_1402677d0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_1402677d0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402677d0

// @f4 0x140267860
namespace f4m_140267860 {
void FUN_140267860()
{
}
}   // namespace f4m_140267860

// @f4 0x140267870
namespace f4m_140267870 {
void* FUN_140267870(void* value)
{
    return value;
}
}   // namespace f4m_140267870

// @f4 0x140267880
namespace f4m_140267880 {
void* FUN_140267880(void* value)
{
    return value;
}
}   // namespace f4m_140267880

// @f4 0x140267890
namespace f4m_140267890 {
// src: reasoned name

extern unsigned char DAT_1436de2b8[];

void* FUN_140267890()
{
    return DAT_1436de2b8;
}
}   // namespace f4m_140267890

// @f4 0x1402678a0
namespace f4m_1402678a0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402678a0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402678a0

// @f4 0x1402678b0
namespace f4m_1402678b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402678b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402678b0

// @f4 0x1402678c0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402678c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140267a00(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1402678c0(unsigned char* table)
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
                FUN_140267a00(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402678c0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140267a00
namespace f4m_140267a00 {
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

extern HashEntry* FUN_140267770(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140267a00(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140267770(table, entries);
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
}   // namespace f4m_140267a00

// @f4 0x140267b50
namespace f4m_140267b50 {
struct HashMap_140267b50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140266da0(HashMap_140267b50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402678c0(HashMap_140267b50* map);

void FUN_140267b50(HashMap_140267b50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140266da0(map, map->entries, keyHash, key, value, &result))
        FUN_1402678c0(map);
}
}   // namespace f4m_140267b50

// @f4 0x140267cd0
namespace f4m_140267cd0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140267cd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140267cd0

// @f4 0x140267d20
namespace f4m_140267d20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140267d20(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140267d20
