// src/f4staging/f4blk_1405e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <string.h>
#include "TESForm.h"
#include "BSTArray.h"

// @f4 0x1405ec010
namespace f4m_1405ec010 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1405ec010(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1405ec010

// @f4 0x1405ec0d0
namespace f4m_1405ec0d0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1405ec0d0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1405ec0d0

// @f4 0x1405ec190
namespace f4m_1405ec190 {
class Sorter_1405ec190
{
public:
    void FUN_1405ec190(void* compare);

    char pad00[0x18];
    uint32_t size;              // 0x18
};

uint32_t FUN_1405e57e0(Sorter_1405ec190* array, void* compare, uint32_t low, uint32_t high);
void FUN_1405e5aa0(Sorter_1405ec190* array, void* compare, uint32_t low, uint32_t high);

void Sorter_1405ec190::FUN_1405ec190(void* compare)
{
    if (size > 1)
    {
        uint32_t high = size - 1;
        if (high != 0)
        {
            uint32_t pivot = FUN_1405e57e0(this, compare, 0, high);
            if (pivot != 0)
                FUN_1405e5aa0(this, compare, 0, pivot - 1);
            if (pivot < size - 1)
                FUN_1405e5aa0(this, compare, pivot + 1, high);
        }
    }
}
}   // namespace f4m_1405ec190

// @f4 0x1405ec210
namespace f4m_1405ec210 {
unsigned int FUN_1405e58d0(void* array, const void* functor, unsigned int low, unsigned int high);
void FUN_1405e5b30(void* array, const void* functor, unsigned int low, unsigned int high);

struct QuestArray
{
    char padding[0x18];
    unsigned int iSize;
};

// QuickSort<TESQuest *, QuestSorter, BSScrapArrayAllocator>  // src: PDB 1.10.155
void FUN_1405ec210(QuestArray* arArray, const void* arFunctor)
{
    unsigned int iSize = arArray->iSize;
    if (iSize > 1)
    {
        unsigned int last = iSize - 1;
        if (last != 0)
        {
            unsigned int pivot = FUN_1405e58d0(arArray, arFunctor, 0, last);
            if (pivot != 0)
                FUN_1405e5b30(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->iSize - 1)
                FUN_1405e5b30(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1405ec210

// @f4 0x1405ec290
namespace f4m_1405ec290 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1405e59a0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1405e5bc0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1405ec290(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1405e59a0(list, key, 0, last);
            if (found != 0) {
                FUN_1405e5bc0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1405e5bc0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1405ec290

// @f4 0x1405ec310
namespace f4m_1405ec310 {
uint64_t FUN_141b12c80(uint32_t);

uint64_t FUN_1405ec310(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t callResult1 = FUN_141b12c80(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    return value3 + (static_cast<uint64_t>(static_cast<uint32_t>(callResult1)) * 4);
}
}   // namespace f4m_1405ec310

// @f4 0x1405ec330
namespace f4m_1405ec330 {
struct Array_1405ec330 {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        uint32_t* m_o08_ptr;
        uint32_t m_o08_inline[2];
    };
    uint32_t m_o10;
};

extern void FUN_1405f66b0(Array_1405ec330* arr, uint32_t index, uint32_t count);

bool FUN_1405ec330(Array_1405ec330* arr, const uint32_t* val) {
    int32_t idx = -1;
    uint32_t count = arr->m_o10;
    for (uint32_t i = 0; i < count && idx == -1; ++i) {
        const uint32_t* data = (arr->m_o00 & 0x80000000) ? arr->m_o08_inline : arr->m_o08_ptr;
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    if (idx != -1) {
        FUN_1405f66b0(arr, static_cast<uint32_t>(idx), 1);
    }
    return idx != -1;
}
}   // namespace f4m_1405ec330

// @f4 0x1405ec3a0
namespace f4m_1405ec3a0 {
struct Array_1405ec330 {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        uint32_t* m_o08_ptr;
        uint32_t m_o08_inline[2];
    };
    uint32_t m_o10;
};

extern void FUN_1405f66b0(Array_1405ec330* arr, uint32_t index, uint32_t count);

bool FUN_1405ec3a0(Array_1405ec330* arr, const uint32_t* val) {
    int32_t idx = -1;
    uint32_t count = arr->m_o10;
    for (uint32_t i = 0; i < count && idx == -1; ++i) {
        const uint32_t* data = (arr->m_o00 & 0x80000000) ? arr->m_o08_inline : arr->m_o08_ptr;
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    if (idx != -1) {
        FUN_1405f66b0(arr, static_cast<uint32_t>(idx), 1);
    }
    return idx != -1;
}
}   // namespace f4m_1405ec3a0

// @f4 0x1405ec410
namespace f4m_1405ec410 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1405f3f40(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1405ec410(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1405ec410(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1405f3f40(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ec410

// @f4 0x1405ec580
namespace f4m_1405ec580 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1405f3fa0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1405ec580(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1405ec580(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1405f3fa0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ec580

// @f4 0x1405ec6f0
namespace f4m_1405ec6f0 {
struct HashEntry
{
    uint64_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1405f4000(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool FUN_1405ec6f0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = FUN_1405f4000(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1405ec6f0

// @f4 0x1405ec870
namespace f4m_1405ec870 {
void FUN_1405ebab0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1405ec870(void* first, void* second, void* third, void* fourth)
{
    FUN_1405ebab0(first, second, third, fourth, 1);
}
}   // namespace f4m_1405ec870

// @f4 0x1405ec890
namespace f4m_1405ec890 {
// Scatter table insert: hashes the key with CRC32, then keeps growing the table until the insert at that hash
// succeeds.

void FUN_141b10830(uint32_t& a_hash, uint64_t a_key, uint32_t a_seed);

struct KeyHash1405ec890
{
	uint32_t operator()(uint64_t a_key) const
	{
		uint32_t hash;
		FUN_141b10830(hash, a_key, 0);
		return hash;
	}
};

struct HashTableEntry1405ec890
{
	uint64_t key;  // 00
};

struct HashTable1405ec890
{
	bool FUN_1405ec410(HashTableEntry1405ec890* a_entries, uint32_t a_hash, const uint64_t& a_key,
		const void* a_value, const void* a_extra);
	void FUN_1405f61e0();
	void FUN_1405ec890(const uint64_t& a_key, const void* a_value, const void* a_extra);

	uint64_t unk00;                     // 00
	uint32_t capacity;                  // 08
	uint32_t freeCount;                 // 0C
	uint32_t freeOffset;                // 10
	uint32_t unk14;                     // 14
	HashTableEntry1405ec890* sentinel;  // 18
	HashTableEntry1405ec890* entries;   // 20
};

void HashTable1405ec890::FUN_1405ec890(const uint64_t& a_key, const void* a_value, const void* a_extra)
{
	uint32_t hash = KeyHash1405ec890()(a_key);
	while (!FUN_1405ec410(entries, hash, a_key, a_value, a_extra))
		FUN_1405f61e0();
}
}   // namespace f4m_1405ec890

// @f4 0x1405ec920
namespace f4m_1405ec920 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1405f62f0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1405ec580(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1405ec920(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405ec580(table, table->entries, keyHash, key, value, extra)) {
        FUN_1405f62f0(table);
    }
}
}   // namespace f4m_1405ec920

// @f4 0x1405ec9b0
namespace f4m_1405ec9b0 {
extern bool FUN_1405ec6f0(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_1405f6400(void* table);

void FUN_1405ec9b0(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_1405ec6f0(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_1405f6400(table);
    }
}
}   // namespace f4m_1405ec9b0

// @f4 0x1405eca50
namespace f4m_1405eca50 {
class SortedArray;
class SortedObject;

extern int32_t FUN_1405e7000(const SortedArray* entries, SortedObject* const& entry);
extern void FUN_1405f48a0(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t FUN_1405eca50(SortedArray* entries, SortedObject* const& entry)
{
    const int32_t index = FUN_1405e7000(entries, entry);
    if (index != -1)
        FUN_1405f48a0(entries, index, entry);
    return index;
}
}   // namespace f4m_1405eca50

// @f4 0x1405ecd30
namespace f4m_1405ecd30 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class Unknown1405ecd30Allocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405ecd30Functor {
    const void* const* vtable;
    Unknown1405ecd30Allocator* allocator;
};

// A quest.  src: RTTI (TESQuest is a TESForm)
class TESQuest : public TESForm {
};

class TESObjectREFR;

// Sets every field of a ConditionCheckParams to its default.  src: f4decomp_symbols.json
uint8_t* FUN_14072a720(uint8_t* fields) throw();

// What a condition is checked against.  src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    ConditionCheckParams() { FUN_14072a720(reinterpret_cast<uint8_t*>(this)); }

    void InitFromForm(const TESForm* form);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A BSTArray of the references a target points at.
class Unknown1405ecd30RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A target of a quest objective.  src: PC_PDB_2019 TESQuestTarget
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& quest, ConditionCheckParams* params, bool force);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    Unknown1405ecd30RefArray TargetA;
};

// An objective of a quest.  src: PC_PDB_2019 BGSQuestObjective
class BGSQuestObjective {
public:

    void FUN_1405ecd30(struct Unknown1405ecd30Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// A BSScrapArray of quest targets.
class Unknown1405ecd30Array : public Unknown1405ecd30Allocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown1405ecd30Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            TESQuestTarget** slot = static_cast<TESQuestTarget**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// Updates the targets of an objective and keeps the list of the ones that have something to point at.
struct Unknown1405ecd30Updater {
    void operator()(TESQuestTarget* target)
    {
        if (target && pObjective) {
            ConditionCheckParams params;
            params.InitFromForm(pQuest);
            if (pObjective->cState == 1) {
                target->UpdateTargetArray(*pQuest, &params, bForce);
                if (target->TargetA.size) {
                    if (rTargets.GetItemIndex(target) == (uint32_t)-1) {
                        rTargets.Add(target);
                    }
                    return;
                }
            }
            uint32_t index = rTargets.GetItemIndex(target);
            if (index != (uint32_t)-1) {
                rTargets.RemoveFast(index);
            }
        }
    }

    bool IsDone() const { return pObjective == nullptr; }


    Unknown1405ecd30Array& rTargets;
    const TESQuest* pQuest;
    const BGSQuestObjective* pObjective;
    bool bForce;
};

// Visits every target of the objective with the updater until it asks to stop (VisitTargets).
// src: PC_PDB_2019 0x1405ecd30
void BGSQuestObjective::FUN_1405ecd30(Unknown1405ecd30Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
        if (arFunc.IsDone()) {
            i = uiNumTargets;
        }
    }
}
}   // namespace f4m_1405ecd30

// @f4 0x1405ecf10
namespace f4m_1405ecf10 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405ecf10Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESQuest : public TESForm {
};

// The context a condition is evaluated in.  src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    ConditionCheckParams();
    void InitFromForm(const TESForm* form);

    void* pActionRef;
    void* pTargetRef;
    const TESQuest* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1405ecf10Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moved = count;
        uint32_t remaining = size - index - 1;
        if (remaining < moved) {
            moved = remaining;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class TESQuestTarget;

// The quest target's references.  src: PC_PDB_2019 TESQuestTarget
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& quest, ConditionCheckParams* params, bool forceRepath);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    BSTArray<void*> TargetA;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

class BGSQuestObjective;

// Collects the objective's targets that have references and drops the others.
// src: PC_PDB_2019 `anonymous-namespace'::TargetsUpdater<TESQuestTarget *,BSTArrayHeapAllocator>
struct TargetsUpdater {
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget)
    {
        if (apTarget && pObjective) {
            ConditionCheckParams paramdata;
            paramdata.InitFromForm(pQuest);
            if (ObjectiveState() == 1 && UpdateTarget(apTarget, &paramdata)) {

                if (TargetArray.GetItemIndex(apTarget) == (uint32_t)-1) {
                    TargetArray.Add(apTarget);
                }
            } else {
                uint32_t index = TargetArray.GetItemIndex(apTarget);
                if (index != (uint32_t)-1) {
                    TargetArray.RemoveFast(index, 1);
                }
            }
        }
        return pObjective ? BSContainer::kContinue : BSContainer::kStop;
    }
    // Refreshes the target's references; true when it has any.
    bool UpdateTarget(TESQuestTarget* apTarget, ConditionCheckParams* params)
    {
        apTarget->UpdateTargetArray(*pQuest, params, bForceRepath);
        return apTarget->TargetA.size != 0;
    }
    inline char ObjectiveState() const;

    BSTArray<TESQuestTarget*>& TargetArray;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    bool bForceRepath;
};

// A quest objective.  src: PC_PDB_2019 BGSQuestObjective
class BGSQuestObjective {
public:
    void VisitTargets(TargetsUpdater& arFunc);

    void* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    char cState;
    uint32_t uiFlags;
};

inline char TargetsUpdater::ObjectiveState() const
{
    return pObjective->cState;
}

// Hands every target to arFunc until it asks to stop.  src: PC_PDB_2019 0x1405ecf10
void BGSQuestObjective::VisitTargets(TargetsUpdater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        if (arFunc(pTargetsA[i]) == BSContainer::kStop) {
            i = uiNumTargets;
        }
    }
}
}   // namespace f4m_1405ecf10
