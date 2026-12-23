// src/f4staging/f4blk_140620000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14062e020
namespace f4m_14062e020 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_14062e020(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14062e020

// @f4 0x14062e1c0
namespace f4m_14062e1c0 {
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

extern HashEntry* FUN_14062b6b0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062e1c0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b6b0(table, entries);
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
}   // namespace f4m_14062e1c0

// @f4 0x14062e310
namespace f4m_14062e310 {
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

extern HashEntry* FUN_14062b710(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062e310(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b710(table, entries);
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
}   // namespace f4m_14062e310

// @f4 0x14062e460
namespace f4m_14062e460 {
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

extern HashEntry* FUN_14062b770(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062e460(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b770(table, entries);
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
}   // namespace f4m_14062e460

// @f4 0x14062e5b0
namespace f4m_14062e5b0 {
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

extern HashEntry* FUN_14062b7d0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062e5b0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b7d0(table, entries);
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
}   // namespace f4m_14062e5b0

// @f4 0x14062e700
namespace f4m_14062e700 {
struct HashMap_14062e700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140625db0(HashMap_14062e700* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062c3a0(HashMap_14062e700* map);

void FUN_14062e700(HashMap_14062e700* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140625db0(map, map->entries, keyHash, key, value, &result))
        FUN_14062c3a0(map);
}
}   // namespace f4m_14062e700

// @f4 0x14062e790
namespace f4m_14062e790 {
struct HashMap_14062e790
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140625f20(HashMap_14062e790* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062c4b0(HashMap_14062e790* map);

void FUN_14062e790(HashMap_14062e790* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140625f20(map, map->entries, keyHash, key, value, &result))
        FUN_14062c4b0(map);
}
}   // namespace f4m_14062e790

// @f4 0x14062e820
namespace f4m_14062e820 {
struct HashMap_14062e820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140626090(HashMap_14062e820* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062c5c0(HashMap_14062e820* map);

void FUN_14062e820(HashMap_14062e820* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140626090(map, map->entries, keyHash, key, value, &result))
        FUN_14062c5c0(map);
}
}   // namespace f4m_14062e820

// @f4 0x14062e8b0
namespace f4m_14062e8b0 {
struct HashMap_14062e8b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140626200(HashMap_14062e8b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062c6d0(HashMap_14062e8b0* map);

void FUN_14062e8b0(HashMap_14062e8b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140626200(map, map->entries, keyHash, key, value, &result))
        FUN_14062c6d0(map);
}
}   // namespace f4m_14062e8b0

// @f4 0x14062e940
namespace f4m_14062e940 {
struct HashMap_14062e940
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140626370(HashMap_14062e940* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062c7e0(HashMap_14062e940* map);

void FUN_14062e940(HashMap_14062e940* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140626370(map, map->entries, keyHash, key, value, &result))
        FUN_14062c7e0(map);
}
}   // namespace f4m_14062e940

// @f4 0x14062e9d0
namespace f4m_14062e9d0 {
struct HashMap_14062e9d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1406264e0(HashMap_14062e9d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062c8f0(HashMap_14062e9d0* map);

void FUN_14062e9d0(HashMap_14062e9d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1406264e0(map, map->entries, keyHash, key, value, &result))
        FUN_14062c8f0(map);
}
}   // namespace f4m_14062e9d0

// @f4 0x14062ea60
namespace f4m_14062ea60 {
struct ScatterEntry;
struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;
};

struct ValuePair
{
    void* first;
    void* second;
};

struct PointerKeyPolicy {};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
bool FUN_140626650(ScatterTable* table, ScatterEntry* entries, uint32_t hash,
                  const void* const& key, const ValuePair& value, PointerKeyPolicy& policy);
void FUN_14062ca00(ScatterTable* table);

void FUN_14062ea60(ScatterTable* table, const void* const& key, const ValuePair& value)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    PointerKeyPolicy policy;
    while (!FUN_140626650(table, table->entries, hash, key, value, policy))
        FUN_14062ca00(table);
}
}   // namespace f4m_14062ea60

// @f4 0x14062eaf0
namespace f4m_14062eaf0 {
struct HashMap_14062eaf0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1406267f0(HashMap_14062eaf0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062cb10(HashMap_14062eaf0* map);

void FUN_14062eaf0(HashMap_14062eaf0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1406267f0(map, map->entries, keyHash, key, value, &result))
        FUN_14062cb10(map);
}
}   // namespace f4m_14062eaf0

// @f4 0x14062eb80
namespace f4m_14062eb80 {
struct HashMap_14062eb80
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140626960(HashMap_14062eb80* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062cc20(HashMap_14062eb80* map);

void FUN_14062eb80(HashMap_14062eb80* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140626960(map, map->entries, keyHash, key, value, &result))
        FUN_14062cc20(map);
}
}   // namespace f4m_14062eb80

// @f4 0x14062ec10
namespace f4m_14062ec10 {
struct HashMap_14062ec10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140626ad0(HashMap_14062ec10* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14062cd30(HashMap_14062ec10* map);

void FUN_14062ec10(HashMap_14062ec10* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140626ad0(map, map->entries, keyHash, key, value, &result))
        FUN_14062cd30(map);
}
}   // namespace f4m_14062ec10

// @f4 0x14062eca0
namespace f4m_14062eca0 {
// Scatter table base: m_pTable is the entry array used by SetAt. // src: PDB 1.10.155
struct ScatterTableBase
{
	char m_pad0[0x20];
	void* m_pTable; // +0x20
};

struct NoOpPreviousValueFunctor
{
};

extern "C" void FUN_141b10830(unsigned int* aiCRC, unsigned __int64 value, int initial);
extern "C" bool FUN_140626c40(ScatterTableBase* pTableBase, void* pTable, unsigned int aiCRC, const void** aKey, int* aValue, NoOpPreviousValueFunctor* pPreviousValue);
extern "C" void FUN_14062ce40(ScatterTableBase* pTableBase);

// BSTScatterTableBase<TESTopicInfo const*, CHARISMA_CHALLENGE_SUCCESS>::SetAtImpl:
// hashes the key and inserts the entry, rehashing until the insert succeeds. // src: PDB 1.10.155
bool FUN_14062eca0(ScatterTableBase* pThis, const void** aKey, int* aValue)
{
	unsigned int aiCRC;
	FUN_141b10830(&aiCRC, (unsigned __int64)*aKey, 0);
	unsigned int crc = aiCRC;
	NoOpPreviousValueFunctor previousValue;
	bool result = FUN_140626c40(pThis, pThis->m_pTable, crc, aKey, aValue, &previousValue);
	while (!result)
	{
		FUN_14062ce40(pThis);
		result = FUN_140626c40(pThis, pThis->m_pTable, crc, aKey, aValue, &previousValue);
	}
	return result;
}
}   // namespace f4m_14062eca0

// @f4 0x14062ed60
namespace f4m_14062ed60 {
// Replaces the handler stored at +0x58, handing the previous one to the new handler first.

struct Handler58_14062ed60
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void TakeOver(Handler58_14062ed60* a_previous);
};

struct Owner58_14062ed60
{
	void*      field00;
	void*      field08;
	void*      field10;
	void*      field18;
	void*      field20;
	void*      field28;
	void*      field30;
	void*      field38;
	void*      field40;
	void*      field48;
	void*      field50;
	Handler58_14062ed60* current;
};

void FUN_14062ed60(Owner58_14062ed60* a_this, Handler58_14062ed60* a_new)
{
	if (a_this->current) {
		a_new->TakeOver(a_this->current);
	}
	a_this->current = a_new;
}
}   // namespace f4m_14062ed60
