// src/f4staging/f4blk_1402f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <string.h>

// @f4 0x1402f7000
namespace f4m_1402f7000 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402f7000(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7000

// @f4 0x1402f7010
namespace f4m_1402f7010 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402f7010(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7010

// @f4 0x1402f7020
namespace f4m_1402f7020 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402f7020(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f7020

// @f4 0x1402f7030
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f7030 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1402f73f0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1402f7030(unsigned char* table)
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
                FUN_1402f73f0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402f7030
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f7140
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402f7140 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1402f7540(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1402f7140(unsigned char* table)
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
                FUN_1402f7540(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402f7140
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402f7250
namespace f4m_1402f7250 {
struct UnkTable_1402f7250
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1402f7250
{
    uint64_t unk00;
    UnkTable_1402f7250 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1402f4440(UnkTable_1402f7250* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1402f7250(UnkOwner_1402f7250* owner, uint64_t* key)
{
    UnkTable_1402f7250* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1402f4440(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1402f7250

// @f4 0x1402f72a0
namespace f4m_1402f72a0 {
struct UnkTable_1402f72a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1402f72a0
{
    uint64_t unk00;
    UnkTable_1402f72a0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1402f4510(UnkTable_1402f72a0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_1402f72a0(UnkOwner_1402f72a0* owner, uint64_t* key)
{
    UnkTable_1402f72a0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1402f4510(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1402f72a0

// @f4 0x1402f72f0
namespace f4m_1402f72f0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_1402f4440(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_1402f72f0(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_1402f72f0(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_1402f4440(table, hash, key, removed);
}
}   // namespace f4m_1402f72f0

// @f4 0x1402f7310
namespace f4m_1402f7310 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_1402f4510(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_1402f7310(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_1402f7310(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_1402f4510(table, hash, key, removed);
}
}   // namespace f4m_1402f7310

// @f4 0x1402f7330
namespace f4m_1402f7330 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};
struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t available;
    uint32_t lastFreeIndex;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1402f4440(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, bool* removed);

bool FUN_1402f7330(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    bool removed;
    return FUN_1402f4440(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_1402f7330

// @f4 0x1402f7380
namespace f4m_1402f7380 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1402f4510(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1402f7380(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1402f4510(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_1402f7380

// @f4 0x1402f73f0
namespace f4m_1402f73f0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_1402f6670(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402f73f0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402f6670(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402f73f0

// @f4 0x1402f7540
namespace f4m_1402f7540 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_1402f66d0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402f7540(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402f66d0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402f7540

// @f4 0x1402f7690
namespace f4m_1402f7690 {
struct HashMap_1402f7690
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402f5000(HashMap_1402f7690* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402f7030(HashMap_1402f7690* map);

void FUN_1402f7690(HashMap_1402f7690* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402f5000(map, map->entries, keyHash, key, value, &result))
        FUN_1402f7030(map);
}
}   // namespace f4m_1402f7690

// @f4 0x1402f7720
namespace f4m_1402f7720 {
struct HashMap_1402f7720
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402f5170(HashMap_1402f7720* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402f7140(HashMap_1402f7720* map);

void FUN_1402f7720(HashMap_1402f7720* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402f5170(map, map->entries, keyHash, key, value, &result))
        FUN_1402f7140(map);
}
}   // namespace f4m_1402f7720

// @f4 0x1402f7880
namespace f4m_1402f7880 {
struct Component1402f7880 {
    void* unk00;
};

struct Form1402f7880 {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0xad];
    Component1402f7880 componentC8;
    uint8_t unk0D0[0x50];
    Component1402f7880 component120;
};

// The component for form types 0x1B, 0x24 and 0x2A, nothing for the others.
Component1402f7880* FUN_1402f7880(Form1402f7880* form)
{
    int type = form->formType;
    switch (type) {
    case 0x1B:
    case 0x2A:
        return &form->component120;
    case 0x24:
        return &form->componentC8;
    default:
        return nullptr;
    }
}
}   // namespace f4m_1402f7880

// @f4 0x1402f78b0
namespace f4m_1402f78b0 {
struct RefCountedObject {
    virtual ~RefCountedObject();
    uintptr_t reserved08;
    uintptr_t reserved10;
    uintptr_t reserved18;
    uintptr_t reserved20;
    uintptr_t reserved28;
    volatile long referenceCount;
};

struct ObjectRef {
    RefCountedObject* object;
    void FUN_1402f78b0(const ObjectRef& source);
};

void ObjectRef::FUN_1402f78b0(const ObjectRef& source)
{
    RefCountedObject* incoming = source.object;
    RefCountedObject* previous = object;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(&incoming->referenceCount);
        object = incoming;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
            delete previous;
    }
}
}   // namespace f4m_1402f78b0

// @f4 0x1402f78f0
namespace f4m_1402f78f0 {
struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x28];
    long refCount;
};

void FUN_1402f78f0(RefCounted** target, RefCounted** source)
{
    RefCounted* current = *target;
    RefCounted* other = *source;
    if (current == other)
        return;
    if (current != NULL)
        _InterlockedIncrement(&current->refCount);
    *source = current;
    if (other != NULL)
    {
        if (_InterlockedDecrement(&other->refCount) == 0)
            other->unknown000(1);
    }
}
}   // namespace f4m_1402f78f0

// @f4 0x1402f7930
namespace f4m_1402f7930 {
// FUN_1402f7930: null test of the first pointer in a block (src: reasoned from cmp [rcx],rax / setne al).
bool FUN_1402f7930(void* const* block)
{
    return block[0] != NULL;
}
}   // namespace f4m_1402f7930

// @f4 0x1402f7a90
namespace f4m_1402f7a90 {
struct RefCountedObject
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

struct RefHandle
{
    RefCountedObject* object;
};

RefHandle* FUN_1402f7a90(RefHandle* handle, RefCountedObject** source)
{
    RefCountedObject* incoming = *source;
    RefCountedObject* previous = handle->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        handle->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    return handle;
}
}   // namespace f4m_1402f7a90

// @f4 0x1402f7b50
namespace f4m_1402f7b50 {
class RefObject_1402f7b50
{
public:
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08 (low dword at +8)
};

struct Sub_1402f7b50
{
    char pad00[0x100];
    void* node;                     // 0x100
};

class Target_1402f7b50
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual Sub_1402f7b50* GetSub();
};

RefObject_1402f7b50* FUN_14008a430(void* node);

struct Link_1402f7b50
{
    Target_1402f7b50* target;       // 0x00
    RefObject_1402f7b50* ref;       // 0x08

    Link_1402f7b50* FUN_1402f7b50(Target_1402f7b50* t, RefObject_1402f7b50* r);
};

Link_1402f7b50* Link_1402f7b50::FUN_1402f7b50(Target_1402f7b50* t, RefObject_1402f7b50* r)
{
    Target_1402f7b50** p = &target;
    *p = t;
    ref = r;
    if (r)
        _InterlockedIncrement(&r->refCount);
    if (t && t->GetSub() && !r)
    {
        RefObject_1402f7b50* newRef = FUN_14008a430(t->GetSub()->node);
        RefObject_1402f7b50* old = ref;
        if (newRef != old)
        {
            if (newRef)
                _InterlockedIncrement(&newRef->refCount);
            ref = newRef;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Delete(1);
        }
    }
    return this;
}
}   // namespace f4m_1402f7b50

// @f4 0x1402f7bf0
namespace f4m_1402f7bf0 {
struct FUN_1402f7bf0_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: copy constructor; copies the key and takes a reference to the object.
struct FUN_1402f7bf0_Ref
{
    FUN_1402f7bf0_Ref(const FUN_1402f7bf0_Ref& other);

    void*                 key;    // 0x00
    FUN_1402f7bf0_Object* object; // 0x08
};

FUN_1402f7bf0_Ref::FUN_1402f7bf0_Ref(const FUN_1402f7bf0_Ref& other) : key(other.key), object(other.object)
{
    if (other.object)
        _InterlockedIncrement(&other.object->refCount);
}
}   // namespace f4m_1402f7bf0

// @f4 0x1402f7c20
namespace f4m_1402f7c20 {
struct SharedCounted_1402f7c20 {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unkPad;
    uint64_t unk10;
};

struct SharedPair_1402f7c20 {
    uint64_t value;
    SharedCounted_1402f7c20* owner;
};

SharedPair_1402f7c20* FUN_1402f7c20(SharedPair_1402f7c20* dest, const SharedPair_1402f7c20* src)
{
    dest->value = src->value;
    SharedCounted_1402f7c20* incoming = src->owner;
    SharedCounted_1402f7c20* previous = dest->owner;
    if (incoming != previous) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        dest->owner = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            previous->unk00(1);
        }
    }
    return dest;
}
}   // namespace f4m_1402f7c20

// @f4 0x1402f7cf0
namespace f4m_1402f7cf0 {
// FUN_1402f7cf0: resolves a reference handle and passes the reference (or null) on to the
// owner, keeping it alive for the call.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted() throw();
    virtual void DeleteThis() throw();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase() throw();

    unsigned char pad08[0x18];
};

class TESObjectREFR : public RefObjectBase, public HandleRefCounted
{
};

struct RefPtr
{
    RefPtr() throw() : object(0) {}

    ~RefPtr() throw()
    {
        if (object) {
            HandleRefCounted* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    TESObjectREFR* object;
};

struct RefHandle
{
    uint32_t value;
};

void FUN_14000ab60(const RefHandle* a_handle, TESObjectREFR** a_ref) throw();

struct HandleUser
{
    void FUN_1402f7cf0(void* a_arg, const RefHandle* a_handle);
    void FUN_1402f7f00(void* a_arg, TESObjectREFR* a_ref) throw();
};

void HandleUser::FUN_1402f7cf0(void* a_arg, const RefHandle* a_handle)
{
    TESObjectREFR* found = 0;
    FUN_14000ab60(a_handle, &found);
    RefPtr ref;
    ref.object = found;
    FUN_1402f7f00(a_arg, found);
}
}   // namespace f4m_1402f7cf0

// @f4 0x1402f7d70
namespace f4m_1402f7d70 {
// BGSObjectInstance::SaveGame (0x1402f7d70)
// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z


// src: PDB symbol ?GetInventoryItem@TESObjectREFR@@QEBAPEBVBGSInventoryItem@@PEBVTESBoundObject@@@Z
class TESBoundObject : public TESForm {};
class TBO_InstanceData;

// src: PDB symbol ?GetInstanceDataStack@BGSInventoryItem@@QEBAIPEBVTBO_InstanceData@@@Z
class BGSInventoryItem {
public:
    unsigned int GetInstanceDataStack(const TBO_InstanceData* apData) const;
};

// src: PDB symbol ?GetInventoryItem@TESObjectREFR@@QEBAPEBVBGSInventoryItem@@PEBVTESBoundObject@@@Z
class TESObjectREFR : public TESForm {
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* apObject) const;
};

// src: PDB symbols ?SaveFormID@BGSSaveGameBuffer@@QEAAXPEBVTESForm@@I@Z, ?ExpandBuffer@BGSSaveGameBuffer@@IEAAXI@Z
class BGSSaveGameBuffer {
protected:
    void ExpandBuffer(unsigned int auiSize);

public:
    virtual ~BGSSaveGameBuffer();
    unsigned char* pBuffer;
    unsigned int uiSize;
    unsigned int uiPosition;

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    void SaveDataBuffer(const void* apData, unsigned int auiSize) {
        if (auiSize == 4) {
            unsigned int uiVal = *(const unsigned int*)apData;
            unsigned int uiNewPos = uiPosition + auiSize;
            if (uiNewPos > uiSize) {
                ExpandBuffer(uiNewPos);
            }
            *(unsigned int*)(pBuffer + uiPosition) = uiVal;
            uiPosition = uiNewPos;
        } else {
            memmove(pBuffer + uiPosition, apData, auiSize);
        }
    }

    template <class T>
    void SaveData(const T& aData) {
        SaveDataBuffer(&aData, sizeof(T));
    }
};

// src: PDB symbol ?SaveGameWarning@@YAXPEBDZZ
void SaveGameWarning(const char* apFormat, ...);

template <class T>
class BSTSmartPointer {
public:
    T* pPointer;

    T* get() const { return pPointer; }
    operator bool() const { return pPointer != nullptr; }
};

// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;

    void SaveGame(BGSSaveGameBuffer* apBuffer, TESObjectREFR* apRef, bool abUnused) const;
};

// src: PDB symbol ?SaveGame@BGSObjectInstance@@QEBAXPEAVBGSSaveGameBuffer@@PEAVTESObjectREFR@@_N@Z
void BGSObjectInstance::SaveGame(BGSSaveGameBuffer* apBuffer, TESObjectREFR* apRef, bool abUnused) const {
    apBuffer->SaveFormID(pObject, 0);
    unsigned int uiStack = 0xFFFFFFFF;
    if (pObject && spInstanceData.get()) {
        const TESBoundObject* pBoundObject = pObject->IsBoundObject() ? static_cast<const TESBoundObject*>(pObject) : nullptr;
        if (apRef && pBoundObject) {
            const BGSInventoryItem* pItem = apRef->GetInventoryItem(pBoundObject);
            uiStack = pItem ? pItem->GetInstanceDataStack(spInstanceData.get()) : 0xFFFFFFFF;
            if (uiStack == 0xFFFFFFFF) {
                SaveGameWarning(
                    "Stack or inventory item not found when saving object instance '%s' (%08X): Ref: '%s' (%08X) Item: %p Stack: %08X",
                    pObject->GetFormEditorID(), pObject->GetFormID(),
                    apRef->GetFormEditorID(), apRef->GetFormID(),
                    pItem, uiStack);
            }
        } else {
            SaveGameWarning(
                "Ref or bound object not found when saving object instance '%s' (%08X): Ref: '%s' (%08X) Bound Object: %p",
                pObject->GetFormEditorID(), pObject->GetFormID(),
                apRef ? apRef->GetFormEditorID() : "Not Found",
                apRef ? apRef->GetFormID() : 0,
                pBoundObject);
        }
    }
    apBuffer->SaveData(uiStack);
}
}   // namespace f4m_1402f7d70
