// src/f4staging/f4blk_142890000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142892020
namespace f4m_142892020 {
extern void* DAT_146732e10;
extern void* DAT_146732e18;
extern void* DAT_146732e20;
extern void* DAT_146732e28;
extern void* DAT_146732e30;

int FUN_142892020()
{
    DAT_146732e10 = 0;
    DAT_146732e18 = 0;
    DAT_146732e20 = 0;
    DAT_146732e28 = 0;
    DAT_146732e30 = 0;
    return 0;
}
}   // namespace f4m_142892020

// @f4 0x142892050
namespace f4m_142892050 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142892690(void*);

void FUN_142892050(Object* apArg1)
{
    FUN_142892690(&apArg1->m8);
}
}   // namespace f4m_142892050

// @f4 0x142892060
namespace f4m_142892060 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142892750(void*);

void FUN_142892060(Object* apArg1)
{
    FUN_142892750(&apArg1->m8);
}
}   // namespace f4m_142892060

// @f4 0x142892070
namespace f4m_142892070 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142892810(void*);

void FUN_142892070(Object* apArg1)
{
    FUN_142892810(&apArg1->m8);
}
}   // namespace f4m_142892070

// @f4 0x142892080
namespace f4m_142892080 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1428928d0(void*);

void FUN_142892080(Object* apArg1)
{
    FUN_1428928d0(&apArg1->m8);
}
}   // namespace f4m_142892080

// @f4 0x142892090
namespace f4m_142892090 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_142892990(void*);

void FUN_142892090(Object* apArg1)
{
    FUN_142892990(&apArg1->m8);
}
}   // namespace f4m_142892090

// @f4 0x1428920a0
namespace f4m_1428920a0 {
void FUN_142892690();

void FUN_1428920a0(void)
{
    FUN_142892690();
    return;
}
}   // namespace f4m_1428920a0

