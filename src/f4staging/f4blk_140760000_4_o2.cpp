// src/f4staging/f4blk_140760000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140764020
namespace f4m_140764020 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140764020(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140764020(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140764020

// @f4 0x140764080
namespace f4m_140764080 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140764080(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140764080(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140764080

// @f4 0x140764130
namespace f4m_140764130 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_140764130(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140764130

// @f4 0x140764190
namespace f4m_140764190 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140764190(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140764190

// @f4 0x140764220
namespace f4m_140764220 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140764220
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140764220* next;
};

struct HashMap_140764220
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140764220* sentinel;
    uint64_t unk18;
    HashMapEntry_140764220* entries;
};

bool FUN_140764220(const HashMap_140764220* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140764220* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140764220* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140764220

// @f4 0x1407642b0
namespace f4m_1407642b0 {
// FUN_1407642b0: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1407642b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1407603c0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void FUN_1407642b0(const uint32_t& a_key, void* a_value);
};

void Table_1407642b0::FUN_1407642b0(const uint32_t& a_key, void* a_value)
{
	Table_1407642b0* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1407603c0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1407642b0

// @f4 0x140764300
namespace f4m_140764300 {
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140764300_Entry {
    uint64_t val;
    _140764300_Entry* next;
};

struct _140764300_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140764300_Entry* sentinel;
    uint64_t f18;
    _140764300_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140764300(const uint64_t* key, uint64_t* out);
};

bool _140764300_Table::Find_140764300(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    FUN_141b10830(&h, *key, 0);
    _140764300_Entry* found = 0;
    if (entries) {
        _140764300_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140764300

// @f4 0x140764390
namespace f4m_140764390 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed); // CRC-32 of an 8-byte key

struct Entry_140764390;

// A hash table keyed by 8-byte values.
struct Table_140764390
{
    Entry_140764390* FUN_140760320(Entry_140764390* entries, uint32_t hash, const uint64_t* key, uint64_t value); // looks the key up
    Entry_140764390* FUN_140764390(const uint64_t* key, uint64_t value);

    uint8_t          unk00[0x20];
    Entry_140764390* entries; // 0x20
};

// Hashes the key and looks it up.
Entry_140764390* Table_140764390::FUN_140764390(const uint64_t* key, uint64_t value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_140760320(entries, hash, key, value);
}
}   // namespace f4m_140764390

// @f4 0x1407643f0
namespace f4m_1407643f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

typedef volatile long InterlockedCount;

class BSSafeSleep {
public:
    BSSafeSleep() : yields(0) {}

    void Wait()
    {
        if (yields < 10000) {
            ++yields;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

private:
    unsigned int yields;
};

struct ObstacleTaskData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class NavMeshObstacleManager {
    unsigned char obstacleState[0x270];
    BSTArray<ObstacleTaskData*> BackgroundTasks;
    BSTArray<ObstacleTaskData*> ProcessedTasks;
    BSSpinLock ProcessedTaskLock;

    unsigned int GetBackgroundTaskCount();
};

// src: PC_PDB_2019 0x1407643f0
unsigned int NavMeshObstacleManager::GetBackgroundTaskCount()
{
    BSSpinLock& lock = ProcessedTaskLock;
    const unsigned long thread = GetCurrentThreadId();
    InterlockedCount* const count = reinterpret_cast<InterlockedCount*>(&lock.lockCount);
    if (lock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(count, 1, 0) != 0)
            sleeper.Wait();
        lock.owningThread = thread;
        _mm_mfence();
    }
    const unsigned int taskCount = BackgroundTasks.size;
    lock.Unlock();
    return taskCount;
}
}   // namespace f4m_1407643f0

// @f4 0x1407644e0
namespace f4m_1407644e0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1407644e0 { uint64_t key; ScatterEntry_1407644e0* next; };

struct ScatterTable_1407644e0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1407644e0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1407644e0* entries;

    __forceinline ScatterEntry_1407644e0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_1407644e0* result = 0;
        if (entries) {
            ScatterEntry_1407644e0* e = &entries[hash & (capacity - 1)];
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

struct Owner_1407644e0 {
    uint8_t pad0[0x8];
    ScatterTable_1407644e0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_1407644e0(Owner_1407644e0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_1407644e0

// @f4 0x140764570
namespace f4m_140764570 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140764570(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140764570

// @f4 0x1407645d0
namespace f4m_1407645d0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407645d0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407645d0

// @f4 0x140764630
namespace f4m_140764630 {
// Scatter-table entry: key plus the link to the next entry in its bucket.
// src: PDB 1.10.155 (BSTScatterTableEntry<bhkNPCollisionObject const *,...,BSTSetKeyValuePolicy>)
struct ObstacleTableEntry
{
    const void* Item;               // offset 0
    ObstacleTableEntry* pNext;      // offset 8
};

// Scatter-table kernel: tracks the free-list state of the table.
// src: PDB 1.10.155 (BSTScatterTableKernel<BSTScatterTableTraits<...>,8>)
struct ObstacleTableKernel
{
    char reserved;                  // offset 0
    unsigned int uiSize;            // offset 4
    unsigned int uiFree;            // offset 8
    unsigned int uiLastFree;        // offset 0xC
    ObstacleTableEntry* pTerminator; // offset 0x10

    ObstacleTableEntry* FUN_140764630(ObstacleTableEntry* apTable);
};

// Returns an unused entry from the table's free list, or null when none is free.
ObstacleTableEntry* ObstacleTableKernel::FUN_140764630(ObstacleTableEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ObstacleTableEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            ObstacleTableEntry* entry = &apTable[uiLastFree];
            if (entry->pNext == nullptr)
                result = entry;
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140764630

// @f4 0x140764680
namespace f4m_140764680 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_140764680(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140764680

// @f4 0x140764760
namespace f4m_140764760 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SpinCounter
{
    uint32_t count;
};

class NavMeshObstacleManager
{
public:
    unsigned int GetProcessedTaskCount();

private:
    uint8_t m_bUpdateAllObstacles;
    uint64_t m_kFormIDMap[6];
    uint64_t m_kQueuedRefsToAdd[3];
    uint64_t m_kQueuedRefsToRemove[3];
    uint64_t m_kObstaclesUpdate[3];
    uint64_t m_kObstaclesToAddToUpdate[3];
    uint64_t m_kObstaclesToRemoveFromUpdate[3];
    uint64_t m_kColObjToObstacleMap[6];
    uint64_t m_kRemoveSignalSet[6];
    uint64_t m_kLostCollisionObjectSet[6];
    uint64_t m_kQueuedClosedDoor[3];
    uint64_t m_kQueuedOpenDoor[3];
    uint64_t m_kQueuedRemovedDoor[3];
    uint64_t m_kOpenDoorMap[6];
    uint64_t m_kClosedDoorMap[6];
    uint64_t m_kObstacleTaskletJobber[11];
    uint64_t m_kCurrentNavMeshTaskMap[6];
    uint64_t m_kBackgroundTasks[3];
    uint64_t m_kProcessedTasksData;
    uint64_t m_kProcessedTasksCapacity;
    uint32_t m_uiProcessedTaskCount;
    uint32_t m_uiProcessedTaskPad;
    BSSpinLock ProcessedTaskLock;
};

// src: PC_PDB_2019 0x140764760
unsigned int NavMeshObstacleManager::GetProcessedTaskCount()
{
    uint32_t threadId = GetCurrentThreadId();
    if (ProcessedTaskLock.owningThread == threadId)
    {
        _InterlockedIncrement((long*)&ProcessedTaskLock.lockCount);
    }
    else
    {
        SpinCounter spins = { 0 };
        while (_InterlockedCompareExchange((long*)&ProcessedTaskLock.lockCount, 1, 0) != 0)
        {
            if (spins.count < 10000)
            {
                ++spins.count;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        ProcessedTaskLock.owningThread = threadId;
        _mm_mfence();
    }

    uint32_t result = m_uiProcessedTaskCount;
    ProcessedTaskLock.Unlock();
    return result;
}
}   // namespace f4m_140764760

// @f4 0x140764910
namespace f4m_140764910 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_140764910(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140764910

// @f4 0x140764b20
namespace f4m_140764b20 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140764b20(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140764b20

// @f4 0x140764b50
namespace f4m_140764b50 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESObjectREFRPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESObjectREFR*));
}
}   // namespace f4m_140764b50

// @f4 0x140764b80
namespace f4m_140764b80 {
struct NiPointerBSNavmeshObstacleData;  // NiPointer<BSNavmeshObstacleData>

// BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSNavmeshObstacleDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSNavmeshObstacleData>) */);
}
}   // namespace f4m_140764b80

// @f4 0x140764bb0
namespace f4m_140764bb0 {
// Does nothing (an empty override or callback).
void FUN_140764bb0()
{
}
}   // namespace f4m_140764bb0

// @f4 0x140764bc0
namespace f4m_140764bc0 {
// Does nothing (an empty override or callback).
void FUN_140764bc0()
{
}
}   // namespace f4m_140764bc0

// @f4 0x140764bd0
namespace f4m_140764bd0 {
// Does nothing (an empty override or callback).
void FUN_140764bd0()
{
}
}   // namespace f4m_140764bd0

// @f4 0x140764be0
namespace f4m_140764be0 {
// Does nothing (an empty override or callback).
void FUN_140764be0()
{
}
}   // namespace f4m_140764be0

// @f4 0x140764bf0
namespace f4m_140764bf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140764cd0(void*);

void FUN_140764bf0(Object* apArg1)
{
    FUN_140764cd0(&apArg1->m8);
}
}   // namespace f4m_140764bf0

// @f4 0x140764c00
namespace f4m_140764c00 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140764d60(void*);

void FUN_140764c00(Object* apArg1)
{
    FUN_140764d60(&apArg1->m8);
}
}   // namespace f4m_140764c00

// @f4 0x140764c10
namespace f4m_140764c10 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140764c10(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140764c10

// @f4 0x140764c70
namespace f4m_140764c70 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140764c70(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140764c70

// @f4 0x140764cd0
namespace f4m_140764cd0 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool FUN_140764cd0(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140764cd0

// @f4 0x140764d60
namespace f4m_140764d60 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool FUN_140764d60(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140764d60

// @f4 0x140764f70
namespace f4m_140764f70 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_140765a60(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140764f70();
};

void BSTScatterTable::FUN_140764f70() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140765a60(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140764f70
