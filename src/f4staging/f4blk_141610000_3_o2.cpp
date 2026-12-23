// src/f4staging/f4blk_141610000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1416131d0
namespace f4m_1416131d0 {
class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
    void Slerp(float, const NiQuaternion&, const NiQuaternion&);
};

extern NiQuaternion DAT_143848c00;
extern float DAT_142c48d60;
extern float DAT_142c4b18c;

extern "C" float FUN_141c94520(unsigned short);

template<class T>
class BSTInterpolatorData
{
public:
    uintptr_t InterpolatorDataA;
    unsigned int uiSize;
};

struct SlerpCalculationPolicy
{
};

// src: PC_PDB_2019 0x1416131d0
void BSLinearInterpolate(const BSTInterpolatorData<NiQuaternion>& arData, float afTime, NiQuaternion& arOutData, const SlerpCalculationPolicy& arFunctor)
{
    unsigned char flag = *(const unsigned char*)&arData;
    unsigned int count = arData.uiSize;
    float time = afTime;
    unsigned char invFlag = (unsigned char)~flag;
    unsigned int extra = (unsigned int)(invFlag & 1);
    if (count <= extra)
        return;

    uintptr_t base = arData.InterpolatorDataA & ~uintptr_t(1);
    uintptr_t timeBase = base + ((uint64_t)count << 4);
    float first;
    if (!(flag & 1) && count)
        first = FUN_141c94520(*(const unsigned short*)timeBase);
    else
        first = 0.0f;

    float last;
    if (arData.uiSize)
    {
        uintptr_t lastBase = (arData.InterpolatorDataA & ~uintptr_t(1)) + ((uint64_t)arData.uiSize << 4);
        last = FUN_141c94520(*(const unsigned short*)(lastBase + (uint64_t)(arData.uiSize - 1) * 2));
    }
    else
        last = 0.0f;

    if (time > last)
        time = last;
    else if (!(time >= first))
        time = first;

    bool found = false;
    unsigned int index = 0;
    float endTime = 0.0f;
search_loop:
    if (index >= arData.uiSize)
        goto search_done;
    endTime = FUN_141c94520(*(const unsigned short*)(timeBase + (uint64_t)index * 2));
    found = endTime >= time;
    ++index;
    if (!found)
        goto search_loop;
search_done:

    if (found)
    {
        --index;
        if (index == 0 && !(flag & 1))
        {
            const NiQuaternion* source;
            unsigned char localFlag = *(const unsigned char*)&arData;
            unsigned char invertedFlag = (unsigned char)~localFlag;
            unsigned int required = (unsigned int)(invertedFlag & 1);
            if (arData.uiSize > required)
                source = (const NiQuaternion*)(arData.InterpolatorDataA & ~uintptr_t(1));
            else
                source = &DAT_143848c00;
            arOutData.m_fW = source->m_fW;
            arOutData.m_fX = source->m_fX;
            arOutData.m_fY = source->m_fY;
            arOutData.m_fZ = source->m_fZ;
        }
        else
        {
            float fraction = DAT_142c48d60;
            float startTime = 0.0f;
            if (index)
                startTime = FUN_141c94520(*(const unsigned short*)(timeBase + (uint64_t)(index - 1) * 2));
            float delta = endTime - startTime;
            if (delta > DAT_142c4b18c)
                fraction = (time - startTime) / delta;

            uintptr_t localBase = arData.InterpolatorDataA & ~uintptr_t(1);
            const NiQuaternion* from;
            if (index == 0)
                from = &DAT_143848c00;
            else
                from = (const NiQuaternion*)localBase + (index - 1);
            const NiQuaternion* to = (const NiQuaternion*)localBase + index;
            arOutData.Slerp(fraction, *from, *to);
        }
    
    }
    else
    {
        const NiQuaternion* source;
        unsigned char localFlag = *(const unsigned char*)&arData;
        unsigned char invertedFlag = (unsigned char)~localFlag;
        unsigned int required = (unsigned int)(invertedFlag & 1);
        if (arData.uiSize > required)
        {
            unsigned int lastIndex = arData.uiSize - 1;
            source = (const NiQuaternion*)(arData.InterpolatorDataA & ~uintptr_t(1)) + lastIndex;
        }
        else
            source = &DAT_143848c00;
        arOutData.m_fW = source->m_fW;
        arOutData.m_fX = source->m_fX;
        arOutData.m_fY = source->m_fY;
        arOutData.m_fZ = source->m_fZ;
    
    }

}
}   // namespace f4m_1416131d0

// @f4 0x1416134a0
namespace f4m_1416134a0 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry1416134a0
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry1416134a0* next;
};

