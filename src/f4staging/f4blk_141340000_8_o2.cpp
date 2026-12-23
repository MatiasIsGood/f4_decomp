// src/f4staging/f4blk_141340000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stdarg.h>
#include <string.h>

// @f4 0x141348010
namespace f4m_141348010 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141348010(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141348010

// @f4 0x141348020
namespace f4m_141348020 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141348020(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141348020

// @f4 0x141348030
namespace f4m_141348030 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141348030(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141348030

// @f4 0x141348040
namespace f4m_141348040 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
}
}   // namespace f4m_141348040

// @f4 0x141348050
namespace f4m_141348050 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields28And30_141348050(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 40) = 0;
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
}
}   // namespace f4m_141348050

// @f4 0x141348060
namespace f4m_141348060 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_141348060(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_141348060

// @f4 0x141348080
namespace f4m_141348080 {
// FUN_141348080: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_141348080 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_141348080 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_141348080(Entry_141348080* a_entries);
};

void Table_141348080::FUN_141348080(Entry_141348080* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_141348080

// @f4 0x1413480a0
namespace f4m_1413480a0 {
// FUN_1413480a0: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry_1413480a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table_1413480a0 {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void FUN_1413480a0(Entry_1413480a0* a_entries);
};

void Table_1413480a0::FUN_1413480a0(Entry_1413480a0* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace f4m_1413480a0

// @f4 0x1413480c0
namespace f4m_1413480c0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_1413480c0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_1413480c0

// @f4 0x1413480f0
namespace f4m_1413480f0 {
// Does nothing (an empty override or callback).
void FUN_1413480f0()
{
}
}   // namespace f4m_1413480f0

// @f4 0x141348100
namespace f4m_141348100 {
// Does nothing (an empty override or callback).
void FUN_141348100()
{
}
}   // namespace f4m_141348100

// @f4 0x141348110
namespace f4m_141348110 {
// Does nothing (an empty override or callback).
void FUN_141348110()
{
}
}   // namespace f4m_141348110

// @f4 0x141348120
namespace f4m_141348120 {
void* FUN_141348120(void* value)
{
    return value;
}
}   // namespace f4m_141348120

// @f4 0x141348130
namespace f4m_141348130 {
void* FUN_141348130(void* value)
{
    return value;
}
}   // namespace f4m_141348130

// @f4 0x141348140
namespace f4m_141348140 {
void* FUN_141348140(void* value)
{
    return value;
}
}   // namespace f4m_141348140

// @f4 0x141348150
namespace f4m_141348150 {
void* FUN_141348150(void* value)
{
    return value;
}
}   // namespace f4m_141348150

// @f4 0x141348160
namespace f4m_141348160 {
void* FUN_141348160(void* value)
{
    return value;
}
}   // namespace f4m_141348160

// @f4 0x141348170
namespace f4m_141348170 {
void* FUN_141348170(void* value)
{
    return value;
}
}   // namespace f4m_141348170

// @f4 0x141348180
namespace f4m_141348180 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
};

unsigned int FUN_141348180(UnkObject* self) {
    return self->unk32;
}
}   // namespace f4m_141348180

// @f4 0x141348190
namespace f4m_141348190 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint16_t unk30;
    uint16_t unk32;
};

unsigned int FUN_141348190(UnkObject* self) {
    return self->unk32;
}
}   // namespace f4m_141348190

// @f4 0x1413481a0
namespace f4m_1413481a0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1413481a0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1413481a0

// @f4 0x1413481b0
namespace f4m_1413481b0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_1413481b0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1413481b0

// @f4 0x1413481c0
namespace f4m_1413481c0 {
// Counter of total and used slots.
struct SlotCounter
{
    uint32_t id;     // 0x00
    uint32_t total;  // 0x04
    uint32_t used;   // 0x08

    uint32_t FUN_1413481c0() const;
};

// Number of slots still free.
uint32_t SlotCounter::FUN_1413481c0() const
{
    return total - used;
}
}   // namespace f4m_1413481c0

