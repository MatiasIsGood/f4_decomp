// src/f4staging/f4blk_141640000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <emmintrin.h>

// @f4 0x14164c010
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
namespace f4m_14164c010 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};
#endif

void FUN_14164c010(void*, BSAnimationDBData* product)
{
    delete product;
}
}   // namespace f4m_14164c010
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x14164c030
namespace f4m_14164c030 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 DAT_145b02ec0;
unsigned __int64 FUN_14164b960(void*);

void FUN_14164c030(Object* apThis)
{
	unsigned __int64 r0 = FUN_14164b960(&apThis->k10);
	unsigned __int64 v0 = r0;
	DAT_145b02ec0 = 0;
}
}   // namespace f4m_14164c030

// @f4 0x14164c070
namespace f4m_14164c070 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_14164c070(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_14164c070

// @f4 0x14164c0d0
namespace f4m_14164c0d0 {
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

bool FUN_14164c0d0(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_14164c0d0

// @f4 0x14164c170
namespace f4m_14164c170 {
extern char DAT_145b02eb8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14164c170() const;
};

const void* BGSProcedureRangeExecState::FUN_14164c170() const
{
    return &DAT_145b02eb8;
}
}   // namespace f4m_14164c170

// @f4 0x14164c180
namespace f4m_14164c180 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_14164c180(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_14164c180(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_14164c180

// @f4 0x14164c1e0
namespace f4m_14164c1e0 {
extern "C" void FUN_141b10930(BSSpinLock* lock);
extern "C" void FUN_141b10bf0(BSSpinLock* lock);
extern "C" void FUN_141b10830(uint32_t* hash, void* text, uint32_t seed);

// An interned-string key.  src: reasoned name
struct StringKey
{
    void* m_pData;  // 0x00
};

// One chained map entry: key, value, next.  src: reasoned name
struct MapNode
{
    uint64_t m_uiKey;    // 0x00
    uint64_t m_uiValue;  // 0x08
    MapNode* m_pNext;    // 0x10
};

// The locked map the lookup walks.  src: reasoned name
struct LockedMap
{
    uint8_t m_auGap00[0x14];
    uint32_t m_uiCount;      // 0x14
    uint8_t m_auGap18[8];
    MapNode* m_pSentinel;    // 0x20
    uint8_t m_auGap28[8];
    MapNode* m_pTable;       // 0x30
    BSSpinLock m_kLock;      // 0x38
};

// Holds the map's spin lock for the duration of the lookup.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock)
        : m_pLock(lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedLock() throw()
    {
        if (m_pLock != NULL)
            FUN_141b10bf0(m_pLock);
    }

    BSSpinLock* m_pLock;
};

// src: reasoned name — looks the key up under the map's lock and returns its value.
uint64_t FUN_14164c1e0(LockedMap* self, const StringKey* key)
{
    ScopedLock guard(&self->m_kLock);

    uint64_t result = 0;

    uint32_t hash;
    FUN_141b10830(&hash, key->m_pData, 0);

    MapNode* found = NULL;
    MapNode* table = self->m_pTable;
    if (table != NULL)
    {
        MapNode* entry = &table[hash & (self->m_uiCount - 1)];
        if (entry != NULL && entry->m_pNext != NULL)
        {
            do
            {
                if (entry->m_uiKey == (uint64_t)key->m_pData)
                {
                    found = entry;
                    break;
                }
                entry = entry->m_pNext;
            } while (entry != NULL && entry != self->m_pSentinel);
        }
    }

    if (found > (MapNode*)0)
        result = found->m_uiValue;

    return result;
}
}   // namespace f4m_14164c1e0

// @f4 0x14164c2e0
namespace f4m_14164c2e0 {
extern unsigned char DAT_145b02ed0[];
extern void* DAT_145b02ec0;
void* FUN_14164b6f0(void*);

void FUN_14164c2e0()
{
    if (DAT_145b02ec0 == 0)
    {
        DAT_145b02ec0 = FUN_14164b6f0(DAT_145b02ed0);
    }
}
}   // namespace f4m_14164c2e0

// @f4 0x14164c310
namespace f4m_14164c310 {
extern unsigned char DAT_145b02ed0[];
extern void* DAT_145b02ec0;
void* FUN_14164b6f0(void*);

void FUN_14164c310()
{
    if (DAT_145b02ec0 == 0)
    {
        DAT_145b02ec0 = FUN_14164b6f0(DAT_145b02ed0);
    }
}
}   // namespace f4m_14164c310

// @f4 0x14164c360
namespace f4m_14164c360 {
struct Part_14164c360
{
    void FUN_14164b960() throw();
    char pad[8];
};

struct Singleton_14164c360
{
    char pad00[0x10];
    Part_14164c360 part;        // 0x10
};

extern Singleton_14164c360* DAT_145b02ec0;

void FUN_14164c360()
{
    if (DAT_145b02ec0)
    {
        DAT_145b02ec0->part.FUN_14164b960();
        DAT_145b02ec0 = 0;
    }
}
}   // namespace f4m_14164c360

// @f4 0x14164c390
namespace f4m_14164c390 {
extern void* DAT_145b02ec0;

void FUN_14164b960(void* ptr);

void FUN_14164c390()
{
    if (DAT_145b02ec0)
    {
        FUN_14164b960((char*)DAT_145b02ec0 + 0x10);
        DAT_145b02ec0 = NULL;
    }
}
}   // namespace f4m_14164c390

// @f4 0x14164c4f0
namespace f4m_14164c4f0 {
// Does nothing (an empty override or callback).
void FUN_14164c4f0()
{
}
}   // namespace f4m_14164c4f0

// @f4 0x14164c500
namespace f4m_14164c500 {
extern char DAT_145b02ed0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14164c500() const;
};

const void* BGSProcedureRangeExecState::FUN_14164c500() const
{
    return &DAT_145b02ed0;
}
}   // namespace f4m_14164c500

// @f4 0x14164c510
namespace f4m_14164c510 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14164c590(void*);

void FUN_14164c510(Object* apArg1)
{
    FUN_14164c590(&apArg1->m8);
}
}   // namespace f4m_14164c510

// @f4 0x14164c520
namespace f4m_14164c520 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14164c520
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14164c520(HashTableHeader_14164c520* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_14164c520

// @f4 0x14164c590
namespace f4m_14164c590 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_14164c590 { uint64_t key; void* value; ScatterEntry_14164c590* next; };

struct ScatterTable_14164c590 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14164c590* sentinel;
    uint8_t pad18[8];
    ScatterEntry_14164c590* entries;

    __forceinline ScatterEntry_14164c590* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_14164c590* result = 0;
        if (entries) {
            ScatterEntry_14164c590* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains_14164c590(ScatterTable_14164c590* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace f4m_14164c590

// @f4 0x14164c6b0
namespace f4m_14164c6b0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14164c890(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14164c6b0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14164c890(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14164c6b0

// @f4 0x14164c890
namespace f4m_14164c890 {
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

extern HashEntry* FUN_14164c180(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14164c890(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14164c180(table, entries);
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
}   // namespace f4m_14164c890

// @f4 0x14164c9e0
namespace f4m_14164c9e0 {
// The chained bucket table the insert helpers work on: a power-of-two bucket array at
// +0x20 plus the free-entry list and the counters that track it.  The entries themselves
// are 0x18 bytes: key at +0, value at +8, chain link at +0x10.
// src: reasoned name (the neighbouring find, grow and remove routines use the same layout)
struct HashContainer {
    uint32_t unk00;
    uint32_t bucketCount;
    int32_t freeCount;
    uint32_t nextFree;
    void* chainEnd;
    uint64_t unk18;
    void* buckets;
};

// Hashes a key and stores the 32-bit result at the given address.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// Puts a key/value pair into the bucket the hash selects.  The trailing flag is
// unused on this insert path.
bool FUN_14164b2d0(HashContainer* self, void* buckets, uint32_t hash, const uint64_t* key,
                   const uint64_t* value, bool* inserted);

// Grows the bucket array and rehashes the entries already stored.
void FUN_14164c6b0(HashContainer* self);

// Adds one key/value pair, growing the table until the pair fits.
void FUN_14164c9e0(HashContainer* self, const uint64_t* key, const uint64_t* value)
{
    uint32_t hash;
    bool inserted;

    FUN_141b10830(&hash, *key, 0);
    uint32_t bucketHash = hash;
    while (!FUN_14164b2d0(self, self->buckets, bucketHash, key, value, &inserted))
        FUN_14164c6b0(self);
}
}   // namespace f4m_14164c9e0

// @f4 0x14164caf0
namespace f4m_14164caf0 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __m128 DAT_142db9dd0;
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __m128 DAT_142db9eb0;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9da0;
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadSin)
__m128 FUN_14164caf0(const __m128* input)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, *input);
    __m128 signBit = _mm_and_ps(DAT_142db9e00, *input);

    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = DAT_142db9e50;
    __m128 reduce2 = DAT_142db9e60;
    __m128 reduce3 = DAT_142db9e70;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = DAT_142db9dd0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9de0);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, DAT_142db9df0);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, DAT_142db9eb0);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, DAT_142db9e80);

    __m128 y2 = DAT_142db9da0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, DAT_142db9e80);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace f4m_14164caf0

// @f4 0x14164cc40
namespace f4m_14164cc40 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128i DAT_142db9ec0;
extern __declspec(align(16)) float DAT_142db9dd0[4];
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __declspec(align(16)) float DAT_142db9eb0[4];
extern __m128 DAT_142db9e80;
extern __declspec(align(16)) float DAT_142db9da0[4];
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 FUN_14164cc40(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, value);
    __m128i two = _mm_add_epi32(DAT_142db9ec0, DAT_142db9ec0);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, magnitude));
    count = _mm_add_epi32(count, DAT_142db9ec0);
    count = _mm_andnot_si128(DAT_142db9ec0, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(DAT_142db9e60, countF);
    __m128 stepC = _mm_mul_ps(DAT_142db9e70, countF);
    __m128 stepA = _mm_mul_ps(DAT_142db9e50, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(DAT_142db9eb0), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(DAT_142db9dd0), square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9de0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, DAT_142db9df0);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, DAT_142db9e80);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(DAT_142db9da0), square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9db0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, DAT_142db9dc0);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_14164cc40

