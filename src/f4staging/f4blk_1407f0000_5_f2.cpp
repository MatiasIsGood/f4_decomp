// src/f4staging/f4blk_1407f0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1407f51b0
namespace f4m_1407f51b0 {
// One entry of the value map (24 bytes): its key, value and chain link.
struct KeyedValueEntry {
    const void* key;          // 00
    float value;              // 08
    char unk0C[0x04];         // 0C
    KeyedValueEntry* next;    // 10
};

// The owner of the value map: the map's capacity, sentinel and entries.
struct KeyedValueOwner {
    char unk00[0x9C];             // 00
    uint32_t capacity;            // 9C
    char unkA0[0x08];             // A0
    KeyedValueEntry* sentinel;    // A8
    char unkB0[0x08];             // B0
    KeyedValueEntry* entries;     // B8
};

void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The map entry filed under a key, or NULL.
__forceinline KeyedValueEntry* KeyedValueFind(KeyedValueOwner* owner, const void* key)
{
    KeyedValueEntry* found = NULL;
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    KeyedValueEntry* entries = owner->entries;
    if (entries) {
        KeyedValueEntry* entry = &entries[hash & (owner->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != owner->sentinel);
        }
    }
    return found;
}

// src: reasoned name (a keyed value with a default; the real name is not known yet).
// The value filed under the key; when there is none (or it is zero), the value filed under no key, else zero.
float FUN_1407f51b0(KeyedValueOwner* owner, const void* key)
{
    float value = 0.0f;
    KeyedValueEntry* entry = KeyedValueFind(owner, key);
    if (entry) {
        value = entry->value;
        if (value != 0.0f) {
            return value;
        }
    }
    entry = KeyedValueFind(owner, NULL);
    if (entry) {
        return entry->value;
    }
    return value;
}
}   // namespace f4m_1407f51b0

// @f4 0x1407f52c0
namespace f4m_1407f52c0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

class TESQuest;

typedef BSTScatterTableTraits<TESQuest*, float, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<TESQuest*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, float,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    QuestHoursTraits;

// src: PC_PDB_2019 (BSTHashMap<TESQuest*, float, BSTDefaultScatterTable>; layout from the code)
struct QuestHoursMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<QuestHoursTraits> m_table;      // 08
};

// src: PC_PDB_2019
class BGSStoryManagerQuestNode
{
public:
    void SetQuestHoursUntilReset(TESQuest* apQuest, float afTime);

    uint8_t pad00[0x90];                            // BGSStoryManagerNodeBase, Children, PerQuestFlags
    QuestHoursMap PerQuestHoursUntilReset;          // 90
};

// src: PC_PDB_2019 0x1407f52c0
void BGSStoryManagerQuestNode::SetQuestHoursUntilReset(TESQuest* apQuest, float afTime)
{
    if (afTime != 0.0f)
        PerQuestHoursUntilReset.m_table.SetAt(apQuest, afTime);
    else
        PerQuestHoursUntilReset.m_table.Remove(apQuest);
}
}   // namespace f4m_1407f52c0
