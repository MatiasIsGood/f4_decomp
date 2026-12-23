// src/f4staging/f4blk_140cb0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140cb9070
namespace f4m_140cb9070 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140cb9070(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cb9070(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb9070

// @f4 0x140cb90d0
namespace f4m_140cb90d0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140cb90d0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cb90d0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb90d0

// @f4 0x140cb9180
namespace f4m_140cb9180 {
struct ScatterEntry140cb9180 {
    BSFixedString* key;
    float value;
    ScatterEntry140cb9180* next;
};

struct ScatterTable140cb9180 {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    ScatterEntry140cb9180* sentinel;
    uint8_t pad18[0x8];
    ScatterEntry140cb9180* entries;
};

extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

template <typename Traits>
class BSTScatterTableBase {
public:
    bool GetAtImpl(BSFixedString const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140cb9180
bool BSTScatterTableBase<int>::GetAtImpl(BSFixedString const& aKey, float& aValue) const
{
    uint32_t hash;
    FUN_141b10830(&hash, (uint64_t)aKey.pData, 0);

    ScatterEntry140cb9180* result = 0;
    ScatterEntry140cb9180* entries = ((ScatterTable140cb9180*)this)->entries;
    if (entries) {
        ScatterEntry140cb9180* entry = &entries[hash & (((ScatterTable140cb9180*)this)->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key->pData == aKey.pData) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ((ScatterTable140cb9180*)this)->sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_140cb9180

// @f4 0x140cb9220
namespace f4m_140cb9220 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cb9220
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cb9220* next;
};

struct HashMap_140cb9220
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cb9220* sentinel;
    uint64_t unk18;
    HashMapEntry_140cb9220* entries;
};

bool FUN_140cb9220(const HashMap_140cb9220* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140cb9220* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cb9220* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cb9220

// @f4 0x140cb92b0
namespace f4m_140cb92b0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cb92b0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cb92b0* next;
};

struct HashMap_140cb92b0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cb92b0* sentinel;
    uint64_t unk18;
    HashMapEntry_140cb92b0* entries;
};

bool FUN_140cb92b0(const HashMap_140cb92b0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140cb92b0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cb92b0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cb92b0

// @f4 0x140cb9340
namespace f4m_140cb9340 {
// FUN_140cb9340: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cb9340
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140cb4890(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_140cb9340(const uint32_t& a_key, void* a_value);
};

void Table_140cb9340::FUN_140cb9340(const uint32_t& a_key, void* a_value)
{
	Table_140cb9340* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_140cb4890(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140cb9340

// @f4 0x140cb9390
namespace f4m_140cb9390 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140cb9390(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140cb9390

// @f4 0x140cb9420
namespace f4m_140cb9420 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140cb9420(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140cb9420

// @f4 0x140cb94c0
namespace f4m_140cb94c0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140cb94c0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140cb94c0* next;
};

struct HashMap_140cb94c0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140cb94c0* sentinel;
    uint64_t unk18;
    HashEntry_140cb94c0* entries;
};

bool FUN_140cb94c0(HashMap_140cb94c0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140cb94c0* found = nullptr;
    if (map->entries) {
        HashEntry_140cb94c0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140cb94c0

// @f4 0x140cb9560
namespace f4m_140cb9560 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140cb9560(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140cb9560

// @f4 0x140cb9630
namespace f4m_140cb9630 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_140cb2a20(char* table, void* key, void (*callback)());
extern void FUN_140cb9e00();
extern void* FUN_140cb7e50(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_140cb2db0(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_140cb9630(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_140cb2a20(&owner->table, key, FUN_140cb9e00);
    } else {
        entry = FUN_140cb7e50(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_140cb2db0(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_140cb9630

// @f4 0x140cb9700
namespace f4m_140cb9700 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140cb9700(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140cb9700(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_140cb9700

// @f4 0x140cb9760
namespace f4m_140cb9760 {
// BSTScatterTableEntry<uint, BGSCharacterMorph::Group*>: one slot of the hash table.
struct UintBGSCharacterMorph_GroupEntry {
    uint32_t key;
    void* value;
    UintBGSCharacterMorph_GroupEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCharacterMorph::Group*: the counts of a hash table.
struct UintBGSCharacterMorph_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCharacterMorph_GroupEntry* GetNewEntry(UintBGSCharacterMorph_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCharacterMorph_GroupEntry* UintBGSCharacterMorph_GroupEntryKernel::GetNewEntry(UintBGSCharacterMorph_GroupEntry* entries)
{
    UintBGSCharacterMorph_GroupEntry* entry = nullptr;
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
}   // namespace f4m_140cb9760

// @f4 0x140cb97c0
namespace f4m_140cb97c0 {
// BSTScatterTableEntry<uint, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct UintBGSCharacterTint_Template_GroupEntry {
    uint32_t key;
    void* value;
    UintBGSCharacterTint_Template_GroupEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct UintBGSCharacterTint_Template_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCharacterTint_Template_GroupEntry* GetNewEntry(UintBGSCharacterTint_Template_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCharacterTint_Template_GroupEntry* UintBGSCharacterTint_Template_GroupEntryKernel::GetNewEntry(UintBGSCharacterTint_Template_GroupEntry* entries)
{
    UintBGSCharacterTint_Template_GroupEntry* entry = nullptr;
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
}   // namespace f4m_140cb97c0

// @f4 0x140cb9820
namespace f4m_140cb9820 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* FUN_140cb9820(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::FUN_140cb9820(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb9820

// @f4 0x140cb9880
namespace f4m_140cb9880 {
struct HashEntry_140cb9880
{
    uint64_t value;     // 00
    HashEntry_140cb9880* next;    // 08
};

struct HashTable_140cb9880
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140cb9880* FUN_140cb9880(HashTable_140cb9880* table, HashEntry_140cb9880* entries)
{
    HashEntry_140cb9880* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140cb9880* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140cb9880

// @f4 0x140cb98d0
namespace f4m_140cb98d0 {
// BSTScatterTableEntry<BGSCharacterMorph::Group*, BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys BGSCharacterMorph::Group* and values BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* GetNewEntry(BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntryKernel::GetNewEntry(BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* entries)
{
    BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* entry = nullptr;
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
}   // namespace f4m_140cb98d0

// @f4 0x140cb9930
namespace f4m_140cb9930 {
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry {
    void* key;
    void* value;
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* next;
};

// BSTScatterTableKernel for keys BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>* and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* GetNewEntry(BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntryKernel::GetNewEntry(BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entries)
{
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entry = nullptr;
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
}   // namespace f4m_140cb9930

// @f4 0x140cb99b0
namespace f4m_140cb99b0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140cb99b0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140cb99b0

// @f4 0x140cb99d0
namespace f4m_140cb99d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140cb99d0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140cb99d0

// @f4 0x140cb99f0
namespace f4m_140cb99f0 {
void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

struct BSCStringHashPolicy {
    uint32_t operator()(const char* const& key) const;
};

// src: reasoned name (hashes a string key for a scatter table)
uint32_t BSCStringHashPolicy::operator()(const char* const& key) const
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}
}   // namespace f4m_140cb99f0

// @f4 0x140cb9c60
namespace f4m_140cb9c60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140cb9c60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140cb9c60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_140cb9c60

// @f4 0x140cb9d90
namespace f4m_140cb9d90 {
// Does nothing (an empty override or callback).
void FUN_140cb9d90()
{
}
}   // namespace f4m_140cb9d90

// @f4 0x140cb9da0
namespace f4m_140cb9da0 {
// Does nothing (an empty override or callback).
void FUN_140cb9da0()
{
}
}   // namespace f4m_140cb9da0

// @f4 0x140cb9db0
namespace f4m_140cb9db0 {
// Does nothing (an empty override or callback).
void FUN_140cb9db0()
{
}
}   // namespace f4m_140cb9db0

// @f4 0x140cb9dc0
namespace f4m_140cb9dc0 {
// Does nothing (an empty override or callback).
void FUN_140cb9dc0()
{
}
}   // namespace f4m_140cb9dc0

// @f4 0x140cb9dd0
namespace f4m_140cb9dd0 {
// Does nothing (an empty override or callback).
void FUN_140cb9dd0()
{
}
}   // namespace f4m_140cb9dd0

// @f4 0x140cb9de0
namespace f4m_140cb9de0 {
// Does nothing (an empty override or callback).
void FUN_140cb9de0()
{
}
}   // namespace f4m_140cb9de0

// @f4 0x140cb9df0
namespace f4m_140cb9df0 {
// Does nothing (an empty override or callback).
void FUN_140cb9df0()
{
}
}   // namespace f4m_140cb9df0

// @f4 0x140cb9e00
namespace f4m_140cb9e00 {
// Does nothing (an empty override or callback).
void FUN_140cb9e00()
{
}
}   // namespace f4m_140cb9e00

// @f4 0x140cb9e10
namespace f4m_140cb9e10 {
void* FUN_140cb9e10(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_140cb9e10

// @f4 0x140cb9e20
namespace f4m_140cb9e20 {
// Object holding a second part at offset 0x400.
struct LargeObject
{
    uint8_t pad000[0x400];
    uint8_t tail[1];  // 0x400

    uint8_t* FUN_140cb9e20();
};

// Returns the part that starts at offset 0x400.
uint8_t* LargeObject::FUN_140cb9e20()
{
    return tail;
}
}   // namespace f4m_140cb9e20

// @f4 0x140cb9e30
namespace f4m_140cb9e30 {
struct GetterTarget_140cb9e30
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
};

// Reads the 32-bit value at offset 0x3c.
int FUN_140cb9e30(const GetterTarget_140cb9e30* object)
{
    return object->unk3c;
}
}   // namespace f4m_140cb9e30

// @f4 0x140cb9e40
namespace f4m_140cb9e40 {
struct Stand {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;

    uint64_t* FUN_140cb9e40();
};

// Returns the address of the member at +0x30.
uint64_t* Stand::FUN_140cb9e40()
{
    return &unk30;
}
}   // namespace f4m_140cb9e40

// @f4 0x140cb9e50
namespace f4m_140cb9e50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* FUN_140cb9e50(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_140cb9e50

// @f4 0x140cb9e60
namespace f4m_140cb9e60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_140cb9e60(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_140cb9e60

// @f4 0x140cb9e70
namespace f4m_140cb9e70 {
struct FUN_140cb9e70_Struct {
    uint8_t unk00[0x698];
    void* unk698[0x1];
};

struct FUN_140cb9e70_Data {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void* FUN_140cb9e70(FUN_140cb9e70_Struct* self, int32_t index)
{
    void** array = (void**)self->unk698;
    void* ptr = array[index];

    if (ptr != nullptr)
    {
        FUN_140cb9e70_Data* data = (FUN_140cb9e70_Data*)ptr;
        return data->unk20;
    }

    return nullptr;
}
}   // namespace f4m_140cb9e70

// @f4 0x140cb9e90
namespace f4m_140cb9e90 {
// Per-sex face data attached to a race; pPresetNPCsA holds the chargen head presets. // src: PDB 1.10.155
struct FaceRelatedData // src: PDB 1.10.155
{
    void* unk00;
    void* unk08;
    void* unk10;
    FaceRelatedData* pPresetNPCsA; // 0x18
};

struct TESRace // src: PDB 1.10.155
{
    char unk000[0x698];
    FaceRelatedData* pFaceRelatedData[2]; // 0x698
};

// TESRace::QAvailableHeadPresets -- returns the head preset list for a sex. // src: PDB 1.10.155
FaceRelatedData* __fastcall FUN_140cb9e90(TESRace* thisPtr, int aeSex)
{
    FaceRelatedData* result = thisPtr->pFaceRelatedData[aeSex];
    if (result != nullptr)
        return result->pPresetNPCsA;
    return result;
}
}   // namespace f4m_140cb9e90

// @f4 0x140cb9eb0
namespace f4m_140cb9eb0 {
struct Obj { char m_pad[1]; };
Obj* FUN_140cb9eb0(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace f4m_140cb9eb0

// @f4 0x140cb9ec0
namespace f4m_140cb9ec0 {
// The object this getter reads.
struct UnkObject_140cb9ec0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
};

int32_t FUN_140cb9ec0(UnkObject_140cb9ec0 *object)
{
    return object->unk0c;
}
}   // namespace f4m_140cb9ec0

// @f4 0x140cb9ed0
namespace f4m_140cb9ed0 {
// The record the owner below points to at +0x90; a 32-bit value at +0x10.
struct LinkedRecord_140cb9ed0
{
	void* unk00;
	void* unk08;
	unsigned int m_value;  // 10
};

// An object pointing to a record at +0x90 (its earlier fields are not known here).
struct RecordHolder_140cb9ed0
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
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	LinkedRecord_140cb9ed0* m_record;  // 90

	unsigned int FUN_140cb9ed0() const;
};

// The 32-bit value at +0x10 of the linked record.
unsigned int RecordHolder_140cb9ed0::FUN_140cb9ed0() const
{
	return m_record->m_value;
}
}   // namespace f4m_140cb9ed0

// @f4 0x140cb9ee0
namespace f4m_140cb9ee0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_140cb9ee0(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_140cb9ee0

// @f4 0x140cb9ef0
namespace f4m_140cb9ef0 {
// Stand-in for the block this accessor reads a counter from.
struct CounterBlock
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    int unk28;
};

int FUN_140cb9ef0(CounterBlock *self)
{
    return self->unk28;
}
}   // namespace f4m_140cb9ef0

// @f4 0x140cb9f00
namespace f4m_140cb9f00 {
class NiAVObject {
public:
    bool FUN_140cb9f00();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_140cb9f00()
{
    return flags == 0;
}
}   // namespace f4m_140cb9f00

// @f4 0x140cb9f10
namespace f4m_140cb9f10 {
struct ObjectWithValue20 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  uint32_t value20;
};

// src: reasoned name: reads the 32-bit value at offset 0x20.
uint32_t ReadValue20(const ObjectWithValue20 *object) {
  return object->value20;
}
}   // namespace f4m_140cb9f10

// @f4 0x140cb9f20
namespace f4m_140cb9f20 {
// TESRace::FaceRelatedData  // src: PDB 1.10.155
struct FaceRelatedData
{
    void* pTintingTemplate;
    void* pFaceDetailsTextureSetsA; // src: PDB 1.10.155
};

// TESRace  // src: PDB 1.10.155
struct TESRace
{
    char pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2]; // src: PDB 1.10.155
};

// TESRace::QFaceDetailsTextureSets  // src: PDB 1.10.155
FaceRelatedData* FUN_140cb9f20(TESRace* aThis, int aeSex)
{
    FaceRelatedData* result = aThis->pFaceRelatedData[aeSex];
    if (result != nullptr)
        return (FaceRelatedData*)result->pFaceDetailsTextureSetsA;
    return result;
}
}   // namespace f4m_140cb9f20

// @f4 0x140cb9f40
namespace f4m_140cb9f40 {
// An object with a flag byte at +0x1E (its earlier fields are not known here).
struct FlaggedObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	int unk18;
	short unk1C;
	unsigned char m_flags;  // 1E

	bool FUN_140cb9f40() const;
};

// Tests flag bit 1.
bool FlaggedObject::FUN_140cb9f40() const
{
	return (m_flags & 2) > 0;
}
}   // namespace f4m_140cb9f40

// @f4 0x140cb9f50
namespace f4m_140cb9f50 {
struct UnkObject_140cb9f50
{
    void* unk00;
};

// Returns the pointer stored in the object's first slot.
void* FUN_140cb9f50(UnkObject_140cb9f50* object)
{
    return object->unk00;
}
}   // namespace f4m_140cb9f50

// @f4 0x140cb9f60
namespace f4m_140cb9f60 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140cb9f60(void* object)
{
    return object;
}
}   // namespace f4m_140cb9f60

// @f4 0x140cb9f70
namespace f4m_140cb9f70 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140cb9f70(void* object)
{
    return object;
}
}   // namespace f4m_140cb9f70

// @f4 0x140cb9f80
namespace f4m_140cb9f80 {
// Returns its argument unchanged.
void *FUN_140cb9f80(void *value)
{
    return value;
}
}   // namespace f4m_140cb9f80

// @f4 0x140cb9f90
namespace f4m_140cb9f90 {
void* FUN_140cb9f90(void* value)
{
    return value;
}
}   // namespace f4m_140cb9f90

// @f4 0x140cb9fa0
namespace f4m_140cb9fa0 {
void* FUN_140cb9fa0(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fa0

// @f4 0x140cb9fb0
namespace f4m_140cb9fb0 {
void* FUN_140cb9fb0(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fb0

// @f4 0x140cb9fc0
namespace f4m_140cb9fc0 {
__int64 FUN_140cb9fc0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140cb9fc0

// @f4 0x140cb9fd0
namespace f4m_140cb9fd0 {
void* FUN_140cb9fd0(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fd0

// @f4 0x140cb9fe0
namespace f4m_140cb9fe0 {
void* FUN_140cb9fe0(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fe0

// @f4 0x140cb9ff0
namespace f4m_140cb9ff0 {
void* FUN_140cb9ff0(void* value)
{
    return value;
}
}   // namespace f4m_140cb9ff0
