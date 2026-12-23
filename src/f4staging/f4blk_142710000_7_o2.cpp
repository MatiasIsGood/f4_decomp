// src/f4staging/f4blk_142710000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1427170a0
namespace f4m_1427170a0 {
// Does nothing (an empty override or callback).
void FUN_1427170a0()
{
}
}   // namespace f4m_1427170a0

// @f4 0x1427170b0
namespace f4m_1427170b0 {
// Does nothing (an empty override or callback).
void FUN_1427170b0()
{
}
}   // namespace f4m_1427170b0

// @f4 0x1427170c0
namespace f4m_1427170c0 {
// Does nothing (an empty override or callback).
void FUN_1427170c0()
{
}
}   // namespace f4m_1427170c0

// @f4 0x1427170d0
namespace f4m_1427170d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1427170d0(Obj* self) { return (Obj*)((char*)self + 0x1010); }
}   // namespace f4m_1427170d0

// @f4 0x1427170e0
namespace f4m_1427170e0 {
struct Holder;

Holder* FUN_1427170e0(Holder* self)
{
    return self;
}
}   // namespace f4m_1427170e0

// @f4 0x1427170f0
namespace f4m_1427170f0 {
// Returns its argument unchanged.
void* FUN_1427170f0(void* value)
{
    return value;
}
}   // namespace f4m_1427170f0

// @f4 0x142717100
namespace f4m_142717100 {
// Returns the pointer it is given (identity).
void* FUN_142717100(void* object)
{
    return object;
}
}   // namespace f4m_142717100

// @f4 0x142717110
namespace f4m_142717110 {
// Returns the pointer it is given (identity).
void* FUN_142717110(void* object)
{
    return object;
}
}   // namespace f4m_142717110

// @f4 0x142717120
namespace f4m_142717120 {
// Returns the pointer it is given (identity).
void* FUN_142717120(void* object)
{
    return object;
}
}   // namespace f4m_142717120

// @f4 0x142717130
namespace f4m_142717130 {
// Returns the pointer it is given (identity).
void* FUN_142717130(void* object)
{
    return object;
}
}   // namespace f4m_142717130

// @f4 0x142717140
namespace f4m_142717140 {
// The object this accessor reads from: a 64-bit field followed by the 16-bit value it returns.
struct Rec142717140 {
    uint64_t unk00;   // 0x00
    uint16_t unk08;   // 0x08
};

uint16_t FUN_142717140(Rec142717140* self)
{
    return self->unk08;
}
}   // namespace f4m_142717140

