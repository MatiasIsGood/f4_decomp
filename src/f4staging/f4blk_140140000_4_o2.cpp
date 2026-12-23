// src/f4staging/f4blk_140140000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x140144150
namespace f4m_140144150 {
// Embedded interface at +0x48 that answers membership queries.
class MembershipQuery140144150
{
public:
    virtual void Unknown00();
    virtual bool Contains(const void* entry);
};

struct QueryOwner140144150 {
    uint8_t unknown00[0x48];
    MembershipQuery140144150 query;
};

extern uint8_t DAT_1458d4e98[]; // excluded entry (flag set)
extern uint8_t DAT_1458d4ea0[]; // excluded entry (flag clear)
extern uint8_t DAT_1458d3540[]; // required entry (flag set)
extern uint8_t DAT_1458d3548[]; // required entry (flag clear)

bool FUN_1401f2e00(QueryOwner140144150* owner);

// True when the owner qualifies, does not contain the excluded entry and does contain the required one; the flag
// picks which pair of entries is tested.
bool FUN_140144150(QueryOwner140144150* owner, bool flag)
{
    bool result = false;
    if (FUN_1401f2e00(owner)) {
        const void* excluded = DAT_1458d4ea0;
        if (flag) {
            excluded = DAT_1458d4e98;
        }
        if (owner->query.Contains(excluded)) {
            result = false;
        } else if (owner->query.Contains(flag ? DAT_1458d3540 : DAT_1458d3548)) {
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140144150

// @f4 0x140144220
namespace f4m_140144220 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140144220(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140144220

// @f4 0x1401442a0
namespace f4m_1401442a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401442a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401442a0

// @f4 0x140144330
namespace f4m_140144330 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140144330(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140144330

// @f4 0x140144380
namespace f4m_140144380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140144380(ManagedObject* const& object)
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
}   // namespace f4m_140144380

// @f4 0x140144400
namespace f4m_140144400 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140144400(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140144400

// @f4 0x140144420
namespace f4m_140144420 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140144420(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140144420

// @f4 0x140144490
namespace f4m_140144490 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140144490: hash a 64-bit value with the supplied seed.
uint32_t FUN_140144490(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140144490

// @f4 0x1401444b0
namespace f4m_1401444b0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1401444b0(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_1401444b0

// @f4 0x1401444d0
namespace f4m_1401444d0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_1401444d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1401444d0

// @f4 0x1401445a0
namespace f4m_1401445a0 {
struct FlagEntry
{
    const char* key;
    uint8_t value;
    FlagEntry* next;
};

struct FlagTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FlagEntry* chainEnd;
};

bool FUN_1401445a0(const FlagTable* table, FlagEntry* entries, uint32_t hash,
                   const char* const& key, uint8_t* value)
{
    FlagEntry* result = 0;
    if (entries)
    {
        const size_t mask = table->capacity - 1;
        FlagEntry* entry = entries + (mask & static_cast<size_t>(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    const bool found = result != 0;
    if (found)
        *value = result->value;
    return found;
}
}   // namespace f4m_1401445a0

// @f4 0x140144610
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140144610 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140144610(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140144610
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401446d0
namespace f4m_1401446d0 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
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

extern HashEntry* FUN_140145060(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1401446d0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140145060(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1401446d0

// @f4 0x140144840
namespace f4m_140144840 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140145420(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1401446d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140144840(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401446d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140145420(table);
    }
}
}   // namespace f4m_140144840

// @f4 0x1401449f0
namespace f4m_1401449f0 {
extern "C" void FUN_141ba68d0(void* self);
extern "C" void* DAT_142c58528;
extern "C" float DAT_1436d5fc0;

struct BSAutoCloseController_1401449f0 {
    void* vtable;
    uint8_t unk08[0x40];
    int32_t unk48;
    float unk4c;
};

extern "C" BSAutoCloseController_1401449f0* FUN_1401449f0(BSAutoCloseController_1401449f0* self, int32_t* src)
{
    FUN_141ba68d0(self);
    self->vtable = &DAT_142c58528;
    self->unk48 = *src;
    self->unk4c = DAT_1436d5fc0;
    return self;
}
}   // namespace f4m_1401449f0

// @f4 0x140144a70
namespace f4m_140144a70 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Hash map bucket: key, value, then the chain link (null when the bucket is free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map with its bucket block on the game heap.
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t lastFree;   // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t unk18;
    MapEntry* entries;   // 0x20
};

void FUN_1401452a0(MapEntry* entry, uint64_t* value);

// clear: destroys every used bucket, frees the block and resets the counts.
void FUN_140144a70(HashMap* map)
{
    if (map->entries)
    {
        MapEntry* entry = map->entries;
        uint32_t remaining = map->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                FUN_1401452a0(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(map->entries);
        map->capacity = 0;
        map->freeCount = 0;
        map->entries = 0;
        map->lastFree = 0;
    }
    else
    {
        map->capacity = 0;
        map->freeCount = 0;
        map->lastFree = 0;
    }
}
}   // namespace f4m_140144a70

// @f4 0x140144b70
namespace f4m_140144b70 {
extern void* DAT_142c58528[];

struct TESObjectREFR;
struct BSHandleRefObject;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct BSPointerHandleTESObjectREFR {
    uint32_t m_handle;
};

struct BSHandleRefObject {
    void** m_vftable;
    long m_refCount;
};

struct TESObjectREFR {
    uint8_t m_padding[0x20];
    BSHandleRefObject m_handleRefObject;
};

struct RefHolder {
    TESObjectREFR* ptr;
};

extern "C" {
bool FUN_14000ab60(BSPointerHandleTESObjectREFR* handle, NiPointerTESObjectREFR* spref);
bool FUN_140143720(TESObjectREFR* object, bool open, bool force);
void FUN_141ba6950(void* controller);
}

namespace {
struct BSAutoCloseController {
    virtual ~BSAutoCloseController();
    uint8_t m_padding[0x40];
    BSPointerHandleTESObjectREFR m_handle;
    float m_timer;
};
}

// Releases the tracked form when the controller goes away.
// src: PC_PDB_2019 0x140144b70
BSAutoCloseController::~BSAutoCloseController()
{
    *reinterpret_cast<void**>(this) = DAT_142c58528;
    if (!(m_timer <= 0.0f)) {
        NiPointerTESObjectREFR object;
        object.m_pObject = nullptr;
        FUN_14000ab60(&m_handle, &object);
        if (object.m_pObject) {
            RefHolder ref;
            ref.ptr = object.m_pObject;
            FUN_140143720(ref.ptr, false, true);
            BSHandleRefObject* refObject = &ref.ptr->m_handleRefObject;
            if ((_InterlockedDecrement(&refObject->m_refCount) & 0x3ff) == 0)
                reinterpret_cast<void(__fastcall *)(BSHandleRefObject*)>(refObject->m_vftable[1])(refObject);
        }
    }
    FUN_141ba6950(this);
}
}   // namespace f4m_140144b70

// @f4 0x140144bf0
namespace f4m_140144bf0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140144bf0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140144bf0

// @f4 0x140144c70
namespace f4m_140144c70 {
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

// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBoolEntry* FUN_140144c70(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRBoolEntry* TESObjectREFRBoolEntry::FUN_140144c70(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140144c70

// @f4 0x140144cc0
namespace f4m_140144cc0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140144b70(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140144cc0(void* object, uint32_t flags)
{
    FUN_140144b70(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140144cc0

// @f4 0x140144d30
namespace f4m_140144d30 {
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

// BSTScatterTableEntry<TESObjectREFR*, bool>: one slot of the hash table.
struct TESObjectREFRBoolEntry {
    void* key;
    bool value;
    TESObjectREFRBoolEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR*, bool>>
struct TESObjectREFRBoolEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140144d30(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectREFRBoolEntryAllocator::FUN_140144d30(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESObjectREFRBoolEntry), 0, false);
}
}   // namespace f4m_140144d30

// @f4 0x140144dc0
namespace f4m_140144dc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_140144dc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140144dc0

// @f4 0x140144e00
namespace f4m_140144e00 {
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

extern BSReadWriteLock DAT_1458d3538;
extern "C" void FUN_141b109b0(BSReadWriteLock* lock);
extern "C" void FUN_141b10c00(BSReadWriteLock* lock);
extern "C" void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t maxCount);

static inline uint32_t HashKey(const void* arRef) {
    uint32_t hash;
    FUN_141b10830(&hash, arRef, 0);
    return hash;
}

struct StateHashEntry {
    const void* key;
    uint64_t val;
    StateHashEntry* next;
};

extern StateHashEntry* DAT_1436d5ff8;
extern uint32_t DAT_1436d5fdc;
extern StateHashEntry* DAT_1436d5fe8;
extern uint32_t DAT_1436d5fe0;

// src: PC_PDB_2019 0x140144e00
void fn_140144e00(const void* arRef) {
    FUN_141b109b0(&DAT_1458d3538);
    uint32_t hash = HashKey(arRef);
    StateHashEntry* table = DAT_1436d5ff8;
    if (table) {
        StateHashEntry* cur = &table[hash & (DAT_1436d5fdc - 1)];
        if (cur->next) {
            StateHashEntry* sentinel = DAT_1436d5fe8;
            StateHashEntry* prev = 0;
            do {
                if (cur->key == arRef) {
                    StateHashEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(StateHashEntry), next, sizeof(StateHashEntry));
                        next->next = 0;
                    }
                    ++DAT_1436d5fe0;
                    FUN_141b10c00(&DAT_1458d3538);
                    return;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != sentinel);
            FUN_141b10c00(&DAT_1458d3538);
            return;
        }
    }
    FUN_141b10c00(&DAT_1458d3538);
}
}   // namespace f4m_140144e00

// @f4 0x140144f00
namespace f4m_140144f00 {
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

    TableEntry* FUN_140144f00(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140144f00(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140144f00

// @f4 0x140144f70
namespace f4m_140144f70 {
struct Node {
    uint64_t key;
    uint8_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;
    uint64_t unk18;
    Node* buckets;

    bool FUN_140144f70(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool Map::FUN_140144f70(const uint64_t* key, uint8_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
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
}   // namespace f4m_140144f70
