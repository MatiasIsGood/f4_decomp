// src/f4staging/f4blk_140740000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x140748040
namespace f4m_140748040 {
void FUN_140748040(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}
}   // namespace f4m_140748040

// @f4 0x1407480a0
namespace f4m_1407480a0 {
void FUN_1407480a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 24);
    array->elements.size -= count;
}
}   // namespace f4m_1407480a0

// @f4 0x140748100
namespace f4m_140748100 {
// FUN_140748100: removes a run of 16-byte records from an array without keeping the order: each record in the run
// is destroyed (its counted pointer at +0 releases its object, the last release deletes it), the gap is filled from
// the end of the array (as many records as the run has, or the tail after it when that is shorter), and the size
// drops by the run's length. The array uses include/BSTArray.h; the record and the counted object are private
// stand-ins in own words.

struct CountedObject
{
    virtual ~CountedObject();

    long refCount;
};

// A pointer that holds one count of its object.
struct CountedPointer
{
    ~CountedPointer()
    {
        CountedObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
            delete released;
    }

    CountedObject* object;
};

struct CountedRecord
{
    CountedPointer pointer;
    uint8_t unknown008[0x8];
};

struct CountedRecordArray
{
    void FUN_140748100(uint32_t index, uint32_t count);

    CountedRecord* data() { return static_cast<CountedRecord*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void CountedRecordArray::FUN_140748100(uint32_t index, uint32_t count)
{
    uint32_t tail = base.size - index - count;
    uint32_t moveCount = tail < count ? tail : count;
    CountedRecord* records = data() + index;
    for (uint32_t i = 0; i < count; ++i)
        records[i].~CountedRecord();
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(CountedRecord));
    base.size -= count;
}
}   // namespace f4m_140748100

// @f4 0x1407481c0
namespace f4m_1407481c0 {
// FUN_1407481c0: hands out the next 8-byte slot from a chain of 32-slot blocks. When the current
// block is full (or there is none), takes a block from the free list or allocates a new one,
// appends it to the chain and continues from its start. Returns the slot.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotChain
{
    void** FUN_1407481c0();
    SlotBlock* FUN_141b138a0(uint64_t a_size);

    void* unk00;
    void* unk08;
    SlotBlock** tailLink;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** cursor;
    SlotBlock* first;
    uint32_t count;
};

void** SlotChain::FUN_1407481c0()
{
    if (!current || cursor == reinterpret_cast<void**>(&current->next)) {
        SlotBlock* block = freeBlocks;
        if (block) {
            freeBlocks = block->next;
        } else {
            block = FUN_141b138a0(sizeof(SlotBlock));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!first) {
            first = block;
        }
    }
    void** slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1407481c0

// @f4 0x140748250
namespace f4m_140748250 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140748250(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140748250(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 2);
}
}   // namespace f4m_140748250

// @f4 0x140748290
namespace f4m_140748290 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140748290(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140748290(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140748290

// @f4 0x1407482d0
namespace f4m_1407482d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1407482d0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1407482d0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_1407482d0

// @f4 0x140748310
namespace f4m_140748310 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSNavmeshTriangleArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 24  /* sizeof(BSNavmeshTriangle) */);
}
}   // namespace f4m_140748310

// @f4 0x140748350
namespace f4m_140748350 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140748350(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140748350(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140748350

// @f4 0x140748390
namespace f4m_140748390 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140748390(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140748390(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140748390

// @f4 0x1407483d0
namespace f4m_1407483d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1407483d0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1407483d0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 20);
}
}   // namespace f4m_1407483d0

// @f4 0x140748410
namespace f4m_140748410 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140748410(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140748410(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 12);
}
}   // namespace f4m_140748410

// @f4 0x140748450
namespace f4m_140748450 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140748450(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140748450(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140748450

// @f4 0x140748490
namespace f4m_140748490 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140748490(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140748490(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140748490

// @f4 0x140748500
namespace f4m_140748500 {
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
bool FUN_140748500(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140748500

// @f4 0x1407486a0
namespace f4m_1407486a0 {
struct ScatterEntry_1407486a0 {
    uint16_t key;
    uint8_t valueBytes[0xe];
    ScatterEntry_1407486a0* next;
};

struct ScatterTable_1407486a0;
extern ScatterEntry_1407486a0* FUN_140747570(ScatterTable_1407486a0* table, ScatterEntry_1407486a0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1407486a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407486a0* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_1407486a0* entries, uint32_t hash, const ScatterEntry_1407486a0* entry);
};

bool ScatterTable_1407486a0::InsertEntry(ScatterEntry_1407486a0* entries, uint32_t hash, const ScatterEntry_1407486a0* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407486a0* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_1407486a0), entry, sizeof(ScatterEntry_1407486a0));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_1407486a0* freeSlot = FUN_140747570(this, entries);
            uint32_t existingHash;
            FUN_141b107a0(&existingHash, bucket->key, 0);
            ScatterEntry_1407486a0* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_1407486a0), entry, sizeof(ScatterEntry_1407486a0));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_1407486a0), bucket, sizeof(ScatterEntry_1407486a0));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_1407486a0), entry, sizeof(ScatterEntry_1407486a0));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1407486a0

