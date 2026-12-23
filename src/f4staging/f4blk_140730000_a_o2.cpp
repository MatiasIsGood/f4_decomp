// src/f4staging/f4blk_140730000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14073a030
namespace f4m_14073a030 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14073a030(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14073a030

// @f4 0x14073a120
namespace f4m_14073a120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14073a120(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14073a120

// @f4 0x14073a1b0
namespace f4m_14073a1b0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_140739750(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_140739750(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_14073a1b0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_14073a1b0

// @f4 0x14073a210
namespace f4m_14073a210 {
struct ScatterEntry
{
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    ScatterEntry* entries;
    ScatterEntry* chainEnd;

    ScatterEntry* FUN_14073a210(ScatterEntry* buckets, uint32_t hash, const void* const& key);
};

ScatterEntry* ScatterTable::FUN_14073a210(ScatterEntry* buckets, uint32_t hash, const void* const& key)
{
    ScatterEntry* result = 0;
    if (buckets)
    {
        const size_t index = static_cast<size_t>(capacity - 1) & hash;
        ScatterEntry* entry = buckets + index;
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
            } while (entry && entry != chainEnd);
        }
    }
    return result;
}
}   // namespace f4m_14073a210

// @f4 0x14073a270
namespace f4m_14073a270 {
struct S {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t field_0x20;
};

extern "C" {
void FUN_141b10830(int* out, uint64_t a2, int a3);
void FUN_140739750(S* a1, uint64_t a2, int a3, uint64_t* a4, uint64_t a5);
}

void FUN_14073a270(S* self, uint64_t* a2, uint64_t a3)
{
    int local;
    FUN_141b10830(&local, *a2, 0);
    FUN_140739750(self, self->field_0x20, local, a2, a3);
}
}   // namespace f4m_14073a270

// @f4 0x14073a2d0
namespace f4m_14073a2d0 {
// A slot in the probe array: the key marks the slot as occupied.
// src: reasoned name (hash-table probe array)
struct ProbeSlot {
    void* link;
    void* value;
    void* key;
};

// State kept next to the probe array: table length, how many free slots are
// left, and the index where the next probe starts.
// src: reasoned name (hash-table cursor)
struct ProbeCursor {
    uint32_t reserved;
    uint32_t length;
    uint32_t remaining;
    uint32_t index;
};

// Walks the probe array backwards until it finds a vacant slot, then returns
// that slot and consumes one from the remaining-free count.
ProbeSlot* FUN_14073a2d0(ProbeCursor* cursor, ProbeSlot* slots) {
    ProbeSlot* found = nullptr;
    if (cursor->remaining != 0) {
        uint32_t mask = cursor->length - 1;
        while (found == nullptr) {
            cursor->index = (cursor->index - 1) & mask;
            ProbeSlot* slot = &slots[cursor->index];
            if (slot->key == nullptr)
                found = slot;
        }
        --cursor->remaining;
    }
    return found;
}
}   // namespace f4m_14073a2d0

// @f4 0x14073a350
namespace f4m_14073a350 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14073a350(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14073a350

// @f4 0x14073a3e0
namespace f4m_14073a3e0 {
// Does nothing (an empty override or callback).
void FUN_14073a3e0()
{
}
}   // namespace f4m_14073a3e0

// @f4 0x14073a3f0
namespace f4m_14073a3f0 {
// Returns the object pointer it is given.
void* FUN_14073a3f0(void* object) {
    return object;
}
}   // namespace f4m_14073a3f0

// @f4 0x14073a400
namespace f4m_14073a400 {
// Returns its argument unchanged.
void* FUN_14073a400(void* object)
{
    return object;
}
}   // namespace f4m_14073a400

// @f4 0x14073a410
namespace f4m_14073a410 {
// src: reasoned name

extern unsigned char DAT_143743d18[];

void* FUN_14073a410()
{
    return DAT_143743d18;
}
}   // namespace f4m_14073a410

// @f4 0x14073a420
namespace f4m_14073a420 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14073a420(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14073a420

// @f4 0x14073a430
namespace f4m_14073a430 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14073a430(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14073a430

// @f4 0x14073a440
namespace f4m_14073a440 {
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
extern "C" void FUN_14073a640(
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
    void FUN_14073a440();
};

void BSTScatterTable::FUN_14073a440() {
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
                FUN_14073a640(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14073a440

// @f4 0x14073a570
namespace f4m_14073a570 {
struct Entry;
struct Table
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t scanHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};
struct Registry
{
    void* dispatch;
    Table table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_140739580(Table* table, Entry* entries, uint32_t hash, const uint64_t* key, bool* removedValue);

bool FUN_14073a570(Registry* registry, const uint64_t* key)
{
    uint32_t hash;
    Table* table = &registry->table;
    FUN_141b10830(&hash, *key, 0);
    bool removedValue;
    return FUN_140739580(table, table->entries, hash, key, &removedValue);
}
}   // namespace f4m_14073a570

// @f4 0x14073a5c0
namespace f4m_14073a5c0 {
uintptr_t FUN_140739580(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14073a5c0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140739580(self, a, b, c, scratch);
}
}   // namespace f4m_14073a5c0

// @f4 0x14073a5e0
namespace f4m_14073a5e0 {
struct HashMap_14073a5e0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140739580(HashMap_14073a5e0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14073a5e0(HashMap_14073a5e0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140739580(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14073a5e0

// @f4 0x14073a640
namespace f4m_14073a640 {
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
    bool FUN_14073a640(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_14073a2d0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_14073a640(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_14073a2d0(this, entries);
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
}   // namespace f4m_14073a640

// @f4 0x14073a790
namespace f4m_14073a790 {
struct HashMap_14073a790
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1407398c0(HashMap_14073a790* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14073a440(HashMap_14073a790* map);

void FUN_14073a790(HashMap_14073a790* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1407398c0(map, map->entries, keyHash, key, value, &result))
        FUN_14073a440(map);
}
}   // namespace f4m_14073a790

// @f4 0x14073a900
namespace f4m_14073a900 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14073a900(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14073a900

// @f4 0x14073a950
namespace f4m_14073a950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14073a950(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14073a950

// @f4 0x14073aa40
namespace f4m_14073aa40 {
extern "C" void* DAT_145aa4288;
extern "C" void FUN_1400f9fe0(void* a, void* b, float* out);

extern "C" void FUN_14073aa40(void* self, float value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* rdx = *reinterpret_cast<void**>(p + 0x30);
    float result;
    FUN_1400f9fe0(DAT_145aa4288, reinterpret_cast<uint8_t*>(rdx) + 0xA0, &result);
    *reinterpret_cast<float*>(p + 0x38) = result - value;
}
}   // namespace f4m_14073aa40