// @f4 0x1428920b0
namespace f4m_1428920b0 {
// src: PC_PDB_2019 0x1428920b0
namespace BSGraphics {
    class DomainShader;
}

namespace BSContainer {
    template <class Key, class Value>
    class HashMapDeleter;
}

namespace BSShaderTechniqueIDMap {
    template <class Key, class Value>
    struct Traits;
}

template <class Traits>
class BSTScatterTableBase
{
protected:
    template <class Functor>
    void ClearEachImpl(Functor& aFunctor, bool abFreeMemory);

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x1428920b0
template <>
template <>
void BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::DomainShader*> >::
    ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*> >(
        BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*>& aFunctor, bool abFreeMemory)
{
    KillTable(aFunctor, abFreeMemory);
}
}   // namespace f4m_1428920b0

// @f4 0x1428920c0
namespace f4m_1428920c0 {
void FUN_142892810();

void FUN_1428920c0(void)
{
    FUN_142892810();
    return;
}
}   // namespace f4m_1428920c0

// @f4 0x1428920d0
namespace f4m_1428920d0 {
void FUN_1428928d0();

void FUN_1428920d0(void)
{
    FUN_1428928d0();
    return;
}
}   // namespace f4m_1428920d0

// @f4 0x1428920e0
namespace f4m_1428920e0 {
void FUN_142892990();

void FUN_1428920e0(void)
{
    FUN_142892990();
    return;
}
}   // namespace f4m_1428920e0

// @f4 0x1428920f0
namespace f4m_1428920f0 {
void FUN_142892690(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void FUN_1428920f0(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      FUN_142892690((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_1428920f0

// @f4 0x142892110
namespace f4m_142892110 {
void FUN_142892750(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void FUN_142892110(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      FUN_142892750((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892110

// @f4 0x142892130
namespace f4m_142892130 {
void FUN_142892810(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void FUN_142892130(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      FUN_142892810((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892130

// @f4 0x142892150
namespace f4m_142892150 {
void FUN_1428928d0(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void FUN_142892150(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      FUN_1428928d0((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892150

// @f4 0x142892170
namespace f4m_142892170 {
void FUN_142892990(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void FUN_142892170(__int64 a0, unsigned char a1)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, a1, v1002, v1003, a0);
      FUN_142892990((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace f4m_142892170

// @f4 0x142892190
namespace f4m_142892190 {
struct HashEntry_142892190 {
    uint32_t* key;                      
    HashEntry_142892190* next;          
};

struct HashTable_142892190 {
    uint32_t unk00;                     
    uint32_t bucketCount;               
    uint32_t unk08;                     
    uint32_t unk0c;                     
    HashEntry_142892190* end;           
};

bool FUN_142892190(HashTable_142892190* table, HashEntry_142892190* buckets, uint32_t hash, uint32_t* key, uint32_t** out)
{
    HashEntry_142892190* found = 0;
    if (buckets != 0) {
        HashEntry_142892190* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (*entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->key;
    return ok;
}
}   // namespace f4m_142892190

// @f4 0x1428921f0
namespace f4m_1428921f0 {
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = nullptr;
        if (buckets) {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool FUN_1428921f0(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::FUN_1428921f0(HashEntry* buckets, uint32_t hash, const uint32_t& key, void*& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    const bool found = entry != nullptr;
    if (found) {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_1428921f0

// @f4 0x142892260
namespace f4m_142892260 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_142892260(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_142892260

// @f4 0x1428922d0
namespace f4m_1428922d0 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_1428922d0 {
	uint32_t* key;              // 00
	HashEntry_1428922d0* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_1428922d0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_1428922d0* buckets; // 20
};

typedef void (*EntryCallback_1428922d0)(uint32_t* value, uint32_t** key);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void FUN_1428922d0(HashTable_1428922d0* table, EntryCallback_1428922d0 callback, bool freeBuckets)
{
	HashEntry_1428922d0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				callback(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_1428922d0

// @f4 0x142892390
namespace f4m_142892390 {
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

void FUN_142892390(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_142892390

// @f4 0x142892450
namespace f4m_142892450 {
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

void FUN_142892450(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_142892450

// @f4 0x142892510
namespace f4m_142892510 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_142892510 {
	uint32_t* key;              // 00
	HashEntry_142892510* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_142892510 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892510* buckets; // 20
};

typedef void (*EntryCallback_142892510)(uint32_t* value, uint32_t** key);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void FUN_142892510(HashTable_142892510* table, EntryCallback_142892510 callback, bool freeBuckets)
{
	HashEntry_142892510* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				callback(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892510

// @f4 0x1428925d0
namespace f4m_1428925d0 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_1428925d0 {
	uint32_t* key;              // 00
	HashEntry_1428925d0* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_1428925d0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_1428925d0* buckets; // 20
};

typedef void (*EntryCallback_1428925d0)(uint32_t* value, uint32_t** key);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void FUN_1428925d0(HashTable_1428925d0* table, EntryCallback_1428925d0 callback, bool freeBuckets)
{
	HashEntry_1428925d0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t* key = entry->key;
				uint32_t value = *key;
				callback(&value, &key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_1428925d0

// @f4 0x142892690
namespace f4m_142892690 {
struct ResourceKey;
struct KeyPool;
extern KeyPool DAT_1461e0900;
void FUN_141d11140(KeyPool* pool, ResourceKey* key);

struct ResourceEntry
{
    ResourceKey* key;
    void* occupancy;

    void Clear()
    {
        if (occupancy)
        {
            FUN_141d11140(&DAT_1461e0900, key);
            occupancy = 0;
        }
    }
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    ResourceEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

void FUN_142892690(ResourceTable* table, void* allocatorContext, bool releaseStorage)
{
    ResourceEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            }
            while (remaining);
        }

        if (releaseStorage)
        {
            ResourceEntry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->available = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_142892690

// @f4 0x142892750
namespace f4m_142892750 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_142892750 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_142892750* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_142892750 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892750* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_1461e0900;

void FUN_141d10bc0(uint8_t* owner, void* value);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void FUN_142892750(HashTable_142892750* table, void* unused, bool freeBuckets)
{
	HashEntry_142892750* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				FUN_141d10bc0(&DAT_1461e0900, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892750

// @f4 0x142892810
namespace f4m_142892810 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_142892810 {
	void* key;                  // 00
	void* value;                // 08
	HashEntry_142892810* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_142892810 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892810* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_1461e0900;

void FUN_141d10a10(uint8_t* owner, void* value);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void FUN_142892810(HashTable_142892810* table, void* unused, bool freeBuckets)
{
	HashEntry_142892810* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				FUN_141d10a10(&DAT_1461e0900, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892810

// @f4 0x1428928d0
namespace f4m_1428928d0 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_1428928d0 {
	void* key;                  // 00
	HashEntry_1428928d0* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_1428928d0 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_1428928d0* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_1461e0900;

void FUN_141d10f10(uint8_t* owner, void* key);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void FUN_1428928d0(HashTable_1428928d0* table, void* unused, bool freeBuckets)
{
	HashEntry_1428928d0* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				FUN_141d10f10(&DAT_1461e0900, entry->key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_1428928d0

// @f4 0x142892990
namespace f4m_142892990 {
struct OwnedObject;

// One chained hash-table slot.  src: reasoned name
struct HashEntry_142892990 {
	void* key;                  // 00
	HashEntry_142892990* next;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable_142892990 {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry_142892990* buckets; // 20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint8_t DAT_1461e0900;

void FUN_141d10860(uint8_t* owner, void* key);
void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void FUN_142892990(HashTable_142892990* table, void* unused, bool freeBuckets)
{
	HashEntry_142892990* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				FUN_141d10860(&DAT_1461e0900, entry->key);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (DAT_1438cce00 != 2)
				FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
			FUN_141b0f2e0(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace f4m_142892990

// @f4 0x142892a50
namespace f4m_142892a50 {
struct KeyObj_142892a50 {
    uint32_t key;
};

struct ScatterEntry_142892a50 {
    KeyObj_142892a50* value;
    ScatterEntry_142892a50* next;

    void Set(KeyObj_142892a50* const& newValue, ScatterEntry_142892a50* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142892a50;
extern ScatterEntry_142892a50* FUN_1428948e0(ScatterTable_142892a50* table, ScatterEntry_142892a50* entries);

struct ScatterTable_142892a50 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892a50* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry_142892a50* entries, uint32_t hash, const uint32_t* key, KeyObj_142892a50* const* value);
};

bool ScatterTable_142892a50::InsertEntry(ScatterEntry_142892a50* entries, uint32_t hash, const uint32_t* key, KeyObj_142892a50* const* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892a50* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892a50* cur = entry;
            do {
                if (cur->value->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142892a50* freeEntry = FUN_1428948e0(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892a50* home = &entries[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892a50), entry, sizeof(ScatterEntry_142892a50));
                        home->next = freeEntry;
                        entry->Set(*value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892a50

// @f4 0x142892bc0
namespace f4m_142892bc0 {
struct ScatterEntry_142892bc0 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_142892bc0* next;
};

struct ScatterTable_142892bc0;
extern ScatterEntry_142892bc0* FUN_142894930(ScatterTable_142892bc0* table, ScatterEntry_142892bc0* entries);

struct ScatterTable_142892bc0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892bc0* sentinel;

    static void SetEntry(ScatterEntry_142892bc0* entry, const uint32_t* key, const uint64_t* value, ScatterEntry_142892bc0* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry_142892bc0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable_142892bc0::InsertEntry(ScatterEntry_142892bc0* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892bc0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, key, value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892bc0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142892bc0* freeEntry = FUN_142894930(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892bc0* home = &entries[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, key, value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry_142892bc0* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892bc0), entry, sizeof(ScatterEntry_142892bc0));
                        prev->next = freeEntry;
                        SetEntry(entry, key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892bc0

// @f4 0x142892d30
namespace f4m_142892d30 {
struct ScatterEntry_142892d30 {
    uint32_t key;
    uint64_t value;
    ScatterEntry_142892d30* next;
};

struct ScatterTable_142892d30;
extern ScatterEntry_142892d30* FUN_142894990(ScatterTable_142892d30* table, ScatterEntry_142892d30* entries);

struct ScatterTable_142892d30 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892d30* sentinel;

    static void SetEntry(ScatterEntry_142892d30* entry, const uint32_t* key, const uint64_t* value, ScatterEntry_142892d30* next) {
        entry->key = *key;
        entry->value = *value;
        entry->next = next;
    }

    bool InsertEntry(ScatterEntry_142892d30* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable_142892d30::InsertEntry(ScatterEntry_142892d30* entries, uint32_t hash, const uint32_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892d30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            SetEntry(entry, key, value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892d30* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142892d30* freeEntry = FUN_142894990(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892d30* home = &entries[entry->key & (capacity - 1)];
                    if (entry == home) {
                        SetEntry(freeEntry, key, value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        ScatterEntry_142892d30* prev = home;
                        while (prev->next != entry) {
                            prev = prev->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892d30), entry, sizeof(ScatterEntry_142892d30));
                        prev->next = freeEntry;
                        SetEntry(entry, key, value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892d30

// @f4 0x142892ea0
namespace f4m_142892ea0 {
struct KeyObj_142892ea0 {
    uint32_t key;
};

struct ScatterEntry_142892ea0 {
    KeyObj_142892ea0* value;
    ScatterEntry_142892ea0* next;

    void Set(KeyObj_142892ea0* const& newValue, ScatterEntry_142892ea0* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142892ea0;
extern ScatterEntry_142892ea0* FUN_1428949f0(ScatterTable_142892ea0* table, ScatterEntry_142892ea0* entries);

struct ScatterTable_142892ea0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142892ea0* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry_142892ea0* entries, uint32_t hash, const uint32_t* key, KeyObj_142892ea0* const* value);
};

bool ScatterTable_142892ea0::InsertEntry(ScatterEntry_142892ea0* entries, uint32_t hash, const uint32_t* key, KeyObj_142892ea0* const* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142892ea0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142892ea0* cur = entry;
            do {
                if (cur->value->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142892ea0* freeEntry = FUN_1428949f0(this, entries);
                if (freeEntry) {
                    ScatterEntry_142892ea0* home = &entries[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142892ea0), entry, sizeof(ScatterEntry_142892ea0));
                        home->next = freeEntry;
                        entry->Set(*value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142892ea0