// @f4 0x1407487f0
namespace f4m_1407487f0 {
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

extern ScatterEntry* FUN_1407475d0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1407487f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1407475d0(table, entries);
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
}   // namespace f4m_1407487f0

// @f4 0x140748940
namespace f4m_140748940 {
// FUN_140748940: inserts a key and its value into a scatter table keyed by 16-bit values, growing the table until the
// insertion succeeds.


void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

inline uint32_t HashKey(const uint16_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 16-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool FUN_1407447f0(Entry* table, uint32_t hash, const uint16_t& key, const TableValue& value, bool& flag);
    void FUN_140747b60();  // grows the table
    void FUN_140748940(const uint16_t& key, const TableValue& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_140748940(const uint16_t& key, const TableValue& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_1407447f0(entries, hash, key, value, flag))
        FUN_140747b60();
}
}   // namespace f4m_140748940

// @f4 0x1407489d0
namespace f4m_1407489d0 {
void FUN_141b107a0(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_140748940_1407489d0
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool FUN_140744980(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void FUN_140747c70();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        FUN_141b107a0(&crc, a_key, 0);
        return crc;
    }

    void FUN_1407489d0(const unsigned short* a_key, void* a_value);
};

void HashTable_140748940_1407489d0::FUN_1407489d0(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!FUN_140744980(entries, hash, a_key, a_value, &existed)) {
        FUN_140747c70();
    }
}
}   // namespace f4m_1407489d0

// @f4 0x140748a60
namespace f4m_140748a60 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140748a60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140744b50(HashMap_140748a60* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140747d80(HashMap_140748a60* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140748a60(HashMap_140748a60* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140744b50(map, map->entries, hash, key, value, &existed))
    {
        FUN_140747d80(map);
    }
}
}   // namespace f4m_140748a60

// @f4 0x140748b20
namespace f4m_140748b20 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// The engine's dynamic array of 16-bit items, built on the shared allocator and base types.
class WordArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }

    bool FUN_140748b20(uint32_t newSize);
};

// Sets the number of items, growing the block when needed; returns false when it cannot grow.
bool WordArray::FUN_140748b20(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        clear();
    }
    else if (newSize == size)
    {
        result = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            result = FUN_141b10ff0(this, newSize, sizeof(uint16_t));
        else
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(uint16_t));
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace f4m_140748b20

// @f4 0x140748bb0
namespace f4m_140748bb0 {
extern "C" {
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_140746e70(void*, uint32_t, uint32_t);
void __fastcall FUN_1407471b0(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};
struct ArrElem {
    RefObj* ptr;
    uint8_t rest[0x8];
    __forceinline ~ArrElem() {
        RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140748bb0
    bool FUN_140748bb0(uint32_t newSize);
};

bool DynArray::FUN_140748bb0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_140746e70(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_1407471b0(this, newSize, size - newSize);
    } else {
        FUN_140746e70(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140748bb0

// @f4 0x140748cb0
namespace f4m_140748cb0 {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_140746eb0(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSNavmeshEdgeExtraInfoArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 12  /* sizeof(BSNavmeshEdgeExtraInfo) */);
        }
        if (result) {
            FUN_140746eb0(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_140746eb0(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748cb0

// @f4 0x140748d50
namespace f4m_140748d50 {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshTriangleArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(BSNavmeshTriangle) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(BSNavmeshTriangle) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748d50

// @f4 0x140748de0
namespace f4m_140748de0 {
extern "C" {
bool __fastcall FUN_141b10ff0(void*, uint32_t, uint32_t);
bool __fastcall FUN_141b11070(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall FUN_140746f10(void*, uint32_t, uint32_t);
void __fastcall FUN_140747220(void*, uint32_t, uint32_t);
}

struct RefObj {
    virtual ~RefObj() = 0;
    volatile long refCount;
};
struct ArrElem {
    RefObj* ptr;
    uint8_t rest[0x8];
    __forceinline ~ArrElem() {
        RefObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x140748de0
    bool FUN_140748de0(uint32_t newSize);
};

bool DynArray::FUN_140748de0(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = FUN_141b10ff0(this, newSize, sizeof(ArrElem));
        } else {
            ok = FUN_141b11070(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            FUN_140746f10(this, size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_140747220(this, newSize, size - newSize);
    } else {
        FUN_140746f10(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_140748de0

// @f4 0x140748ee0
namespace f4m_140748ee0 {
struct BSNavmeshVertex;  // BSNavmeshVertex
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshVertexArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 12  /* sizeof(BSNavmeshVertex) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 12  /* sizeof(BSNavmeshVertex) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748ee0

// @f4 0x140748f70
namespace f4m_140748f70 {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshWaypointArray::SetSize(uint32_t newSize)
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
            result = FUN_141b10ff0(this, newSize, 20  /* sizeof(BSNavmeshWaypoint) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 20  /* sizeof(BSNavmeshWaypoint) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140748f70
