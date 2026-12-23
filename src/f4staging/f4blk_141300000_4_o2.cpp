// src/f4staging/f4blk_141300000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141304040
namespace f4m_141304040 {
// An array of 16-byte items.
struct Array_141304040 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_141304040(uint32_t index, uint32_t count);
};

// Removes count items starting at index.
void Array_141304040::FUN_141304040(uint32_t index, uint32_t count)
{
    if (count == size)
    {
        if (data)
        {
            size = 0;
        }
    }
    else
    {
        MoveItems(data, index, index + count, size - index - count, 0x10);
        size -= count;
    }
}
}   // namespace f4m_141304040

// @f4 0x1413040a0
namespace f4m_1413040a0 {
struct HashEntry;

struct ScatterTable
{
    uint32_t capacity;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;

    bool Remove(const uint64_t& key);
};

struct Registry
{
    void* dispatch;
    ScatterTable table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1412f4e70(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

inline bool ScatterTable::Remove(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    bool removedValue;
    return FUN_1412f4e70(this, entries, hash, key, &removedValue);
}

bool FUN_1413040a0(Registry* registry, const uint64_t& key)
{
    return registry->table.Remove(key);
}
}   // namespace f4m_1413040a0

// @f4 0x1413040f0
namespace f4m_1413040f0 {
struct UnkTable_1413040f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413040f0
{
    uint64_t unk00;
    UnkTable_1413040f0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412f4f70(UnkTable_1413040f0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1413040f0(UnkOwner_1413040f0* owner, uint64_t* key)
{
    UnkTable_1413040f0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412f4f70(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413040f0

// @f4 0x141304140
namespace f4m_141304140 {
struct UnkTable_141304140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141304140
{
    uint64_t unk00;
    UnkTable_141304140 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412f5070(UnkTable_141304140* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141304140(UnkOwner_141304140* owner, uint64_t* key)
{
    UnkTable_141304140* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412f5070(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141304140

// @f4 0x141304190
namespace f4m_141304190 {
struct UnkTable_141304190
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141304190
{
    uint64_t unk00;
    UnkTable_141304190 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412f5160(UnkTable_141304190* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141304190(UnkOwner_141304190* owner, uint64_t* key)
{
    UnkTable_141304190* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412f5160(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141304190

// @f4 0x1413041e0
namespace f4m_1413041e0 {
struct UnkTable_1413041e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1413041e0
{
    uint64_t unk00;
    UnkTable_1413041e0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412f5250(UnkTable_1413041e0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1413041e0(UnkOwner_1413041e0* owner, uint64_t* key)
{
    UnkTable_1413041e0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412f5250(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1413041e0

// @f4 0x141304230
namespace f4m_141304230 {
uintptr_t FUN_1412f4d80(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141304230(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1412f4d80(self, a, b, c, scratch);
}
}   // namespace f4m_141304230

// @f4 0x141304250
namespace f4m_141304250 {
uintptr_t FUN_1412f4e70(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141304250(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1412f4e70(self, a, b, c, scratch);
}
}   // namespace f4m_141304250

// @f4 0x141304270
namespace f4m_141304270 {
uintptr_t FUN_1412f4f70(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141304270(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1412f4f70(self, a, b, c, scratch);
}
}   // namespace f4m_141304270

// @f4 0x141304290
namespace f4m_141304290 {
uintptr_t FUN_1412f5070(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141304290(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1412f5070(self, a, b, c, scratch);
}
}   // namespace f4m_141304290

// @f4 0x1413042b0
namespace f4m_1413042b0 {
uintptr_t FUN_1412f5160(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1413042b0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1412f5160(self, a, b, c, scratch);
}
}   // namespace f4m_1413042b0

// @f4 0x1413042d0
namespace f4m_1413042d0 {
uintptr_t FUN_1412f5250(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1413042d0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1412f5250(self, a, b, c, scratch);
}
}   // namespace f4m_1413042d0

// @f4 0x1413042f0
namespace f4m_1413042f0 {
struct TableEntry_1413042f0;

// A hash table keyed by 64-bit values.
struct Table_1413042f0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_1413042f0* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_1413042f0
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_1413042f0 table;           // 0x10
};

// Hashes a 64-bit key.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool FUN_1412f4e70(Table_1413042f0* table, TableEntry_1413042f0* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool FUN_1413042f0(TableOwner_1413042f0* owner, const uint64_t* key)
{
    Table_1413042f0* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_1412f4e70(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1413042f0

// @f4 0x141304340
namespace f4m_141304340 {
struct TableEntry_141304340;

// A hash table keyed by 64-bit values.
struct Table_141304340
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_141304340* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_141304340
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_141304340 table;           // 0x10
};

// Hashes a 64-bit key.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool FUN_1412f4f70(Table_141304340* table, TableEntry_141304340* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool FUN_141304340(TableOwner_141304340* owner, const uint64_t* key)
{
    Table_141304340* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_1412f4f70(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_141304340

// @f4 0x141304390
namespace f4m_141304390 {
struct TableEntry_141304390;

// A hash table keyed by 64-bit values.
struct Table_141304390
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry_141304390* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner_141304390
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table_141304390 table;           // 0x10
};

// Hashes a 64-bit key.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool FUN_1412f4d80(Table_141304390* table, TableEntry_141304390* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool FUN_141304390(TableOwner_141304390* owner, const uint64_t* key)
{
    Table_141304390* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_1412f4d80(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_141304390

// @f4 0x1413043e0
namespace f4m_1413043e0 {
struct BSMagicShaderParticles;

// BreakableFXManager::ActiveFX.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveFX
{
    BSMagicShaderParticles* pBreakableParticles;  // 0x00
    const void* pMaterialType;                    // 0x08
    unsigned __int64 ullExpireTime;               // 0x10
    unsigned __int64 ullStopTime;                 // 0x18
    bool bStopped;                                // 0x20
};

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct FXArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// BSTArrayIterator<BreakableFXManager::ActiveFX>.  src: PDB 1.10.155
struct FXIterator
{
    const ActiveFX* pCurrent;
};

// BSTArray<BreakableFXManager::ActiveFX,BSTArrayHeapAllocator>::RemoveAt.  src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
FXIterator* FUN_1413043e0(FXArray* array, FXIterator* result, volatile ActiveFX* where)
{
    __int64 index = ((const char*)where->pBreakableParticles - (const char*)array->data) / 40;
    uint32_t iSize = array->size;
    if (iSize == 1)
    {
        if (array->data)
            array->size = 0;
    }
    else
    {
        array->MoveItems(array->data, (uint32_t)index, (uint32_t)index + 1u, iSize - (uint32_t)index - 1u, 40u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (const ActiveFX*)((const char*)array->data + 40 * (uint64_t)(uint32_t)index);
    return result;
}
}   // namespace f4m_1413043e0

// @f4 0x1413044a0
namespace f4m_1413044a0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct FACTION_RANK
{
    uint64_t unk00;
    uint64_t unk08;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt_1413044a0(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1413044a0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt_1413044a0(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt_1413044a0(BSTArrayIterator<FACTION_RANK>);
}   // namespace f4m_1413044a0

// @f4 0x141304540
namespace f4m_141304540 {
extern "C" {
    void FUN_141b10830(uint32_t* outHash, uint64_t key, int seed);
    void FUN_1412ffca0(void* dst, const void* src);
    void FUN_1412feeb0(void* slot);
}

struct Entry_141304540 {
    uint64_t key;
    uint64_t val;
    Entry_141304540* next;
};

struct Iter_141304540 {
    Entry_141304540* cur;
    Entry_141304540* end;
};

struct Table_141304540 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141304540* sentinel;
    uint64_t pad18;
    Entry_141304540* entries;

    Iter_141304540 RemoveAtImpl(Iter_141304540 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141304540
Iter_141304540 Table_141304540::RemoveAtImpl(Iter_141304540 pos)
{
    Entry_141304540* cur = pos.cur;
    if (cur) {
        Entry_141304540* next = cur->next;
        if (next) {
            Entry_141304540* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                Entry_141304540* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_1412ffca0(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            FUN_1412feeb0(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_141304540* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141304540 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141304540

// @f4 0x141304630
namespace f4m_141304630 {
extern "C" {
    void FUN_141b10830(uint32_t* outHash, uint64_t key, int seed);
    void FUN_1412ffd00(void* dst, const void* src);
    void FUN_1412fef30(void* slot);
}

struct Entry_141304630 {
    uint64_t key;
    uint64_t val;
    Entry_141304630* next;
};

struct Iter_141304630 {
    Entry_141304630* cur;
    Entry_141304630* end;
};

struct Table_141304630 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_141304630* sentinel;
    uint64_t pad18;
    Entry_141304630* entries;

    Iter_141304630 RemoveAtImpl(Iter_141304630 pos);
};

// Erases an occupied entry from the scatter table and returns the next valid iterator.
// src: PC_PDB_2019 0x141304630
Iter_141304630 Table_141304630::RemoveAtImpl(Iter_141304630 pos)
{
    Entry_141304630* cur = pos.cur;
    if (cur) {
        Entry_141304630* next = cur->next;
        if (next) {
            Entry_141304630* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                Entry_141304630* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_1412ffd00(cur, next);
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            FUN_1412fef30(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_141304630* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_141304630 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_141304630

// @f4 0x141304720
namespace f4m_141304720 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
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

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_1412ff160(HashEntry* entry);
extern void FUN_1412ffea0(Value* destination, Value* source);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* FUN_141304720(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                FUN_1412ffea0(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            FUN_1412ff160(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141304720

// @f4 0x141304820
namespace f4m_141304820 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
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

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_1412ff1d0(HashEntry* entry);
extern void FUN_141300020(Value* destination, Value* source);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* FUN_141304820(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                FUN_141300020(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            FUN_1412ff1d0(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141304820

// @f4 0x141304920
namespace f4m_141304920 {
struct Value
{
    uint64_t data;
};

struct HashEntry
{
    uint64_t key;
    Value value;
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

struct HashIterator
{
    HashEntry* current;
    HashEntry* end;
};

extern void FUN_1412ff240(HashEntry* entry);
extern void FUN_141300120(Value* destination, Value* source);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry an iterator refers to and returns an iterator at the next occupied entry.
HashIterator* FUN_141304920(HashTable* table, HashIterator* result, HashIterator* position)
{
    HashEntry* entry = position->current;
    if (entry) {
        HashEntry* next = entry->next;
        if (next) {
            HashEntry* removed;
            if (next == table->chainEnd) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                HashEntry* bucket = &table->entries[size_t(hash) & (table->capacity - 1)];
                if (bucket != entry) {
                    HashEntry* previous = bucket;
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = table->chainEnd;
                }
                removed = entry;
                ++entry;
            } else {
                entry->key = next->key;
                FUN_141300120(&entry->value, &next->value);
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                removed = next;
            }
            FUN_1412ff240(removed);
            ++table->freeCount;
        }
        while (IsEmpty(entry, position->end))
            ++entry;
    }
    HashEntry* last = position->end;
    result->current = entry;
    result->end = last;
    return result;
}
}   // namespace f4m_141304920

// @f4 0x141304a20
namespace f4m_141304a20 {
struct UnkTable_141304a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141304a20
{
    uint64_t unk00;
    UnkTable_141304a20 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1412f4d80(UnkTable_141304a20* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141304a20(UnkOwner_141304a20* owner, uint64_t* key)
{
    UnkTable_141304a20* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1412f4d80(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141304a20

// @f4 0x141304a70
namespace f4m_141304a70 {
// FUN_141304a70: removes the 0x28-byte record an iterator points at from an array without keeping the order: the
// last record (if any follows) moves into its place, the size drops by one, and the iterator to the same place is
// returned (an empty iterator when the array became empty). The array uses include/BSTArray.h; the record and the
// iterator are private stand-ins in own words.

struct Record
{
    uint8_t unknown000[0x28];
};

// A position in an array of records.
class RecordIterator
{
public:
    RecordIterator(Record* record) : record(record) {}
    RecordIterator(const RecordIterator& other) : record(other.record) {}

    Record* record;
};

struct RecordArray
{
    RecordIterator FUN_141304a70(RecordIterator position);

    Record* data() { return static_cast<Record*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

RecordIterator RecordArray::FUN_141304a70(RecordIterator position)
{
    uint32_t index = static_cast<uint32_t>(position.record - data());
    uint32_t tail = base.size - index - 1;
    uint32_t moveCount = tail < 1 ? tail : 1;
    base.MoveItems(allocator.data, index, base.size - moveCount, moveCount, sizeof(Record));
    if (--base.size == 0)
        return RecordIterator(0);
    return RecordIterator(data() + index);
}
}   // namespace f4m_141304a70

// @f4 0x141304b20
namespace f4m_141304b20 {
void FUN_141304b20(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 40);
    array->elements.size -= count;
}
}   // namespace f4m_141304b20

// @f4 0x141304b80
namespace f4m_141304b80 {
namespace GameScript {
namespace {
class MagicEffectApplyFilter {
    unsigned char storage[16];
};
}
}
typedef GameScript::MagicEffectApplyFilter Filter;

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<Filter, BSTArrayHeapAllocator> FilterArray;
typedef BSTArrayIterator<Filter> FilterIterator;

template<>
// src: PC_PDB_2019 0x141304b80
FilterIterator FilterArray::RemoveFast(FilterIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(Filter));
    --size;
    return FilterIterator(*this, index);
}
}   // namespace f4m_141304b80

// @f4 0x141304c10
namespace f4m_141304c10 {
void FUN_141304c10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace f4m_141304c10

// @f4 0x141304c70
namespace f4m_141304c70 {
struct HashMap_141304c70
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412f4d80(HashMap_141304c70* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141304c70(HashMap_141304c70* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412f4d80(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304c70

// @f4 0x141304cc0
namespace f4m_141304cc0 {
struct HashEntry;

struct ScatterTable
{
    uint32_t capacity;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1412f4e70(ScatterTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t& key, bool* removedValue);

bool FUN_141304cc0(ScatterTable* table, const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    bool removedValue;
    return FUN_1412f4e70(table, table->entries, hash, key, &removedValue);
}
}   // namespace f4m_141304cc0

// @f4 0x141304d10
namespace f4m_141304d10 {
struct HashMap_141304d10
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412f4f70(HashMap_141304d10* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141304d10(HashMap_141304d10* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412f4f70(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304d10

// @f4 0x141304d60
namespace f4m_141304d60 {
struct HashMap_141304d60
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412f5070(HashMap_141304d60* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141304d60(HashMap_141304d60* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412f5070(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304d60

// @f4 0x141304db0
namespace f4m_141304db0 {
struct HashMap_141304db0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412f5160(HashMap_141304db0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141304db0(HashMap_141304db0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412f5160(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304db0

// @f4 0x141304e00
namespace f4m_141304e00 {
struct HashMap_141304e00
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_1412f5250(HashMap_141304e00* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141304e00(HashMap_141304e00* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_1412f5250(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141304e00

// @f4 0x141304ea0
namespace f4m_141304ea0 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void FUN_141304ea0(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_141304ea0

// @f4 0x141304f60
namespace f4m_141304f60 {
struct Slot {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t link;
};

struct SlotTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Slot* slots;
};

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int* state);

// Allocates the slot array of an empty table, sized to a power of two of at least the requested count.
void FUN_141304f60(SlotTable* table, uint32_t count)
{
    if (count == 0)
        return;
    if (table->slots != 0 || table->capacity != 0)
        return;
    uint32_t size = 1;
    uint32_t steps = 31;
    while (size < count) {
        if (steps-- == 0)
            break;
        size += size;
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Slot* slots = static_cast<Slot*>(DAT_1438cc980.Allocate(size * sizeof(Slot), 0, false));
    table->slots = slots;
    if (!slots)
        return;
    table->capacity = size;
    table->field_08 = size;
    table->field_0c = size;
    for (; size != 0; --size) {
        slots->link = 0;
        ++slots;
    }
}
}   // namespace f4m_141304f60
