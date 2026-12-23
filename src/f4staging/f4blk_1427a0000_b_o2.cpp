// src/f4staging/f4blk_1427a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x1427ab020
namespace f4m_1427ab020 {
extern "C" void* FUN_141b13f70(void* self, uint64_t size, uint32_t align);

struct Cls_1427ab020 {
    uint8_t unk00[4];
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

extern "C" void FUN_1427ab020(Cls_1427ab020* self, uint32_t count)
{
    if (count == 0) {
        return;
    }
    if (self->unk20 != nullptr) {
        return;
    }
    if (self->unk04 != 0) {
        return;
    }
    uint32_t ebx = 1;
    uint32_t edx = ebx + 0x1e;
    if (count > ebx) {
        do {
            uint32_t eax = edx;
            --edx;
            if (eax == 0) {
                break;
            }
            ebx += ebx;
        } while (ebx < count);
    }
    void* rax = FUN_141b13f70(self->unk18, static_cast<uint64_t>(ebx) * 0x50ULL, 0x10);
    self->unk20 = rax;
    if (rax != nullptr) {
        self->unk04 = ebx;
        self->unk08 = ebx;
        self->unk0c = ebx;
        if (ebx != 0) {
            uint8_t* p = static_cast<uint8_t*>(rax) + 0x48;
            uint32_t n = ebx;
            do {
                *reinterpret_cast<void**>(p) = nullptr;
                p += 0x50;
                --n;
            } while (n != 0);
        }
    }
}
}   // namespace f4m_1427ab020

// @f4 0x1427ab0c0
namespace f4m_1427ab0c0 {
// FUN_1427ab0c0: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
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