// @f4 0x14164cd70
namespace f4m_14164cd70 {
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128 DAT_142db9e80;
extern __m128i DAT_142db9ec0;
extern __m128 DAT_142db9da0;
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;
extern __m128 DAT_142db9dd0;
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __m128 DAT_142db9eb0;

// Four-lane polynomial approximation of a periodic function of a scalar input.
__m128 FUN_14164cd70(float input)
{
    __m128 value = _mm_load_ss(&input);
    __m128 sign = _mm_and_ps(DAT_142db9e00, value);
    __m128 magnitude = _mm_andnot_ps(DAT_142db9e00, value);
    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(_mm_mul_ps(DAT_142db9e40, magnitude));
    quadrant = _mm_andnot_si128(one, _mm_add_epi32(quadrant, one));
    __m128 steps = _mm_cvtepi32_ps(quadrant);
    __m128i flip = _mm_slli_epi32(_mm_and_si128(quadrant, four), 29);
    __m128i useSine = _mm_cmpeq_epi32(_mm_and_si128(quadrant, two), _mm_setzero_si128());
    __m128 reduced = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(DAT_142db9e50, steps), magnitude),
        _mm_mul_ps(DAT_142db9e60, steps)), _mm_mul_ps(DAT_142db9e70, steps));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 cosPoly = _mm_add_ps(_mm_mul_ps(square, DAT_142db9dd0), DAT_142db9de0);
    cosPoly = _mm_add_ps(_mm_mul_ps(cosPoly, square), DAT_142db9df0);
    cosPoly = _mm_mul_ps(_mm_mul_ps(cosPoly, square), square);
    cosPoly = _mm_add_ps(_mm_sub_ps(cosPoly, _mm_mul_ps(square, DAT_142db9eb0)), DAT_142db9e80);
    __m128 sinPoly = _mm_add_ps(_mm_mul_ps(square, DAT_142db9da0), DAT_142db9db0);
    sinPoly = _mm_add_ps(_mm_mul_ps(sinPoly, square), DAT_142db9dc0);
    sinPoly = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(sinPoly, square), reduced), reduced);
    __m128 mask = _mm_castsi128_ps(useSine);
    __m128 result = _mm_or_ps(_mm_and_ps(mask, sinPoly), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_xor_ps(_mm_castsi128_ps(flip), sign));
}
}   // namespace f4m_14164cd70

