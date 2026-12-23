// src/f4staging/f4blk_140c10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <type_traits>

// @f4 0x140c1e050
namespace f4m_140c1e050 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c1e050(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c1e050

// @f4 0x140c1e0e0
namespace f4m_140c1e0e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c1e0e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c1e0e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c1e0e0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c1e0e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c1e0e0(void* context, Entry140c1e0e0** item)
{
    EntryManager140c1e0e0* manager = DAT_1438ccfd0;
    Entry140c1e0e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c1e0e0

// @f4 0x140c1e130
namespace f4m_140c1e130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c1e130(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c1e130

// @f4 0x140c1e1b0
namespace f4m_140c1e1b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c1e1b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c1e1b0

// @f4 0x140c1e1d0
namespace f4m_140c1e1d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c1e1d0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c1e1d0

// @f4 0x140c1e200
namespace f4m_140c1e200 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140c1e200(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140c1e200(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c1e200

// @f4 0x140c1e270
namespace f4m_140c1e270 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140c1e270
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140c1e270* m_next;     // 10

	ScatterEntry_140c1e270(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140c1e270* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_140c1e6e0(ScatterEntry_140c1e270* a_entry, ScatterEntry_140c1e270* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140c1e270
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140c1e270* m_eolPtr;   // 10

	ScatterEntry_140c1e270* FUN_140c1e840(ScatterEntry_140c1e270* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140c1e270* Find(ScatterEntry_140c1e270* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140c1e270* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_140c1e270(ScatterEntry_140c1e270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140c1e270::FUN_140c1e270(ScatterEntry_140c1e270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140c1e270* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140c1e270(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140c1e270* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140c1e270* freeEntry = FUN_140c1e840(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140c1e270* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_140c1e6e0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140c1e270* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140c1e270), entry, sizeof(ScatterEntry_140c1e270));
						prev->m_next = freeEntry;
						FUN_140c1e6e0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140c1e270

// @f4 0x140c1e3e0
namespace f4m_140c1e3e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c1e920(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c1e270(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c1e3e0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c1e270(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c1e920(table);
    }
}
}   // namespace f4m_140c1e3e0

// @f4 0x140c1e520
namespace f4m_140c1e520 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_140c1e520(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c1e520

// @f4 0x140c1e550
namespace f4m_140c1e550 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_140c1e550(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_140c1e550(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_140c1e550

// @f4 0x140c1e5d0
namespace f4m_140c1e5d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x57];
    unsigned char m60; // +0x60
    uint8_t pad61[0x37];
    void* m98; // +0x98
    uint8_t pada0[0x10];
    unsigned char mb0; // +0xb0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2a038[];
extern unsigned char DAT_142d2a260[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* FUN_140c05420(void*);
void* FUN_140c08030(void*, int);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140c1e5d0(Object* apArg1, int apArg2)
{
    FUN_140c08030(&apArg1->mb0, apArg2);
    apArg1->m98 = DAT_142d2a260;
    apArg1->m0 = DAT_142d2a038;
    DeleteCriticalSection(&apArg1->m60);
    FUN_140c05420(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c1e5d0

// @f4 0x140c1e660
namespace f4m_140c1e660 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c1e660(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c1e660

// @f4 0x140c1e6e0
namespace f4m_140c1e6e0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_140c1e6e0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140c1e6e0

// @f4 0x140c1e740
namespace f4m_140c1e740 {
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

    TableEntry* FUN_140c1e740(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c1e740(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c1e740

// @f4 0x140c1e7a0
namespace f4m_140c1e7a0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c1e7a0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c1e7a0* next;
};

struct HashMap_140c1e7a0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c1e7a0* sentinel;
    uint64_t unk18;
    HashEntry_140c1e7a0* entries;
};

bool FUN_140c1e7a0(HashMap_140c1e7a0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140c1e7a0* found = nullptr;
    if (map->entries) {
        HashEntry_140c1e7a0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_140c1e7a0

// @f4 0x140c1e840
namespace f4m_140c1e840 {
// BSTScatterTableEntry<BSFixedString, PipboyObject*>: one slot of the hash table.
struct BSFixedStringPipboyObjectEntry {
    void* key;
    void* value;
    BSFixedStringPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values PipboyObject*: the counts of a hash table.
struct BSFixedStringPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringPipboyObjectEntry* GetNewEntry(BSFixedStringPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringPipboyObjectEntry* BSFixedStringPipboyObjectEntryKernel::GetNewEntry(BSFixedStringPipboyObjectEntry* entries)
{
    BSFixedStringPipboyObjectEntry* entry = nullptr;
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
}   // namespace f4m_140c1e840

// @f4 0x140c1e920
namespace f4m_140c1e920 {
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
extern "C" void FUN_140c1ea40(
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
    void FUN_140c1e920();
};

void BSTScatterTable::FUN_140c1e920() {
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
                FUN_140c1ea40(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c1e920

// @f4 0x140c1ea40
namespace f4m_140c1ea40 {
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
    bool FUN_140c1ea40(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140c1e840(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140c1ea40(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140c1e840(this, entries);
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
}   // namespace f4m_140c1ea40

// @f4 0x140c1eb90
namespace f4m_140c1eb90 {
struct HashMap_140c1eb90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140c1e270(HashMap_140c1eb90* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140c1e920(HashMap_140c1eb90* map);

void FUN_140c1eb90(HashMap_140c1eb90* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c1e270(map, map->entries, keyHash, key, value, &result))
        FUN_140c1e920(map);
}
}   // namespace f4m_140c1eb90

// @f4 0x140c1ecc0
namespace f4m_140c1ecc0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c1ecc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c1ecc0

// @f4 0x140c1ed10
namespace f4m_140c1ed10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c1ed10(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c1ed10

// @f4 0x140c1ed60
namespace f4m_140c1ed60 {
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSAnimationGraphEvent;

class BSInputEventUser {
public:
  BSInputEventUser() : bInputEventHandlingEnabled(true) {}
  virtual ~BSInputEventUser();
  bool bInputEventHandlingEnabled;
};

class PipboyManager;
extern PipboyManager *DAT_1459d9dd0;
struct BSTSingletonSDMOpStaticBuffer;
template <class T, class Buffer> class BSTSingletonSDM {
public:
  BSTSingletonSDM() { DAT_1459d9dd0 = static_cast<T *>(this); }
  char pad;
};

class BSSoundHandle {
public:
  BSSoundHandle() : uiID(0xffffffff), bAssumeSuccess(false), eState(0) {}
  unsigned int uiID;
  bool bAssumeSuccess;
  unsigned char eState;
};

extern float DAT_143845a70, DAT_143845a74;
template <class T> struct BSTPointDefaultOps;
template <class T, class Ops> class BSTPoint2 {
public:
  BSTPoint2() : x(DAT_143845a70), y(DAT_143845a74) {}
  T x, y;
};

class BSTriShape;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  T *m_pObject;
};

class Inventory3DManager {
public:
  Inventory3DManager() throw();
  char data[0x140];
};
class BGSNote;
class BGSTerminal;
class TESBoundObject;
class BSFixedString {
public:
  BSFixedString() throw();
  void *data;
};
class PipboyRadioController {
public:
  PipboyRadioController() throw();
  unsigned int data;
};

extern unsigned int DAT_1438cce04;
class TESObjectREFR;
template <class T> class BSPointerHandle {
public:
  BSPointerHandle() : uiHandle(DAT_1438cce04) {}
  unsigned int uiHandle;
};

extern void FUN_1401a34b0(void *self, const void *arOther) throw();
extern const unsigned int DAT_142c5c8e0;
namespace InventoryInterface {
class Handle {
public:
  __forceinline Handle() throw() { FUN_1401a34b0(this, &DAT_142c5c8e0); }
  unsigned int id;
};
}

template <class T> class BSTValueRequestEvent {};
class IsPipboyActiveEvent;
template <class T> class BSTEventSource;
extern void FUN_140c22e50(BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > *self, BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent> > *pSink) throw();
extern char *DAT_1458cec18;
extern char *DAT_145a65b30;
extern char DAT_145a65d80[];
extern char *FUN_140a9bad0(void *apBuffer, void *apData) throw();

template <class T> class BSTOptional {
public:
  BSTOptional() : value(false), engaged(true) {}
  T value;
  bool engaged;
};

template <class T> class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> > {
public:
  BSTOptional<bool> optionalValue;
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } dataLock;
  BSTValueEventSource() throw();
  void BroadcastEvent() throw();
};
template <>
__forceinline BSTValueEventSource<IsPipboyActiveEvent>::BSTValueEventSource() throw() {
  if (!DAT_145a65b30)
    DAT_145a65b30 = FUN_140a9bad0(DAT_145a65d80, DAT_1458cec18 + 16);
  FUN_140c22e50(reinterpret_cast<BSTEventSource<BSTValueRequestEvent<IsPipboyActiveEvent> > *>(DAT_145a65b30 + 16), this);
  BroadcastEvent();
}

class PipboyManager : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSInputEventUser {
public:
  enum LOWER_REASON { NONE = 0 };
  PipboyManager();
  virtual ~PipboyManager();
  BSSoundHandle hPipboyHumSound;
  BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;
  BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;
  NiPointer<BSTriShape> spDebugModeGeom;
  Inventory3DManager _3DModelManager;
  BGSNote *pHolotapeToLoad;
  BGSTerminal *pTerminalToLoad;
  BSFixedString strMenuToOpen;
  BSFixedString strOpenAnimEvent;
  BSFixedString strCloseAnimEvent;
  LOWER_REASON eLoweringReason;
  PipboyRadioController RadioController;
  TESBoundObject *pItemAnimOnClose;
  BSPointerHandle<TESObjectREFR> FastTravelLocation;
  InventoryInterface::Handle hInspectRequestItem;
  unsigned int InspectRequestStack;
  bool bPipboyExamineMode;
  bool bPipboyExamineDirtyFlag;
  bool bPipboyOpening;
  bool bPipboyClosing;
  BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
  bool bIgnoreOpeningFlag;
  bool bAutoSaveOnClose;
  bool _PipboyMenuCloseQueued;
  bool _PipboyRaising;
  bool _WasMotionBlurActive;
  bool _WasPipboyLightActive;
};

// src: PC_PDB_2019 0x140c1ed60
PipboyManager::PipboyManager()
    : pHolotapeToLoad(0), pTerminalToLoad(0), eLoweringReason(NONE), pItemAnimOnClose(0), InspectRequestStack(0),
      bPipboyExamineMode(false), bPipboyExamineDirtyFlag(false), bPipboyOpening(false), bPipboyClosing(false),
      bIgnoreOpeningFlag(false), bAutoSaveOnClose(false), _PipboyMenuCloseQueued(false), _PipboyRaising(false),
      _WasMotionBlurActive(false), _WasPipboyLightActive(false) {}
}   // namespace f4m_140c1ed60

// @f4 0x140c1eef0
namespace f4m_140c1eef0 {
struct BSAnimationGraphEvent; // src: RTTI
class InputEvent;             // src: PC_PDB_2019 0x1409f5280
class ThumbstickEvent;        // src: PC_PDB_2019 0x140c20170
class MouseMoveEvent;         // src: PC_PDB_2019 0x140c20210
class ButtonEvent;            // src: PC_PDB_2019 0x14128bb50
class CharacterEvent;         // src: modding community
class CursorMoveEvent;        // src: modding community
class DeviceConnectEvent;    // src: modding community
class KinectEvent;            // src: modding community

enum BSEventNotifyControl { kContinue, kStop }; // src: reasoned from event dispatch

template <class Event>
class BSTEventSource; // src: PC_PDB_2019 0x140c21820

template <class Event>
class BSTEventSink { // src: RTTI
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) {
        return kContinue;
    }
};

class BSInputEventUser { // src: RTTI
public:
    virtual ~BSInputEventUser() {}
    virtual bool ShouldHandleEvent(const InputEvent*) { return enabled; }
    virtual void HandleEvent(const ButtonEvent*) {}
    virtual void HandleEvent(const CharacterEvent*) {}
    virtual void HandleEvent(const CursorMoveEvent*) {}
    virtual void HandleEvent(const DeviceConnectEvent*) {}
    virtual void HandleEvent(const KinectEvent*) {}
    virtual void HandleEvent(const MouseMoveEvent*) {}
    virtual void HandleEvent(const ThumbstickEvent*) {}

private:
    bool enabled; // src: modding community
};

class PipboyManager; // src: RTTI
extern PipboyManager* DAT_1459d9dd0;

template <class T>
struct BSTSingletonSDMOpStaticBuffer { // src: RTTI
    unsigned char : 8; // The singleton base occupies one byte in the object layout.
};

template <class T, class Policy>
struct BSTSDMTraits : public Policy {}; // src: RTTI

template <class Traits>
struct BSTSingletonSDMBase : public Traits { // src: RTTI
    ~BSTSingletonSDMBase() { DAT_1459d9dd0 = nullptr; }
};

template <class T, template <class> class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > > {}; // src: RTTI

class BSFixedString { // src: PC_PDB_2019 0x141b41e60
public:
    ~BSFixedString();

private:
    const char* data; // src: modding community
};

namespace InterfaceStrings {
const BSFixedString& QPipboyMenu(); // src: PC_PDB_2019 0x14204bd30
}

namespace Interface3D {
class Renderer { // src: PC_PDB_2019 0x140ae5ca0
public:
    static Renderer* GetByName(const BSFixedString& name); // src: PC_PDB_2019 0x140ae5ca0
    void Release();                                      // src: PC_PDB_2019 0x140ae5ad0
};
}

class NiRefObject { // src: RTTI
public:
    virtual ~NiRefObject();
    virtual void DeleteThis(); // src: modding community

    void DecRefCount() { // src: modding community
        const long remaining = _InterlockedDecrement(&refCount);
        if (remaining != 0) {
            return;
        }
        DeleteThis();
    }

private:
    long refCount; // src: modding community
};

class BSTriShape : public NiRefObject {}; // src: RTTI

template <class T>
class NiPointer { // src: PC_PDB_2019 0x140c1eef0
public:
    ~NiPointer() {
        if (!pointer) {
            return;
        }
        pointer->DecRefCount();
    }

private:
    T* pointer; // src: reasoned from the referenced object
};

class Inventory3DManager : public BSInputEventUser { // src: PC_PDB_2019 0x14128a280
public:
    virtual ~Inventory3DManager();

private:
    // src: reasoned from the manager's 320-byte extent and its input handler base
    __declspec(align(16)) std::aligned_storage<304, 8>::type modelState;
};

class BGSNote;
class BGSTerminal;
class TESBoundObject;
class TESObjectREFR;

struct BSSoundHandle { // src: PC_PDB_2019 0x140c1eef0
    unsigned int soundID; // src: modding community
    bool assumeSuccess;   // src: modding community
    unsigned char state;  // src: modding community
};

template <class T>
struct BSTPointDefaultOps;

template <class T, class Ops>
struct BSTPoint2 { // src: PC_PDB_2019 0x140c1eef0
    T x;
    T y;
};

class PipboyRadioController { // src: PC_PDB_2019 0x140c1eef0
    float targetFrequency; // src: reasoned from SetRadioStation
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle { // src: PC_PDB_2019 0x140c1eef0
    unsigned int value; // src: modding community
};

template <class T, class Handle>
class BSPointerHandle { // src: PC_PDB_2019 0x140c1eef0
    Handle handle;
};

namespace InventoryInterface {
class Handle { // src: PC_PDB_2019 0x1401a3530
public:
    ~Handle();

private:
    unsigned int value; // src: reasoned from the inventory handle
};
}

class IsPipboyActiveEvent { // src: PC_PDB_2019 0x140c1eef0
public:
    typedef bool ValueType;
};

template <class Event>
class BSTValueRequestEvent; // src: RTTI

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > { // src: PC_PDB_2019 0x140c22540
public:
    virtual ~BSTValueEventSource();

    // src: reasoned from value synchronization
    BSSpinLock& GetValueLock() const { return lock; }

    // The caller holds the value lock.
    typename Event::ValueType GetLockedValue() const { return value; } // src: reasoned from the guarded read

private:
    typename Event::ValueType value; // src: PC_PDB_2019 0x140c23040
    mutable BSSpinLock lock;         // src: reasoned from the locked value read
};

class PipboyManager
    : public BSTSingletonSDM<PipboyManager, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSAnimationGraphEvent>,
      public BSInputEventUser { // src: PC_PDB_2019 0x140c1eef0
public:
    virtual ~PipboyManager() throw();

protected:
    void StopAnimationGraphListening(); // src: PC_PDB_2019 0x140c21780
    virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent&,
                                             BSTEventSource<BSAnimationGraphEvent>*);
    virtual void HandleEvent(const ThumbstickEvent*);
    virtual void HandleEvent(const MouseMoveEvent*);

private:
    enum LOWER_REASON { kLowerDefault }; // src: PC_PDB_2019 0x140c1eef0
    // src: PC_PDB_2019 0x140c1eef0
    BSSoundHandle hPipboyHumSound;
    BSTPoint2<float, BSTPointDefaultOps<float> > InputVector;
    BSTPoint2<float, BSTPointDefaultOps<float> > NewInput;
    NiPointer<BSTriShape> spDebugModeGeom;
    Inventory3DManager _3DModelManager;
    BGSNote* pHolotapeToLoad;
    BGSTerminal* pTerminalToLoad;
    BSFixedString strMenuToOpen;
    BSFixedString strOpenAnimEvent;
    BSFixedString strCloseAnimEvent;
    LOWER_REASON eLoweringReason;
    PipboyRadioController RadioController;
    TESBoundObject* pItemAnimOnClose;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FastTravelLocation;
    InventoryInterface::Handle hInspectRequestItem;
    unsigned int InspectRequestStack;
    bool bPipboyExamineMode;
    bool bPipboyExamineDirtyFlag;
    bool bPipboyOpening;
    bool bPipboyClosing;
    BSTValueEventSource<IsPipboyActiveEvent> bPipboyActive;
    bool bIgnoreOpeningFlag;
    bool bAutoSaveOnClose;
    bool _PipboyMenuCloseQueued;
    bool _PipboyRaising;
    bool _WasMotionBlurActive;
    bool _WasPipboyLightActive;
};


static_assert(sizeof(PipboyManager) == 496, "PipboyManager layout");

// src: PC_PDB_2019 0x140c1eef0
PipboyManager::~PipboyManager() throw() {
    const BSFixedString& menuName = InterfaceStrings::QPipboyMenu();
    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(menuName);
    if (renderer) {
        renderer->Release();
    }

    bool wasActive;
    {
        BSAutoLock<BSSpinLock> guard(bPipboyActive.GetValueLock());
        wasActive = bPipboyActive.GetLockedValue();
    }
    if (wasActive) {
        StopAnimationGraphListening();
    }
}
}   // namespace f4m_140c1eef0