// @f4 0x142717150
namespace f4m_142717150 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_142717150(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717150

// @f4 0x142717160
namespace f4m_142717160 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_142717160(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717160

// @f4 0x142717170
namespace f4m_142717170 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_142717170(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_142717170

// @f4 0x142717180
namespace f4m_142717180 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142717180(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142717180

// @f4 0x142717190
namespace f4m_142717190 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_142717190(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_142717190

// @f4 0x1427171a0
namespace f4m_1427171a0 {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8_1427171a0(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace f4m_1427171a0

// @f4 0x1427171b0
namespace f4m_1427171b0 {
extern char DAT_1438bda70;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427171b0() const;
};

const void* BGSProcedureRangeExecState::FUN_1427171b0() const
{
    return &DAT_1438bda70;
}
}   // namespace f4m_1427171b0

// @f4 0x1427171c0
namespace f4m_1427171c0 {
extern char DAT_1438bda78;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427171c0() const;
};

const void* BGSProcedureRangeExecState::FUN_1427171c0() const
{
    return &DAT_1438bda78;
}
}   // namespace f4m_1427171c0

// @f4 0x1427171d0
namespace f4m_1427171d0 {
extern char DAT_1438bda74;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1427171d0() const;
};

const void* BGSProcedureRangeExecState::FUN_1427171d0() const
{
    return &DAT_1438bda74;
}
}   // namespace f4m_1427171d0

// @f4 0x1427171e0
namespace f4m_1427171e0 {
bool FUN_1427171e0(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x68) == 0x3u;
}
}   // namespace f4m_1427171e0

// @f4 0x1427171f0
namespace f4m_1427171f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1427171f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1427171f0

// @f4 0x142717200
namespace f4m_142717200 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142717200(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717200

// @f4 0x142717210
namespace f4m_142717210 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142717210(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717210

// @f4 0x142717220
namespace f4m_142717220 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142717220(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717220

// @f4 0x142717230
namespace f4m_142717230 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142717230(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717230

// @f4 0x142717240
namespace f4m_142717240 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_142717240(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_142717240

// @f4 0x142717250
namespace f4m_142717250 {
struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    int field30;
};

int FUN_142717250(const Item* self)
{
    return self->field30;
}
}   // namespace f4m_142717250

// @f4 0x142717260
namespace f4m_142717260 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b10830(uint32_t* hash, void* key, int flags);
extern Entry* FUN_141b13f70(void* allocator, size_t bytes, int alignment);
extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_1427176b0(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void FUN_142717260(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = FUN_141b13f70(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1427176b0(table, table->entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717260

// @f4 0x142717330
namespace f4m_142717330 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b10830(uint32_t* hash, void* key, int flags);
extern Entry* FUN_141b13f70(void* allocator, size_t bytes, int alignment);
extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_142717800(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void FUN_142717330(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = FUN_141b13f70(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_142717800(table, table->entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717330

// @f4 0x142717400
namespace f4m_142717400 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void FUN_141b10830(uint32_t* hash, void* key, int flags);
extern Entry* FUN_141b13f70(void* allocator, size_t bytes, int alignment);
extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_142717950(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void FUN_142717400(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = FUN_141b13f70(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_142717950(table, table->entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b14580(table->allocator, oldEntries);
    }
}
}   // namespace f4m_142717400

// @f4 0x142717540
namespace f4m_142717540 {
struct Pool_142717540;

extern "C" void* FUN_141b138a0(Pool_142717540* pool, unsigned int size);

struct Block_142717540
{
    unsigned char data[0x1010];
    Block_142717540* next;
};

struct Pool_142717540
{
    unsigned char pad_0[0x10];
    Block_142717540** tail;
    Block_142717540* current;
    Block_142717540* recycled;
    unsigned char* cursor;
    Block_142717540* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc_142717540(Pool_142717540* pool)
{
    Block_142717540* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x1010)
    {
        Block_142717540* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block_142717540*)FUN_141b138a0(pool, 0x1018);
        }
        if (fresh != 0)
        {
            Block_142717540** link = &fresh->next;
            *link = 0;
            Block_142717540** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1010;
    return result;
}
}   // namespace f4m_142717540

// @f4 0x1427175d0
namespace f4m_1427175d0 {
// FUN_1427175d0: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* FUN_141b13f70(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void FUN_1427175d0(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::FUN_1427175d0(uint32_t count)
{
    if (count && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < count && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(FUN_141b13f70(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_1427175d0

// @f4 0x1427176b0
namespace f4m_1427176b0 {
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

extern ScatterEntry* FUN_142716e10(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1427176b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_142716e10(table, entries);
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
}   // namespace f4m_1427176b0

// @f4 0x142717800
namespace f4m_142717800 {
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

extern ScatterEntry* FUN_142716e70(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_142717800(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_142716e70(table, entries);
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
}   // namespace f4m_142717800

// @f4 0x142717950
namespace f4m_142717950 {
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

extern ScatterEntry* FUN_142716ed0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_142717950(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_142716ed0(table, entries);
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
}   // namespace f4m_142717950

// @f4 0x142717ac0
namespace f4m_142717ac0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_142717ac0
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_142717ac0* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_142717ac0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_142717ac0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_142717ac0* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_142713940(ScatterEntry_142717ac0* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_142717260();  // grows the table

	bool FUN_142717ac0(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_142717ac0::FUN_142717ac0(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_142713940(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_142717260();
	return result == 1;
}
}   // namespace f4m_142717ac0

// @f4 0x142717b60
namespace f4m_142717b60 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_142717b60
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_142717b60* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_142717b60
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_142717b60* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_142717b60* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_142713ab0(ScatterEntry_142717b60* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_142717400();  // grows the table

	bool FUN_142717b60(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_142717b60::FUN_142717b60(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_142713ab0(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_142717400();
	return result == 1;
}
}   // namespace f4m_142717b60

// @f4 0x142717c00
namespace f4m_142717c00 {
struct HashMap_142717c00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427137c0(HashMap_142717c00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_142717330(HashMap_142717c00* map);

void FUN_142717c00(HashMap_142717c00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427137c0(map, map->entries, keyHash, key, value, &result))
        FUN_142717330(map);
}
}   // namespace f4m_142717c00

// @f4 0x142717c90
namespace f4m_142717c90 {
// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    // src: PC_PDB_2019
    bool Allocate(uint32_t count, uint32_t itemSize);
    // src: PC_PDB_2019
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019
    ~BSFixedString();

    uint64_t unk00;
};

class BSScript
{
public:
    class Internal
    {
    public:
        class ReadableStringTable
        {
        public:
            // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
            class StringEntry
            {
            public:
                uint64_t unk00;
                BSFixedString unk08;
            };
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x142717c90
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = this->Allocate(newSize, sizeof(T));
        } else {
            result = this->Reallocate(newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<BSScript::Internal::ReadableStringTable::StringEntry, BSScrapArrayAllocator>::SetSize(uint32_t);
}   // namespace f4m_142717c90

// @f4 0x142717e20
namespace f4m_142717e20 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

class Payload_FUN_1400390c0
{
public:
    ~Payload_FUN_1400390c0() throw();

    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    char pad[8];
};

class Holder_142717e20
{
public:
    ~Holder_142717e20() throw()
    {
        if (object)
            delete object;
    }

    Payload_FUN_1400390c0* object;
};

void FUN_142717e20(Holder_142717e20* self)
{
    self->~Holder_142717e20();
}
}   // namespace f4m_142717e20

// @f4 0x142717e70
namespace f4m_142717e70 {
extern "C" {
    void FUN_141b14580(void* param1, void* param2);
    void FUN_142708740(void* param);
}

void FUN_142717e70(void* param) {
    void* rbx = *reinterpret_cast<void**>(param);

    if (rbx != nullptr) {
        void* sub_ptr = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) + 8);
        FUN_142708740(sub_ptr);

        void* param1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) - 8);
        void* param2 = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rbx) - 8);
        FUN_141b14580(param1, param2);
    }
}
}   // namespace f4m_142717e70

// @f4 0x142717ef0
namespace f4m_142717ef0 {
struct Holder_142717ef0 {
    void* object;
};
void FUN_14137f470(Holder_142717ef0* holder, void* object);

// Replaces the held object, releasing the old one through FUN_14137f470.
void FUN_142717ef0(Holder_142717ef0* holder, void* object)
{
    void* old = holder->object;
    if (object != old) {
        if (old) {
            FUN_14137f470(holder, old);
        }
        holder->object = object;
    }
}
}   // namespace f4m_142717ef0

// @f4 0x142717f20
namespace f4m_142717f20 {
extern "C" void FUN_1400390c0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b09510_Struct
{
    void* unk00;
};

extern "C" void FUN_142717f20(FUN_140b09510_Struct* self, void* param_rdx)
{
    void* rbx = self->unk00;
    if (param_rdx == rbx) {
        return;
    }
    if (rbx != nullptr) {
        FUN_1400390c0(rbx);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
    }
    self->unk00 = param_rdx;
}
}   // namespace f4m_142717f20

// @f4 0x142717f90
namespace f4m_142717f90 {
extern "C" void FUN_14137e5a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140b09510_Struct
{
    void* unk00;
};

extern "C" void FUN_142717f90(FUN_140b09510_Struct* self, void* param_rdx)
{
    void* rbx = self->unk00;
    if (param_rdx == rbx) {
        return;
    }
    if (rbx != nullptr) {
        FUN_14137e5a0(rbx);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
    }
    self->unk00 = param_rdx;
}
}   // namespace f4m_142717f90