// @f4 0x14164cec0
namespace f4m_14164cec0 {
struct VectorConstant
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant DAT_142db9e00;  // sign mask (-0.0f)
extern const VectorConstant DAT_142db9e40;  // 4 / pi
extern const VectorConstant DAT_142db9e50;  // -pi/4 extended-precision part 1
extern const VectorConstant DAT_142db9e60;  // -pi/4 extended-precision part 2
extern const VectorConstant DAT_142db9e70;  // -pi/4 extended-precision part 3
extern const VectorConstant DAT_142db9e80;  // 1.0f
extern const VectorConstant DAT_142db9eb0;  // 0.5f
extern const VectorConstant DAT_142db9dd0;  // cosine coefficient 0
extern const VectorConstant DAT_142db9de0;  // cosine coefficient 1
extern const VectorConstant DAT_142db9df0;  // cosine coefficient 2
extern const VectorConstant DAT_142db9da0;  // sine coefficient 0
extern const VectorConstant DAT_142db9db0;  // sine coefficient 1
extern const VectorConstant DAT_142db9dc0;  // sine coefficient 2
extern const __m128i DAT_142db9ec0; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 FUN_14164cec0(float angle)
{
    __m128 x = _mm_andnot_ps(DAT_142db9e00, _mm_load_ss(&angle));
    __m128 y = _mm_mul_ps(DAT_142db9e40, x);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(DAT_142db9e50, y), x), _mm_mul_ps(DAT_142db9e60, y)),
                   _mm_mul_ps(DAT_142db9e70, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, DAT_142db9eb0);
    __m128 cosPoly = _mm_mul_ps(z, DAT_142db9dd0);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9de0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9df0);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, DAT_142db9e80);

    __m128 sinPoly = _mm_mul_ps(z, DAT_142db9da0);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9db0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, DAT_142db9dc0);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, DAT_142db9e80);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace f4m_14164cec0
