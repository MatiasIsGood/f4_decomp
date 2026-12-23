// src/f4staging/f4blk_141ae0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141ae70f0
namespace f4m_141ae70f0 {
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
void FUN_141ae9a80(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141ae70f0(ScatterTable* table)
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
			FUN_141ae9a80(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141ae70f0

// @f4 0x141ae7200
namespace f4m_141ae7200 {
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
void FUN_141ae9bd0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141ae7200(ScatterTable* table)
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
			FUN_141ae9bd0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141ae7200

// @f4 0x141ae7310
namespace f4m_141ae7310 {
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(HeapManager* heap, void* memory, bool aligned);
void FUN_141b10830(uint32_t& hash, const void* key, uint32_t seed);

struct ScatterEntry
{
    const void* key;
    uint64_t value08;
    uint64_t value10;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool FUN_141ae9d20(ScatterEntry* table, uint32_t hash, const ScatterEntry* entry);
    void FUN_141ae7310();
};

// Doubles the table (eight entries when empty) and re-inserts every used entry.
void ScatterTable::FUN_141ae7310()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ScatterEntry) * newCapacity, 0, false));
    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;
    if (newEntries) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        while (remaining) {
            entry->next = 0;
            ++entry;
            --remaining;
        }
    }
    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                FUN_141b10830(hash, entry->key, 0);
                FUN_141ae9d20(entries, hash, entry);
            }
            ++entry;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae7310

// @f4 0x141ae7420
namespace f4m_141ae7420 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141ae7420
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141ae7420* next;
};

struct Table_FUN_141ae7420
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141ae7420* entries;
};

void FUN_141ae9ec0(Table_FUN_141ae7420* table, Entry_FUN_141ae7420* entries, unsigned int hash, Entry_FUN_141ae7420* source);

