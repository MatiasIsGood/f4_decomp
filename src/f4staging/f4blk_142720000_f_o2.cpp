// src/f4staging/f4blk_142720000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14272f0e0
namespace f4m_14272f0e0 {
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

extern ScatterEntry* FUN_14272dae0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14272f0e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14272dae0(table, entries);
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
}   // namespace f4m_14272f0e0

// @f4 0x14272f230
namespace f4m_14272f230 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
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

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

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
bool FUN_14272f230(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14272f230

// @f4 0x14272f3d0
namespace f4m_14272f3d0 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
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

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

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
bool FUN_14272f3d0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14272f3d0

// @f4 0x14272f5a0
namespace f4m_14272f5a0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_14272f5a0
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_14272f5a0* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_14272f5a0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14272f5a0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14272f5a0* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_142727c90(ScatterEntry_14272f5a0* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_14272e500();  // grows the table

	bool FUN_14272f5a0(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_14272f5a0::FUN_14272f5a0(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_142727c90(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_14272e500();
	return result == 1;
}
}   // namespace f4m_14272f5a0

// @f4 0x14272f640
namespace f4m_14272f640 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_14272f640
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_14272f640* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_14272f640
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14272f640* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14272f640* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_142727e00(ScatterEntry_14272f640* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_14272e5d0();  // grows the table

	bool FUN_14272f640(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_14272f640::FUN_14272f640(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_142727e00(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_14272e5d0();
	return result == 1;
}
}   // namespace f4m_14272f640

// @f4 0x14272f6e0
namespace f4m_14272f6e0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_14272f6e0
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_14272f6e0* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_14272f6e0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14272f6e0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14272f6e0* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_142727f70(ScatterEntry_14272f6e0* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_14272e840();  // grows the table

	bool FUN_14272f6e0(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_14272f6e0::FUN_14272f6e0(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_142727f70(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_14272e840();
	return result == 1;
}
}   // namespace f4m_14272f6e0

// @f4 0x14272f780
namespace f4m_14272f780 {
struct HashMap_14272f780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427276d0(HashMap_14272f780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14272e430(HashMap_14272f780* map);

void FUN_14272f780(HashMap_14272f780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427276d0(map, map->entries, keyHash, key, value, &result))
        FUN_14272e430(map);
}
}   // namespace f4m_14272f780

// @f4 0x14272f810
namespace f4m_14272f810 {
struct Entry;
struct Resource;

struct ResourceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
bool FUN_142727840(ResourceTable* table, Entry* entries, uint32_t hash,
    const char* const& key, Resource* resource, bool* inserted);
void FUN_14272e6a0(ResourceTable* table);

void FUN_14272f810(ResourceTable* table, const char* const& key, Resource* resource)
{
    uint32_t hashOutput;
    FUN_141b10830(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;
    bool inserted;
    while (!FUN_142727840(table, table->entries, hash, key, resource, &inserted))
        FUN_14272e6a0(table);
}
}   // namespace f4m_14272f810

// @f4 0x14272f8a0
namespace f4m_14272f8a0 {
struct HashMap_14272f8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427279b0(HashMap_14272f8a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14272e770(HashMap_14272f8a0* map);

void FUN_14272f8a0(HashMap_14272f8a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427279b0(map, map->entries, keyHash, key, value, &result))
        FUN_14272e770(map);
}
}   // namespace f4m_14272f8a0

// @f4 0x14272f930
namespace f4m_14272f930 {
struct HashMap_14272f930
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_142727b20(HashMap_14272f930* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14272e910(HashMap_14272f930* map);

void FUN_14272f930(HashMap_14272f930* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142727b20(map, map->entries, keyHash, key, value, &result))
        FUN_14272e910(map);
}
}   // namespace f4m_14272f930

// @f4 0x14272ff20
namespace f4m_14272ff20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    unsigned char m11;
    uint8_t pad12[0x2];
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    void* m68;
    int m70;
    uint8_t pad74[0x4];
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    uint8_t pad94[0x4];
    int m98;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    unsigned char m11;
    uint8_t pad12[0x2];
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    void* m68;
    int m70;
    uint8_t pad74[0x4];
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    uint8_t pad94[0x4];
    int m98;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

void FUN_141b41e40(void*, void*);
void FUN_141b41e60(void*);
void FUN_141b41fc0(void*, void*);
void FUN_14278aca0(void*, void*);

void FUN_14272ff20(Object2* apArg1, Object* apArg2)
{
    {
        __int64 tmp;
        FUN_141b41e40(&tmp, apArg2);
        FUN_141b41fc0(apArg2, apArg1);
        FUN_141b41fc0(apArg1, &tmp);
        FUN_141b41e60(&tmp);
        FUN_141b41e40(&tmp, &apArg2->m8);
        FUN_141b41fc0(&apArg2->m8, &apArg1->m8);
        FUN_141b41fc0(&apArg1->m8, &tmp);
        FUN_141b41e60(&tmp);
    }
    int value = apArg2->m10;
    (&apArg2->m10)[0] = apArg1->m10;
    (&apArg1->m10)[0] = value;
    int value3 = apArg2->m11;
    (&apArg2->m11)[0] = apArg1->m11;
    (&apArg1->m11)[0] = value3;
    int value5 = apArg2->m14;
    (&apArg2->m14)[0] = apArg1->m14;
    (&apArg1->m14)[0] = value5;
    int value7 = apArg2->m18;
    (&apArg2->m18)[0] = apArg1->m18;
    (&apArg1->m18)[0] = value7;
    int value9 = apArg2->m38;
    (&apArg2->m38)[0] = apArg1->m38;
    (&apArg1->m38)[0] = value9;
    void* value11 = apArg2->m20;
    (&apArg2->m20)[0] = apArg1->m20;
    (&apArg1->m20)[0] = value11;
    void* value13 = apArg2->m28;
    (&apArg2->m28)[0] = apArg1->m28;
    (&apArg1->m28)[0] = value13;
    int value15 = apArg2->m30;
    (&apArg2->m30)[0] = apArg1->m30;
    (&apArg1->m30)[0] = value15;
    int value17 = apArg2->m58;
    (&apArg2->m58)[0] = apArg1->m58;
    (&apArg1->m58)[0] = value17;
    void* value19 = apArg2->m40;
    (&apArg2->m40)[0] = apArg1->m40;
    (&apArg1->m40)[0] = value19;
    void* value21 = apArg2->m48;
    (&apArg2->m48)[0] = apArg1->m48;
    (&apArg1->m48)[0] = value21;
    int value23 = apArg2->m50;
    (&apArg2->m50)[0] = apArg1->m50;
    (&apArg1->m50)[0] = value23;
    int value25 = apArg2->m78;
    (&apArg2->m78)[0] = apArg1->m78;
    (&apArg1->m78)[0] = value25;
    void* value27 = apArg2->m60;
    (&apArg2->m60)[0] = apArg1->m60;
    (&apArg1->m60)[0] = value27;
    void* value29 = apArg2->m68;
    (&apArg2->m68)[0] = apArg1->m68;
    (&apArg1->m68)[0] = value29;
    int value31 = apArg2->m70;
    (&apArg2->m70)[0] = apArg1->m70;
    (&apArg1->m70)[0] = value31;
    int value33 = apArg2->m98;
    (&apArg2->m98)[0] = apArg1->m98;
    (&apArg1->m98)[0] = value33;
    void* value35 = apArg2->m80;
    (&apArg2->m80)[0] = apArg1->m80;
    (&apArg1->m80)[0] = value35;
    void* value37 = (&apArg2->m88)[0];
    (&apArg2->m88)[0] = apArg1->m88;
    (&apArg1->m88)[0] = value37;
    int value39 = apArg2->m90;
    (&apArg2->m90)[0] = apArg1->m90;
    (&apArg1->m90)[0] = value39;
    FUN_14278aca0(&apArg1->ma0, &apArg2->ma0);
}
}   // namespace f4m_14272ff20