struct ScatterTable1416134a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1416134a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_1416134a0(ScatterTable1416134a0* table, ScatterTableEntry1416134a0* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1416134a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1416134a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1416134a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1416134a0

// @f4 0x1416135f0
namespace f4m_1416135f0 {
struct StringPoolEntry;

struct FixedString
{
    StringPoolEntry* entry;
};

FixedString* FUN_141b41d70(FixedString* destination, const FixedString& source);

struct NamedWeight
{
    float weight;
    FixedString name;
};

struct NamedWeightArray
{
    const void* allocator;
    NamedWeight* entries;
};

void FUN_1416135f0(NamedWeightArray* array, uint32_t startIndex, uint32_t count,
                   float weight, const FixedString& name)
{
    NamedWeight* current = array->entries + startIndex;
    if (count)
    {
        size_t remaining = count;
        do
        {
            if (current)
            {
                current->weight = weight;
                FUN_141b41d70(&current->name, name);
            }
            ++current;
        } while (--remaining);
    }
}
}   // namespace f4m_1416135f0

// @f4 0x141613930
namespace f4m_141613930 {
struct SortedEntryCompare {};

struct SortedEntryList;

uint32_t FUN_141612d80(SortedEntryList* list, SortedEntryCompare& compare, uint32_t lo, uint32_t hi);  // partition
void FUN_141612ed0(SortedEntryList* list, SortedEntryCompare& compare, uint32_t lo, uint32_t hi);      // quicksort

// A list with an 8-byte header and a BSTArray of entries, kept sorted in place.
struct SortedEntryList {
    void* header;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;


    void QuickSort(SortedEntryCompare& compare, uint32_t lo, uint32_t hi)
    {
        if (lo < hi) {
            uint32_t pivot = FUN_141612d80(this, compare, lo, hi);
            if (pivot > lo)
                FUN_141612ed0(this, compare, lo, pivot - 1);
            if (pivot < base.size - 1)
                FUN_141612ed0(this, compare, pivot + 1, hi);
        }
    }

    void Sort(SortedEntryCompare& compare)
    {
        if (base.size > 1)
            QuickSort(compare, 0, base.size - 1);
    }
};

struct SortedEntryGroup {
    char data[0x50];
    SortedEntryList list;
};

struct SortedEntryGroupIterator {
    SortedEntryGroupIterator(SortedEntryGroup* p) : p(p) {}
    bool operator!=(const SortedEntryGroupIterator& other) const { return p != other.p; }
    void operator++() { ++p; }
    SortedEntryGroup& operator*() const { return *p; }
    SortedEntryGroup* p;
};

struct SortedEntryGroupArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SortedEntryGroupIterator begin() const
    {
        return SortedEntryGroupIterator(base.size == 0 ? 0 : static_cast<SortedEntryGroup*>(allocator.data));
    }
    SortedEntryGroupIterator end() const
    {
        return SortedEntryGroupIterator(base.size == 0 ? 0 : static_cast<SortedEntryGroup*>(allocator.data) + base.size);
    }
};

struct SortedEntryGroupOwner {
    void* vtable;
    SortedEntryGroupArray groups;

    int SortAll();
};

// src: reasoned name (sorts the entry list of every group; always succeeds)
int SortedEntryGroupOwner::SortAll()
{
    SortedEntryCompare compare;
    for (SortedEntryGroup& group : groups) {
        group.list.Sort(compare);
    }
    return 1;
}
}   // namespace f4m_141613930

// @f4 0x1416139f0
namespace f4m_1416139f0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1416139f0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1416139f0

// @f4 0x141613a60
namespace f4m_141613a60 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_141613a60(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_141613a60

// @f4 0x141613ad0
namespace f4m_141613ad0 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool FUN_141613ad0(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_141613ad0

// @f4 0x141613b40
namespace f4m_141613b40 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool FUN_141613b40(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_141613b40

// @f4 0x141613bb0
namespace f4m_141613bb0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141613bb0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_141613bb0(HashTableHeader_141613bb0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141613bb0

// @f4 0x141613c20
namespace f4m_141613c20 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_141613c20
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_141613c20(HashTableHeader_141613c20* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141613c20

// @f4 0x141613c90
namespace f4m_141613c90 {
struct FixedStringLookupValue {
    const char* data;
};

struct FixedStringLookupEntry {
    FixedStringLookupValue key;
    FixedStringLookupValue value;
    FixedStringLookupEntry* next;
};

struct FixedStringLookupTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t unknown08;
    uint32_t unknown0c;
    FixedStringLookupEntry* chainEnd;
};

void FUN_141b41ed0(FixedStringLookupValue* destination, const FixedStringLookupValue* source);

// src: reasoned name from locating the interned string key and copying the value.
bool FindFixedStringScatterValue(const FixedStringLookupTable* table, const FixedStringLookupEntry* entries,
                                 uint32_t hash, const FixedStringLookupValue& key, FixedStringLookupValue& value)
{
    const FixedStringLookupEntry* match = nullptr;
    if (entries) {
        const FixedStringLookupEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            const char* searchKey = key.data;
            do {
                if (entry->key.data == searchKey) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }

    const bool found = match != nullptr;
    if (found) {
        FUN_141b41ed0(&value, &match->value);
    }
    return found;
}
}   // namespace f4m_141613c90

// @f4 0x141613d00
namespace f4m_141613d00 {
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

void FUN_141613d00(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141613d00

// @f4 0x141613dc0
namespace f4m_141613dc0 {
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
void FUN_141613dc0(Container* container, void (*callback)(Slot*, void**), bool release)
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
}   // namespace f4m_141613dc0

// @f4 0x141613e80
namespace f4m_141613e80 {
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
void FUN_141613e80(Container* container, void (*callback)(Slot*, void**), bool release)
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
}   // namespace f4m_141613e80

// @f4 0x141613f40
namespace f4m_141613f40 {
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
void FUN_141613f40(Container* container, void (*callback)(Slot*, void**), bool release)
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
}   // namespace f4m_141613f40
