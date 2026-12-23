// src/f4staging/f4blk_142890000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x142895010
namespace f4m_142895010 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// One slot of the map; an unused slot has a null next.
struct MapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    MapEntry* next;
};

struct HashMap
{
    uint32_t pad00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeOffset;  // 0x0c
    uint8_t pad10[0x10];
    MapEntry* entries;    // 0x20

    void FUN_142895010();
};

void FUN_142895640(HashMap* map, MapEntry* entries, uint32_t key, MapEntry* source);

// Doubles the table (eight slots to start) and re-inserts every used slot.
void HashMap::FUN_142895010()
{
    uint32_t oldCapacity = capacity;
    MapEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    MapEntry* newEntries = (MapEntry*)GameHeapAllocate(sizeof(MapEntry) * newCapacity);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeOffset = newCapacity;
    if (newEntries)
    {
        for (uint32_t i = newCapacity; i != 0; --i)
        {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries)
    {
        MapEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
                FUN_142895640(this, entries, entry->key, entry);
            ++entry;
        }
        GameHeapFree(oldEntries);
    }
}
}   // namespace f4m_142895010

// @f4 0x142895110
namespace f4m_142895110 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct MapEntry {
    unsigned int hash;
};

struct MapBucket {
    MapEntry* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  FUN_141b0f450(void* lock, void* state);
void* FUN_141b0efd0(void* lock, unsigned long long size, void* a3, void* a4);
void  FUN_141b0f2e0(void* lock, void* data, unsigned int flags);
void  FUN_142895790(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void FUN_142895110(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    MapBucket* newTable = (MapBucket*)FUN_141b0efd0(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    FUN_142895790(self, self->buckets, s->entry->hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142895110

// @f4 0x142895210
namespace f4m_142895210 {
extern unsigned int DAT_1438cce00;      // pool state word
extern unsigned char DAT_1438cc980[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct MapEntry {
    unsigned int hash;
};

struct MapBucket {
    MapEntry* entry;
    MapBucket* next;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct HashMap {
    char pad0000[4];
    unsigned int bucketCount;   // 0x04
    unsigned int field8;        // 0x08
    unsigned int growAt;        // 0x0C
    char pad0010[0x10];
    MapBucket* buckets;         // 0x20
};

void  FUN_141b0f450(void* lock, void* state);
void* FUN_141b0efd0(void* lock, unsigned long long size, void* a3, void* a4);
void  FUN_141b0f2e0(void* lock, void* data, unsigned int flags);
void  FUN_142895920(HashMap* self, MapBucket* table, unsigned int hash,
                    MapBucket* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void FUN_142895210(HashMap* self)
{
    unsigned int oldCount = self->bucketCount;
    MapBucket* oldTable = self->buckets;
    unsigned int newCount;
    if (oldCount != 0) {
        newCount = oldCount + oldCount;
    } else {
        newCount = 8;
    }

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    MapBucket* newTable = (MapBucket*)FUN_141b0efd0(
        &DAT_1438cc980, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->bucketCount = newCount;
    self->field8 = newCount;
    self->buckets = newTable;
    self->growAt = newCount;

    if (newTable != NULL && newCount != 0) {
        MapBucket* slot = newTable;
        do {
            slot->next = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (oldTable != NULL) {
        MapBucket* s = oldTable;
        if (oldCount != 0) {
            while (oldCount != 0) {
                --oldCount;
                if (s->next != NULL) {
                    FUN_142895920(self, self->buckets, s->entry->hash, s);
                }
                ++s;
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, oldTable, 0);
    }
}
}   // namespace f4m_142895210

// @f4 0x142895360
namespace f4m_142895360 {
namespace BSGraphics
{
    class ComputeShader
    {
    public:
        uint32_t uiTechniqueID;     // 0x00: the map key
    };
}

namespace BSShaderTechniqueIDMap
{
    template <class K, class V>
    struct Traits
    {
    };

    struct StoragePolicy
    {
    };
}

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K GetKey() const { return value->uiTechniqueID; }

    V value;                        // 0x00
    BSTScatterTableEntry* pNext;    // 0x08: null when the slot is free
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef BSTScatterTableEntry<unsigned int, BSGraphics::ComputeShader*, BSShaderTechniqueIDMap::StoragePolicy> Entry;

    bool SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry);

    Entry* GetFreeEntry(Entry* apTable)
    {
        Entry* pFree = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                Entry* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pFree = pEntry;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    uint32_t uiPad00;           // 0x00
    uint32_t uiSize;            // 0x04
    uint32_t uiFree;            // 0x08
    uint32_t uiLastFree;        // 0x0c
    Entry* pEntryEnd;           // 0x10: chain terminator
};

// src: PC_PDB_2019 0x142895360
template <>
bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::ComputeShader*> >::SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry)
{
    if (apTable)
    {
        Entry* pBucket = &apTable[auiHashValue & (uiSize - 1)];
        if (!pBucket->pNext)
        {
            memcpy_s(pBucket, sizeof(Entry), apEntry, sizeof(Entry));
            pBucket->pNext = pEntryEnd;
            --uiFree;
            return true;
        }

        Entry* pFree = GetFreeEntry(apTable);
        Entry* pHome = &apTable[pBucket->GetKey() & (uiSize - 1)];
        if (pBucket == pHome)
        {
            memcpy_s(pFree, sizeof(Entry), apEntry, sizeof(Entry));
            pFree->pNext = pBucket->pNext;
            pBucket->pNext = pFree;
        }
        else
        {
            while (pHome->pNext != pBucket)
                pHome = pHome->pNext;
            memcpy_s(pFree, sizeof(Entry), pBucket, sizeof(Entry));
            pHome->pNext = pFree;
            memcpy_s(pBucket, sizeof(Entry), apEntry, sizeof(Entry));
            pBucket->pNext = pEntryEnd;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_142895360

// @f4 0x1428954f0
namespace f4m_1428954f0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_142894930(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool FUN_1428954f0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = FUN_142894930(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1428954f0

// @f4 0x142895640
namespace f4m_142895640 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_142894990(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool FUN_142895640(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = FUN_142894990(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142895640

// @f4 0x142895790
namespace f4m_142895790 {
struct Key_142895790
{
    uint32_t hash;
};

struct Entry_142895790
{
    Key_142895790* key;
    Entry_142895790* next;
};

struct Table_142895790
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry_142895790* sentinel;

    bool FUN_142895790(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool Table_142895790::FUN_142895790(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value)
{
    if (entries)
    {
        uint32_t mask = capacity - 1;
        Entry_142895790* entry = &entries[hash & mask];
        if (!entry->next)
        {
            memcpy_s(entry, 0x10, value, 0x10);
            entry->next = sentinel;
            --freeCount;
            return true;
        }

        Entry_142895790* freeEntry = 0;
        if (freeCount)
        {
            do
            {
                freeIndex = (freeIndex - 1) & mask;
                Entry_142895790* candidate = &entries[freeIndex];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --freeCount;
        }

        Entry_142895790* home = &entries[entry->key->hash & mask];
        if (entry == home)
        {
            memcpy_s(freeEntry, 0x10, value, 0x10);
            freeEntry->next = entry->next;
            entry->next = freeEntry;
            goto tail_p2;
        }

        Entry_142895790* prev = home;
        while (prev->next != entry)
            prev = prev->next;
        memcpy_s(freeEntry, 0x10, entry, 0x10);
        prev->next = freeEntry;
        memcpy_s(entry, 0x10, value, 0x10);
        entry->next = sentinel;
        tail_p2:
        return true;
    }
    return false;
}
}   // namespace f4m_142895790

// @f4 0x142895920
namespace f4m_142895920 {
struct Key_142895790
{
    uint32_t hash;
};

struct Entry_142895790
{
    Key_142895790* key;
    Entry_142895790* next;
};

struct Table_142895790
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry_142895790* sentinel;

    bool FUN_142895920(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool Table_142895790::FUN_142895920(Entry_142895790* entries, uint32_t hash, const Entry_142895790* value)
{
    if (entries)
    {
        uint32_t mask = capacity - 1;
        Entry_142895790* entry = &entries[hash & mask];
        if (!entry->next)
        {
            memcpy_s(entry, 0x10, value, 0x10);
            entry->next = sentinel;
            --freeCount;
            return true;
        }

        Entry_142895790* freeEntry = 0;
        if (freeCount)
        {
            do
            {
                freeIndex = (freeIndex - 1) & mask;
                Entry_142895790* candidate = &entries[freeIndex];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            --freeCount;
        }

        Entry_142895790* home = &entries[entry->key->hash & mask];
        if (entry == home)
        {
            memcpy_s(freeEntry, 0x10, value, 0x10);
            freeEntry->next = entry->next;
            entry->next = freeEntry;
            goto tail_p2;
        }

        Entry_142895790* prev = home;
        while (prev->next != entry)
            prev = prev->next;
        memcpy_s(freeEntry, 0x10, entry, 0x10);
        prev->next = freeEntry;
        memcpy_s(entry, 0x10, value, 0x10);
        entry->next = sentinel;
        tail_p2:
        return true;
    }
    return false;
}
}   // namespace f4m_142895920

// @f4 0x142895ab0
namespace f4m_142895ab0 {
struct Map_142895ab0 {
    char pad00[0x20];
    void* entries;  // 20
};
bool FUN_142892a50(Map_142895ab0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void FUN_142894e10(Map_142895ab0* map);

// Inserts the value under the key, growing the map (FUN_142894e10) until FUN_142892a50 succeeds.
bool FUN_142895ab0(Map_142895ab0* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = FUN_142892a50(map, map->entries, hash, key, value, &result))) {
        FUN_142894e10(map);
    }
    return inserted;
}
}   // namespace f4m_142895ab0

// @f4 0x142895b40
namespace f4m_142895b40 {
struct Map_142895b40 {
    char pad00[0x20];
    void* entries;  // 20
};
bool FUN_142892bc0(Map_142895b40* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void FUN_142894f10(Map_142895b40* map);

// Inserts the value under the key, growing the map (FUN_142894f10) until FUN_142892bc0 succeeds.
bool FUN_142895b40(Map_142895b40* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = FUN_142892bc0(map, map->entries, hash, key, value, &result))) {
        FUN_142894f10(map);
    }
    return inserted;
}
}   // namespace f4m_142895b40

// @f4 0x142895bd0
namespace f4m_142895bd0 {
struct Map_142895bd0 {
    char pad00[0x20];
    void* entries;  // 20
};
bool FUN_142892d30(Map_142895bd0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void FUN_142895010(Map_142895bd0* map);

// Inserts the value under the key, growing the map (FUN_142895010) until FUN_142892d30 succeeds.
bool FUN_142895bd0(Map_142895bd0* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = FUN_142892d30(map, map->entries, hash, key, value, &result))) {
        FUN_142895010(map);
    }
    return inserted;
}
}   // namespace f4m_142895bd0

// @f4 0x142895c60
namespace f4m_142895c60 {
struct Map_142895c60 {
    char pad00[0x20];
    void* entries;  // 20
};
bool FUN_142892ea0(Map_142895c60* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void FUN_142895110(Map_142895c60* map);

// Inserts the value under the key, growing the map (FUN_142895110) until FUN_142892ea0 succeeds.
bool FUN_142895c60(Map_142895c60* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = FUN_142892ea0(map, map->entries, hash, key, value, &result))) {
        FUN_142895110(map);
    }
    return inserted;
}
}   // namespace f4m_142895c60

// @f4 0x142895cf0
namespace f4m_142895cf0 {
struct Map_142895cf0 {
    char pad00[0x20];
    void* entries;  // 20
};
bool FUN_142893010(Map_142895cf0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void FUN_142895210(Map_142895cf0* map);

// Inserts the value under the key, growing the map (FUN_142895210) until FUN_142893010 succeeds.
bool FUN_142895cf0(Map_142895cf0* map, const uint32_t* key, void* value)
{
    uint32_t hash = *key;
    void* result;
    bool inserted;
    while (!(inserted = FUN_142893010(map, map->entries, hash, key, value, &result))) {
        FUN_142895210(map);
    }
    return inserted;
}
}   // namespace f4m_142895cf0

// @f4 0x142895e70
namespace f4m_142895e70 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* DAT_14309a278[];
void FUN_1428ce0b0(Object* apThis);

Object* FUN_142895e70(Object* apThis)
{
	FUN_1428ce0b0(apThis);
	apThis->pVtable = DAT_14309a278;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}
}   // namespace f4m_142895e70

// @f4 0x142895eb0
namespace f4m_142895eb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
    uint8_t pad38[0x2];
    unsigned short m3a; // +0x3a
    unsigned short m3c; // +0x3c
    uint8_t pad3e[0xa];
    Object4* m48; // +0x48
    uint8_t pad50[0x60];
    Object6* mb0; // +0xb0
    Object5* mb8; // +0xb8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_14309a278[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1428cd910(void*);
void FUN_1428ce190(void*);

void FUN_142895eb0(Object* apArg1)
{
    apArg1->m0 = DAT_14309a278;
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    void* value7 = apArg1->m48->m10;
    if (apArg1->m48->m10 != 0)
    {
        void* value3 = apArg1->m48->m10;
        FUN_1428cd910(apArg1->m48->m10);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value3, 0);
        value7 = value3;
    }
    void* value12 = apArg1->m48->m18;
    if (apArg1->m48->m18 != 0)
    {
        void* value8 = apArg1->m48->m18;
        FUN_1428cd910(apArg1->m48->m18);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, value8, 0);
        value12 = value8;
    }
    if (apArg1->mb8 != 0)
    {
        Object5* value13 = apArg1->mb8;
        long count0 = _InterlockedDecrement((long*)&apArg1->mb8->m8);
        if (count0 == 0)
        {
            value13->vf1();
        }
    }
    if (apArg1->mb0 != 0)
    {
        Object6* value15 = apArg1->mb0;
        if (_InterlockedDecrement((long*)&apArg1->mb0->m8) == 0)
        {
            value15->vf1();
        }
    }
    FUN_1428ce190(apArg1);
}
}   // namespace f4m_142895eb0
