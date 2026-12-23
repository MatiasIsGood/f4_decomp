// src/f4staging/f4blk_140240000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "MemoryManager.h"

// @f4 0x14024a140
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14024a140 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14024c230(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14024a140(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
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
                FUN_14024c230(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14024a140
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14024a250
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14024a250 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14024c380(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14024a250(unsigned char* table)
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
                FUN_14024c380(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14024a250
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14024a360
namespace f4m_14024a360 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

inline void EnsureMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}

// One slot of the hash set; a slot is free while its chain link is null.
struct HashEntry
{
    uint64_t key;
    HashEntry* chain;
};

struct HashSet
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* unk18;
    HashEntry* entries;

    void FUN_14024c4d0(HashEntry* table, uint32_t hash, HashEntry* source);
    void FUN_14024a360();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashSet::FUN_14024a360()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    EnsureMemoryManager();
    HashEntry* newEntries = static_cast<HashEntry*>(
        FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(HashEntry), 0, false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_14024c4d0(entries, hash, entry);
            }
            ++entry;
        }
        EnsureMemoryManager();
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14024a360

// @f4 0x14024a470
namespace f4m_14024a470 {
void FUN_14024a470(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14024a470

// @f4 0x14024a4d0
namespace f4m_14024a4d0 {
void FUN_14024a4d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14024a4d0

// @f4 0x14024a530
namespace f4m_14024a530 {
struct UnkMap_14024a530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14024a530
{
    uint64_t unk00;
    UnkMap_14024a530 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_14021f8e0(UnkMap_14024a530* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14024a530(UnkOwner_14024a530* a_this, const uint32_t* a_key)
{
    UnkMap_14024a530* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_14021f8e0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14024a530

// @f4 0x14024a590
namespace f4m_14024a590 {
uintptr_t FUN_14021f8e0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14024a590(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14021f8e0(self, a, b, c, scratch);
}
}   // namespace f4m_14024a590

// @f4 0x14024a5b0
namespace f4m_14024a5b0 {
uintptr_t FUN_14021f9b0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14024a5b0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14021f9b0(self, a, b, c, scratch);
}
}   // namespace f4m_14024a5b0

// @f4 0x14024a5d0
namespace f4m_14024a5d0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_14024a5d0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_14024a5d0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14024a5d0

// @f4 0x14024a670
namespace f4m_14024a670 {
void FUN_14024a690(void*, void*);

void* FUN_14024a670(void* apArg1, void* apArg2)
{
    FUN_14024a690(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_14024a670

// @f4 0x14024a690
namespace f4m_14024a690 {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* FUN_14024a690(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* end = position->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace f4m_14024a690

// @f4 0x14024a790
namespace f4m_14024a790 {
void FUN_14024a7f0(void* a, void* b, void* c, void* d);

void FUN_14024a790(void* a, void* b, void* c, void* d)
{
    if (b == c)
        return;
    FUN_14024a7f0(a, b, c, d);
    FUN_14024a7f0(a, c, b, d);
}
}   // namespace f4m_14024a790

// @f4 0x14024a7f0
namespace f4m_14024a7f0 {
// src: PC_PDB_2019 0x14024a7f0

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiStart);
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
};

namespace PowerUtils {
// One edge of the power grid: the node it leads to and the wire/connector that makes it.
struct GridConnection {
    GridConnection(unsigned int auiToNode, unsigned int auiConnection) : uiToNode(auiToNode), uiConnection(auiConnection) {}
    bool operator==(const GridConnection& a) const { return uiToNode == a.uiToNode && uiConnection == a.uiConnection; }

    unsigned int uiToNode;
    unsigned int uiConnection;
};
}

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection> {
    unsigned int operator()(const PowerUtils::GridConnection& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 (class name)
struct BSTScatterTableDefaultKVStorage {
};
// src: PC_PDB_2019 (class name)
struct BSTSetKeyValuePolicy {
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { pNext = 0; }
    const K& GetKey() const { return key; }

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class Storage>
struct BSTScatterTableEntry<K, K, Storage> {
    ~BSTScatterTableEntry() { pNext = 0; }
    const K& GetKey() const { return key; }

    K key;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public BSTScatterTableHeapAllocator<typename Traits::entry_type> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    unsigned int size() const { return this->uiCapacity - this->uiFree; }

    __forceinline entry_type* Find(entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        entry_type* pResult = 0;
        if (apEntries) {
            entry_type* p = &apEntries[auiHash & (this->uiCapacity - 1)];
            if (p && p->pNext) {
                do {
                    if (p->GetKey() == aKey) {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != this->pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(key_type aKey, mapped_type& aValue) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* p = Find(this->pEntries, uiHash, aKey);
        bool bFound = p != 0;
        if (bFound) {
            aValue = p->value;
        }
        return bFound;
    }

    __forceinline bool RemoveAt(key_type aKey)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        if (this->pEntries) {
            entry_type* pEntry = &this->pEntries[uiHash & (this->uiCapacity - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->GetKey() == aKey) {
                        entry_type* pNext = pEntry->pNext;
                        if (pNext == this->pSentinel) {
                            if (pPrev) {
                                pPrev->pNext = this->pSentinel;
                            }
                            pEntry->~entry_type();
                        } else {
                            pEntry->~entry_type();
                            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                            pNext->pNext = 0;
                        }
                        ++this->uiFree;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != this->pSentinel);
            }
        }
        return false;
    }

protected:
    ~BSTScatterTableBase();
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits> {
public:
    ~BSTScatterTable() {}
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
struct BSTDefaultScatterTable {
    typedef BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Type;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTScatterTableHeader, public Table<K, V>::Type {
};

// src: PC_PDB_2019 (class name)
template <class K, template <class> class Hash>
class BSTSet : public BSTScatterTableHeader,
               public BSTScatterTable<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, Hash<K>,
                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > {
public:
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

namespace PowerUtils {
// src: PC_PDB_2019 (class name)
class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> ConnectionSet;

private:
    void RemoveEdgeFromNode(TESObjectREFR* apFromNode, TESObjectREFR* apToNode, TESObjectREFR* apConnection);

public:
    BSTHashMap<unsigned int, ConnectionSet*, BSTDefaultScatterTable> AdjacencyMap;  // +0x00
    uint64_t LoadGameDataA[3];                                                        // +0x30 (BSTArray<GridSaveLoadData>)
    unsigned int LoadElement;                                                         // +0x48
    uint64_t CurrentlyPoweredA[3];                                                    // +0x50 (BSTArray<unsigned int>)
    float fCapacity;                                                                  // +0x68
    float fLoad;                                                                      // +0x6c
};

// src: PC_PDB_2019 0x14024a7f0
void PowerGrid::RemoveEdgeFromNode(TESObjectREFR* apFromNode, TESObjectREFR* apToNode, TESObjectREFR* apConnection)
{
    ConnectionSet* pConnections;
    if (AdjacencyMap.GetAt(apFromNode->iFormID, pConnections)) {
        if (pConnections) {
            GridConnection kConnection(apToNode->iFormID, apConnection ? apConnection->iFormID : 0);
            pConnections->RemoveAt(kConnection);
            if (pConnections->size() == 0) {
                delete pConnections;
                AdjacencyMap.RemoveAt(apFromNode->iFormID);
            }
        }
    }
}
}
}   // namespace f4m_14024a7f0

// @f4 0x14024aa30
namespace f4m_14024aa30 {
// Nested record holding the bucket table.  src: reasoned name — the table is read
// from +0x20 of the record that sits at +8 of the container.
struct SubOwner {
    uint8_t pad0[0x20];
    void* table;
};

// Container whose nested record is used for the lookup.  src: reasoned name.
struct LookupContainer {
    uint8_t pad0[8];
    SubOwner sub;
};

// Hashes a 64-bit key with a seed into a 64-bit result.  src: modding community.
void FUN_141b10830(uint64_t* hash, uint64_t value, uint32_t seed);

// Looks a key up in the table and writes the found entry to out.  src: reasoned name.
bool FUN_14021f9b0(void* owner, void* table, uint32_t hash, const uint64_t* key, void* out);

bool FUN_14024aa30(LookupContainer* self, const uint64_t* key)
{
    uint32_t out;
    uint64_t hash;
    SubOwner* sub = &self->sub;
    FUN_141b10830(&hash, *key, 0);
    return FUN_14021f9b0(sub, sub->table, (uint32_t)hash, key, &out);
}
}   // namespace f4m_14024aa30

// @f4 0x14024aa80
namespace f4m_14024aa80 {
struct SearchTree;

struct TreeEntry
{
    uint32_t key;
    uint32_t value;
};

struct TreeNode
{
    TreeEntry entries[6];
    TreeNode* children[7];
    uint32_t count;
};

void FUN_140243b90(SearchTree* tree, TreeNode* parent, TreeNode* child,
                    uint32_t* underflow, uint32_t index);

void FUN_14024aa80(SearchTree* tree, TreeNode* parent, TreeNode* node,
                    uint32_t* underflow, uint32_t index)
{
    const uint32_t newCount = node->count - 1;
    TreeNode* child = node->children[newCount + 1];
    if (child)
    {
        FUN_14024aa80(tree, parent, child, underflow, index);
        if (*underflow)
            return FUN_140243b90(tree, node, child, underflow, node->count);
    }
    else
    {
        node->children[newCount + 1] = parent->children[index + 1];
        memcpy_s(&parent->entries[index], sizeof(TreeEntry), &node->entries[newCount], sizeof(TreeEntry));
        memcpy_s(&parent->children[1] + index, sizeof(TreeNode*), &node->children[1] + newCount, sizeof(TreeNode*));
        node->count = newCount;
        *underflow = newCount < 3;
    }
}
}   // namespace f4m_14024aa80

// @f4 0x14024ab70
namespace f4m_14024ab70 {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024ab70(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void Workshop_DeletedItemInfoPtrArray::FUN_14024ab70(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(Workshop_DeletedItemInfo*));
    size -= count;
}
}   // namespace f4m_14024ab70

// @f4 0x14024abd0
namespace f4m_14024abd0 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024abd0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::FUN_14024abd0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
    size -= count;
}
}   // namespace f4m_14024abd0

// @f4 0x14024ac30
namespace f4m_14024ac30 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024ac30(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::FUN_14024ac30(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
    size -= count;
}
}   // namespace f4m_14024ac30

// @f4 0x14024ac90
namespace f4m_14024ac90 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024ac90(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::FUN_14024ac90(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
    size -= count;
}
}   // namespace f4m_14024ac90

// @f4 0x14024acf0
namespace f4m_14024acf0 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024acf0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::FUN_14024acf0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
    size -= count;
}
}   // namespace f4m_14024acf0

// @f4 0x14024ad50
namespace f4m_14024ad50 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024ad50(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::FUN_14024ad50(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
    size -= count;
}
}   // namespace f4m_14024ad50

// @f4 0x14024adb0
namespace f4m_14024adb0 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024adb0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::FUN_14024adb0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
    size -= count;
}
}   // namespace f4m_14024adb0

// @f4 0x14024ae10
namespace f4m_14024ae10 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024ae10(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::FUN_14024ae10(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
    size -= count;
}
}   // namespace f4m_14024ae10

// @f4 0x14024ae70
namespace f4m_14024ae70 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024ae70(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkPickRefUpdateEventPtrArray::FUN_14024ae70(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkPickRefUpdateEvent*));
    size -= count;
}
}   // namespace f4m_14024ae70

// @f4 0x14024aed0
namespace f4m_14024aed0 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024aed0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::FUN_14024aed0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
    size -= count;
}
}   // namespace f4m_14024aed0

// @f4 0x14024af30
namespace f4m_14024af30 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024af30(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::FUN_14024af30(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
    size -= count;
}
}   // namespace f4m_14024af30

// @f4 0x14024af90
namespace f4m_14024af90 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024af90(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::FUN_14024af90(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
    size -= count;
}
}   // namespace f4m_14024af90

// @f4 0x14024aff0
namespace f4m_14024aff0 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14024aff0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::FUN_14024aff0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
    size -= count;
}
}   // namespace f4m_14024aff0
