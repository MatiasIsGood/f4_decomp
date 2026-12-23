// src/f4staging/f4blk_140170000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"

// @f4 0x14017e140
namespace f4m_14017e140 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14017e140(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14017e140(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_14017e140

// @f4 0x14017e1a0
namespace f4m_14017e1a0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14017e1a0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14017e1a0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_14017e1a0

// @f4 0x14017e200
namespace f4m_14017e200 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14017e200(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14017e200(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_14017e200

// @f4 0x14017e260
namespace f4m_14017e260 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14017e260(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14017e260(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_14017e260

// @f4 0x14017e310
namespace f4m_14017e310 {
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

    TableEntry* FUN_14017e310(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14017e310(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_14017e310

// @f4 0x14017e370
namespace f4m_14017e370 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e370
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e370* next;
};

struct HashMap_14017e370
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e370* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e370* entries;
};

bool FUN_14017e370(const HashMap_14017e370* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14017e370* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e370* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_14017e370

// @f4 0x14017e400
namespace f4m_14017e400 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e400
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e400* next;
};

struct HashMap_14017e400
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e400* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e400* entries;
};

bool FUN_14017e400(const HashMap_14017e400* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14017e400* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e400* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_14017e400

// @f4 0x14017e490
namespace f4m_14017e490 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e490
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e490* next;
};

struct HashMap_14017e490
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e490* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e490* entries;
};

bool FUN_14017e490(const HashMap_14017e490* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14017e490* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e490* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_14017e490

// @f4 0x14017e520
namespace f4m_14017e520 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_14017e520
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_14017e520* next;
};

struct HashMap_14017e520
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_14017e520* sentinel;
    uint64_t unk18;
    HashMapEntry_14017e520* entries;
};

bool FUN_14017e520(const HashMap_14017e520* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_14017e520* found = 0;
    if (a_map->entries) {
        const HashMapEntry_14017e520* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_14017e520

// @f4 0x14017e5b0
namespace f4m_14017e5b0 {
// Computes the hash of a 32-bit key into an out parameter.
extern void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool FUN_14017e5b0(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace f4m_14017e5b0

// @f4 0x14017e650
namespace f4m_14017e650 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14017e650
{
    uint64_t key;
    uint64_t value;
    HashEntry_14017e650* next;
};

struct HashMap_14017e650
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14017e650* sentinel;
    uint64_t unk18;
    HashEntry_14017e650* entries;
};

bool FUN_14017e650(HashMap_14017e650* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14017e650* found = nullptr;
    if (map->entries) {
        HashEntry_14017e650* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_14017e650

// @f4 0x14017e720
namespace f4m_14017e720 {
// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellBlocksMap*: the counts of a hash table.
struct UintBGSConstructCellBlocksMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellBlocksMapEntry* FUN_14017e720(UintBGSConstructCellBlocksMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellBlocksMapEntry* UintBGSConstructCellBlocksMapEntryKernel::FUN_14017e720(UintBGSConstructCellBlocksMapEntry* entries)
{
    UintBGSConstructCellBlocksMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e720

// @f4 0x14017e780
namespace f4m_14017e780 {
// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellSubBlocksMap*: the counts of a hash table.
struct UintBGSConstructCellSubBlocksMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellSubBlocksMapEntry* FUN_14017e780(UintBGSConstructCellSubBlocksMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellSubBlocksMapEntry* UintBGSConstructCellSubBlocksMapEntryKernel::FUN_14017e780(UintBGSConstructCellSubBlocksMapEntry* entries)
{
    UintBGSConstructCellSubBlocksMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e780

// @f4 0x14017e7e0
namespace f4m_14017e7e0 {
// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellsMap*: the counts of a hash table.
struct UintBGSConstructCellsMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellsMapEntry* FUN_14017e7e0(UintBGSConstructCellsMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellsMapEntry* UintBGSConstructCellsMapEntryKernel::FUN_14017e7e0(UintBGSConstructCellsMapEntry* entries)
{
    UintBGSConstructCellsMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e7e0

// @f4 0x14017e840
namespace f4m_14017e840 {
// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructFormsMap*: the counts of a hash table.
struct UintBGSConstructFormsMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructFormsMapEntry* FUN_14017e840(UintBGSConstructFormsMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructFormsMapEntry* UintBGSConstructFormsMapEntryKernel::FUN_14017e840(UintBGSConstructFormsMapEntry* entries)
{
    UintBGSConstructFormsMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e840

// @f4 0x14017e8a0
namespace f4m_14017e8a0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_14017e8a0(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_14017e8a0

// @f4 0x14017e8f0
namespace f4m_14017e8f0 {
// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;
};

// BSTScatterTableKernel for keys TESFile* and values BGSConstructFormsInFileMap*: the counts of a hash table.
struct TESFileBGSConstructFormsInFileMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFileBGSConstructFormsInFileMapEntry* FUN_14017e8f0(TESFileBGSConstructFormsInFileMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFileBGSConstructFormsInFileMapEntry* TESFileBGSConstructFormsInFileMapEntryKernel::FUN_14017e8f0(TESFileBGSConstructFormsInFileMapEntry* entries)
{
    TESFileBGSConstructFormsInFileMapEntry* entry = nullptr;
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
}   // namespace f4m_14017e8f0

// @f4 0x14017ea00
namespace f4m_14017ea00 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_14017ea00(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14017ea00

// @f4 0x14017ec00
namespace f4m_14017ec00 {
struct DispatchView14017ec00 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14017ec00* view, uint32_t index, uint32_t width);

void FUN_14017ec00(void* self, uint32_t index)
{
    DispatchView14017ec00 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14017ec00

// @f4 0x14017ec40
namespace f4m_14017ec40 {
// src: PDB 1.10.155

extern "C" void* DAT_142c49db8[];
extern "C" bool FUN_141b10d50(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);

struct LocalFunc_14017ec40 {
    void* vftable;
    void* allocator;
};

struct Elem_14017ec40 {
    uint32_t f00;
    uint32_t unk04;
    uint64_t f08;
    Elem_14017ec40() : f00(0), f08(0) {}
};

struct ScrapArr_14017ec40 {
    void* scrapHeap;
    Elem_14017ec40* pData;
    uint32_t uiCapacity;
    uint32_t unk14;
    uint32_t uiSize;

    bool InitialSetup_14017ec40(uint32_t initCap, uint32_t initSize);
};

bool ScrapArr_14017ec40::InitialSetup_14017ec40(uint32_t initCap, uint32_t initSize) {
    uiSize = 0;
    uint32_t allocCap = (initCap > initSize) ? initCap : initSize;
    LocalFunc_14017ec40 func;
    func.vftable = DAT_142c49db8;
    func.allocator = this;
    bool ok = FUN_141b10d50(&uiSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(Elem_14017ec40));
    if (ok && initSize) {
        Elem_14017ec40* p = pData;
        for (uint32_t i = 0; i < initSize; ++i) {
            ::new (&p[i]) Elem_14017ec40();
        }
        uiSize = initSize;
    }
    return ok;
}
}   // namespace f4m_14017ec40

// @f4 0x14017edb0
namespace f4m_14017edb0 {
// Does nothing (an empty override or callback).
void FUN_14017edb0()
{
}
}   // namespace f4m_14017edb0

// @f4 0x14017edc0
namespace f4m_14017edc0 {
// Does nothing (an empty override or callback).
void FUN_14017edc0()
{
}
}   // namespace f4m_14017edc0

// @f4 0x14017edd0
namespace f4m_14017edd0 {
// Does nothing (an empty override or callback).
void FUN_14017edd0()
{
}
}   // namespace f4m_14017edd0

// @f4 0x14017ede0
namespace f4m_14017ede0 {
// Does nothing (an empty override or callback).
void FUN_14017ede0()
{
}
}   // namespace f4m_14017ede0

// @f4 0x14017edf0
namespace f4m_14017edf0 {
// Does nothing (an empty override or callback).
void FUN_14017edf0()
{
}
}   // namespace f4m_14017edf0

// @f4 0x14017ee00
namespace f4m_14017ee00 {
void FUN_14017ee00()
{
}
}   // namespace f4m_14017ee00

// @f4 0x14017ee10
namespace f4m_14017ee10 {
struct Obj { char m_pad[1]; };
Obj* FUN_14017ee10(Obj* self) { return (Obj*)((char*)self + 0xfc0); }
}   // namespace f4m_14017ee10

// @f4 0x14017ee20
namespace f4m_14017ee20 {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_14017ee20(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_14017ee20

// @f4 0x14017ee30
namespace f4m_14017ee30 {
// Returns the object itself.
void* FUN_14017ee30(void* self) { return self; }
}   // namespace f4m_14017ee30

// @f4 0x14017ee40
namespace f4m_14017ee40 {
// Returns the object itself.
void* FUN_14017ee40(void* self) { return self; }
}   // namespace f4m_14017ee40

// @f4 0x14017ee50
namespace f4m_14017ee50 {
// Returns the object itself.
void* FUN_14017ee50(void* self) { return self; }
}   // namespace f4m_14017ee50

// @f4 0x14017ee60
namespace f4m_14017ee60 {
// Returns the object itself.
void* FUN_14017ee60(void* self) { return self; }
}   // namespace f4m_14017ee60

// @f4 0x14017ee70
namespace f4m_14017ee70 {
// Returns the object itself.
void* FUN_14017ee70(void* self) { return self; }
}   // namespace f4m_14017ee70

// @f4 0x14017ee80
namespace f4m_14017ee80 {
// Returns the object itself.
void* FUN_14017ee80(void* self) { return self; }
}   // namespace f4m_14017ee80

// @f4 0x14017ee90
namespace f4m_14017ee90 {
// Returns the object itself.
void* FUN_14017ee90(void* self) { return self; }
}   // namespace f4m_14017ee90

// @f4 0x14017eea0
namespace f4m_14017eea0 {
// Returns the object itself.
void* FUN_14017eea0(void* self) { return self; }
}   // namespace f4m_14017eea0

// @f4 0x14017eeb0
namespace f4m_14017eeb0 {
// Returns the object itself.
void* FUN_14017eeb0(void* self) { return self; }
}   // namespace f4m_14017eeb0

// @f4 0x14017eec0
namespace f4m_14017eec0 {
// Returns the object itself.
void* FUN_14017eec0(void* self) { return self; }
}   // namespace f4m_14017eec0

// @f4 0x14017eed0
namespace f4m_14017eed0 {
// Returns the object itself.
void* FUN_14017eed0(void* self) { return self; }
}   // namespace f4m_14017eed0

// @f4 0x14017eee0
namespace f4m_14017eee0 {
// Returns the object itself.
void* FUN_14017eee0(void* self) { return self; }
}   // namespace f4m_14017eee0

// @f4 0x14017eef0
namespace f4m_14017eef0 {
// src: reasoned name

extern unsigned char DAT_1436d8598[];

void* FUN_14017eef0()
{
    return DAT_1436d8598;
}
}   // namespace f4m_14017eef0

// @f4 0x14017ef00
namespace f4m_14017ef00 {
// src: reasoned name

extern unsigned char DAT_1436d8594[];

void* FUN_14017ef00()
{
    return DAT_1436d8594;
}
}   // namespace f4m_14017ef00

// @f4 0x14017ef10
namespace f4m_14017ef10 {
// src: reasoned name

extern unsigned char DAT_1436d8590[];

void* FUN_14017ef10()
{
    return DAT_1436d8590;
}
}   // namespace f4m_14017ef10

// @f4 0x14017ef20
namespace f4m_14017ef20 {
// src: reasoned name

extern unsigned char DAT_1436d858c[];

void* FUN_14017ef20()
{
    return DAT_1436d858c;
}
}   // namespace f4m_14017ef20

// @f4 0x14017ef30
namespace f4m_14017ef30 {
// src: reasoned name

extern unsigned char DAT_1436d8588[];

void* FUN_14017ef30()
{
    return DAT_1436d8588;
}
}   // namespace f4m_14017ef30

// @f4 0x14017ef40
namespace f4m_14017ef40 {
// src: reasoned name

extern unsigned char DAT_1436d859c[];

void* FUN_14017ef40()
{
    return DAT_1436d859c;
}
}   // namespace f4m_14017ef40

// @f4 0x14017ef50
namespace f4m_14017ef50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017ef50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef50

// @f4 0x14017ef60
namespace f4m_14017ef60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017ef60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef60

// @f4 0x14017ef70
namespace f4m_14017ef70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017ef70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef70

// @f4 0x14017ef80
namespace f4m_14017ef80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017ef80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef80

// @f4 0x14017ef90
namespace f4m_14017ef90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017ef90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017ef90

// @f4 0x14017efa0
namespace f4m_14017efa0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017efa0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efa0

// @f4 0x14017efb0
namespace f4m_14017efb0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017efb0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efb0

// @f4 0x14017efc0
namespace f4m_14017efc0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017efc0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efc0

// @f4 0x14017efd0
namespace f4m_14017efd0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017efd0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efd0

// @f4 0x14017efe0
namespace f4m_14017efe0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017efe0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017efe0

// @f4 0x14017eff0
namespace f4m_14017eff0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14017eff0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14017eff0
