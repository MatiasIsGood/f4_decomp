// src/f4staging/f4blk_141ae0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x141ae3070
namespace f4m_141ae3070 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void FUN_141b11be0(BSTSmallArrayHeapAllocator<32>*) throw();
extern void FUN_141b10fc0(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            FUN_141b11be0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace {
struct PendingAudioIO {
    unsigned char requestData[0x10];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<32> > extraData;
};
}

template<>
// src: PC_PDB_2019 0x141ae3070
void BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    PendingAudioIO* next = static_cast<PendingAudioIO*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~PendingAudioIO();
}
}   // namespace f4m_141ae3070

// @f4 0x141ae32d0
namespace f4m_141ae32d0 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

class QueuedResourceTask {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ae32d0
void QueuedResourceTask::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(3) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_141ae32d0

// @f4 0x141ae3320
namespace f4m_141ae3320 {
// name: inline/heap storage flag 0x80000000

struct BSSimpleArray {
    uint32_t flags;
    uint32_t size;
    void* data;
};

// src: reasoned name (returns a pointer to element `index`, inline or heap storage)
void* SmallArray_GetElementPtr_141ae3320(BSSimpleArray* array, uint32_t index)
{
    char* base;
    if (array->flags & 0x80000000) {
        base = reinterpret_cast<char*>(array) + 8;
    } else {
        base = static_cast<char*>(array->data);
    }
    return base + static_cast<size_t>(index) * 4;
}
}   // namespace f4m_141ae3320

// @f4 0x141ae3340
namespace f4m_141ae3340 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141ae39e0(void*);

void FUN_141ae3340(Object* apArg1)
{
    FUN_141ae39e0(&apArg1->m8);
}
}   // namespace f4m_141ae3340

// @f4 0x141ae3350
namespace f4m_141ae3350 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141ae3a70(void*);

void FUN_141ae3350(Object* apArg1)
{
    FUN_141ae3a70(&apArg1->m8);
}
}   // namespace f4m_141ae3350

// @f4 0x141ae3360
namespace f4m_141ae3360 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141ae3b00(void*);

void FUN_141ae3360(Object* apArg1)
{
    FUN_141ae3b00(&apArg1->m8);
}
}   // namespace f4m_141ae3360

// @f4 0x141ae3370
namespace f4m_141ae3370 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141ae3b90(void*);

void FUN_141ae3370(Object* apArg1)
{
    FUN_141ae3b90(&apArg1->m8);
}
}   // namespace f4m_141ae3370

// @f4 0x141ae3380
namespace f4m_141ae3380 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141ae3c30(void*);

void FUN_141ae3380(Object* apArg1)
{
    FUN_141ae3c30(&apArg1->m8);
}
}   // namespace f4m_141ae3380

