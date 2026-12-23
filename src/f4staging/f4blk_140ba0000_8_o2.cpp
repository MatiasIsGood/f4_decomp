// src/f4staging/f4blk_140ba0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140ba8010
namespace f4m_140ba8010 {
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

    TableEntry* FUN_140ba8010(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140ba8010(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140ba8010

// @f4 0x140ba8070
namespace f4m_140ba8070 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_140ba8070(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140ba8070

// @f4 0x140ba8110
namespace f4m_140ba8110 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140ba8110(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[51](arg0);
    bool value3 = result2 != 0;
    return value3;
}
}   // namespace f4m_140ba8110

// @f4 0x140ba8130
namespace f4m_140ba8130 {
// BSTScatterTableEntry<BGSKeyword*, uint>: one slot of the hash table.
struct BGSKeywordUintEntry {
    void* key;
    uint32_t value;
    BGSKeywordUintEntry* next;
};

// BSTScatterTableKernel for keys BGSKeyword* and values uint: the counts of a hash table.
struct BGSKeywordUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSKeywordUintEntry* GetNewEntry(BGSKeywordUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordUintEntry* BGSKeywordUintEntryKernel::GetNewEntry(BGSKeywordUintEntry* entries)
{
    BGSKeywordUintEntry* entry = nullptr;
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
}   // namespace f4m_140ba8130

// @f4 0x140ba8190
namespace f4m_140ba8190 {
// One bucket of the table. The bucket is free while its item pointer is null.
struct TableBucket {
    void* key;
    void* value;
    void* item;
};

// The table header. capacity is a power of two; the scan walks back from cursor.
struct TableHeader {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t cursor;
};

TableBucket* FUN_140ba8190(TableHeader* table, TableBucket* buckets)
{
    uint32_t count = table->count;
    TableBucket* found = 0;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->cursor = (table->cursor - 1) & mask;
            if (buckets[table->cursor].item == 0)
                found = &buckets[table->cursor];
        } while (found == 0);
        table->count = count - 1;
    }
    return found;
}
}   // namespace f4m_140ba8190

// @f4 0x140ba82a0
namespace f4m_140ba82a0 {
// Does nothing (an empty override or callback).
void FUN_140ba82a0()
{
}
}   // namespace f4m_140ba82a0

// @f4 0x140ba82b0
namespace f4m_140ba82b0 {
// Does nothing (an empty override or callback).
void FUN_140ba82b0()
{
}
}   // namespace f4m_140ba82b0

// @f4 0x140ba82c0
namespace f4m_140ba82c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140ba8340(void*);

void FUN_140ba82c0(Object* apArg1)
{
    FUN_140ba8340(&apArg1->m8);
}
}   // namespace f4m_140ba82c0

// @f4 0x140ba82d0
namespace f4m_140ba82d0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_140ba82d0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_140ba82d0(HashTableHeader_140ba82d0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_140ba82d0

// @f4 0x140ba8340
namespace f4m_140ba8340 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_140ba8340
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_140ba8340* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_140ba8340
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_140ba8340* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_140ba8340* m_entries;     // 20

	bool FUN_140ba8340(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_140ba8340::FUN_140ba8340(const unsigned __int64& a_key) const
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	ScatterEntry_140ba8340* found = 0;
	if (m_entries)
	{
		ScatterEntry_140ba8340* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_140ba8340

// @f4 0x140ba8420
namespace f4m_140ba8420 {
// Element of the hashed array (0x18 bytes).
struct Node140ba8420 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140ba8420 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140ba8420* f20;     // +0x20 data

    void FUN_140ba8420();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_140ba8620(Cls140ba8420*, Node140ba8420*, int, Node140ba8420*);
extern void FUN_141b14580(void*, void*);

void Cls140ba8420::FUN_140ba8420()
{
    uint32_t count = f04;
    Node140ba8420* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140ba8420* data = (Node140ba8420*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node140ba8420), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140ba8420* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140ba8420* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_140ba8620(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_140ba8420

// @f4 0x140ba84f0
namespace f4m_140ba84f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140ba8770(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140ba84f0();
};

void BSTScatterTable::FUN_140ba84f0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140ba8770(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140ba84f0

// @f4 0x140ba8620
namespace f4m_140ba8620 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140ba8620(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140ba8130(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140ba8620(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140ba8130(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140ba8620

// @f4 0x140ba8770
namespace f4m_140ba8770 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140ba8770(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140ba8190(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140ba8770(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140ba8190(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140ba8770

// @f4 0x140ba88c0
namespace f4m_140ba88c0 {
struct HashMap_140ba88c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ba73e0(HashMap_140ba88c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140ba8420(HashMap_140ba88c0* map);

void FUN_140ba88c0(HashMap_140ba88c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ba73e0(map, map->entries, keyHash, key, value, &result))
        FUN_140ba8420(map);
}
}   // namespace f4m_140ba88c0

// @f4 0x140ba8950
namespace f4m_140ba8950 {
struct HashMap_140ba8950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ba7550(HashMap_140ba8950* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140ba84f0(HashMap_140ba8950* map);

void FUN_140ba8950(HashMap_140ba8950* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ba7550(map, map->entries, keyHash, key, value, &result))
        FUN_140ba84f0(map);
}
}   // namespace f4m_140ba8950

// @f4 0x140ba8aa0
namespace f4m_140ba8aa0 {
extern float DAT_143781fc0;
extern void FUN_141b41ca0(void* text);
extern void FUN_141b426a0(void* text);
struct PromptRequestReferenceCount
{
    unsigned int references;
    PromptRequestReferenceCount() : references(0) {}
};
class IPromptMenuRequest : public PromptRequestReferenceCount
{
public:
    IPromptMenuRequest();
    virtual ~IPromptMenuRequest();
    void* title;
    void* message;
    float timeout;
    bool active;
};
// src: RTTI IPromptMenuRequest identifies the initialized request interface.
IPromptMenuRequest::IPromptMenuRequest()
{
    FUN_141b41ca0(&title);
    FUN_141b426a0(&message);
    timeout = DAT_143781fc0;
    active = false;
}
}   // namespace f4m_140ba8aa0

// @f4 0x140ba8af0
namespace f4m_140ba8af0 {
void FUN_141b41e60(char*);
void FUN_141b427e0(char*);
extern char DAT_142d244f0[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140ba8af0(char* arg0)
{
    *reinterpret_cast<char**>(((arg0 + 0x18) - 0x18)) = DAT_142d244f0;
    FUN_141b427e0((arg0 + 0x18));
    FUN_141b41e60((arg0 + 0x10));
}
}   // namespace f4m_140ba8af0

// @f4 0x140ba8b30
namespace f4m_140ba8b30 {
namespace nsLevelUpMenu {
class LevelUpPromptRequest;
}

bool FUN_140ba8b30(const nsLevelUpMenu::LevelUpPromptRequest*)
{
    return true;
}
}   // namespace f4m_140ba8b30
