// src/f4staging/f4blk_140cd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140cd1010
namespace f4m_140cd1010 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cd1010

// @f4 0x140cd11a0
namespace f4m_140cd11a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd11a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd11a0

// @f4 0x140cd11e0
namespace f4m_140cd11e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd11e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd11e0

// @f4 0x140cd1220
namespace f4m_140cd1220 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd1220(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd1220

// @f4 0x140cd1260
namespace f4m_140cd1260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd1260(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd1260

// @f4 0x140cd12a0
namespace f4m_140cd12a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd12a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd12a0

// @f4 0x140cd12e0
namespace f4m_140cd12e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd12e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd12e0

// @f4 0x140cd1320
namespace f4m_140cd1320 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140cd1320(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cd1320

// @f4 0x140cd1570
namespace f4m_140cd1570 {
int FUN_140cd1570(uint8_t* object)
{
    int index = -1;
    uint64_t offset = 0;
    uint32_t bit = 0;
    while (bit < 0x100)
    {
        uint8_t value = object[0x4000 + offset];
        if (value != 0xff)
        {
            int count = 0;
            if ((value & 0xf0) == 0xf0)
            {
                count = 4;
                value <<= 4;
            }
            if ((value & 0xc0) == 0xc0)
            {
                count += 2;
                value <<= 2;
            }
            if ((int8_t)value < 0)
                ++count;
            index = count + bit;
        }
        bit += 8;
        ++offset;
        if (index == -1)
            continue;
        break;
    }
    return index;
}
}   // namespace f4m_140cd1570

// @f4 0x140cd15e0
namespace f4m_140cd15e0 {
struct SlotBitmap
{
    uint8_t unk0000[0x1800];
    uint8_t usedBits[8];  // 1800, most significant bit first

    int FUN_140cd15e0() const;
};

// Returns the index of the first clear bit in the 64-bit usage map, or -1 when all are set.
int SlotBitmap::FUN_140cd15e0() const
{
    int result = -1;
    size_t index = 0;
    for (uint32_t bit = 0; result == -1 && bit < 64; bit += 8, ++index)
    {
        uint8_t bits = usedBits[index];
        if (bits != 0xFF)
        {
            int count = 0;
            if ((bits & 0xF0) == 0xF0)
            {
                count = 4;
                bits <<= 4;
            }
            if ((bits & 0xC0) == 0xC0)
            {
                count += 2;
                bits <<= 2;
            }
            if (bits & 0x80)
                ++count;
            result = count + bit;
        }
    }
    return result;
}
}   // namespace f4m_140cd15e0

// @f4 0x140cd1650
namespace f4m_140cd1650 {
struct BitMapObj {
    uint8_t unk00[0x300];
    uint8_t bits[2];
};

// src: reasoned from disassembly
int FUN_140cd1650(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 16) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace f4m_140cd1650

// @f4 0x140cd16c0
namespace f4m_140cd16c0 {
struct BitMapObj {
    uint8_t unk00[0x800];
    uint8_t bits[4];
};

// src: reasoned from disassembly
int FUN_140cd16c0(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 32) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace f4m_140cd16c0

// @f4 0x140cd1730
namespace f4m_140cd1730 {
struct BitMapObj {
    uint8_t unk00[0x1000];
    uint8_t bits[8];
};

// src: reasoned from disassembly
int FUN_140cd1730(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 64) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace f4m_140cd1730

// @f4 0x140cd17a0
namespace f4m_140cd17a0 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And20(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
}
}   // namespace f4m_140cd17a0

// @f4 0x140cd17b0
namespace f4m_140cd17b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd1aa0(void*);

void FUN_140cd17b0(Object* apArg1)
{
    FUN_140cd1aa0(&apArg1->m8);
}
}   // namespace f4m_140cd17b0

// @f4 0x140cd17c0
namespace f4m_140cd17c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd1b30(void*);

void FUN_140cd17c0(Object* apArg1)
{
    FUN_140cd1b30(&apArg1->m8);
}
}   // namespace f4m_140cd17c0

// @f4 0x140cd17d0
namespace f4m_140cd17d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd1bc0(void*);

void FUN_140cd17d0(Object* apArg1)
{
    FUN_140cd1bc0(&apArg1->m8);
}
}   // namespace f4m_140cd17d0

// @f4 0x140cd17e0
namespace f4m_140cd17e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd1c50(void*);

void FUN_140cd17e0(Object* apArg1)
{
    FUN_140cd1c50(&apArg1->m8);
}
}   // namespace f4m_140cd17e0

// @f4 0x140cd17f0
namespace f4m_140cd17f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd1ce0(void*);

void FUN_140cd17f0(Object* apArg1)
{
    FUN_140cd1ce0(&apArg1->m8);
}
}   // namespace f4m_140cd17f0

// @f4 0x140cd1800
namespace f4m_140cd1800 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd1d70(void*);

void FUN_140cd1800(Object* apArg1)
{
    FUN_140cd1d70(&apArg1->m8);
}
}   // namespace f4m_140cd1800

// @f4 0x140cd1810
namespace f4m_140cd1810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140cd1e00(void*);