// @f4 0x141ae3390
namespace f4m_141ae3390 {
// FUN_141ae3390: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_141ae3390
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad81e0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_141ae3390
{
	void*           vtbl;   // 00
	Table_141ae3390 table;  // 08

	void FUN_141ae3390(const uint32_t& a_key, void* a_value);
};
void Owner_141ae3390::FUN_141ae3390(const uint32_t& a_key, void* a_value)
{
	Table_141ae3390* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_141ad81e0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141ae3390

// @f4 0x141ae3400
namespace f4m_141ae3400 {
// FUN_141ae3400: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_141ae3400
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141ad82f0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_141ae3400
{
	void*           vtbl;   // 00
	Table_141ae3400 table;  // 08

	void FUN_141ae3400(const uint32_t& a_key, void* a_value);
};
void Owner_141ae3400::FUN_141ae3400(const uint32_t& a_key, void* a_value)
{
	Table_141ae3400* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_141ad82f0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141ae3400

// @f4 0x141ae34c0
namespace f4m_141ae34c0 {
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

    TableEntry* FUN_141ae34c0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae34c0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141ae34c0

// @f4 0x141ae3520
namespace f4m_141ae3520 {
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

    TableEntry* FUN_141ae3520(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae3520(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141ae3520

// @f4 0x141ae3580
namespace f4m_141ae3580 {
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

    TableEntry* FUN_141ae3580(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae3580(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141ae3580

// @f4 0x141ae3630
namespace f4m_141ae3630 {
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

    TableEntry* FUN_141ae3630(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae3630(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141ae3630

// @f4 0x141ae3690
namespace f4m_141ae3690 {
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

    TableEntry* FUN_141ae3690(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae3690(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141ae3690

// @f4 0x141ae36f0
namespace f4m_141ae36f0 {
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

    TableEntry* FUN_141ae36f0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae36f0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_141ae36f0

// @f4 0x141ae3750
namespace f4m_141ae3750 {
// One entry of the hash map: key, value, chain link.
struct Entry141ae3750 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry141ae3750* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable141ae3750 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry141ae3750* sentinel;   // 10 (end of chain)

    Entry141ae3750* FUN_141ae3750(Entry141ae3750* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry141ae3750* ScatterTable141ae3750::FUN_141ae3750(Entry141ae3750* entries, uint32_t hash, const uint32_t& key)
{
    Entry141ae3750* result = NULL;
    if (entries != NULL)
    {
        Entry141ae3750* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141ae3750

// @f4 0x141ae37b0
namespace f4m_141ae37b0 {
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

    TableEntry* FUN_141ae37b0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae37b0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141ae37b0

// @f4 0x141ae3810
namespace f4m_141ae3810 {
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

    TableEntry* FUN_141ae3810(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae3810(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141ae3810

// @f4 0x141ae3870
namespace f4m_141ae3870 {
struct FUN_141ae3870_Entry {
    uint64_t key;
    uint64_t value;
    FUN_141ae3870_Entry* next;
};

struct FUN_141ae3870_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_141ae3870_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
FUN_141ae3870_Entry* FUN_141ae3870(FUN_141ae3870_Table* table, FUN_141ae3870_Entry* entries, uint32_t hash, const uint64_t* key)
{
    FUN_141ae3870_Entry* result = 0;
    if (entries) {
        FUN_141ae3870_Entry* entry = &entries[(table->capacity - 1) & hash];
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
}   // namespace f4m_141ae3870

// @f4 0x141ae3920
namespace f4m_141ae3920 {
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

    TableEntry* FUN_141ae3920(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141ae3920(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141ae3920

// @f4 0x141ae3980
namespace f4m_141ae3980 {
struct ScatterEntry141ae3980 {
    uint32_t key;
    void* value;
    ScatterEntry141ae3980* next;
};

struct ScatterTableBase141ae3980 {
    ScatterEntry141ae3980* FindEntry(ScatterEntry141ae3980* entries, uint32_t hash, const uint32_t& key);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t grow;
    ScatterEntry141ae3980* sentinel;
};

// src: reasoned name (finds the entry for a key in a scatter table's hashed bucket chain)
ScatterEntry141ae3980* ScatterTableBase141ae3980::FindEntry(ScatterEntry141ae3980* entries, uint32_t hash,
                                                            const uint32_t& key)
{
    ScatterEntry141ae3980* result = 0;
    if (entries) {
        ScatterEntry141ae3980* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_141ae3980

// @f4 0x141ae39e0
namespace f4m_141ae39e0 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// One slot of a hash map keyed by 32-bit values; an unused slot has a null next.
struct HashEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint8_t pad08[8];
    HashEntry* sentinel;  // 0x10 (end of chain)
    uint8_t pad18[8];
    HashEntry* entries;   // 0x20

    bool FUN_141ae39e0(const uint32_t& key, void*& value);
};

// Looks the key up; on success copies its value out.
bool HashMap::FUN_141ae39e0(const uint32_t& key, void*& value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != sentinel);
        }
    }
    bool result = found != 0;
    if (result)
        value = found->value;
    return result;
}
}   // namespace f4m_141ae39e0

// @f4 0x141ae3a70
namespace f4m_141ae3a70 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141ae3a70
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141ae3a70* next;
};

struct HashMap_141ae3a70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141ae3a70* sentinel;
    uint64_t unk18;
    HashMapEntry_141ae3a70* entries;
};

bool FUN_141ae3a70(const HashMap_141ae3a70* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_141ae3a70* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141ae3a70* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_141ae3a70

// @f4 0x141ae3b00
namespace f4m_141ae3b00 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_141ae3b00
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_141ae3b00* next;
};

struct HashMap_141ae3b00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_141ae3b00* sentinel;
    uint64_t unk18;
    HashMapEntry_141ae3b00* entries;
};

bool FUN_141ae3b00(const HashMap_141ae3b00* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_141ae3b00* found = 0;
    if (a_map->entries) {
        const HashMapEntry_141ae3b00* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_141ae3b00

// @f4 0x141ae3b90
namespace f4m_141ae3b90 {
// Computes the hash of a 32-bit key into an out parameter.
extern void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool FUN_141ae3b90(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace f4m_141ae3b90

// @f4 0x141ae3c30
namespace f4m_141ae3c30 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141adf4f0(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_141ae3c30(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141adf4f0(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141ae3c30

// @f4 0x141ae3cd0
namespace f4m_141ae3cd0 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Table_141ae3cd0
{
    char pad00[0x20];
    void* entries;                  // 0x20
};

bool FUN_141ad81e0(Table_141ae3cd0* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

bool FUN_141ae3cd0(Table_141ae3cd0* table, const uint32_t* key, void** out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    return FUN_141ad81e0(table, table->entries, hash, key, out);
}
}   // namespace f4m_141ae3cd0

// @f4 0x141ae3d20
namespace f4m_141ae3d20 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141adf7c0(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_141ae3d20(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141adf7c0(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_141ae3d20

// @f4 0x141ae3dc0
namespace f4m_141ae3dc0 {
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Table_141ae3dc0
{
    char pad00[0x20];
    void* entries;                  // 0x20
};

bool FUN_141ad82f0(Table_141ae3dc0* table, void* entries, uint32_t hash, const uint32_t* key, void** out);

bool FUN_141ae3dc0(Table_141ae3dc0* table, const uint32_t* key, void** out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    return FUN_141ad82f0(table, table->entries, hash, key, out);
}
}   // namespace f4m_141ae3dc0

// @f4 0x141ae3e10
namespace f4m_141ae3e10 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141adf640(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_141ae3e10(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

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
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141adf640(destination, &found->value);
    return result;
}
}   // namespace f4m_141ae3e10

// @f4 0x141ae3eb0
namespace f4m_141ae3eb0 {
class BSISoundOutputModel
{
public:
    void* vtable;
};

struct ScatterEntry141ae3eb0
{
    const BSISoundOutputModel* key;
    float value;
    ScatterEntry141ae3eb0* next;
};

struct ScatterTable141ae3eb0
{
    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x8];
    ScatterEntry141ae3eb0* sentinel;
    uint8_t pad18[0x8];
    ScatterEntry141ae3eb0* entries;

    bool GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const;
};

extern "C" void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

// src: PC_PDB_2019 0x141ae3eb0
bool ScatterTable141ae3eb0::GetAtImpl(const BSISoundOutputModel* const& aKey, float& aValue) const
{
    uint32_t hash;
    FUN_141b10830(&hash, aKey, 0);
    ScatterEntry141ae3eb0* found = 0;
    ScatterEntry141ae3eb0* entry = entries;
    if (entry)
    {
        entry += static_cast<size_t>((capacity - 1) & hash);
        if (entry)
        {
            if (entry->next)
            {
                const BSISoundOutputModel* target = aKey;
                do
                {
                    if (entry->key == target)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace f4m_141ae3eb0

// @f4 0x141ae3f50
namespace f4m_141ae3f50 {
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

bool FUN_141ae3f50(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_141ae3f50

// @f4 0x141ae3ff0
namespace f4m_141ae3ff0 {
class NiAVObject;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

struct ScatterEntry
{
    const NiAVObject* key;      // 0x00
    NiPoint3 value;             // 0x08
    unsigned int pad14;         // 0x14
    ScatterEntry* next;         // 0x18
};

struct ScatterTable
{
    unsigned int pad00;         // 0x00
    unsigned int uiSize;        // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    ScatterEntry* terminator;   // 0x10
    unsigned __int64 pad18;     // 0x18
    ScatterEntry* entries;      // 0x20

    bool FUN_141ae3ff0(const NiAVObject* const& aKey, NiPoint3& aValue) const; // src: PC_PDB_2019 0x141ae3ff0
};

bool ScatterTable::FUN_141ae3ff0(const NiAVObject* const& aKey, NiPoint3& aValue) const // src: PC_PDB_2019 0x141ae3ff0
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)aKey, 0u);

    ScatterEntry* found = nullptr;
    ScatterEntry* entries = this->entries;
    if (entries != nullptr)
    {
        ScatterEntry* entry = &entries[crc & (this->uiSize - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != nullptr && entry != this->terminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        float* destination = &aValue.x;
        const float* source = &found->value.x;
        destination[0] = source[0];
        destination[1] = source[1];
        destination[2] = source[2];
    }
    return result;
}
}   // namespace f4m_141ae3ff0
