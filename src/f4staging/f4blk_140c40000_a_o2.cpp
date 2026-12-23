// src/f4staging/f4blk_140c40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c4a080
namespace f4m_140c4a080 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c4af10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c49d10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c4a080(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c49d10(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c4af10(table);
    }
}
}   // namespace f4m_140c4a080

// @f4 0x140c4a110
namespace f4m_140c4a110 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140c4b020(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140c49e80(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140c4a110(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140c49e80(table, table->entries, keyHash, key, value, extra)) {
        FUN_140c4b020(table);
    }
}
}   // namespace f4m_140c4a110

// @f4 0x140c4a3b0
namespace f4m_140c4a3b0 {
void FUN_141b42770(void*, void*, void*);

void* FUN_140c4a3b0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b42770(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c4a3b0

// @f4 0x140c4a3e0
namespace f4m_140c4a3e0 {
void FUN_141b42770(void*, void*, void*);

void* FUN_140c4a3e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b42770(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140c4a3e0

// @f4 0x140c4a430
namespace f4m_140c4a430 {
void FUN_141b42770(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c4a430(char* arg0, char* arg1, void* arg2, char* arg3)
{
    FUN_141b42770(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_140c4a430

// @f4 0x140c4a470
namespace f4m_140c4a470 {
void FUN_141b42770(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c4a470(char* arg0, char* arg1, void* arg2, char* arg3)
{
    FUN_141b42770(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_140c4a470

// @f4 0x140c4a580
namespace f4m_140c4a580 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyWorkshopData;

void FUN_140c08d60(PipboyWorkshopData* object);  // PipboyWorkshopData's destructor

// src: RTTI (slot 0 of PipboyWorkshopData's vtable, .?AVPipboyWorkshopData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyWorkshopData* object, unsigned int flags)
{
    FUN_140c08d60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c4a580

// @f4 0x140c4a5e0
namespace f4m_140c4a5e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c4a5e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c4a5e0

// @f4 0x140c4a630
namespace f4m_140c4a630 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c4a630(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c4a630

// @f4 0x140c4a680
namespace f4m_140c4a680 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c4a680(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c4a680

// @f4 0x140c4a780
namespace f4m_140c4a780 {
struct Base_140c4a780
{
    uint64_t unk00;
};

void FUN_141b42770(Base_140c4a780* base, void* source); // constructor

struct Object_140c4a780 : Base_140c4a780
{
    void* second; // 0x08
    void* first;  // 0x10
};

// Constructs an object in the given storage, when there is any.
void FUN_140c4a780(Object_140c4a780* storage, void* first, void* source, void* const& second)
{
    if (storage)
    {
        FUN_141b42770(storage, source);
        storage->second = second;
        storage->first = first;
    }
}
}   // namespace f4m_140c4a780

// @f4 0x140c4a7d0
namespace f4m_140c4a7d0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b42770(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_140c4a7d0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b42770(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_140c4a7d0

// @f4 0x140c4a850
namespace f4m_140c4a850 {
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

    TableEntry* FUN_140c4a850(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c4a850(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_140c4a850

// @f4 0x140c4a8b0
namespace f4m_140c4a8b0 {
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

    TableEntry* FUN_140c4a8b0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c4a8b0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c4a8b0

// @f4 0x140c4a910
namespace f4m_140c4a910 {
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

    TableEntry* FUN_140c4a910(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c4a910(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c4a910

// @f4 0x140c4a970
namespace f4m_140c4a970 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c4a970
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c4a970* next;
};

struct HashMap_140c4a970
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c4a970* sentinel;
    uint64_t unk18;
    HashMapEntry_140c4a970* entries;
};

bool FUN_140c4a970(const HashMap_140c4a970* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140c4a970* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c4a970* entry = &a_map->entries[hash & (a_map->capacity - 1)];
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
}   // namespace f4m_140c4a970

// @f4 0x140c4aa00
namespace f4m_140c4aa00 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c4aa00
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c4aa00* next;
};

struct HashMap_140c4aa00
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c4aa00* sentinel;
    uint64_t unk18;
    HashEntry_140c4aa00* entries;
};

bool FUN_140c4aa00(HashMap_140c4aa00* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140c4aa00* found = nullptr;
    if (map->entries) {
        HashEntry_140c4aa00* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c4aa00

// @f4 0x140c4aaa0
namespace f4m_140c4aaa0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c4aaa0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c4aaa0* next;
};

struct HashMap_140c4aaa0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c4aaa0* sentinel;
    uint64_t unk18;
    HashEntry_140c4aaa0* entries;
};

bool FUN_140c4aaa0(HashMap_140c4aaa0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140c4aaa0* found = nullptr;
    if (map->entries) {
        HashEntry_140c4aaa0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140c4aaa0

// @f4 0x140c4ab40
namespace f4m_140c4ab40 {
// BSTScatterTableEntry<uint, PipboyObject*>: one slot of the hash table.
struct UintPipboyObjectEntry {
    uint32_t key;
    void* value;
    UintPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys uint and values PipboyObject*: the counts of a hash table.
struct UintPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintPipboyObjectEntry* GetNewEntry(UintPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintPipboyObjectEntry* UintPipboyObjectEntryKernel::GetNewEntry(UintPipboyObjectEntry* entries)
{
    UintPipboyObjectEntry* entry = nullptr;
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
}   // namespace f4m_140c4ab40

// @f4 0x140c4aba0
namespace f4m_140c4aba0 {
// BSTScatterTableEntry<BSFixedStringCS, int_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSFixedStringCSInt_TESObjectREFREntry {
    void* key;
    void* value;
    BSFixedStringCSInt_TESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values int_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSInt_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSInt_TESObjectREFREntry* BSTScatterTableKernel(BSFixedStringCSInt_TESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSInt_TESObjectREFREntry* BSFixedStringCSInt_TESObjectREFREntryKernel::BSTScatterTableKernel(BSFixedStringCSInt_TESObjectREFREntry* entries)
{
    BSFixedStringCSInt_TESObjectREFREntry* entry = nullptr;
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
}   // namespace f4m_140c4aba0

// @f4 0x140c4ac00
namespace f4m_140c4ac00 {
// BSTScatterTableEntry<BSFixedStringCS, uint_(*)(TESObjectREFR&)>: one slot of the hash table.
struct BSFixedStringCSUint_TESObjectREFREntry {
    void* key;
    void* value;
    BSFixedStringCSUint_TESObjectREFREntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values uint_(*)(TESObjectREFR&): the counts of a hash table.
struct BSFixedStringCSUint_TESObjectREFREntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSUint_TESObjectREFREntry* BSTScatterTableKernel(BSFixedStringCSUint_TESObjectREFREntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSUint_TESObjectREFREntry* BSFixedStringCSUint_TESObjectREFREntryKernel::BSTScatterTableKernel(BSFixedStringCSUint_TESObjectREFREntry* entries)
{
    BSFixedStringCSUint_TESObjectREFREntry* entry = nullptr;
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
}   // namespace f4m_140c4ac00

// @f4 0x140c4ac60
namespace f4m_140c4ac60 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c4ac60(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c4ac60

// @f4 0x140c4ae00
namespace f4m_140c4ae00 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c4ae00
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140c4ae00* next;
};

struct Table_FUN_140c4ae00
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c4ae00* entries;
};

void FUN_140c4b160(Table_FUN_140c4ae00* table, Entry_FUN_140c4ae00* entries, unsigned int hash, Entry_FUN_140c4ae00* source);

void FUN_140c4ae00(Table_FUN_140c4ae00* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c4ae00* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c4ae00* entries = (Entry_FUN_140c4ae00*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c4ae00), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c4ae00* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140c4b160(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c4ae00

// @f4 0x140c4af10
namespace f4m_140c4af10 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140c4b2b0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140c4af10();
};

void BSTScatterTable::FUN_140c4af10() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140c4b2b0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140c4af10