void FUN_140cd1810(Object* apArg1)
{
    FUN_140cd1e00(&apArg1->m8);
}
}   // namespace f4m_140cd1810

// @f4 0x140cd1820
namespace f4m_140cd1820 {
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

    TableEntry* FUN_140cd1820(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cd1820(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140cd1820

// @f4 0x140cd18d0
namespace f4m_140cd18d0 {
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

    TableEntry* FUN_140cd18d0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cd18d0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140cd18d0

// @f4 0x140cd1930
namespace f4m_140cd1930 {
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

    TableEntry* FUN_140cd1930(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cd1930(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140cd1930

// @f4 0x140cd1990
namespace f4m_140cd1990 {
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

    TableEntry* FUN_140cd1990(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cd1990(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140cd1990

// @f4 0x140cd19f0
namespace f4m_140cd19f0 {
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

    TableEntry* FUN_140cd19f0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140cd19f0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140cd19f0

// @f4 0x140cd1aa0
namespace f4m_140cd1aa0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1aa0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1aa0* next;
};

struct HashMap_140cd1aa0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1aa0* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1aa0* entries;
};

bool FUN_140cd1aa0(const HashMap_140cd1aa0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140cd1aa0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1aa0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140cd1aa0

// @f4 0x140cd1bc0
namespace f4m_140cd1bc0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140cd1bc0(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140cd1bc0

// @f4 0x140cd1c50
namespace f4m_140cd1c50 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1c50
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1c50* next;
};

struct HashMap_140cd1c50
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1c50* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1c50* entries;
};

bool FUN_140cd1c50(const HashMap_140cd1c50* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140cd1c50* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1c50* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140cd1c50

// @f4 0x140cd1ce0
namespace f4m_140cd1ce0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1ce0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1ce0* next;
};

struct HashMap_140cd1ce0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1ce0* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1ce0* entries;
};

bool FUN_140cd1ce0(const HashMap_140cd1ce0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140cd1ce0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1ce0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140cd1ce0

// @f4 0x140cd1d70
namespace f4m_140cd1d70 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cd1d70
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cd1d70* next;
};

struct HashMap_140cd1d70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cd1d70* sentinel;
    uint64_t unk18;
    HashMapEntry_140cd1d70* entries;
};

bool FUN_140cd1d70(const HashMap_140cd1d70* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140cd1d70* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cd1d70* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140cd1d70

// @f4 0x140cd1e00
namespace f4m_140cd1e00 {
struct Value_140cd1e00
{
    uint32_t v[4];
};

struct HashEntry_140cd1e00
{
    uint32_t key;                     // 0x00
    Value_140cd1e00 value;            // 0x04
    char pad14[4];
    HashEntry_140cd1e00* next;        // 0x18: null when the slot is empty
};

struct HashTable_140cd1e00
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    HashEntry_140cd1e00* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry_140cd1e00* entries;     // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_140cd1e00* Find_140cd1e00(HashTable_140cd1e00* table, HashEntry_140cd1e00* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry_140cd1e00* result = 0;
    if (entries)
    {
        HashEntry_140cd1e00* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool FUN_140cd1e00(HashTable_140cd1e00* table, const uint32_t* key, Value_140cd1e00* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry_140cd1e00* entry = Find_140cd1e00(table, table->entries, hash, key);
    bool found = entry ? true : false;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_140cd1e00

// @f4 0x140cd1ea0
namespace f4m_140cd1ea0 {
// BSTScatterTableEntry<uint, `anonymous_namespace'::SceneChannel*>: one slot of the hash table.
struct UintAnonymous_namespace_SceneChannelEntry {
    uint32_t key;
    void* value;
    UintAnonymous_namespace_SceneChannelEntry* next;
};

// BSTScatterTableKernel for keys uint and values `anonymous_namespace'::SceneChannel*: the counts of a hash table.
struct UintAnonymous_namespace_SceneChannelEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintAnonymous_namespace_SceneChannelEntry* GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintAnonymous_namespace_SceneChannelEntry* UintAnonymous_namespace_SceneChannelEntryKernel::GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* entries)
{
    UintAnonymous_namespace_SceneChannelEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd1ea0

// @f4 0x140cd1f00
namespace f4m_140cd1f00 {
struct HashEntry_140cd1f00
{
    uint64_t value;     // 00
    HashEntry_140cd1f00* next;    // 08
};

struct HashTable_140cd1f00
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140cd1f00* FUN_140cd1f00(HashTable_140cd1f00* table, HashEntry_140cd1f00* entries)
{
    HashEntry_140cd1f00* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140cd1f00* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140cd1f00

// @f4 0x140cd1f50
namespace f4m_140cd1f50 {
struct HashEntry_140cd1f50
{
    uint64_t value;     // 00
    HashEntry_140cd1f50* next;    // 08
};

struct HashTable_140cd1f50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140cd1f50* FUN_140cd1f50(HashTable_140cd1f50* table, HashEntry_140cd1f50* entries)
{
    HashEntry_140cd1f50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140cd1f50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140cd1f50

// @f4 0x140cd1fa0
namespace f4m_140cd1fa0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RangeInfo*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RangeInfo*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd1fa0
