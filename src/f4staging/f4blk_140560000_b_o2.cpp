// src/f4staging/f4blk_140560000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x14056b090
namespace f4m_14056b090 {
extern void *FUN_1405d98e0(void *owner, uint32_t identifier);
// src: RTTI for BGSLocAlias, reasoned resolution through the alias owner.
void *ResolveLocationAlias(void *alias) {
  typedef void *(*GetOwner)(void *);
  GetOwner *methods = *static_cast<GetOwner **>(alias);
  void *owner = methods[4](alias);
  if (owner)
    return FUN_1405d98e0(owner,
                         *reinterpret_cast<const uint32_t *>(
                             static_cast<const uint8_t *>(alias) + 0x54));
  return 0;
}
}   // namespace f4m_14056b090

// @f4 0x14056b0d0
namespace f4m_14056b0d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14056b0d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14056b0d0

// @f4 0x14056b160
namespace f4m_14056b160 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14056b160(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14056b160

// @f4 0x14056b180
namespace f4m_14056b180 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14056b180(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14056b180

// @f4 0x14056b1b0
namespace f4m_14056b1b0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14056b1b0: hash a 64-bit value with the supplied seed.
uint32_t FUN_14056b1b0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14056b1b0

// @f4 0x14056b1d0
namespace f4m_14056b1d0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_14056b1d0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_14056b1d0

// @f4 0x14056b1f0
namespace f4m_14056b1f0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14056b1f0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14056b1f0

// @f4 0x14056b2c0
namespace f4m_14056b2c0 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14056b2c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14056b2c0

// @f4 0x14056b390
namespace f4m_14056b390 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14056b390(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14056b390

// @f4 0x14056b3e0
namespace f4m_14056b3e0 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool FUN_14056b3e0(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_14056b3e0

// @f4 0x14056b450
namespace f4m_14056b450 {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    bool Remove(void* const& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (BSTArray remove of the first element equal to item)
bool BSTPointerArray::Remove(void* const& item)
{
    uint32_t index = 0xffffffff;
    for (int i = 0; (uint32_t)i < base.size && index == 0xffffffff; ++i) {
        if (((void**)allocator.data)[i] == item)
            index = i;
    }
    if (index != 0xffffffff) {
        if (base.size == 1) {
            if (allocator.data)
                base.size = 0;
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, 8);
            --base.size;
        }
    }
    return index != 0xffffffff;
}
}   // namespace f4m_14056b450

// @f4 0x14056b4f0
namespace f4m_14056b4f0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_14056b4f0(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_14056b4f0

// @f4 0x14056b590
namespace f4m_14056b590 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* FUN_14056bf00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_14056b590(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14056bf00(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14056b590

// @f4 0x14056b700
namespace f4m_14056b700 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14056c100(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14056b590(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14056b700(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14056b590(table, table->entries, keyHash, key, value, extra)) {
        FUN_14056c100(table);
    }
}
}   // namespace f4m_14056b700

// @f4 0x14056b810
namespace f4m_14056b810 {
// Constructor of a small alias record: vtable pointer, a BSFixedString name, an owner pointer, an id and two zeroed fields.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    void* data;
};

extern char DAT_142cb5488;

class BGSBaseAlias {
public:
    BGSBaseAlias(void* owner_, int id_, const BSFixedString& name_);

    void* vtable;         // +0x00
    BSFixedString name;   // +0x08
    void* owner;          // +0x10
    int id;               // +0x18
    int unk1C;            // +0x1C
    uint16_t unk20;       // +0x20
};

BGSBaseAlias::BGSBaseAlias(void* owner_, int id_, const BSFixedString& name_)
    : vtable(&DAT_142cb5488), name(name_), owner(owner_), id(id_), unk1C(0), unk20(0)
{
}
}   // namespace f4m_14056b810

// @f4 0x14056b870
namespace f4m_14056b870 {
uint64_t FUN_141b41d40(uint64_t, uint32_t);

extern unsigned char DAT_142cb5488[];

uint64_t FUN_14056b870(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cb5488);
    FUN_141b41d40((arg1 + 8), 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0xffffffffu;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0;
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(0);
    return arg1;
}
}   // namespace f4m_14056b870

// @f4 0x14056b8b0
namespace f4m_14056b8b0 {
struct BGSBaseAlias;  // BGSBaseAlias
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>
struct BGSBaseAliasPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14056b8b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSBaseAliasPtrArray::FUN_14056b8b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14056b8b0

// @f4 0x14056b970
namespace f4m_14056b970 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_14056b970(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056b970

// @f4 0x14056b9f0
namespace f4m_14056b9f0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void FUN_141b0f450(unsigned char* cbuffer, unsigned* initFence);
void FUN_141b0f2e0(unsigned char* cbuffer, void* block, bool aligned);

class BGSBaseAlias;

struct AliasEntry
{
    const BGSBaseAlias* Key;   // 0x00
    unsigned int Value;        // 0x08
    AliasEntry* pNext;         // 0x10
};

// BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
AliasEntry* FUN_14056b9f0(AliasEntry* entry, int flags)
{
    entry->pNext = nullptr;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, entry, false);
    }
    return entry;
}
}   // namespace f4m_14056b9f0

// @f4 0x14056ba40
namespace f4m_14056ba40 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_14056ba40(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056ba40

// @f4 0x14056ba90
namespace f4m_14056ba90 {
// src: PC_PDB_2019 0x14056ba90
// BGSBaseAlias::`scalar deleting destructor'

extern "C" {
    extern char DAT_142cb5488[];
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void FUN_141b0f450(char*, unsigned int*);
    void Deallocate(void*, bool);
    void FUN_141b41e60(void*);
}

class BGSBaseAlias
{
public:
    void* AliasName;                     // +0x08
    char pad[0x18];                      // +0x10 .. +0x28
};

// src: PC_PDB_2019 0x14056ba90
void* FUN_14056ba90(BGSBaseAlias* p, unsigned int flags)
{
    char* base = (char*)p;
    *(void**)p = DAT_142cb5488;
    FUN_141b41e60(base + 8);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
    return p;
}
}   // namespace f4m_14056ba90

// @f4 0x14056bb00
namespace f4m_14056bb00 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseMemory(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

class BGSLocAlias;
void FUN_14056a950(BGSLocAlias* alias);

BGSLocAlias* FUN_14056bb00(BGSLocAlias* alias, uint32_t flags)
{
    FUN_14056a950(alias);
    if (flags & 1)
        ReleaseMemory(alias);
    return alias;
}
}   // namespace f4m_14056bb00

// @f4 0x14056bb60
namespace f4m_14056bb60 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14056bb60(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14056bb60

// @f4 0x14056bbb0
namespace f4m_14056bbb0 {
struct BGSBaseAlias;  // BGSBaseAlias

// BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>
struct BGSBaseAliasPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSBaseAliasPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14056bbb0

// @f4 0x14056bbe0
namespace f4m_14056bbe0 {
// FUN_14056bbe0: clears the pointer at +0x38.
// src: reasoned (name unknown)
struct Object_14056bbe0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    void FUN_14056bbe0();
};

void Object_14056bbe0::FUN_14056bbe0()
{
    value = 0;
}
}   // namespace f4m_14056bbe0

// @f4 0x14056bbf0
namespace f4m_14056bbf0 {
// FUN_14056bbf0: builds a table entry in place from a key, a 32-bit value and the next entry of its chain. The entry
// is a private stand-in in own words (the layout of a scatter-table entry: key, value, next).

struct TableEntry
{
    TableEntry(void* const& key, const uint32_t& value, TableEntry* next) : key(key), value(value), next(next) {}

    void* key;
    uint32_t value;
    TableEntry* next;
};

void FUN_14056bbf0(TableEntry* where, TableEntry* next, void* const& key, const uint32_t& value)
{
    new (where) TableEntry(key, value, next);
}
}   // namespace f4m_14056bbf0

// @f4 0x14056bc10
namespace f4m_14056bc10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14056bc10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14056bc10

// @f4 0x14056bc80
namespace f4m_14056bc80 {
class BGSBaseAlias;

// Array of alias pointers stored per key (size at +0x10).
struct AliasArray {
    BGSBaseAlias** data;
    uint64_t capacity;
    uint32_t count;
};

struct AliasMapEntry {
    BGSBaseAlias* key;
    AliasArray* value;
    AliasMapEntry* next;
};

extern AliasMapEntry* DAT_143714188;
extern uint32_t DAT_14371416c;
extern uint32_t DAT_143714170;
extern AliasMapEntry* DAT_143714178;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}
bool FUN_14056b4f0(AliasArray& arr, BGSBaseAlias* const& value);
void* FUN_14056b970(AliasArray* arr, uint32_t flags);

class BGSBaseAlias {
public:
    void DetachFromAlias(BGSBaseAlias* apAlias);
};

// src: PC_PDB_2019 0x14056bc80
void BGSBaseAlias::DetachFromAlias(BGSBaseAlias* apAlias)
{
    if (!apAlias)
        return;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, (uint64_t)apAlias, 0);
    AliasMapEntry* entry = 0;
    if (DAT_143714188) {
        entry = &DAT_143714188[hash & (DAT_14371416c - 1)];
    }
    if (!entry || !entry->next)
        return;
    AliasMapEntry* end = DAT_143714178;
    AliasMapEntry* found = 0;
    do {
        if (entry->key == apAlias) {
            found = entry;
            break;
        }
        entry = entry->next;
    } while (entry && entry != end);
    entry = found;
    if (!entry)
        return;
    AliasArray* arr = entry->value;
    if (!arr)
        return;
    {
        BGSBaseAlias* self = this;
        FUN_14056b4f0(*arr, self);
    }
    if (arr->count != 0)
        return;
    {
    uint32_t hash2;
    BSCRC32::GenerateCRC(hash2, (uint64_t)apAlias, 0);
    if (DAT_143714188) {
        AliasMapEntry* head = &DAT_143714188[hash2 & (DAT_14371416c - 1)];
        if (head->next) {
            AliasMapEntry* prev = 0;
            AliasMapEntry* cur = head;
            do {
                if (cur->key == apAlias) {
                    AliasMapEntry* next = cur->next;
                    if (next == DAT_143714178) {
                        if (prev)
                            prev->next = DAT_143714178;
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(AliasMapEntry), next, sizeof(AliasMapEntry));
                        next->next = 0;
                    }
                    ++DAT_143714170;
                    break;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != DAT_143714178);
        }
    }
    }
    FUN_14056b970(arr, 1);
}
}   // namespace f4m_14056bc80

// @f4 0x14056be00
namespace f4m_14056be00 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_14056be00(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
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
}   // namespace f4m_14056be00

// @f4 0x14056be60
namespace f4m_14056be60 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14056be60
{
    uint64_t key;
    uint64_t value;
    HashEntry_14056be60* next;
};

struct HashMap_14056be60
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14056be60* sentinel;
    uint64_t unk18;
    HashEntry_14056be60* entries;
};

bool FUN_14056be60(HashMap_14056be60* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14056be60* found = nullptr;
    if (map->entries) {
        HashEntry_14056be60* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_14056be60

// @f4 0x14056bf00
namespace f4m_14056bf00 {
// Scatter-table free slot search: walks the free offset backwards around the power-of-two table until it finds an
// entry with no chain link, and takes it from the free count.

struct ScatterEntry14056bf00
{
	uint64_t key;                  // 00
	uint64_t value;                // 08
	ScatterEntry14056bf00* next;  // 10
};

struct ScatterTable14056bf00
{
	ScatterEntry14056bf00* FUN_14056bf00(ScatterEntry14056bf00* a_entries);

	uint32_t unk00;       // 00
	uint32_t capacity;    // 04
	uint32_t freeCount;   // 08
	uint32_t freeOffset;  // 0C
};

ScatterEntry14056bf00* ScatterTable14056bf00::FUN_14056bf00(ScatterEntry14056bf00* a_entries)
{
	ScatterEntry14056bf00* entry = 0;
	if (freeCount) {
		uint32_t mask = capacity - 1;
		do {
			freeOffset = (freeOffset - 1) & mask;
			ScatterEntry14056bf00* candidate = a_entries + freeOffset;
			if (!candidate->next)
				entry = candidate;
		} while (!entry);
		--freeCount;
	}
	return entry;
}
}   // namespace f4m_14056bf00

// @f4 0x14056bf60
namespace f4m_14056bf60 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_14056bf60(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14056bf60