// @f4 0x1413481d0
namespace f4m_1413481d0 {
struct Record_1413481d0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1413481d0(const Record_1413481d0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1413481d0

// @f4 0x1413481e0
namespace f4m_1413481e0 {
// FUN_1413481e0: returns the name string stored at +0x28, or "" when none is set.

struct NamedEntry
{
    const char* FUN_1413481e0() const;

    unsigned char pad00[0x28];
    const char* name;
};

const char* NamedEntry::FUN_1413481e0() const
{
    return name ? name : "";
}
}   // namespace f4m_1413481e0

// @f4 0x141348200
namespace f4m_141348200 {
extern unsigned char DAT_142c4bb83[];

struct Object
{
    uint8_t unknown000[0x28];
    unsigned char* unknown028;
};

unsigned char* FUN_141348200(Object* object)
{
    return object->unknown028 ? object->unknown028 : DAT_142c4bb83;
}
}   // namespace f4m_141348200

// @f4 0x141348220
namespace f4m_141348220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141348220(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348220

// @f4 0x141348230
namespace f4m_141348230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141348230(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348230

// @f4 0x141348240
namespace f4m_141348240 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141348240(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348240

// @f4 0x141348250
namespace f4m_141348250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141348250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348250

// @f4 0x141348260
namespace f4m_141348260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141348260(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348260

// @f4 0x141348270
namespace f4m_141348270 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141348270(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141348270

// @f4 0x141348280
namespace f4m_141348280 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141348280
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141348280* next;
};

struct Table_FUN_141348280
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141348280* entries;
};

void FUN_141348cf0(Table_FUN_141348280* table, Entry_FUN_141348280* entries, unsigned int hash, Entry_FUN_141348280* source);

void FUN_141348280(Table_FUN_141348280* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141348280* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141348280* entries = (Entry_FUN_141348280*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141348280), 0, false);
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
        Entry_FUN_141348280* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141348cf0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141348280

// @f4 0x141348390
namespace f4m_141348390 {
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
void FUN_141348e40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141348390(ScatterTable* table)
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
			FUN_141348e40(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141348390

// @f4 0x1413484a0
namespace f4m_1413484a0 {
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
void FUN_141348f90(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1413484a0(ScatterTable* table)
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
			FUN_141348f90(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1413484a0

// @f4 0x1413485d0
namespace f4m_1413485d0 {
// FUN_1413485d0: removes a run of pairs from an array of string-keyed pairs: a run as long as the array just empties it;
// otherwise the run's pairs are destroyed and the pairs after them move down. The array uses include/ BSTArray.h;
// BSFixedString's destructor is bound by name; the pair and the owning struct are private stand-ins in own words.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

struct StringPair
{
    BSFixedString key;
    void* value;
};

static inline void DestroyPairs(StringPair* first, uint32_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        first[i].~StringPair();
}

struct StringPairArray
{
    void FUN_1413485d0(uint32_t index, uint32_t count);

    StringPair* data() { return static_cast<StringPair*>(allocator.data); }

    void clear()
    {
        if (allocator.data)
        {
            DestroyPairs(data(), base.size);
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void StringPairArray::FUN_1413485d0(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        clear();
    }
    else
    {
        StringPair* first = data() + index;
        DestroyPairs(first, count);
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(StringPair));
        base.size -= count;
    }
}
}   // namespace f4m_1413485d0

// @f4 0x141348690
namespace f4m_141348690 {
struct UnkMap_141348690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_141348690
{
    uint64_t unk00;
    UnkMap_141348690 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_141345190(UnkMap_141348690* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_141348690(UnkOwner_141348690* a_this, const uint32_t* a_key)
{
    UnkMap_141348690* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_141345190(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_141348690

// @f4 0x1413486e0
namespace f4m_1413486e0 {
struct UnkTable_1413486e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413486e0
{
    uint64_t unk00;
    UnkTable_1413486e0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141345260(UnkTable_1413486e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1413486e0(UnkOwner_1413486e0* owner, uint64_t* key)
{
    UnkTable_1413486e0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141345260(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413486e0

// @f4 0x141348730
namespace f4m_141348730 {
struct UnkTable_141348730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141348730
{
    uint64_t unk00;
    UnkTable_141348730 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141345360(UnkTable_141348730* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141348730(UnkOwner_141348730* owner, uint64_t* key)
{
    UnkTable_141348730* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141345360(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141348730

// @f4 0x141348780
namespace f4m_141348780 {
struct ScatterTable;
struct ScatterEntry;
struct MappedValue;

struct ScatterValue {
    uint32_t key;
    MappedValue* value;
};

bool FUN_141345190(ScatterTable* table, ScatterEntry* buckets, uint32_t hash,
    const uint32_t& key, ScatterValue* scratch);

bool FUN_141348780(ScatterTable* table, ScatterEntry* buckets, uint32_t hash,
    const uint32_t& key)
{
    ScatterValue scratch;
    return FUN_141345190(table, buckets, hash, key, &scratch);
}
}   // namespace f4m_141348780

// @f4 0x1413487a0
namespace f4m_1413487a0 {
uintptr_t FUN_141345260(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1413487a0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141345260(self, a, b, c, scratch);
}
}   // namespace f4m_1413487a0

// @f4 0x1413487c0
namespace f4m_1413487c0 {
uintptr_t FUN_141345360(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1413487c0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141345360(self, a, b, c, scratch);
}
}   // namespace f4m_1413487c0

// @f4 0x1413487e0
namespace f4m_1413487e0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_1413487e0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_1413485d0(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_1413487e0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_1413485d0(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1413487e0

// @f4 0x141348850
namespace f4m_141348850 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_141348850(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_1413488c0(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_141348850(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_1413488c0(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141348850

// @f4 0x1413488c0
namespace f4m_1413488c0 {
// Elements of this array are 16 bytes and are destroyed through an out-of-line helper.
struct Item {
    void* key;
    void* value;
};

extern void FUN_141b41e60(void* item);

// A growable array: the heap block first, then the element count.
class ItemArray {
public:
    BSTArrayHeapAllocator allocator;  // data at +0x00, capacity at +0x08
    BSTArrayBase base;                // size at +0x10
};

// Removes count elements starting at index: destroys them, slides the rest of
// the block into place and shrinks the array.
void FUN_1413488c0(ItemArray* self, uint32_t index, uint32_t count) {
    uint32_t tail = self->base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    Item* item = static_cast<Item*>(self->allocator.data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        FUN_141b41e60(item);
        ++item;
    }
    self->base.MoveItems(self->allocator.data, index, self->base.size - moveCount, moveCount, sizeof(Item));
    self->base.size -= count;
}

}   // namespace f4m_1413488c0

// @f4 0x141348970
namespace f4m_141348970 {
struct UnkMap_141348970
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_141345190(UnkMap_141348970* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_141348970(UnkMap_141348970* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_141345190(map, map->entries, hash, key, &found);
}
}   // namespace f4m_141348970

// @f4 0x1413489c0
namespace f4m_1413489c0 {
struct HashMap_1413489c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141345260(HashMap_1413489c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_1413489c0(HashMap_1413489c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141345260(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1413489c0

// @f4 0x141348a10
namespace f4m_141348a10 {
struct HashMap_141348a10
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141345360(HashMap_141348a10* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141348a10(HashMap_141348a10* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141345360(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141348a10

// @f4 0x141348a60
namespace f4m_141348a60 {
void FUN_1413493a0(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of FUN_1413493a0: it packs its arguments into a va_list and forwards them).
void FUN_141348a60(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_1413493a0(target, format, args);
    va_end(args);
}
}   // namespace f4m_141348a60

// @f4 0x141348a90
namespace f4m_141348a90 {
void FUN_1413494c0(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of FUN_1413494c0: it packs its arguments into a va_list and forwards them).
void FUN_141348a90(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_1413494c0(target, format, args);
    va_end(args);
}
}   // namespace f4m_141348a90

// @f4 0x141348ac0
namespace f4m_141348ac0 {
struct _141348ac0_StaticString {
    char buf[0x24];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_141348ac0(const char* src, size_t maxLen);
};


bool _141348ac0_StaticString::Set_141348ac0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x24;
        if (maxLen > 0x24) {
            maxLen = 0x24;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_141348ac0

// @f4 0x141348bc0
namespace f4m_141348bc0 {
struct _141348bc0_StaticString {
    char buf[0x25];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_141348bc0(const char* src, size_t maxLen);
};


bool _141348bc0_StaticString::Set_141348bc0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x25;
        if (maxLen > 0x25) {
            maxLen = 0x25;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_141348bc0

// @f4 0x141348cf0
namespace f4m_141348cf0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_141347d30(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141348cf0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141347d30(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141348cf0

// @f4 0x141348e40
namespace f4m_141348e40 {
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

extern ScatterEntry* FUN_141347d90(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141348e40(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141347d90(table, entries);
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
}   // namespace f4m_141348e40

// @f4 0x141348f90
namespace f4m_141348f90 {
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

extern ScatterEntry* FUN_141347df0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141348f90(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141347df0(table, entries);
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
}   // namespace f4m_141348f90
