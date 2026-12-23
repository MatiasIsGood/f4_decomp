// src/f4staging/f4blk_1407f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1407f80b0
namespace f4m_1407f80b0 {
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
extern "C" void FUN_1407f8580(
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
    void FUN_1407f80b0();
};

void BSTScatterTable::FUN_1407f80b0() {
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
                FUN_1407f8580(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1407f80b0

// @f4 0x1407f81c0
namespace f4m_1407f81c0 {
void FUN_1407f81c0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1407f81c0

// @f4 0x1407f8220
namespace f4m_1407f8220 {
// FUN_1407f8220: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1407f8220
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1407f65e0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1407f8220
{
	void*           vtbl;   // 00
	Table_1407f8220 table;  // 08

	void FUN_1407f8220(void* const& a_key, void* a_value);
};
void Owner_1407f8220::FUN_1407f8220(void* const& a_key, void* a_value)
{
	Table_1407f8220* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1407f65e0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407f8220

// @f4 0x1407f8280
namespace f4m_1407f8280 {
// FUN_1407f8280: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1407f8280
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1407f66b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1407f8280
{
	void*           vtbl;   // 00
	Table_1407f8280 table;  // 08

	void FUN_1407f8280(void* const& a_key, void* a_value);
};
void Owner_1407f8280::FUN_1407f8280(void* const& a_key, void* a_value)
{
	Table_1407f8280* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1407f66b0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407f8280

// @f4 0x1407f82e0
namespace f4m_1407f82e0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1407f65e0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1407f82e0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1407f65e0(a, b, c, d, &value);
}
}   // namespace f4m_1407f82e0

// @f4 0x1407f8310
namespace f4m_1407f8310 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1407f66b0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1407f8310(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1407f66b0(a, b, c, d, &value);
}
}   // namespace f4m_1407f8310

// @f4 0x1407f8340
namespace f4m_1407f8340 {
// FUN_1407f8340: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1407f8340
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1407f65e0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_1407f8340(void* const& a_key, void* a_value);
};

void Table_1407f8340::FUN_1407f8340(void* const& a_key, void* a_value)
{
	Table_1407f8340* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1407f65e0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1407f8340

// @f4 0x1407f83a0
namespace f4m_1407f83a0 {
struct ScatterEntry
{
    const char* key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* buckets;

    bool FUN_1407f66b0(ScatterEntry* storage, uint32_t hash, const char* const& key,
                       uint32_t* const& removedValue);
    bool FUN_1407f83a0(const char* const& key, uint32_t* removedValue);
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);

bool ScatterTable::FUN_1407f83a0(const char* const& key, uint32_t* removedValue)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    uint32_t* const output = removedValue;
    return FUN_1407f66b0(buckets, hash, key, output);
}
}   // namespace f4m_1407f83a0

// @f4 0x1407f8430
namespace f4m_1407f8430 {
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

extern HashEntry* FUN_1407f7c50(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1407f8430(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1407f7c50(table, entries);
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
}   // namespace f4m_1407f8430

// @f4 0x1407f8580
namespace f4m_1407f8580 {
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
    bool FUN_1407f8580(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_1407f7cb0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_1407f8580(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_1407f7cb0(this, entries);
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
}   // namespace f4m_1407f8580

// @f4 0x1407f86d0
namespace f4m_1407f86d0 {
struct HashMap_1407f86d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1407f6a10(HashMap_1407f86d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1407f7fa0(HashMap_1407f86d0* map);

void FUN_1407f86d0(HashMap_1407f86d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1407f6a10(map, map->entries, keyHash, key, value, &result))
        FUN_1407f7fa0(map);
}
}   // namespace f4m_1407f86d0

// @f4 0x1407f8760
namespace f4m_1407f8760 {
struct HashMap_1407f8760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1407f6b80(HashMap_1407f8760* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1407f80b0(HashMap_1407f8760* map);

void FUN_1407f8760(HashMap_1407f8760* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1407f6b80(map, map->entries, keyHash, key, value, &result))
        FUN_1407f80b0(map);
}
}   // namespace f4m_1407f8760

// @f4 0x1407f88e0
namespace f4m_1407f88e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407f88e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407f88e0

// @f4 0x1407f8930
namespace f4m_1407f8930 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407f8930 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407f8930 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407f8930* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1407f8930* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407f8930(void* context, Entry1407f8930** item)
{
    EntryManager1407f8930* manager = DAT_1458cd0a0;
    Entry1407f8930* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407f8930

// @f4 0x1407f8980
namespace f4m_1407f8980 {
class BGSStoryTeller;

void FUN_141b10fd0(void* allocator) throw();   // the heap allocator's constructor
void FUN_141b10d00(uint32_t* size) throw();    // the array base's constructor
void FUN_140436fc0(BGSStoryTeller* teller) throw();  // registers the story teller

extern BGSStoryTeller* DAT_1458d0778;  // the story teller singleton
extern void* DAT_1436e8dc0;            // the shared empty-chain sentinel of its map

// An array member as the story teller holds it: the heap block and the count.
struct S8980Array {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    S8980Array()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&size);
    }
};

// The story teller's map (0x30 bytes, at +0xD8).
struct S8980Map {
    char unk00[0x0C];      // 00
    uint32_t capacity;     // 0C
    uint32_t freeCount;    // 10
    uint32_t goodCount;    // 14
    void* sentinel;        // 18
    char unk20[0x08];      // 20
    void* entries;         // 28

    S8980Map() : capacity(0), freeCount(0), goodCount(0), sentinel(&DAT_1436e8dc0), entries(NULL) {}
};

// src: RTTI .?AV?$BSTEventSink@UTESQuestStageItemDoneEvent@@@@
struct TESQuestStageItemDoneEvent;
template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event* event, void* source) = 0;
};

// src: RTTI .?AU?$BSTSingletonSDM@VBGSStoryTeller@@UBSTSingletonSDMOpStaticBuffer@@@@ (simplified): publishes the
// object as the singleton when it is built.
template <class T>
struct S8980Singleton {
    char unk00;   // 00

    S8980Singleton();
};

// src: RTTI .?AVBGSStoryTeller@@
class BGSStoryTeller : public BSTEventSink<TESQuestStageItemDoneEvent>, public S8980Singleton<BGSStoryTeller> {
public:
    __forceinline BGSStoryTeller() : unkD0(false)
    {
        FUN_140436fc0(this);
    }
    virtual ~BGSStoryTeller();
    virtual uint32_t ProcessEvent(const TESQuestStageItemDoneEvent* event, void* source);

    static void* operator new(size_t, void* where)
    {
        return where;
    }

    static void operator delete(void*, void*)
    {
    }

    S8980Array array10;        // 10
    S8980Array array28;        // 28
    S8980Array array40;        // 40
    S8980Array array58;        // 58
    S8980Array array70;        // 70
    S8980Array array88;        // 88
    S8980Array arrayA0;        // A0
    S8980Array arrayB8;        // B8
    bool unkD0;                // D0
    S8980Map map;              // D8
};

template <class T>
__forceinline S8980Singleton<T>::S8980Singleton()
{
    DAT_1458d0778 = static_cast<T*>(this);
}

// src: RTTI .?AVBGSStoryTeller@@; its constructor.
BGSStoryTeller* FUN_1407f8980(BGSStoryTeller* teller)
{
    __assume(teller != NULL);
    return new (teller) BGSStoryTeller;
}
}   // namespace f4m_1407f8980

// @f4 0x1407f8d10
namespace f4m_1407f8d10 {
struct Object;

// A packed key.  src: reasoned name
struct Key {
    uint32_t id;
    uint16_t index;
    uint8_t kind;
};

void FUN_1407fafd0(Object* object, uint32_t id, uint16_t index, uint8_t kind);

// Unpacks the key for the call; continues with 0.
int FUN_1407f8d10(Object* object, const Key* key)
{
    FUN_1407fafd0(object, key->id, key->index, key->kind);
    return 0;
}
}   // namespace f4m_1407f8d10

// @f4 0x1407f8de0
namespace f4m_1407f8de0 {
void FUN_1407f8e10(void*, void*);
void FUN_1407f96d0(void*, void*);

void FUN_1407f8de0(void* apArg1, void* apArg2)
{
    FUN_1407f8e10(apArg1, apArg2);
    FUN_1407f96d0(apArg1, apArg2);
}
}   // namespace f4m_1407f8de0
