// src/f4staging/f4blk_140050000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <typeinfo>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>

// @f4 0x140056090
namespace f4m_140056090 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;

    bool FUN_140055da0(HashEntry* table, uint32_t hash, const uint64_t& key,
                       const uint64_t& value, uint64_t* previousValue);
    void FUN_140056870();
    void FUN_140056090(const uint64_t& key, const uint64_t& value, uint64_t* previousValue);
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

void HashMap::FUN_140056090(const uint64_t& key, const uint64_t& value, uint64_t* previousValue)
{
    uint32_t hashOutput;
    FUN_141b10830(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;
    while (!FUN_140055da0(entries, hash, key, value, previousValue))
        FUN_140056870();
}
}   // namespace f4m_140056090

// @f4 0x140056120
namespace f4m_140056120 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140056870(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140055f20(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140056120(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140055f20(table, table->entries, keyHash, key, value, extra)) {
        FUN_140056870(table);
    }
}
}   // namespace f4m_140056120

// @f4 0x140056320
namespace f4m_140056320 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140056810(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140056320(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140056810(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140056320

// @f4 0x140056430
namespace f4m_140056430 {
extern "C" void* FUN_140152c90(uint32_t id);
extern "C" char DAT_1436cb140[];
extern "C" char DAT_1436ce490[];
void* FUN_140056430(void* a, uint32_t* b) {
    void* p = FUN_140152c90(*b);
    return __RTDynamicCast(p, 0, DAT_1436cb140, DAT_1436ce490, 0);
}
}   // namespace f4m_140056430

// @f4 0x140056480
namespace f4m_140056480 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSSoundTagComponentBGSSoundTagSetEntry* FUN_140056480(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSSoundTagComponentBGSSoundTagSetEntry* BGSSoundTagComponentBGSSoundTagSetEntry::FUN_140056480(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140056480

// @f4 0x1400564d0
namespace f4m_1400564d0 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c4c558[];
    extern char DAT_142c4bf38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140055440(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_1400564d0 {
    void* vptr;

    FUN_1400564d0(int flag);
};

FUN_1400564d0::FUN_1400564d0(int flag)
{
    vptr = DAT_142c4c558;
    FUN_140055440(this);
    vptr = DAT_142c4bf38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1400564d0

// @f4 0x140056540
namespace f4m_140056540 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>>
struct BGSSoundTagComponentBGSSoundTagSetEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140056540(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSSoundTagComponentBGSSoundTagSetEntryAllocator::FUN_140056540(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSSoundTagComponentBGSSoundTagSetEntry), 0, false);
}
}   // namespace f4m_140056540

// @f4 0x1400565b0
namespace f4m_1400565b0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry_1400565b0(void*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_1400565b0

// @f4 0x140056610
namespace f4m_140056610 {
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

HashNode* FUN_140056610(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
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
}   // namespace f4m_140056610

// @f4 0x140056670
namespace f4m_140056670 {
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

bool FUN_140056670(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_140056670

// @f4 0x140056720
namespace f4m_140056720 {
// BSTScatterTableEntry<BGSSoundTagComponent*, BGSSoundTagSet*>: one slot of the hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntry {
    void* key;
    void* value;
    BGSSoundTagComponentBGSSoundTagSetEntry* next;
};

// BSTScatterTableKernel for keys BGSSoundTagComponent* and values BGSSoundTagSet*: the counts of a hash table.
struct BGSSoundTagComponentBGSSoundTagSetEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSoundTagComponentBGSSoundTagSetEntry* FUN_140056720(BGSSoundTagComponentBGSSoundTagSetEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSoundTagComponentBGSSoundTagSetEntry* BGSSoundTagComponentBGSSoundTagSetEntryKernel::FUN_140056720(BGSSoundTagComponentBGSSoundTagSetEntry* entries)
{
    BGSSoundTagComponentBGSSoundTagSetEntry* entry = nullptr;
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
}   // namespace f4m_140056720

// @f4 0x140056780
namespace f4m_140056780 {
extern "C" void FUN_141b10830(int* out, uint64_t value, int zero);
int FUN_140056780(void* a, uint64_t* b) {
    int n;
    FUN_141b10830(&n, *b, 0);
    return n;
}
}   // namespace f4m_140056780

// @f4 0x140056810
namespace f4m_140056810 {
void FUN_140056810()
{
}
}   // namespace f4m_140056810

// @f4 0x140056820
namespace f4m_140056820 {
// Returns the given object unchanged.
void* FUN_140056820(void* object)
{
    return object;
}
}   // namespace f4m_140056820

// @f4 0x140056830
namespace f4m_140056830 {
// Returns the given object unchanged.
void* FUN_140056830(void* object)
{
    return object;
}
}   // namespace f4m_140056830

// @f4 0x140056840
namespace f4m_140056840 {
extern uint8_t DAT_1436ce488[];

// Returns the address of a static object.
void* FUN_140056840()
{
    return DAT_1436ce488;
}
}   // namespace f4m_140056840

// @f4 0x140056850
namespace f4m_140056850 {
struct NodeLinks
{
    void* unk00;
    void* unk08;
};

void* FUN_140056850(NodeLinks* self)
{
    return &self->unk08;
}
}   // namespace f4m_140056850

// @f4 0x140056860
namespace f4m_140056860 {
struct ValueCell {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
};

void* FUN_140056860(ValueCell* self)
{
    return &self->unk08;
}
}   // namespace f4m_140056860

// @f4 0x140056870
namespace f4m_140056870 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

inline void EnsureMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
}

// One slot of the hash map; a slot is free while its chain link is null.
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* unk18;
    HashEntry* entries;

    void FUN_140056b50(HashEntry* table, uint32_t hash, HashEntry* source);
    void FUN_140056870();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashMap::FUN_140056870()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    EnsureMemoryManager();
    HashEntry* newEntries = static_cast<HashEntry*>(
        FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(HashEntry), 0, false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140056b50(entries, hash, entry);
            }
            ++entry;
        }
        EnsureMemoryManager();
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140056870

// @f4 0x140056980
namespace f4m_140056980 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

struct ScatterHolder {
    uint64_t field_0;
    ScatterTable table;
};

struct Key {
    uint32_t value;
};

void FUN_141b10830(Key* hash, uint64_t key, uint32_t mode);
bool FUN_140055b10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool FUN_140056980(ScatterHolder* holder, const uint64_t* key)
{
    ScatterTable* table = &holder->table;
    Key hash;
    FUN_141b10830(&hash, *key, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return FUN_140055b10(table, entries, hashValue, key, &result);
}
}   // namespace f4m_140056980

// @f4 0x1400569d0
namespace f4m_1400569d0 {
// FUN_1400569d0: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x1400569d0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

void FUN_140055b10(void* object, void* value, void* extra, void* extra2, void* buffer);

struct TempBuffer
{
    void* first;
    void* second;
};

void FUN_1400569d0(void* object, void* value, void* extra, void* extra2)
{
    TempBuffer buffer;
    FUN_140055b10(object, value, extra, extra2, &buffer);
}
}   // namespace f4m_1400569d0

// @f4 0x1400569f0
namespace f4m_1400569f0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);
bool FUN_140055a30(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

bool FUN_1400569f0(TableOwner* owner, void* const& key, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    FUN_141b10830(hash, key, 0);
    void* foundValue = value;
    return FUN_140055a30(table, table->entries, hash, key, foundValue);
}
}   // namespace f4m_1400569f0

// @f4 0x140056a50
namespace f4m_140056a50 {
void FUN_140055a30(void* object, void* source, void* count, void* context, void*& value);

void FUN_140056a50(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    FUN_140055a30(object, source, count, context, copy);
}
}   // namespace f4m_140056a50

// @f4 0x140056a80
namespace f4m_140056a80 {
extern "C" void FUN_141b10830(int* out, uint64_t value, int zero);
extern "C" void FUN_140055a30(void* self, void* p, uint32_t n, void* q, void* extra);
struct S { char pad[0x20]; void* f20; };
void FUN_140056a80(S* self, uint64_t* b, uint64_t v) {
    int tmp;
    FUN_141b10830(&tmp, *b, 0);
    int n = tmp;
    uint64_t local = v;
    FUN_140055a30(self, self->f20, n, b, &local);
}
}   // namespace f4m_140056a80

// @f4 0x140056ae0
namespace f4m_140056ae0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

struct Key {
    uint32_t value;
};

void FUN_141b10830(Key* hash, uint64_t key, uint32_t mode);
bool FUN_140055b10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, void* result);

bool FUN_140056ae0(ScatterTable* table, const uint64_t* key)
{
    Key hash;
    FUN_141b10830(&hash, *key, 0);
    uint32_t hashValue = hash.value;
    void* entries = table->entries;
    uint8_t result;
    return FUN_140055b10(table, entries, hashValue, key, &result);
}
}   // namespace f4m_140056ae0

// @f4 0x140056b50
namespace f4m_140056b50 {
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

extern HashEntry* FUN_140056720(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140056b50(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140056720(table, entries);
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
}   // namespace f4m_140056b50

// @f4 0x140056ca0
namespace f4m_140056ca0 {
struct HashMap_140056ca0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140055f20(HashMap_140056ca0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140056870(HashMap_140056ca0* map);

void FUN_140056ca0(HashMap_140056ca0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140055f20(map, map->entries, keyHash, key, value, &result))
        FUN_140056870(map);
}
}   // namespace f4m_140056ca0

// @f4 0x140056dc0
namespace f4m_140056dc0 {
extern "C" void* FUN_141c93980(void* a, void* b, bool c, bool d);
extern "C" char DAT_1458cf0e0;
bool FUN_140056dc0(void* a)
{
    void* r = FUN_141c93980(a, &DAT_1458cf0e0, true, true);
    return r != nullptr;
}
}   // namespace f4m_140056dc0

// @f4 0x140056df0
namespace f4m_140056df0 {
class BSFixedString { public: const char* p; };
class NiAVObject { public: char unk00[0x60]; float tx, ty, tz; };
class hkVector4f { public: __m128 v; };
class InitActionI;
class ExtraInitActions
{
public:
    static ExtraInitActions* GetOrCreate(TESObjectREFR& r);
    InitActionI* Find(unsigned int id) const;
};
class BSUtilities { public: static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool a, bool b); };
extern BSFixedString DAT_1458cf0e0;
extern BSFixedString DAT_1458cf0e8;
extern float DAT_1458cf0d8;
extern hkVector4f DAT_143828470;
namespace BGSConveyorBelt
{
enum Errors { E0 };
Errors Add(TESObjectREFR& r, const BSFixedString& n, const hkVector4f& v, bool a, bool b);
// src: PC_PDB_2019 0x140056df0
Errors FUN_140056df0(TESObjectREFR& arReference, NiAVObject& ar3d)
{
    NiAVObject* belt = BSUtilities::GetObjectByName(&ar3d, DAT_1458cf0e0, true, true);
    NiAVObject* dir = BSUtilities::GetObjectByName(&ar3d, DAT_1458cf0e8, true, true);
    if (belt)
    {
        hkVector4f linVel; linVel.v = _mm_load_ps((const float*)&DAT_143828470);
        if (dir)
        {
            float* f = (float*)&linVel;
            f[0] = DAT_1458cf0d8 * dir->tx;
            f[1] = DAT_1458cf0d8 * dir->ty;
            f[2] = DAT_1458cf0d8 * dir->tz;
            f[3] = 0.0f;
        }
        if (!ExtraInitActions::GetOrCreate(arReference)->Find(2))
            return Add(arReference, DAT_1458cf0e0, linVel, true, false);
    }
    return (Errors)0;
}
}
}   // namespace f4m_140056df0
