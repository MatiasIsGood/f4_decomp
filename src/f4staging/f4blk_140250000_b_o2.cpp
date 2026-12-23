// src/f4staging/f4blk_140250000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14025b010
namespace f4m_14025b010 {
struct Object
{
    uint8_t unknown000[0x10];
    void* link;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, Object* object, void* context);

Object* FUN_14025b010(Object* object, unsigned int flags)
{
    object->link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, NULL);
    }
    return object;
}
}   // namespace f4m_14025b010

// @f4 0x14025b060
namespace f4m_14025b060 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<hknpBodyId, uint>: one slot of the hash table.
struct HknpBodyIdUintEntry {
    uint32_t key;
    uint32_t value;
    HknpBodyIdUintEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    HknpBodyIdUintEntry* FUN_14025b060(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
HknpBodyIdUintEntry* HknpBodyIdUintEntry::FUN_14025b060(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14025b060

// @f4 0x14025b0b0
namespace f4m_14025b0b0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_14025b0b0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_14025b0b0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 28);
}
}   // namespace f4m_14025b0b0

// @f4 0x14025b0f0
namespace f4m_14025b0f0 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_CollisionObjectInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 28  /* sizeof(NVFlex::CollisionObjectInfo) */);
}
}   // namespace f4m_14025b0f0

// @f4 0x14025b130
namespace f4m_14025b130 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_14025b130(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace f4m_14025b130

// @f4 0x14025b180
namespace f4m_14025b180 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 24-byte element stride.
void* Allocate24ByteEntries(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 24, 0, false);
}
}   // namespace f4m_14025b180