    void FUN_1427ab0c0(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::FUN_1427ab0c0(uint32_t count)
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
}   // namespace f4m_1427ab0c0

// @f4 0x1427ab160
namespace f4m_1427ab160 {
// Element held by the managed array: 0x20 bytes, with a link pointer at 0x18.
// src: reasoned name from the 0x20 stride and the pointer cleared at +0x18.
struct ManagedElement {
    uint64_t slot0;
    uint64_t slot8;
    uint64_t slot10;
    void*    link;          // +0x18
};

// The owning container.  src: reasoned name from the fields read/written here.
struct ManagedArray {
    uint32_t field0;
    uint32_t capacity;      // +4
    uint32_t size;          // +8
    uint32_t reserved;      // +0xc
    uint64_t field10;
    void*    allocator;     // +0x18
    void*    data;          // +0x20
};

extern "C" void* FUN_141b13f70(void* allocator, size_t bytes, uint32_t alignment);

// src: modding community (BSTArray-family growth): allocate backing storage for a
// 32-byte-element array, sized to the next power of two, and clear each link.
void ReserveArrayStorage(ManagedArray* self, uint32_t count)
{
    if (count == 0)
        return;
    if (self->data != nullptr)
        return;
    if (self->capacity != 0)
        return;

    uint32_t cap = 1;
    uint32_t guard = cap + 30;
    if (count > cap) {
        do {
            uint32_t prev = guard;
            --guard;
            if (prev == 0)
                break;
            cap += cap;
        } while (cap < count);
    }

    void* block = FUN_141b13f70(self->allocator, cap * sizeof(ManagedElement), 16);
    self->data = block;
    if (block == nullptr)
        return;

    self->capacity = cap;
    self->size = cap;
    self->reserved = cap;

    ManagedElement* elem = static_cast<ManagedElement*>(block);
    for (uint32_t i = cap; i != 0; --i) {
        elem->link = nullptr;
        ++elem;
    }
}
}   // namespace f4m_1427ab160

// @f4 0x1427ab2b0
namespace f4m_1427ab2b0 {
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
    void FUN_1427ab2b0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1427ab2b0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1427ab2b0

// @f4 0x1427ab340
namespace f4m_1427ab340 {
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

extern ScatterEntry* FUN_1427a9ce0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1427ab340(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1427a9ce0(table, entries);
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
}   // namespace f4m_1427ab340

// @f4 0x1427ab490
namespace f4m_1427ab490 {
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

extern ScatterEntry* FUN_1427a9d40(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1427ab490(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1427a9d40(table, entries);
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
}   // namespace f4m_1427ab490

// @f4 0x1427ab5e0
namespace f4m_1427ab5e0 {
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

extern ScatterEntry* FUN_1427a9da0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1427ab5e0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1427a9da0(table, entries);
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
}   // namespace f4m_1427ab5e0

// @f4 0x1427ab730
namespace f4m_1427ab730 {
extern "C" uint32_t __fastcall FUN_141b10830(uint32_t* hashOut, uint64_t key, uint32_t seed);

struct _1427ab730_Entry {
    uint64_t key;
    uint8_t data[0x40];
    _1427ab730_Entry* next;
};


class _1427ab730_Table {
public:
    uint32_t unk0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t freeCursor;
    _1427ab730_Entry* sentinel;

    // src: reasoned name
    bool InsertEntry(_1427ab730_Entry* entries, uint32_t hash, const _1427ab730_Entry* src);
};


// Inserts a 48-byte scatter-table entry with Robin-Hood-style chain relocation.
bool _1427ab730_Table::InsertEntry(_1427ab730_Entry* entries, uint32_t hash, const _1427ab730_Entry* src) {
    if (entries) {
        uint32_t mask = cap - 1;
        _1427ab730_Entry* slot = entries + (hash & mask);
        if (!slot->next) {
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
            --freeCount;
            return true;
        }
        _1427ab730_Entry* freeSlot = 0;
        if (freeCount) {
            do {
                freeCursor = (freeCursor - 1) & mask;
                _1427ab730_Entry* cand = entries + freeCursor;
                if (!cand->next) {
                    freeSlot = cand;
                }
            } while (!freeSlot);
            --freeCount;
        }
        uint32_t bh;
        FUN_141b10830(&bh, slot->key, 0);
        _1427ab730_Entry* head = entries + (bh & (cap - 1));
        if (slot == head) {
            memcpy_s(freeSlot, sizeof(*slot), src, sizeof(*slot));
            freeSlot->next = slot->next;
            slot->next = freeSlot;
        } else {
            _1427ab730_Entry* prev = head;
            while (prev->next != slot) {
                prev = prev->next;
            }
            memcpy_s(freeSlot, sizeof(*slot), slot, sizeof(*slot));
            prev->next = freeSlot;
            memcpy_s(slot, sizeof(*slot), src, sizeof(*slot));
            slot->next = sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1427ab730

// @f4 0x1427ab8d0
namespace f4m_1427ab8d0 {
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

extern ScatterEntry* FUN_1427a9e60(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1427ab8d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1427a9e60(table, entries);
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
}   // namespace f4m_1427ab8d0

// @f4 0x1427aba20
namespace f4m_1427aba20 {
struct HashMap_1427aba20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427a33b0(HashMap_1427aba20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1427aa870(HashMap_1427aba20* map);

void FUN_1427aba20(HashMap_1427aba20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a33b0(map, map->entries, keyHash, key, value, &result))
        FUN_1427aa870(map);
}
}   // namespace f4m_1427aba20

// @f4 0x1427abab0
namespace f4m_1427abab0 {
struct HashMap_1427abab0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427a3520(HashMap_1427abab0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1427aa940(HashMap_1427abab0* map);

void FUN_1427abab0(HashMap_1427abab0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a3520(map, map->entries, keyHash, key, value, &result))
        FUN_1427aa940(map);
}
}   // namespace f4m_1427abab0

// @f4 0x1427abb40
namespace f4m_1427abb40 {
struct HashMap_1427abb40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427a36d0(HashMap_1427abb40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1427aaa10(HashMap_1427abb40* map);

void FUN_1427abb40(HashMap_1427abb40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a36d0(map, map->entries, keyHash, key, value, &result))
        FUN_1427aaa10(map);
}
}   // namespace f4m_1427abb40

// @f4 0x1427abbd0
namespace f4m_1427abbd0 {
struct HashMap_1427abbd0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427a3880(HashMap_1427abbd0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1427aab20(HashMap_1427abbd0* map);

void FUN_1427abbd0(HashMap_1427abbd0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a3880(map, map->entries, keyHash, key, value, &result))
        FUN_1427aab20(map);
}
}   // namespace f4m_1427abbd0

// @f4 0x1427abc60
namespace f4m_1427abc60 {
struct HashMap_1427abc60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1427a39f0(HashMap_1427abc60* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1427aabf0(HashMap_1427abc60* map);

void FUN_1427abc60(HashMap_1427abc60* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427a39f0(map, map->entries, keyHash, key, value, &result))
        FUN_1427aabf0(map);
}
}   // namespace f4m_1427abc60

// @f4 0x1427abea0
namespace f4m_1427abea0 {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, uint64_t destinationSize, const void* source, uint64_t count);

void FUN_1427abea0(uint64_t* elements, uint32_t index, uint32_t count)
{
    uint32_t remaining = count - index;
    if (remaining == 0)
        return;
    uint64_t size = (uint64_t)remaining * 8;
    memmove_s(elements + index, size, elements + index + 1, size);
    memmove_s(elements + index + 7, size, elements + index + 8, size);
}
}   // namespace f4m_1427abea0

// @f4 0x1427abf10
namespace f4m_1427abf10 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_1430834f8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_193429bc9a476f2b0613b82566cacb70>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_193429bc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_1430834f8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427abf10

// @f4 0x1427abf90
namespace f4m_1427abf90 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143083578;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_42508bb0ea655875a10b84da51e7510d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_42508bb0_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_143083578;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1427abf90
