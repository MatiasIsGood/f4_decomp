// src/f4staging/f4blk_140620000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14062d040
namespace f4m_14062d040 {
struct UnkTable_14062d040
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d040
{
    uint64_t unk00;
    UnkTable_14062d040 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140624530(UnkTable_14062d040* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d040(UnkOwner_14062d040* owner, uint64_t* key)
{
    UnkTable_14062d040* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140624530(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d040

// @f4 0x14062d090
namespace f4m_14062d090 {
struct UnkTable_14062d090
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d090
{
    uint64_t unk00;
    UnkTable_14062d090 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140624600(UnkTable_14062d090* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d090(UnkOwner_14062d090* owner, uint64_t* key)
{
    UnkTable_14062d090* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140624600(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d090

// @f4 0x14062d0e0
namespace f4m_14062d0e0 {
struct UnkTable_14062d0e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d0e0
{
    uint64_t unk00;
    UnkTable_14062d0e0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1406246d0(UnkTable_14062d0e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d0e0(UnkOwner_14062d0e0* owner, uint64_t* key)
{
    UnkTable_14062d0e0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1406246d0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d0e0

// @f4 0x14062d130
namespace f4m_14062d130 {
struct UnkTable_14062d130
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d130
{
    uint64_t unk00;
    UnkTable_14062d130 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1406247a0(UnkTable_14062d130* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d130(UnkOwner_14062d130* owner, uint64_t* key)
{
    UnkTable_14062d130* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1406247a0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d130

// @f4 0x14062d180
namespace f4m_14062d180 {
struct UnkTable_14062d180
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d180
{
    uint64_t unk00;
    UnkTable_14062d180 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140624860(UnkTable_14062d180* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d180(UnkOwner_14062d180* owner, uint64_t* key)
{
    UnkTable_14062d180* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140624860(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d180

// @f4 0x14062d1d0
namespace f4m_14062d1d0 {
struct UnkTable_14062d1d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d1d0
{
    uint64_t unk00;
    UnkTable_14062d1d0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140624960(UnkTable_14062d1d0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d1d0(UnkOwner_14062d1d0* owner, uint64_t* key)
{
    UnkTable_14062d1d0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140624960(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d1d0

// @f4 0x14062d220
namespace f4m_14062d220 {
struct UnkTable_14062d220
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d220
{
    uint64_t unk00;
    UnkTable_14062d220 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140624a60(UnkTable_14062d220* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d220(UnkOwner_14062d220* owner, uint64_t* key)
{
    UnkTable_14062d220* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140624a60(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d220

// @f4 0x14062d270
namespace f4m_14062d270 {
struct UnkTable_14062d270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14062d270
{
    uint64_t unk00;
    UnkTable_14062d270 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140624b30(UnkTable_14062d270* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14062d270(UnkOwner_14062d270* owner, uint64_t* key)
{
    UnkTable_14062d270* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140624b30(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14062d270

// @f4 0x14062d2c0
namespace f4m_14062d2c0 {
uintptr_t FUN_1406242c0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d2c0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1406242c0(self, a, b, c, scratch);
}
}   // namespace f4m_14062d2c0

// @f4 0x14062d2e0
namespace f4m_14062d2e0 {
uintptr_t FUN_140624390(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d2e0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624390(self, a, b, c, scratch);
}
}   // namespace f4m_14062d2e0

// @f4 0x14062d300
namespace f4m_14062d300 {
uintptr_t FUN_140624460(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d300(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624460(self, a, b, c, scratch);
}
}   // namespace f4m_14062d300

// @f4 0x14062d320
namespace f4m_14062d320 {
uintptr_t FUN_140624530(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d320(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624530(self, a, b, c, scratch);
}
}   // namespace f4m_14062d320

// @f4 0x14062d340
namespace f4m_14062d340 {
uintptr_t FUN_140624600(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d340(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624600(self, a, b, c, scratch);
}
}   // namespace f4m_14062d340

// @f4 0x14062d360
namespace f4m_14062d360 {
uintptr_t FUN_1406246d0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d360(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1406246d0(self, a, b, c, scratch);
}
}   // namespace f4m_14062d360

// @f4 0x14062d380
namespace f4m_14062d380 {
uintptr_t FUN_1406247a0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d380(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1406247a0(self, a, b, c, scratch);
}
}   // namespace f4m_14062d380

// @f4 0x14062d3a0
namespace f4m_14062d3a0 {
uintptr_t FUN_140624860(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d3a0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624860(self, a, b, c, scratch);
}
}   // namespace f4m_14062d3a0

// @f4 0x14062d3c0
namespace f4m_14062d3c0 {
uintptr_t FUN_140624960(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d3c0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624960(self, a, b, c, scratch);
}
}   // namespace f4m_14062d3c0

// @f4 0x14062d3e0
namespace f4m_14062d3e0 {
uintptr_t FUN_140624a60(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d3e0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624a60(self, a, b, c, scratch);
}
}   // namespace f4m_14062d3e0

// @f4 0x14062d400
namespace f4m_14062d400 {
uintptr_t FUN_140624b30(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14062d400(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140624b30(self, a, b, c, scratch);
}
}   // namespace f4m_14062d400

// @f4 0x14062d420
namespace f4m_14062d420 {
struct HashMap_14062d420
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1406242c0(HashMap_14062d420* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d420(HashMap_14062d420* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1406242c0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d420

// @f4 0x14062d470
namespace f4m_14062d470 {
struct HashMap_14062d470
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624390(HashMap_14062d470* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d470(HashMap_14062d470* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624390(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d470

// @f4 0x14062d4c0
namespace f4m_14062d4c0 {
struct HashMap_14062d4c0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624460(HashMap_14062d4c0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d4c0(HashMap_14062d4c0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624460(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d4c0

// @f4 0x14062d510
namespace f4m_14062d510 {
struct HashMap_14062d510
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624530(HashMap_14062d510* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d510(HashMap_14062d510* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624530(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d510

// @f4 0x14062d560
namespace f4m_14062d560 {
struct HashMap_14062d560
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624600(HashMap_14062d560* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d560(HashMap_14062d560* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624600(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d560

// @f4 0x14062d5b0
namespace f4m_14062d5b0 {
struct HashMap_14062d5b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1406246d0(HashMap_14062d5b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d5b0(HashMap_14062d5b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1406246d0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d5b0

// @f4 0x14062d600
namespace f4m_14062d600 {
struct HashMap_14062d600
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1406247a0(HashMap_14062d600* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d600(HashMap_14062d600* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1406247a0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d600

// @f4 0x14062d650
namespace f4m_14062d650 {
struct HashMap_14062d650
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624860(HashMap_14062d650* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d650(HashMap_14062d650* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624860(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d650

// @f4 0x14062d6a0
namespace f4m_14062d6a0 {
struct HashMap_14062d6a0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624960(HashMap_14062d6a0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d6a0(HashMap_14062d6a0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624960(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d6a0

// @f4 0x14062d6f0
namespace f4m_14062d6f0 {
struct HashMap_14062d6f0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624a60(HashMap_14062d6f0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d6f0(HashMap_14062d6f0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624a60(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d6f0

// @f4 0x14062d740
namespace f4m_14062d740 {
struct HashMap_14062d740
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140624b30(HashMap_14062d740* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14062d740(HashMap_14062d740* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140624b30(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14062d740

// @f4 0x14062d840
namespace f4m_14062d840 {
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

extern HashEntry* FUN_14062b420(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062d840(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b420(table, entries);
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
}   // namespace f4m_14062d840

// @f4 0x14062d990
namespace f4m_14062d990 {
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

extern HashEntry* FUN_14062b480(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062d990(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b480(table, entries);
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
}   // namespace f4m_14062d990

// @f4 0x14062dae0
namespace f4m_14062dae0 {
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

extern HashEntry* FUN_14062b4e0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062dae0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b4e0(table, entries);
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
}   // namespace f4m_14062dae0

// @f4 0x14062dc30
namespace f4m_14062dc30 {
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
    bool FUN_14062dc30(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_14062b540(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_14062dc30(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_14062b540(this, entries);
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
}   // namespace f4m_14062dc30

// @f4 0x14062dd80
namespace f4m_14062dd80 {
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

extern HashEntry* FUN_14062b5a0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062dd80(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b5a0(table, entries);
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
}   // namespace f4m_14062dd80

// @f4 0x14062ded0
namespace f4m_14062ded0 {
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

extern HashEntry* FUN_14062b600(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14062ded0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14062b600(table, entries);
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
}   // namespace f4m_14062ded0