// @f4 0x14025b1d0
namespace f4m_14025b1d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_14025b1d0(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_14025b1d0

// @f4 0x14025b2a0
namespace f4m_14025b2a0 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14025b2a0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b2a0

// @f4 0x14025b2d0
namespace f4m_14025b2d0 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14025b2d0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b2d0

// @f4 0x14025b300
namespace f4m_14025b300 {
struct NVFlex_CollisionObjectInfo;  // NVFlex::CollisionObjectInfo

// BSTArray<NVFlex::CollisionObjectInfo, BSTArrayHeapAllocator>
struct NVFlex_CollisionObjectInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_CollisionObjectInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14025b300

// @f4 0x14025b330
namespace f4m_14025b330 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14025b330(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b330

// @f4 0x14025b360
namespace f4m_14025b360 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14025b360(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b360

// @f4 0x14025b390
namespace f4m_14025b390 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14025b390(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b390

// @f4 0x14025b3c0
namespace f4m_14025b3c0 {
void FUN_14026ae90(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void FUN_14025b3c0(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            FUN_14026ae90(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace f4m_14025b3c0

// @f4 0x14025b4f0
namespace f4m_14025b4f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025b4f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025b4f0

// @f4 0x14025b530
namespace f4m_14025b530 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025b530(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025b530

// @f4 0x14025b570
namespace f4m_14025b570 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14025b570(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14025b570

// @f4 0x14025b730
namespace f4m_14025b730 {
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

    TableEntry* FUN_14025b730(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14025b730(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_14025b730

// @f4 0x14025b7e0
namespace f4m_14025b7e0 {
struct FUN_14025b7e0_Entry {
    uint64_t key;
    uint64_t first;
    uint64_t second;
    FUN_14025b7e0_Entry* next;
};

struct FUN_14025b7e0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_14025b7e0_Entry* sentinel;
    uint64_t reserved2;
    FUN_14025b7e0_Entry* entries;
};

struct FUN_14025b7e0_Value {
    uint64_t first;
    uint64_t second;
};

struct FUN_14025b7e0_Hash {
    uint32_t value;
};

void FUN_141b10830(FUN_14025b7e0_Hash* result, uint64_t key, int seed);

// Hashes the key, finds its entry in the table and copies the stored pair to the output; false when absent.
bool FUN_14025b7e0(FUN_14025b7e0_Table* table, const uint64_t* key, FUN_14025b7e0_Value* value)
{
    FUN_14025b7e0_Hash hash;
    FUN_141b10830(&hash, *key, 0);
    FUN_14025b7e0_Entry* result = 0;
    if (table->entries) {
        FUN_14025b7e0_Entry* entry = &table->entries[(table->capacity - 1) & hash.value];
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
    bool found = result != 0;
    if (found) {
        value->first = result->first;
        value->second = result->second;
    }
    return found;
}
}   // namespace f4m_14025b7e0

// @f4 0x14025b880
namespace f4m_14025b880 {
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

bool FUN_14025b880(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_14025b880

// @f4 0x14025b920
namespace f4m_14025b920 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_14025b920(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_14025b920

// @f4 0x14025b9b0
namespace f4m_14025b9b0 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_14025b9b0(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_14025b9b0

// @f4 0x14025ba00
namespace f4m_14025ba00 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* FUN_14025ba00(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    if (table->freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        --table->freeCount;
    }
    return freeEntry;
}
}   // namespace f4m_14025ba00

// @f4 0x14025ba60
namespace f4m_14025ba60 {
struct HashEntry_14025ba60
{
    uint64_t value;     // 00
    HashEntry_14025ba60* next;    // 08
};

struct HashTable_14025ba60
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14025ba60* FUN_14025ba60(HashTable_14025ba60* table, HashEntry_14025ba60* entries)
{
    HashEntry_14025ba60* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14025ba60* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14025ba60

// @f4 0x14025bab0
namespace f4m_14025bab0 {
// FUN_14025bab0: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14025bab0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14025bab0(const Entry_14025bab0* a_it, const Entry_14025bab0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14025bab0* FUN_14025bab0(Entry_14025bab0* a_begin, Entry_14025bab0* a_end)
{
    while (IsEmpty_14025bab0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14025bab0

// @f4 0x14025bad0
namespace f4m_14025bad0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14025bad0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14025bad0

// @f4 0x14025baf0
namespace f4m_14025baf0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14025baf0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14025baf0

// @f4 0x14025bb10
namespace f4m_14025bb10 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_14025bb10(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_14025bb10

// @f4 0x14025bc80
namespace f4m_14025bc80 {
// Does nothing (an empty override or callback).
void FUN_14025bc80()
{
}
}   // namespace f4m_14025bc80

// @f4 0x14025bc90
namespace f4m_14025bc90 {
// Does nothing (an empty override or callback).
void FUN_14025bc90()
{
}
}   // namespace f4m_14025bc90

// @f4 0x14025bca0
namespace f4m_14025bca0 {
void FUN_14025bca0()
{
}
}   // namespace f4m_14025bca0

// @f4 0x14025bcb0
namespace f4m_14025bcb0 {
struct Obj {
    char m_pad[0x100];
    int m_value;
};

int FUN_14025bcb0(Obj* self) { return self->m_value; }
}   // namespace f4m_14025bcb0

// @f4 0x14025bcc0
namespace f4m_14025bcc0 {
int32_t FUN_14025bcc0(const char *self)
{
    return *reinterpret_cast<const int32_t *>(self + 8);
}
}   // namespace f4m_14025bcc0

// @f4 0x14025bcd0
namespace f4m_14025bcd0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14025bcd0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_14025bcd0(Owner_14025bcd0* p) { return p->value; }
}   // namespace f4m_14025bcd0

// @f4 0x14025bce0
namespace f4m_14025bce0 {
// Returns the object itself.
void* FUN_14025bce0(void* self) { return self; }
}   // namespace f4m_14025bce0

// @f4 0x14025bcf0
namespace f4m_14025bcf0 {
// Returns the object itself.
void* FUN_14025bcf0(void* self) { return self; }
}   // namespace f4m_14025bcf0

// @f4 0x14025bd00
namespace f4m_14025bd00 {
// Returns the object itself.
void* FUN_14025bd00(void* self) { return self; }
}   // namespace f4m_14025bd00

// @f4 0x14025bd10
namespace f4m_14025bd10 {
// Returns the object itself.
void* FUN_14025bd10(void* self) { return self; }
}   // namespace f4m_14025bd10

// @f4 0x14025bd20
namespace f4m_14025bd20 {
// Returns the object itself.
void* FUN_14025bd20(void* self) { return self; }
}   // namespace f4m_14025bd20

// @f4 0x14025bd30
namespace f4m_14025bd30 {
// Returns the object itself.
void* FUN_14025bd30(void* self) { return self; }
}   // namespace f4m_14025bd30

// @f4 0x14025bd40
namespace f4m_14025bd40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14025bd40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd40

// @f4 0x14025bd50
namespace f4m_14025bd50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14025bd50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd50

// @f4 0x14025bd60
namespace f4m_14025bd60 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_14025bd60(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14025bd60

// @f4 0x14025bd70
namespace f4m_14025bd70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14025bd70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd70

// @f4 0x14025bd80
namespace f4m_14025bd80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14025bd80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14025bd80

// @f4 0x14025bd90
namespace f4m_14025bd90 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_14025bd90(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14025bd90

// @f4 0x14025bda0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14025bda0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14025c300(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14025bda0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_14025c300(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14025bda0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025beb0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14025beb0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14025c4a0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14025beb0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_14025c4a0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14025beb0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14025bfc0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14025bfc0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_14025c5f0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_14025bfc0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_14025c5f0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14025bfc0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
