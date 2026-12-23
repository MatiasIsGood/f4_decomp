// src/f4staging/f4blk_1405c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1405c9080
namespace f4m_1405c9080 {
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

void FUN_1405c9080(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1405c9080

// @f4 0x1405c9140
namespace f4m_1405c9140 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_1405c9140(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1405c9140

// @f4 0x1405c9200
namespace f4m_1405c9200 {
// src: RTTI
class BGSColorForm : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSColorForm; returns whether the read worked.
bool FUN_1405c9200(Reader* reader, BGSColorForm** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSColorForm*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1405c9200

// @f4 0x1405c9260
namespace f4m_1405c9260 {
// src: RTTI
class BGSHeadPart : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSHeadPart; returns whether the read worked.
bool FUN_1405c9260(Reader* reader, BGSHeadPart** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSHeadPart*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1405c9260

// @f4 0x1405c92c0
namespace f4m_1405c92c0 {
// src: RTTI
class BGSOutfit : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSOutfit; returns whether the read worked.
bool FUN_1405c92c0(Reader* reader, BGSOutfit** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSOutfit*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1405c92c0

// @f4 0x1405c9320
namespace f4m_1405c9320 {
struct LoadBuffer;

// Texture set form.  src: RTTI
class BGSTextureSet : public TESForm
{
public:
};

bool FUN_140d06bc0(LoadBuffer* buffer, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form ID from the save and resolves it to a texture set (null when it is not one); returns whether the read worked.
bool FUN_1405c9320(LoadBuffer* buffer, BGSTextureSet** textureSet)
{
    uint32_t formID = 0;
    bool read = FUN_140d06bc0(buffer, &formID);
    *textureSet = dynamic_cast<BGSTextureSet*>(FUN_140152c90(formID));
    return read;
}
}   // namespace f4m_1405c9320

// @f4 0x1405c9380
namespace f4m_1405c9380 {
// src: RTTI
class TESClass : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESClass; returns whether the read worked.
bool FUN_1405c9380(Reader* reader, TESClass** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESClass*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1405c9380

// @f4 0x1405c93e0
namespace f4m_1405c93e0 {
// src: RTTI
class TESRace : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESRace; returns whether the read worked.
bool FUN_1405c93e0(Reader* reader, TESRace** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESRace*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1405c93e0

// @f4 0x1405c9440
namespace f4m_1405c9440 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1405c4590(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1405c4660(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1405c9440(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1405c4590(list, context, 0, last);
            if (pivot != 0)
                FUN_1405c4660(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1405c4660(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1405c9440

// @f4 0x1405c9590
namespace f4m_1405c9590 {
void FUN_14030c030(void* self, void** out);

void FUN_1405c9590(void* self, void* dest)
{
    void* result = 0;
    FUN_14030c030(self, &result);
    *(void**)dest = result;
}
}   // namespace f4m_1405c9590

// @f4 0x1405c95c0
namespace f4m_1405c95c0 {
void FUN_14030c030(void* self, void** out);

void FUN_1405c95c0(void* self, void* dest)
{
    void* result = 0;
    FUN_14030c030(self, &result);
    *(void**)dest = result;
}
}   // namespace f4m_1405c95c0

// @f4 0x1405c95f0
namespace f4m_1405c95f0 {
void FUN_14030c030(void* self, void** out);

void FUN_1405c95f0(void* self, void* dest)
{
    void* result = 0;
    FUN_14030c030(self, &result);
    *(void**)dest = result;
}
}   // namespace f4m_1405c95f0

// @f4 0x1405c9710
namespace f4m_1405c9710 {
struct PointerArray_1405c9710
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

// Removes the first occurrence of the item, keeping the order; true when it was found.
bool FUN_1405c9710(PointerArray_1405c9710* array, void* const* item)
{
    uint32_t count = array->base.size;
    int index = -1;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i] == *item)
            index = i;
    }
    if (index != -1)
    {
        if (count == 1)
        {
            if (array->data)
                array->base.size = 0;
        }
        else
        {
            array->base.MoveItems(array->data, index, index + 1, count - index - 1, sizeof(void*));
            --array->base.size;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405c9710

// @f4 0x1405c97b0
namespace f4m_1405c97b0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1405c97b0(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405c97b0

// @f4 0x1405c9850
namespace f4m_1405c9850 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool FUN_1405c9850(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_1405c9850

// @f4 0x1405c98d0
namespace f4m_1405c98d0 {
struct ScatterEntry_1405c98d0 {
    uint64_t key;
    uint64_t value;
    ScatterEntry_1405c98d0* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry_1405c98d0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1405c98d0;
extern ScatterEntry_1405c98d0* FUN_1405d00a0(ScatterTable_1405c98d0* table, ScatterEntry_1405c98d0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1405c98d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1405c98d0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1405c98d0* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, uint64_t* outOld);
};

bool ScatterTable_1405c98d0::InsertEntry(ScatterEntry_1405c98d0* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, uint64_t* outOld) {
    bool result = false;
    if (entries) {
        ScatterEntry_1405c98d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1405c98d0* cur = entry;
            do {
                if (cur->key == *key) {
                    *outOld = cur->value;
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1405c98d0* freeEntry = FUN_1405d00a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1405c98d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1405c98d0), entry, sizeof(ScatterEntry_1405c98d0));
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
}   // namespace f4m_1405c98d0

// @f4 0x1405c9a50
namespace f4m_1405c9a50 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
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

extern HashEntry* FUN_1405cff30(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1405c9a50(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1405cff30(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
}   // namespace f4m_1405c9a50

// @f4 0x1405c9d70
namespace f4m_1405c9d70 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* FUN_1405cffe0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1405c9d70(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1405cffe0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1405c9d70

// @f4 0x1405c9ee0
namespace f4m_1405c9ee0 {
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

extern "C" ScatterTableEntry* FUN_1405d0040(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_1405c9ee0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_1405c9ee0(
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
                ScatterTableEntry* freeEntry = FUN_1405d0040(this, entries);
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
}   // namespace f4m_1405c9ee0
