// src/f4staging/f4blk_1405d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1405d2020
namespace f4m_1405d2020 {
// FUN_1405d2020: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405d2020
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1405c4a90(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1405d2020
{
	void*           vtbl;   // 00
	Table_1405d2020 table;  // 08

	void FUN_1405d2020(void* const& a_key, void* a_value);
};
void Owner_1405d2020::FUN_1405d2020(void* const& a_key, void* a_value)
{
	Table_1405d2020* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1405c4a90(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d2020

// @f4 0x1405d2080
namespace f4m_1405d2080 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1405c48d0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1405d2080(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1405c48d0(a, b, c, d, &value);
}
}   // namespace f4m_1405d2080

// @f4 0x1405d20b0
namespace f4m_1405d20b0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1405c49b0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1405d20b0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1405c49b0(a, b, c, d, &value);
}
}   // namespace f4m_1405d20b0

// @f4 0x1405d20e0
namespace f4m_1405d20e0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_1405c4a90(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_1405d20e0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_1405c4a90(a, b, c, d, &value);
}
}   // namespace f4m_1405d20e0

// @f4 0x1405d2110
namespace f4m_1405d2110 {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* FUN_1405d2110(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict in) {
    ScatterEntry* current = in->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                FUN_141b107a0(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, in->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = in->end;
    return result;
}

}   // namespace f4m_1405d2110

// @f4 0x1405d2200
namespace f4m_1405d2200 {
// FUN_1405d2200: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1405d2200
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1405c48d0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_1405d2200(const uint32_t& a_key, void* a_value);
};

void Table_1405d2200::FUN_1405d2200(const uint32_t& a_key, void* a_value)
{
	Table_1405d2200* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1405c48d0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d2200

// @f4 0x1405d2260
namespace f4m_1405d2260 {
// FUN_1405d2260: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405d2260
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1405c49b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_1405d2260(void* const& a_key, void* a_value);
};

void Table_1405d2260::FUN_1405d2260(void* const& a_key, void* a_value)
{
	Table_1405d2260* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1405c49b0(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d2260

// @f4 0x1405d22c0
namespace f4m_1405d22c0 {
// FUN_1405d22c0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405d22c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1405c4a90(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_1405d22c0(void* const& a_key, void* a_value);
};

void Table_1405d22c0::FUN_1405d22c0(void* const& a_key, void* a_value)
{
	Table_1405d22c0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_1405c4a90(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d22c0

// @f4 0x1405d2320
namespace f4m_1405d2320 {
void FUN_1405d2320(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405d2320

// @f4 0x1405d2380
namespace f4m_1405d2380 {
void FUN_1405d2380(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_1405d2380

// @f4 0x1405d23e0
namespace f4m_1405d23e0 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_1405d23e0 {
    uint8_t items[0x30];
    Page_1405d23e0* next;
};

struct ChunkQueue_1405d23e0 {
    uint64_t unk00;
    Page_1405d23e0* head;
    Page_1405d23e0** tailNext;
    Page_1405d23e0* tail;
    Page_1405d23e0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1405d23e0(ChunkQueue_1405d23e0* queue, bool freePages) {
    Page_1405d23e0* cur = queue->head;
    Page_1405d23e0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1405d23e0

// @f4 0x1405d2450
namespace f4m_1405d2450 {
struct UnkMap_1405d2450
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1405c4b70(UnkMap_1405d2450* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1405d2450(UnkMap_1405d2450* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1405c4b70(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1405d2450

// @f4 0x1405d24a0
namespace f4m_1405d24a0 {
struct HashMap_1405d24a0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1405c4c40(HashMap_1405d24a0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1405d24a0(HashMap_1405d24a0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1405c4c40(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405d24a0

// @f4 0x1405d24f0
namespace f4m_1405d24f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// A form index (empty is 0xFFFF), allocated on the engine heap.
struct D24F0Index {
    uint16_t value;   // 00

    D24F0Index() : value(0xFFFF) {}

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.FUN_141b0f2e0(block, false);
    }
};

// A list of form indices.
struct D24F0List {
    D24F0Index* indices;   // 00
    uint32_t count;       // 08
};

class D24F0Form;

D24F0Form* FUN_140569070(uint32_t kind, uint16_t index);   // the form an index names

// src: reasoned name (removes a form from an index list; the real name is not known yet).
// Finds the form's index and, when listed, makes a list one shorter without it and frees the old list.
void FUN_1405d24f0(D24F0List* list, D24F0Form* form)
{
    if (!form) {
        return;
    }
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (FUN_140569070(2, list->indices[i].value) == form) {
            found = i;
            i = list->count;
        }
    }
    if (found == 0xFFFFFFFF) {
        return;
    }
    D24F0Index* indices = new D24F0Index[list->count - 1];
    uint32_t kept = 0;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (i != found) {
            D24F0Index* slot = &indices[kept++];
            *slot = list->indices[i];
        }
    }
    delete[] list->indices;
    --list->count;
    list->indices = indices;
}
}   // namespace f4m_1405d24f0

// @f4 0x1405d2650
namespace f4m_1405d2650 {
// A block of six 8-byte slots followed by the next-block link.
struct Block_1405d2650
{
    uint64_t         slots[6]; // 0x00
    Block_1405d2650* next;     // 0x30
};

// A queue of 8-byte slots kept in linked blocks.
struct SlotQueue_1405d2650
{
    uint64_t* FUN_1405d2650();
    Block_1405d2650* FUN_141b138a0(uint64_t size); // allocates a block

    uint8_t           unk00[0x10];
    Block_1405d2650** tail;      // 0x10, link to fill with the next block
    Block_1405d2650*  current;   // 0x18
    Block_1405d2650*  freeList;  // 0x20
    uint64_t*         cursor;    // 0x28
    Block_1405d2650*  first;     // 0x30
    uint32_t          count;     // 0x38
};

// Reserves the next slot, starting a new block when the current one is full.
uint64_t* SlotQueue_1405d2650::FUN_1405d2650()
{
    if (!current || cursor == current->slots + 6)
    {
        Block_1405d2650* block = freeList;
        if (block)
        {
            freeList = block->next;
        }
        else
        {
            block = FUN_141b138a0(sizeof(Block_1405d2650));
        }
        if (block)
        {
            block->next = NULL;
            *tail = block;
            tail = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!first)
        {
            first = block;
        }
    }
    ++count;
    return cursor++;
}
}   // namespace f4m_1405d2650

// @f4 0x1405d2700
namespace f4m_1405d2700 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1405d2700(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1405d2700(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1405d2700

// @f4 0x1405d27c0
namespace f4m_1405d27c0 {
struct SetEntry
{
    uint32_t key;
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

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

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
bool FUN_1405d27c0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1405d27c0

// @f4 0x1405d2950
namespace f4m_1405d2950 {
// An entry of the map (48 bytes): its key first and the chain link at +0x28 (the sentinel ends a chain; NULL marks a
// free entry).
struct C2950Entry {
    uint32_t key;           // 00
    char unk04[0x24];       // 04
    C2950Entry* next;       // 28
};

// The map: its capacity (a power of two), free entry count, the free search position and the chain sentinel.
struct C2950Map {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04
    uint32_t freeCount;          // 08
    uint32_t freeIndex;          // 0C
    C2950Entry* sentinel;        // 10
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // hashes a key

// Takes a free entry, searching backwards from the last position.
inline C2950Entry* C2950TakeFree(C2950Map* map, C2950Entry* entries)
{
    C2950Entry* found = NULL;
    if (map->freeCount) {
        do {
            map->freeIndex = (map->freeIndex - 1) & (map->capacity - 1);
            C2950Entry* entry = &entries[map->freeIndex];
            if (!entry->next) {
                found = entry;
            }
        } while (!found);
        --map->freeCount;
    }
    return found;
}

// src: reasoned name (the insert of a scatter-table map with 48-byte entries; the real name is not known yet).
// Inserts a new entry under its hash: into an empty home entry directly; otherwise into a free entry chained after
// the home entry (when the entry there belongs to that chain) or into the home entry after moving the displaced
// entry to the free one. Returns false only when there are no entries.
bool FUN_1405d2950(C2950Map* map, C2950Entry* entries, uint32_t hash, const C2950Entry* item)
{
    if (entries) {
        C2950Entry* entry = &entries[hash & (map->capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(C2950Entry), item, sizeof(C2950Entry));
            entry->next = map->sentinel;
            --map->freeCount;
            return true;
        }
        C2950Entry* freeEntry = C2950TakeFree(map, entries);
        uint32_t homeHash;
        FUN_141b107a0(&homeHash, entry->key, 0);
        C2950Entry* home = &entries[homeHash & (map->capacity - 1)];
        if (entry == home) {
            memcpy_s(freeEntry, sizeof(C2950Entry), item, sizeof(C2950Entry));
            freeEntry->next = entry->next;
            entry->next = freeEntry;
        } else {
            C2950Entry* previous = home;
            while (previous->next != entry) {
                previous = previous->next;
            }
            memcpy_s(freeEntry, sizeof(C2950Entry), entry, sizeof(C2950Entry));
            previous->next = freeEntry;
            memcpy_s(entry, sizeof(C2950Entry), item, sizeof(C2950Entry));
            entry->next = map->sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1405d2950

// @f4 0x1405d2af0
namespace f4m_1405d2af0 {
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

extern HashEntry* FUN_1405cffe0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405d2af0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405cffe0(table, entries);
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
}   // namespace f4m_1405d2af0

// @f4 0x1405d2c40
namespace f4m_1405d2c40 {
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

extern HashEntry* FUN_1405d0040(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405d2c40(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405d0040(table, entries);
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
}   // namespace f4m_1405d2c40

// @f4 0x1405d2d90
namespace f4m_1405d2d90 {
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

extern HashEntry* FUN_1405d00a0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1405d2d90(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1405d00a0(table, entries);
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
}   // namespace f4m_1405d2d90

// @f4 0x1405d2ee0
namespace f4m_1405d2ee0 {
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
    bool FUN_1405d2ee0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_1405d0100(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_1405d2ee0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_1405d0100(this, entries);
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
}   // namespace f4m_1405d2ee0
