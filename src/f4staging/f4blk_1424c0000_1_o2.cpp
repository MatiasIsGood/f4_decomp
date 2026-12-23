// src/f4staging/f4blk_1424c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <cstdint>
#include <float.h>

// @f4 0x1424c1020
namespace f4m_1424c1020 {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};

struct ScatterTable {
    uint8_t unk_00[0x20];
    void* entries;
};

struct ScatterTableKey {
    unsigned int hash;
};

void FUN_141b107a0(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool FUN_1424b9dd0(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool FUN_1424c1020(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    FUN_141b107a0(&key, entry->id, 0);
    return FUN_1424b9dd0(table, table->entries, key.hash, entry, &removed);
}
}   // namespace f4m_1424c1020

// @f4 0x1424c1070
namespace f4m_1424c1070 {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};

struct ScatterTable {
    uint8_t unk_00[0x20];
    void* entries;
};

struct ScatterTableKey {
    unsigned int hash;
};

void FUN_141b107a0(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool FUN_1424b9e90(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool FUN_1424c1070(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    FUN_141b107a0(&key, entry->id, 0);
    return FUN_1424b9e90(table, table->entries, key.hash, entry, &removed);
}
}   // namespace f4m_1424c1070

// @f4 0x1424c10c0
namespace f4m_1424c10c0 {
struct UnkMap_1424c10c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1424b9f50(UnkMap_1424c10c0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1424c10c0(UnkMap_1424c10c0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1424b9f50(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1424c10c0

// @f4 0x1424c1110
namespace f4m_1424c1110 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_1424c1110(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1424c1110

// @f4 0x1424c1230
namespace f4m_1424c1230 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1424c1230(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1424c1230(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_1424c1230

// @f4 0x1424c1290
namespace f4m_1424c1290 {
struct SetEntry
{
    uint16_t key;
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
bool FUN_1424c1290(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1424c1290

// @f4 0x1424c1430
namespace f4m_1424c1430 {
struct SetEntry
{
    uint16_t key;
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
bool FUN_1424c1430(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1424c1430

// @f4 0x1424c15d0
namespace f4m_1424c15d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0x50];
    int m70;
};

struct Object4
{
    unsigned short m0;
    uint8_t pad2[0x16];
    void* m18;
    void* m20;
    uint8_t pad28[0x48];
    int m70;
};

struct StackObj40
{
    unsigned short m0;
    uint8_t pad2[0x6];
    void* m8;
};

struct StackObj50
{
    void* m0;
    int m8;
};

void* FUN_141b138a0(void*, int);
unsigned char FUN_1424bc260(void*, void*, void*, void*, void*, void*, void*, unsigned char);

int FUN_1424c15d0(Object* apArg1, void* apArg2, void* apArg3)
{
    char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (apArg1->m10 == 0)
    {
        Object3* value4;
        if (apArg1->m18 != 0)
        {
            void* value = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m18;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = FUN_141b138a0(apArg1, 0x80);
            apArg1->mc += 0xa;
            value4 = (Object3*)result;
        }
        value4->m70 = 0;
        apArg1->m10 = value4;
        value4->m18 = 0;
    }
    void* value5 = apArg1->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = FUN_1424bc260(apArg1, value5, &tmp4, &tmp3, apArg2, apArg3, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (apArg1->m18 != 0)
        {
            void* value7 = apArg1->m18;
            apArg1->m18 = (Object2*)apArg1->m18->m18;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = FUN_141b138a0(apArg1, 0x80);
            apArg1->mc += 0xa;
            value9 = (Object4*)result3;
        }
        value9->m70 = 1;
        value9->m18 = value5;
        value9->m0 = tmp3.m0;
        value9->m20 = tmp3.m8;
        apArg1->m10 = value9;
    }
    apArg1->m8 += tmp2.m8;
    return result2;
}
}   // namespace f4m_1424c15d0

// @f4 0x1424c16f0
namespace f4m_1424c16f0 {
void FUN_141b107a0(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_1424c16f0
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool FUN_1424bcb60(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void FUN_1424c09c0();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        FUN_141b107a0(&crc, a_key, 0);
        return crc;
    }

    void FUN_1424c16f0(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_1424c16f0::FUN_1424c16f0(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!FUN_1424bcb60(entries, hash, a_key, a_value, &existed)) {
        FUN_1424c09c0();
    }
}
}   // namespace f4m_1424c16f0

// @f4 0x1424c1780
namespace f4m_1424c1780 {
struct Entry;
struct Value;

struct IndexTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void FUN_1424c1780(const uint16_t& key, const Value& value);
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1424bcca0(IndexTable* table, Entry* entries, uint32_t hash, const uint16_t& key, const Value& value, bool* inserted);
void FUN_1424c0ad0(IndexTable* table);

void IndexTable::FUN_1424c1780(const uint16_t& key, const Value& value)
{
    uint32_t hashOutput;
    FUN_141b107a0(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;

    bool inserted;
    while (!FUN_1424bcca0(this, entries, hash, key, value, &inserted))
        FUN_1424c0ad0(this);
}
}   // namespace f4m_1424c1780

// @f4 0x1424c18b0
namespace f4m_1424c18b0 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 4  /* sizeof(int) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 4  /* sizeof(int) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1424c18b0

// @f4 0x1424c1970
namespace f4m_1424c1970 {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends a copy of the item; nothing happens when the array cannot grow.
    void Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
    }
};

// The cell grid of a navmesh: each cell lists the triangles that touch it.
class BSNavmeshGrid {
public:
    void SetTriangleData(uint16_t aTriangle, uint32_t auiColumn, uint32_t auiRow);

    uint32_t uiGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 kGridBoundsMin;
    NiPoint3 kGridBoundsMax;
    BSTArray<uint16_t>* pGridData;
};

// Adds a triangle to the list of the cell at the given column and row.
// src: PC_PDB_2019 0x1424c1970
void BSNavmeshGrid::SetTriangleData(uint16_t aTriangle, uint32_t auiColumn, uint32_t auiRow) {
    pGridData[uiGridSize * auiRow + auiColumn].Add(aTriangle);
}
}   // namespace f4m_1424c1970

// @f4 0x1424c1a50
namespace f4m_1424c1a50 {
struct ShiftArrays1424c1a50_1424c1a50
{
    uint16_t unk00[16];  
    uint64_t unk20[1];   
};

void FUN_1424c1a50(ShiftArrays1424c1a50_1424c1a50* array, uint32_t index, uint32_t count)
{
    uint32_t shift = count - index;
    if (shift == 0)
        return;

    memmove_s(array->unk00 + index + 1, shift * sizeof(uint16_t),
              array->unk00 + index, shift * sizeof(uint16_t));
    memmove_s(array->unk20 + index + 1, shift * sizeof(uint64_t),
              array->unk20 + index, shift * sizeof(uint64_t));
}
}   // namespace f4m_1424c1a50

// @f4 0x1424c1ac0
namespace f4m_1424c1ac0 {
// src: reasoned name

void FUN_14255b060(void*, void*);

bool FUN_1424c1ac0(char* rcx, char* rdx)
{
    FUN_14255b060(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1ac0

// @f4 0x1424c1ae0
namespace f4m_1424c1ae0 {
// src: reasoned name

void FUN_14250fc20(void*, void*);

bool FUN_1424c1ae0(char* rcx, char* rdx)
{
    FUN_14250fc20(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1ae0

// @f4 0x1424c1b00
namespace f4m_1424c1b00 {
// src: reasoned name

void FUN_142510070(void*, void*);

bool FUN_1424c1b00(char* rcx, char* rdx)
{
    FUN_142510070(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1b00

// @f4 0x1424c1b20
namespace f4m_1424c1b20 {
// src: reasoned name

void FUN_14255afc0(void*, void*);

bool FUN_1424c1b20(char* rcx, char* rdx)
{
    FUN_14255afc0(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1b20

// @f4 0x1424c1b40
namespace f4m_1424c1b40 {
class DispatchInterface1424c1b40_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1424c1b40_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1424c1b40_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface1424c1b40_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1424c1b40_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint8_t FUN_1424c1b40(uint64_t arg1, uint64_t arg2)
{
    const float value2 = *reinterpret_cast<const float*>(arg2);
    reinterpret_cast<DispatchInterface1424c1b40_17*>(arg1)->Invoke(value2);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x4);
    reinterpret_cast<DispatchInterface1424c1b40_25*>(arg1)->Invoke(value5);
    const float value8 = *reinterpret_cast<const float*>(arg2 + 0x8);
    reinterpret_cast<DispatchInterface1424c1b40_33*>(arg1)->Invoke(value8);
    const uint16_t value11 = *reinterpret_cast<const uint16_t*>(arg2 + 0xc);
    reinterpret_cast<DispatchInterface1424c1b40_40*>(arg1)->Invoke(static_cast<uint32_t>(value11));
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    reinterpret_cast<DispatchInterface1424c1b40_4c*>(arg1)->Invoke(value14);
    return 1;
}
}   // namespace f4m_1424c1b40

// @f4 0x1424c1ba0
namespace f4m_1424c1ba0 {
extern "C" void FUN_14255b060(void* elem, void* dst);

uint8_t FUN_1424c1ba0(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14255b060(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424c1ba0

// @f4 0x1424c1c00
namespace f4m_1424c1c00 {
extern "C" void FUN_14250fc20(void* elem, void* dst);

uint8_t FUN_1424c1c00(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14250fc20(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 24;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424c1c00

// @f4 0x1424c1c60
namespace f4m_1424c1c60 {
// A container that can reserve space for a set of incoming items and then
// adopts each of them through a per-item helper.
struct ItemContainer {
    virtual void first() = 0;
    virtual void second() = 0;
    virtual void third() = 0;
    virtual void fourth() = 0;
    virtual void reserve(uint32_t count) = 0;
};

struct AdoptableItem {
    uint8_t bytes[16];
};

struct ItemSource {
    AdoptableItem* items;
    uint8_t pad[8];
    uint32_t count;
};

void FUN_142510070(AdoptableItem* item, ItemContainer* container);

bool FUN_1424c1c60(ItemContainer* container, ItemSource* source) {
    uint32_t count = source->count;
    container->reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        FUN_142510070(&source->items[i], container);
    }
    return true;
}
}   // namespace f4m_1424c1c60

// @f4 0x1424c1cc0
namespace f4m_1424c1cc0 {
extern "C" void FUN_14255afc0(void* elem, void* dst);

uint8_t FUN_1424c1cc0(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14255afc0(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424c1cc0

// @f4 0x1424c1d20
namespace f4m_1424c1d20 {
struct Vertex_1424c1d20
{
    float x;                
    float y;                
    float z;                
    uint16_t unk0c;         
    uint16_t unk0e;         
    uint32_t unk10;         
};

struct Geometry_1424c1d20
{
    Vertex_1424c1d20* vertices;  
    uint64_t unk08;              
    uint32_t count;              
};

struct Writer_1424c1d20
{
    virtual void unk00() = 0;
    virtual void unk08(float value) = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t value) = 0;
    virtual void unk28() = 0;
    virtual void unk30(uint32_t value) = 0;
};

bool FUN_1424c1d20(Writer_1424c1d20* writer, Geometry_1424c1d20* geometry)
{
    uint32_t count = geometry->count;
    writer->unk20(count);

    for (uint32_t i = 0; i < count; i++)
    {
        Vertex_1424c1d20* vertex = &geometry->vertices[i];
        writer->unk08(vertex->x);
        writer->unk08(vertex->y);
        writer->unk08(vertex->z);
        writer->unk30(vertex->unk0c);
        writer->unk20(vertex->unk10);
    }

    return true;
}
}   // namespace f4m_1424c1d20

// @f4 0x1424c1dd0
namespace f4m_1424c1dd0 {
struct Object
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020(uint32_t count) = 0;
};

struct ItemList
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_1424f9e90(void** entry, Object* object);

bool FUN_1424c1dd0(Object* object, ItemList* list)
{
    uint32_t count = list->count;
    object->unknown020(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_1424f9e90(&list->entries[i], object);
    return true;
}
}   // namespace f4m_1424c1dd0

// @f4 0x1424c1e30
namespace f4m_1424c1e30 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// src: reasoned names (slot 4 writes 32 bits, slot 6 writes 16 bits)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void FUN_vslot01();
    virtual void FUN_vslot02();
    virtual void FUN_vslot03();
    virtual void WriteUInt32(unsigned int auiValue);
    virtual void FUN_vslot05();
    virtual void WriteUInt16(unsigned short ausValue);
};

namespace BSPathingStream
{
    template <class T>
    struct Trait
    {
        static bool Write(BSPathingStreamWrite& arStream, const T& arVal);
    };

    typedef BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable> ShortMap;

    // src: PC_PDB_2019 0x1424c1e30
    template <>
    bool Trait<ShortMap>::Write(BSPathingStreamWrite& arStream, const ShortMap& arVal)
    {
        arStream.WriteUInt32(arVal.QSize());
        for (ShortMap::const_iterator it = arVal.begin(); it != arVal.end(); ++it)
        {
            unsigned short usKey = 0;
            unsigned short usValue = 0;
            if (it.operator->())
            {
                usKey = it->kKey;
                usValue = it->kValue;
            }
            arStream.WriteUInt16(usKey);
            arStream.WriteUInt16(usValue);
        }
        return true;
    }
}
}   // namespace f4m_1424c1e30

// @f4 0x1424c1f10
namespace f4m_1424c1f10 {
// src: reasoned name

void FUN_1424f9e90(void*, void*);

bool FUN_1424c1f10(char* rcx, char* rdx)
{
    FUN_1424f9e90(rdx, rcx);
    return 1;
}
}   // namespace f4m_1424c1f10

// @f4 0x1424c1f50
namespace f4m_1424c1f50 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}
};
extern const NiPoint3 DAT_145c08da0;
extern const NiPoint3 DAT_1438487e0;

class BSPathingLocation {
public:
  BSPathingLocation() throw();
  NiPoint3 Location;
  const void *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
  void ClearClientData() throw() { uiClientData &= ~3; }
};

class BSPathingStart {
public:
  BSPathingStart() throw() : Tangent(FLT_MAX) { Location.ClearClientData(); }
  BSPathingLocation Location;
  float Tangent;
};

class BSPathingGoal {
public:
  BSPathingGoal() throw()
      : TargetPoint(DAT_145c08da0), fTargetAngleTolerance(FLT_MAX), fZDelta(FLT_MAX),
        fGoalRadius(FLT_MAX), fNormalizedSpeedAtGoal(0) {
    Location.uiClientData = 0;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
};

class AvoidNodeArray;
class BSPathingLockData;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pObject(0) {}
  T *pObject;
};

class BSPathingRestrictions {
public:
  BSPathingRestrictions() throw() : AreaCenter(DAT_1438487e0), fAreaRadius(FLT_MAX) {}
  BSTSmartPointer<AvoidNodeArray> spAvoidNodeArray;
  NiPoint3 AreaCenter;
  float fAreaRadius;
};

class BSPathingSearchParameters {
public:
  BSPathingSearchParameters() throw();
  float fPreferredCostFactor;
  float fTangentSmoothingFactor;
  unsigned short uiRetryCount;
  unsigned short uiFlags;
  void AddFlags(unsigned short ausFlags) throw() { uiFlags |= ausFlags; }
};

class BSPathingActorAttributes {
public:
  BSPathingActorAttributes() throw()
      : fRadius(FLT_MAX), fHeight(FLT_MAX), fFloatHeight(0), uiData(4),
        ucTraversalFlags(3) {}
  void SetFlag(unsigned auiFlag, bool abSet) throw() {
    if (abSet)
      uiData |= auiFlag;
    else
      uiData &= ~auiFlag;
  }
  void SetRadius(float afRadius) throw() { fRadius = afRadius; }
  void SetHeight(float afHeight) throw() { fHeight = afHeight; }
  void AddTraversalFlags(unsigned char aucFlags) throw() { ucTraversalFlags |= aucFlags; }
  float fRadius;
  float fHeight;
  float fFloatHeight;
  BSTSmartPointer<BSPathingLockData> spLockData;
  unsigned uiData;
  unsigned char ucTraversalFlags;
};

class MovementActorAvoidanceParameters {
public:
  MovementActorAvoidanceParameters() throw();
  void *pAvoidanceData[4];
};

class MeanderSettingsData {
public:
  MeanderSettingsData() throw() : eMeanderType(0) {}
  unsigned eMeanderType;
  float fMeanderValues[5];
};

extern void FUN_141b10fd0(BSTArrayHeapAllocator *self) throw();
extern void FUN_141b10d00(BSTArrayBase *self) throw();
template <class T> class BSTArray {
public:
  BSTArray() throw() {
    FUN_141b10fd0(&block);
    FUN_141b10d00(&count);
  }
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
};

class IMovementParameters;

class BSIntrusiveRefCounted {
public:
  BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
  long uiRefCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  BSPathingRequest();
  virtual ~BSPathingRequest();
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSPathingRestrictions Restrictions;
  BSPathingSearchParameters SearchParameters;
  BSPathingActorAttributes ActorAttributes;
  MovementActorAvoidanceParameters ActorAvoidanceParameters;
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  MeanderSettingsData MeanderSettings;
  BSTArray<BSPathingStart> OptionalStartArray;
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
};

// src: PC_PDB_2019 0x1424c1f50
BSPathingRequest::BSPathingRequest()
    : bShouldMotionCorrectStartIdle(true), bRequiresPathStartIdle(false), bDisablePathEndIdle(false) {
  Goal.fGoalRadius = 35.0f;
  Goal.fZDelta = 180.0f;
  ActorAttributes.SetFlag(2, false);
  ActorAttributes.SetFlag(1, true);
  ActorAttributes.SetRadius(35.0f);
  ActorAttributes.SetHeight(128.0f);
  ActorAttributes.AddTraversalFlags(3);
  SearchParameters.AddFlags(9);
  ActorAttributes.SetFlag(0x400, true);
}
}   // namespace f4m_1424c1f50
