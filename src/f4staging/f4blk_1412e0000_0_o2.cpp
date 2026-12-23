// src/f4staging/f4blk_1412e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1412e0010
namespace f4m_1412e0010 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1412e0010
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_1412e0010* next;
};

struct Table_FUN_1412e0010
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1412e0010* entries;
};

void FUN_1412e1440(Table_FUN_1412e0010* table, Entry_FUN_1412e0010* entries, unsigned int hash, Entry_FUN_1412e0010* source);

void FUN_1412e0010(Table_FUN_1412e0010* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1412e0010* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1412e0010* entries = (Entry_FUN_1412e0010*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1412e0010), 0, false);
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
        Entry_FUN_1412e0010* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_1412e1440(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1412e0010

// @f4 0x1412e0120
namespace f4m_1412e0120 {
class MemoryManager;

struct ReferencedResourceStorage1412e0120 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1412dc7f0(ReferencedResourceStorage1412e0120* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412e0120(ReferencedResourceStorage1412e0120* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1412dc7f0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412e0120

// @f4 0x1412e01d0
namespace f4m_1412e01d0 {
class MemoryManager;

struct ReferencedResourceStorag1412e01d0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1412dc8d0(ReferencedResourceStorag1412e01d0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412e01d0(ReferencedResourceStorag1412e01d0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1412dc8d0(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412e01d0

// @f4 0x1412e0220
namespace f4m_1412e0220 {
struct VMValue;
struct MemoryManager;

struct ValueStorage
{
    long references;
    uint32_t capacity;
    uint64_t type;
    VMValue* values;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);
void DAT_1412df4e0(VMValue* value);
void FUN_1412d9dc0(VMValue** values, void (*destroy)(VMValue* value), bool releaseStorage);

inline void ReleaseStorage(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

void FUN_1412e0220(ValueStorage* storage)
{
    if (storage && !_InterlockedDecrement(&storage->references))
    {
        FUN_1412d9dc0(&storage->values, DAT_1412df4e0, true);
        ReleaseStorage(storage);
    }
}
}   // namespace f4m_1412e0220

// @f4 0x1412e0280
namespace f4m_1412e0280 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_1412d9ee0(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_1412df4f0(void* item);

// A BSIntrusiveRefCounted container.
struct Shared1412e0280 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_1412e0280(Shared1412e0280* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_1412d9ee0(shared->contents, DAT_1412df4f0, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_1412e0280

// @f4 0x1412e02e0
namespace f4m_1412e02e0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_1412d9dc0(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_1412df4e0(void* item);

// A BSIntrusiveRefCounted container.
struct Shared1412e02e0 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_1412e02e0(Shared1412e02e0* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_1412d9dc0(shared->contents, DAT_1412df4e0, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_1412e02e0

// @f4 0x1412e0340
namespace f4m_1412e0340 {
class MemoryManager;

struct ReferencedResourceStorag1412e0340 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_1412dca40(ReferencedResourceStorag1412e0340* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1412e0340(ReferencedResourceStorag1412e0340* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_1412dca40(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1412e0340

// @f4 0x1412e0390
namespace f4m_1412e0390 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void FUN_1412d9dc0(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void DAT_1412df4e0(void* item);

// A BSIntrusiveRefCounted container.
struct Shared1412e0390 {
    long refCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void FUN_1412e0390(Shared1412e0390* shared)
{
    if (shared != NULL && _InterlockedDecrement(&shared->refCount) == 0)
    {
        FUN_1412d9dc0(shared->contents, DAT_1412df4e0, true);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, shared, false);
    }
}
}   // namespace f4m_1412e0390

// @f4 0x1412e03f0
namespace f4m_1412e03f0 {
struct UnkMap_1412e03f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e03f0
{
    uint64_t unk00;
    UnkMap_1412e03f0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1412d9230(UnkMap_1412e03f0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1412e03f0(UnkOwner_1412e03f0* a_this, const uint32_t* a_key)
{
    UnkMap_1412e03f0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1412d9230(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e03f0

// @f4 0x1412e0440
namespace f4m_1412e0440 {
struct UnkMap_1412e0440
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e0440
{
    uint64_t unk00;
    UnkMap_1412e0440 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1412d9320(UnkMap_1412e0440* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1412e0440(UnkOwner_1412e0440* a_this, const uint32_t* a_key)
{
    UnkMap_1412e0440* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1412d9320(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e0440

// @f4 0x1412e0490
namespace f4m_1412e0490 {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool FUN_1412d9410(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool FUN_1412e0490(Holder* holder, uint32_t* id)
{
    Object* obj = &holder->inner;
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return FUN_1412d9410(obj, data, value, id, &result);
}
}   // namespace f4m_1412e0490

// @f4 0x1412e04e0
namespace f4m_1412e04e0 {
struct UnkMap_1412e04e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e04e0
{
    uint64_t unk00;
    UnkMap_1412e04e0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1412d9500(UnkMap_1412e04e0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1412e04e0(UnkOwner_1412e04e0* a_this, const uint32_t* a_key)
{
    UnkMap_1412e04e0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1412d9500(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e04e0

// @f4 0x1412e0530
namespace f4m_1412e0530 {
struct UnkMap_1412e0530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e0530
{
    uint64_t unk00;
    UnkMap_1412e0530 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1412d95f0(UnkMap_1412e0530* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1412e0530(UnkOwner_1412e0530* a_this, const uint32_t* a_key)
{
    UnkMap_1412e0530* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1412d95f0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e0530

// @f4 0x1412e0580
namespace f4m_1412e0580 {
struct UnkMap_1412e0580
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1412e0580
{
    uint64_t unk00;
    UnkMap_1412e0580 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1412d96e0(UnkMap_1412e0580* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1412e0580(UnkOwner_1412e0580* a_this, const uint32_t* a_key)
{
    UnkMap_1412e0580* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1412d96e0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1412e0580

// @f4 0x1412e05d0
namespace f4m_1412e05d0 {
struct Key {
    uint32_t value;
};

struct Object {
    void* vtable;
    void* field_08;
    uint8_t field_10[0x10];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
struct Holder {
    uint64_t field_00;
    Object inner;
};

bool FUN_1412d97d0(Object* object, void* data, uint32_t key, uint32_t* id, void* result);

bool FUN_1412e05d0(Holder* holder, uint32_t* id)
{
    Object* obj = &holder->inner;
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    void* data = obj->field_20;
    uint8_t result;
    return FUN_1412d97d0(obj, data, value, id, &result);
}
}   // namespace f4m_1412e05d0

// @f4 0x1412e0620
namespace f4m_1412e0620 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412d9230(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412e0620(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412d9230(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e0620

// @f4 0x1412e0640
namespace f4m_1412e0640 {
void* FUN_1412d9320(void* object, void* first, void* second, void* third, void** outExtra);

// src: reasoned name (overload that discards the extra out-value)
void* FUN_1412e0640(void* object, void* first, void* second, void* third)
{
    void* extra;
    return FUN_1412d9320(object, first, second, third, &extra);
}
}   // namespace f4m_1412e0640

// @f4 0x1412e0660
namespace f4m_1412e0660 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412d9410(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412e0660(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412d9410(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e0660

// @f4 0x1412e0680
namespace f4m_1412e0680 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412d9500(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412e0680(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412d9500(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e0680

// @f4 0x1412e06a0
namespace f4m_1412e06a0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412d95f0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412e06a0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412d95f0(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e06a0

// @f4 0x1412e06c0
namespace f4m_1412e06c0 {
void* FUN_1412d96e0(void* owner, void* key, void* data, void* context, void** outEntry);

// src: reasoned name (the lookup with the out entry discarded)
void* FindEntryIgnoringResult(void* owner, void* key, void* data, void* context)
{
    void* entry;
    return FUN_1412d96e0(owner, key, data, context, &entry);
}
}   // namespace f4m_1412e06c0

// @f4 0x1412e06e0
namespace f4m_1412e06e0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_1412d97d0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_1412e06e0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_1412d97d0(table, entries, count, key, &removed);
}
}   // namespace f4m_1412e06e0

// @f4 0x1412e0700
namespace f4m_1412e0700 {
struct UnkMap_1412e0700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1412d9230(UnkMap_1412e0700* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1412e0700(UnkMap_1412e0700* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1412d9230(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0700

// @f4 0x1412e0750
namespace f4m_1412e0750 {
struct UnkMap_1412e0750
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1412d9320(UnkMap_1412e0750* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1412e0750(UnkMap_1412e0750* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1412d9320(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0750

// @f4 0x1412e07a0
namespace f4m_1412e07a0 {
// The hash of a key: the low word is the value used for the lookup.
// src: reasoned name
struct Hash
{
    unsigned int value;    // 0x00
    unsigned int m_pad04;  // 0x04
};

// The iterator the removal fills in.  src: reasoned name
struct Iter
{
    unsigned int m_index;   // 0x00
};

// The map holder.  src: reasoned name
struct Self
{
    char pad000[0x20];
    void* m_p20;   // 0x20
};

// Computes the hash of the key.  src: reasoned name
extern "C" void FUN_141b107a0(Hash* aOut, unsigned int aKey, unsigned int aSeed);

// Removes the entry for the key, reporting the position through aIter.
// src: reasoned name
extern "C" bool FUN_1412d9410(void* aMap, void* aEntry, unsigned int aHash, const unsigned int* aKey, Iter* aIter);

// Removes the entry for the key.
// src: reasoned name
bool FUN_1412e07a0(Self* self, const unsigned int* a2)
{
    Hash h;
    FUN_141b107a0(&h, *a2, 0);
    Iter it;
    return FUN_1412d9410(self, self->m_p20, h.value, a2, &it);
}
}   // namespace f4m_1412e07a0

// @f4 0x1412e07f0
namespace f4m_1412e07f0 {
struct UnkMap_1412e07f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1412d9500(UnkMap_1412e07f0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1412e07f0(UnkMap_1412e07f0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1412d9500(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e07f0

// @f4 0x1412e0840
namespace f4m_1412e0840 {
struct UnkMap_1412e0840
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1412d95f0(UnkMap_1412e0840* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1412e0840(UnkMap_1412e0840* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1412d95f0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0840

// @f4 0x1412e0890
namespace f4m_1412e0890 {
struct UnkMap_1412e0890
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1412d96e0(UnkMap_1412e0890* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1412e0890(UnkMap_1412e0890* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1412d96e0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1412e0890

// @f4 0x1412e08e0
namespace f4m_1412e08e0 {
struct Entry;
struct FormTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    uint32_t sizePolicy;
    Entry* chainEnd;
    void* allocator;
    Entry* buckets;
};

void FUN_141b107a0(uint32_t* hash, uint32_t formId, uint32_t seed);
bool FUN_1412d97d0(FormTable* table, Entry* buckets, uint32_t hash,
    const uint32_t* formId, bool* relocated);

bool FUN_1412e08e0(FormTable* table, const uint32_t* formId)
{
    uint32_t hash;
    bool relocated;
    FUN_141b107a0(&hash, *formId, 0);
    return FUN_1412d97d0(table, table->buckets, hash, formId, &relocated);
}
}   // namespace f4m_1412e08e0

// @f4 0x1412e09c0
namespace f4m_1412e09c0 {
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

extern ScatterEntry* FUN_1412ded80(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e09c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412ded80(table, entries);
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
}   // namespace f4m_1412e09c0

// @f4 0x1412e0b10
namespace f4m_1412e0b10 {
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

extern ScatterEntry* FUN_1412dede0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e0b10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412dede0(table, entries);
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
}   // namespace f4m_1412e0b10

// @f4 0x1412e0c60
namespace f4m_1412e0c60 {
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

extern ScatterEntry* FUN_1412dee40(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e0c60(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412dee40(table, entries);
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
}   // namespace f4m_1412e0c60

// @f4 0x1412e0db0
namespace f4m_1412e0db0 {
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

extern ScatterEntry* FUN_1412deea0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e0db0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412deea0(table, entries);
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
}   // namespace f4m_1412e0db0

// @f4 0x1412e0f00
namespace f4m_1412e0f00 {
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

extern ScatterEntry* FUN_1412def00(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e0f00(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412def00(table, entries);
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
}   // namespace f4m_1412e0f00
