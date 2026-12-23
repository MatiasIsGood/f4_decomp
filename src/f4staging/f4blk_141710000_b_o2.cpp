// src/f4staging/f4blk_141710000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x14171b010
namespace f4m_14171b010 {
// Always false (a trivial override).
bool FUN_14171b010()
{
    return false;
}
}   // namespace f4m_14171b010

// @f4 0x14171b020
namespace f4m_14171b020 {
void FUN_1416391f0(void*);

int FUN_14171b020(void*, void*, void* object)
{
    FUN_1416391f0(object);
    return 0;
}
}   // namespace f4m_14171b020

// @f4 0x14171b050
namespace f4m_14171b050 {
extern __declspec(thread) int DAT_146a8c9c0;
unsigned char FUN_141719aa0(void*);
bool FUN_14171b050(void* object)
{
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x7a;
    unsigned char value = FUN_141719aa0(object);
    DAT_146a8c9c0 = saved;
    return value != 0;
}
}   // namespace f4m_14171b050

// @f4 0x14171b0c0
namespace f4m_14171b0c0 {
extern "C" void* FUN_14171ad50(void* self);
extern "C" void* FUN_1416391f0(void* self, const void* other);
extern "C" void FUN_141719880(void* self, void* item);
extern "C" void FUN_1417197c0(void* self, void* item);
extern "C" void FUN_1400244d0(void* self, int a);

struct Cls_14171b0c0 {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
    uint8_t unk800[0x600];
    uint8_t unk_e00[8];
    uint8_t unk_e08[8];
};

struct RefCounted_14171b0c0 {
    uint32_t unk00;
    volatile long refCount;
};

extern "C" void FUN_14171b0c0(Cls_14171b0c0* self, void* value)
{
    void* item = FUN_14171ad50(self->unk800);
    if (item != nullptr) {
        FUN_1416391f0(item, value);
        FUN_141719880(self->unk200, item);
        return;
    }
    RefCounted_14171b0c0* rc = reinterpret_cast<RefCounted_14171b0c0*>(self->unk_e00);
    FUN_1400244d0(rc, 0);
    FUN_1417197c0(self->unk_e08, value);
    if (rc != nullptr) {
        long old = rc->refCount;
        long val = old - 1;
        if (val == 0) {
            rc->unk00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&rc->refCount, 0, old);
        } else {
            _InterlockedDecrement(&rc->refCount);
        }
    }
}
}   // namespace f4m_14171b0c0

// @f4 0x14171b2e0
namespace f4m_14171b2e0 {
// Returns the fixed value 0x40; what the value means is not known yet.
int FUN_14171b2e0()
{
    return 0x40;
}
}   // namespace f4m_14171b2e0

// @f4 0x14171b2f0
namespace f4m_14171b2f0 {
int FUN_14171b2f0()
{
    return 0;
}
}   // namespace f4m_14171b2f0

// @f4 0x14171b300
namespace f4m_14171b300 {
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
void FUN_14171bcc0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14171b300(ScatterTable* table)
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
			FUN_14171bcc0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14171b300

// @f4 0x14171b410
namespace f4m_14171b410 {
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
void FUN_14171be10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14171b410(ScatterTable* table)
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
			FUN_14171be10(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14171b410

// @f4 0x14171b520
namespace f4m_14171b520 {
struct UnkTable_14171b520
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14171b520
{
    uint64_t unk00;
    UnkTable_14171b520 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141717e30(UnkTable_14171b520* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14171b520(UnkOwner_14171b520* owner, uint64_t* key)
{
    UnkTable_14171b520* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141717e30(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14171b520

// @f4 0x14171b570
namespace f4m_14171b570 {
struct UnkTable_14171b570
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14171b570
{
    uint64_t unk00;
    UnkTable_14171b570 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141717f00(UnkTable_14171b570* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14171b570(UnkOwner_14171b570* owner, uint64_t* key)
{
    UnkTable_14171b570* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141717f00(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14171b570

// @f4 0x14171b5c0
namespace f4m_14171b5c0 {
uintptr_t FUN_141717e30(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14171b5c0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141717e30(self, a, b, c, scratch);
}
}   // namespace f4m_14171b5c0

// @f4 0x14171b5e0
namespace f4m_14171b5e0 {
uintptr_t FUN_141717f00(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14171b5e0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141717f00(self, a, b, c, scratch);
}
}   // namespace f4m_14171b5e0

// @f4 0x14171b600
namespace f4m_14171b600 {
struct QueuePage204814171b600 {
    void* entries[256];
    QueuePage204814171b600* next;
};

struct PagedPointerQueue204814171b600 {
    QueuePage204814171b600* first;
    QueuePage204814171b600** tailLink;
    QueuePage204814171b600* last;
    QueuePage204814171b600* recycled;
    void** writeCursor;
    QueuePage204814171b600* readPage;
};

void FUN_141b137e0(PagedPointerQueue204814171b600* queue, QueuePage204814171b600* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_14171b600(PagedPointerQueue204814171b600* queue, bool releaseMemory)
{
    QueuePage204814171b600* page = queue->first;
    QueuePage204814171b600* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        FUN_141b137e0(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage204814171b600* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace f4m_14171b600

// @f4 0x14171b680
namespace f4m_14171b680 {
struct HashMap_14171b680
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141717e30(HashMap_14171b680* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14171b680(HashMap_14171b680* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141717e30(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14171b680

// @f4 0x14171b6d0
namespace f4m_14171b6d0 {
struct KeyEntry;

// The key comparison handed to the removal helper; it holds no state.
struct KeyCompare
{
};

// A hash table keyed by pointers.
struct PointerTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    KeyEntry* sentinel;
    uint64_t unk18;
    KeyEntry* entries;

    bool FUN_14171b6d0(void* const& key);
};

void FUN_141b10830(uint32_t* hash, uint64_t data, uint32_t seed);
bool FUN_141717f00(PointerTable* table, KeyEntry* entries, uint32_t hash, void* const& key, KeyCompare* compare);

// Removes the entry for key; returns whether one was found.
bool PointerTable::FUN_14171b6d0(void* const& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, reinterpret_cast<uint64_t>(key), 0);
    KeyCompare compare;
    return FUN_141717f00(this, entries, hash, key, &compare);
}
}   // namespace f4m_14171b6d0

// @f4 0x14171b720
namespace f4m_14171b720 {
extern "C" void* FUN_141b13790(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14171b720(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b13790(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace f4m_14171b720

// @f4 0x14171bcc0
namespace f4m_14171bcc0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14171a350(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14171bcc0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14171a350(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14171bcc0

// @f4 0x14171be10
namespace f4m_14171be10 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_14171a3b0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14171be10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_14171a3b0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14171be10

// @f4 0x14171bf60
namespace f4m_14171bf60 {
struct HashMap_14171bf60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141718330(HashMap_14171bf60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14171b300(HashMap_14171bf60* map);

void FUN_14171bf60(HashMap_14171bf60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141718330(map, map->entries, keyHash, key, value, &result))
        FUN_14171b300(map);
}
}   // namespace f4m_14171bf60

// @f4 0x14171bff0
namespace f4m_14171bff0 {
struct HashMap_14171bff0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1417184a0(HashMap_14171bff0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14171b410(HashMap_14171bff0* map);

void FUN_14171bff0(HashMap_14171bff0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1417184a0(map, map->entries, keyHash, key, value, &result))
        FUN_14171b410(map);
}
}   // namespace f4m_14171bff0