void FUN_141ae7420(Table_FUN_141ae7420* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141ae7420* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141ae7420* entries = (Entry_FUN_141ae7420*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141ae7420), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141ae7420* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141ae9ec0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141ae7420

// @f4 0x141ae7530
namespace f4m_141ae7530 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void FUN_141ae7530(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_141ae7530

// @f4 0x141ae7580
namespace f4m_141ae7580 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void FUN_141ae7580(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_141ae7580

// @f4 0x141ae75d0
namespace f4m_141ae75d0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_141ad94f0(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_141ae5850(void* item);

// A BSIntrusiveRefCounted container.
struct Shared141ae75d0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_141ae75d0(Shared141ae75d0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_141ad94f0(shared->contents, DAT_141ae5850, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_141ae75d0

// @f4 0x141ae7650
namespace f4m_141ae7650 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, uint8_t flag);
extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14042ddc0 {
    volatile long refCount;
};

extern "C" void FUN_141ae7650(RefCounted_14042ddc0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
}
}   // namespace f4m_141ae7650

// @f4 0x141ae76a0
namespace f4m_141ae76a0 {
class BSNullImplAudio;

void FUN_141ae76a0(BSNullImplAudio*)
{
}
}   // namespace f4m_141ae76a0

// @f4 0x141ae76b0
namespace f4m_141ae76b0 {
struct UnkMap_141ae76b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141ae76b0
{
    uint64_t unk00;
    UnkMap_141ae76b0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_141ad5fd0(UnkMap_141ae76b0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141ae76b0(UnkOwner_141ae76b0* a_this, const uint32_t* a_key)
{
    UnkMap_141ae76b0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_141ad5fd0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae76b0

// @f4 0x141ae7700
namespace f4m_141ae7700 {
struct UnkMap_141ae7700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141ae7700
{
    uint64_t unk00;
    UnkMap_141ae7700 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_141ad60a0(UnkMap_141ae7700* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141ae7700(UnkOwner_141ae7700* a_this, const uint32_t* a_key)
{
    UnkMap_141ae7700* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_141ad60a0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae7700

// @f4 0x141ae7750
namespace f4m_141ae7750 {
struct UnkMap_141ae7750
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141ae7750
{
    uint64_t unk00;
    UnkMap_141ae7750 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_141ad6160(UnkMap_141ae7750* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141ae7750(UnkOwner_141ae7750* a_this, const uint32_t* a_key)
{
    UnkMap_141ae7750* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_141ad6160(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141ae7750

// @f4 0x141ae77a0
namespace f4m_141ae77a0 {
struct UnkTable_141ae77a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141ae77a0
{
    uint64_t unk00;
    UnkTable_141ae77a0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141ad6280(UnkTable_141ae77a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141ae77a0(UnkOwner_141ae77a0* owner, uint64_t* key)
{
    UnkTable_141ae77a0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141ad6280(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141ae77a0

// @f4 0x141ae77f0
namespace f4m_141ae77f0 {
struct UnkTable_141ae77f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141ae77f0
{
    uint64_t unk00;
    UnkTable_141ae77f0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141ad6350(UnkTable_141ae77f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141ae77f0(UnkOwner_141ae77f0* owner, uint64_t* key)
{
    UnkTable_141ae77f0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141ad6350(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141ae77f0

// @f4 0x141ae7860
namespace f4m_141ae7860 {
uintptr_t FUN_141ad5fd0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141ae7860(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141ad5fd0(self, a, b, c, scratch);
}
}   // namespace f4m_141ae7860

// @f4 0x141ae7880
namespace f4m_141ae7880 {
uintptr_t FUN_141ad60a0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141ae7880(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141ad60a0(self, a, b, c, scratch);
}
}   // namespace f4m_141ae7880

// @f4 0x141ae78a0
namespace f4m_141ae78a0 {
uintptr_t FUN_141ad6160(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141ae78a0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141ad6160(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78a0

// @f4 0x141ae78c0
namespace f4m_141ae78c0 {
uintptr_t FUN_141ad6280(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141ae78c0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141ad6280(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78c0

// @f4 0x141ae78e0
namespace f4m_141ae78e0 {
uintptr_t FUN_141ad6350(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141ae78e0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141ad6350(self, a, b, c, scratch);
}
}   // namespace f4m_141ae78e0

// @f4 0x141ae7900
namespace f4m_141ae7900 {
// FUN_141ae7900: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7900
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad5960(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7900
{
	void*           vtbl;   // 00
	Table_141ae7900 table;  // 08

	void FUN_141ae7900(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7900::FUN_141ae7900(const uint32_t& a_key, void* a_value)
{
	Table_141ae7900* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ad5960(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7900

// @f4 0x141ae7960
namespace f4m_141ae7960 {
// FUN_141ae7960: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7960
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad5a30(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7960
{
	void*           vtbl;   // 00
	Table_141ae7960 table;  // 08

	void FUN_141ae7960(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7960::FUN_141ae7960(const uint32_t& a_key, void* a_value)
{
	Table_141ae7960* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ad5a30(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7960

// @f4 0x141ae79c0
namespace f4m_141ae79c0 {
// FUN_141ae79c0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae79c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad5b00(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae79c0
{
	void*           vtbl;   // 00
	Table_141ae79c0 table;  // 08

	void FUN_141ae79c0(const uint32_t& a_key, void* a_value);
};
void Owner_141ae79c0::FUN_141ae79c0(const uint32_t& a_key, void* a_value)
{
	Table_141ae79c0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ad5b00(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae79c0

// @f4 0x141ae7a20
namespace f4m_141ae7a20 {
// FUN_141ae7a20: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7a20
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad5bd0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7a20
{
	void*           vtbl;   // 00
	Table_141ae7a20 table;  // 08

	void FUN_141ae7a20(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7a20::FUN_141ae7a20(const uint32_t& a_key, void* a_value)
{
	Table_141ae7a20* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ad5bd0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7a20

// @f4 0x141ae7a80
namespace f4m_141ae7a80 {
// FUN_141ae7a80: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7a80
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad5d30(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7a80
{
	void*           vtbl;   // 00
	Table_141ae7a80 table;  // 08

	void FUN_141ae7a80(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7a80::FUN_141ae7a80(const uint32_t& a_key, void* a_value)
{
	Table_141ae7a80* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ad5d30(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7a80

// @f4 0x141ae7ae0
namespace f4m_141ae7ae0 {
// FUN_141ae7ae0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_141ae7ae0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad5e80(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_141ae7ae0
{
	void*           vtbl;   // 00
	Table_141ae7ae0 table;  // 08

	void FUN_141ae7ae0(const uint32_t& a_key, void* a_value);
};
void Owner_141ae7ae0::FUN_141ae7ae0(const uint32_t& a_key, void* a_value)
{
	Table_141ae7ae0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141ad5e80(t->entries, hash, a_key, value);
}
}   // namespace f4m_141ae7ae0

// @f4 0x141ae7b40
namespace f4m_141ae7b40 {
struct ListNode_141ae7b40 {
    ListNode_141ae7b40* next;
    ListNode_141ae7b40* prev;
};

struct ListIter_141ae7b40 {
    ListNode_141ae7b40* node;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* a, void* b) throw();
void FUN_141b0f2e0(void* a, void* node, int z) throw();

ListIter_141ae7b40* FUN_141ae7b40(void* self, ListIter_141ae7b40* out, ListIter_141ae7b40* it)
{
    ListNode_141ae7b40* node = it->node;
    ListNode_141ae7b40* next = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = 0;
    node->next = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, node, 0);
    out->node = next;
    return out;
}
}   // namespace f4m_141ae7b40

// @f4 0x141ae7bc0
namespace f4m_141ae7bc0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141ad5960(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ae7bc0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141ad5960(a, b, c, d, &value);
}
}   // namespace f4m_141ae7bc0

// @f4 0x141ae7bf0
namespace f4m_141ae7bf0 {
struct Handle_141ae7bf0
{
    Handle_141ae7bf0(uint64_t value) : value(value) {}

    uint64_t value;
};

void* FUN_141ad5a30(void* a1, void* a2, void* a3, void* a4, const Handle_141ae7bf0& handle);

// Forwards to the form that takes the last argument by reference.
void* FUN_141ae7bf0(void* a1, void* a2, void* a3, void* a4, uint64_t handle)
{
    return FUN_141ad5a30(a1, a2, a3, a4, handle);
}
}   // namespace f4m_141ae7bf0

// @f4 0x141ae7c20
namespace f4m_141ae7c20 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141ad5b00(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ae7c20(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141ad5b00(a, b, c, d, &value);
}
}   // namespace f4m_141ae7c20

// @f4 0x141ae7c50
namespace f4m_141ae7c50 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141ad5bd0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ae7c50(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141ad5bd0(a, b, c, d, &value);
}
}   // namespace f4m_141ae7c50

// @f4 0x141ae7c80
namespace f4m_141ae7c80 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141ad5d30(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ae7c80(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141ad5d30(a, b, c, d, &value);
}
}   // namespace f4m_141ae7c80

// @f4 0x141ae7cb0
namespace f4m_141ae7cb0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141ad5e80(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141ae7cb0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141ad5e80(a, b, c, d, &value);
}
}   // namespace f4m_141ae7cb0

// @f4 0x141ae7ce0
namespace f4m_141ae7ce0 {
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool FUN_141ad5960(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool FUN_141ae7ce0(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* tmp = val;
    return FUN_141ad5960(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7ce0

// @f4 0x141ae7d40
namespace f4m_141ae7d40 {
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool FUN_141ad5a30(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool FUN_141ae7d40(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* tmp = val;
    return FUN_141ad5a30(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7d40

// @f4 0x141ae7da0
namespace f4m_141ae7da0 {
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool FUN_141ad5b00(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool FUN_141ae7da0(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* tmp = val;
    return FUN_141ad5b00(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7da0

// @f4 0x141ae7e00
namespace f4m_141ae7e00 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_141adf2a0(HashEntry* destination, HashEntry* source);
extern void FUN_141ae2df0(HashEntry* entry);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* FUN_141ae7e00(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b107a0(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                FUN_141adf2a0(current, next);
                if (next < current)
                    ++current;
            }
            FUN_141ae2df0(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace f4m_141ae7e00

// @f4 0x141ae7ef0
namespace f4m_141ae7ef0 {
extern "C" void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern "C" bool FUN_141ad5bd0(void* map, void* table, uint32_t hash, const uint32_t& key, void** pVal);
struct Map { uint64_t unk00[4]; void* m_table; };
bool FUN_141ae7ef0(Map* self, const uint32_t& key, void* val) {
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    void* tmp = val;
    return FUN_141ad5bd0(self, self->m_table, hash, key, &tmp);
}
}   // namespace f4m_141ae7ef0

// @f4 0x141ae7f50
namespace f4m_141ae7f50 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    HashEntry* field_18;
    HashEntry* entries;
};

static bool IsEmptySlot(const HashEntry* current, const HashEntry* end) { return current < end && current->next == 0; }

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_141adf330(HashEntry* destination, HashEntry* source);
extern void FUN_141ae2e80(HashEntry* entry);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

HashIterator* FUN_141ae7f50(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* current = position->current;
    if (current) {
        HashEntry* next = current->next;
        if (next) {
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b107a0(&hash, current->key, 0);
                HashEntry* home = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (home != current) {
                    HashEntry* previous = home;
                    while (previous->next != current)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                next = current;
                ++current;
            } else {
                FUN_141adf330(current, next);
                if (next < current)
                    ++current;
            }
            FUN_141ae2e80(next);
            ++table->freeCount;
        }
        while (IsEmptySlot(current, position->end))
            ++current;
    }
    result->end = position->end;
    result->current = current;
    return result;
}
}   // namespace f4m_141ae7f50
