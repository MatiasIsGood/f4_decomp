// src/f4staging/f4blk_142750000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x142757080
namespace f4m_142757080 {
struct RefObj_142757080 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_14271b7e0(RefObj_142757080* obj);
}

struct SmartPtr_142757080 {
    RefObj_142757080* ptr;

    __forceinline SmartPtr_142757080& operator=(const SmartPtr_142757080& other) {
        RefObj_142757080* old = ptr;
        RefObj_142757080* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_14271b7e0(old);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_142757080(const SmartPtr_142757080& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142757080 {
    uint64_t key;
    SmartPtr_142757080 value;
    ScatterEntry_142757080* next;

    ScatterEntry_142757080(const uint64_t& newKey, const SmartPtr_142757080& newValue, ScatterEntry_142757080* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142757080;
extern ScatterEntry_142757080* FUN_142767150(ScatterTable_142757080* table, ScatterEntry_142757080* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_142757080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142757080* sentinel;

    bool SetAt(ScatterEntry_142757080* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142757080* value);
};

// src: PC_PDB_2019 0x142757080
bool ScatterTable_142757080::SetAt(ScatterEntry_142757080* entries, uint32_t hash, const uint64_t* key, const SmartPtr_142757080* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142757080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142757080(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142757080* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142757080* freeEntry = FUN_142767150(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_142757080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_142757080(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142757080), entry, sizeof(ScatterEntry_142757080));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_142757080(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142757080

// @f4 0x142757270
namespace f4m_142757270 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_1427671b0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_142757270(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_142757270(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_1427671b0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142757270

// @f4 0x1427573e0
namespace f4m_1427573e0 {
struct SharedArr_1427573e0 { uint64_t unk00[2]; };
extern "C" void FUN_14275cef0(SharedArr_1427573e0* dst, const SharedArr_1427573e0* src);
struct ScatterEntry_1427573e0;
struct ScatterTable_1427573e0;

extern "C" {
void FUN_142758bd0(ScatterEntry_1427573e0* dst, const uint64_t* key, const SharedArr_1427573e0* value);
}
extern ScatterEntry_1427573e0* FUN_142767040(ScatterTable_1427573e0* table, ScatterEntry_1427573e0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry_1427573e0 {
    uint64_t key;
    SharedArr_1427573e0 value;
    ScatterEntry_1427573e0* next;

    __forceinline ScatterEntry_1427573e0(ScatterEntry_1427573e0* nextEntry, const uint64_t& newKey, const SharedArr_1427573e0& newValue) {
        FUN_142758bd0(this, &newKey, &newValue); next = nextEntry;
    }
};

struct ScatterTable_1427573e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427573e0* sentinel;

    bool SetAt(ScatterEntry_1427573e0* entries, uint32_t hash, const uint64_t* key, const SharedArr_1427573e0* value, SharedArr_1427573e0& prevOut);
};

// src: PC_PDB_2019 0x1427573e0
bool ScatterTable_1427573e0::SetAt(ScatterEntry_1427573e0* entries, uint32_t hash, const uint64_t* key, const SharedArr_1427573e0* value, SharedArr_1427573e0& prevOut) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427573e0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427573e0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427573e0* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_14275cef0(&prevOut, &cur->value);
                    FUN_14275cef0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427573e0* freeEntry = FUN_142767040(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1427573e0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1427573e0(entry->next, *key, *value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427573e0), entry, sizeof(ScatterEntry_1427573e0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1427573e0(sentinel, *key, *value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427573e0

// @f4 0x142757550
namespace f4m_142757550 {
void* FUN_142752e50(void* a, void* b, void* c, void* d, bool flag);

// Calls FUN_142752e50 with the flag clear.
void* FUN_142757550(void* a, void* b, void* c, void* d)
{
    return FUN_142752e50(a, b, c, d, false);
}
}   // namespace f4m_142757550

// @f4 0x142757570
namespace f4m_142757570 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1427562d0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_142768c20(Object* object);

// Retries an operation until it succeeds.
void FUN_142757570(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1427562d0(object, object->field_20, value, id, arg, extra))
        FUN_142768c20(object);
}
}   // namespace f4m_142757570

// @f4 0x142757600
namespace f4m_142757600 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1427564b0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_142768d30(Object* object);

// Retries an operation until it succeeds.
void FUN_142757600(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1427564b0(object, object->field_20, value, id, arg, extra))
        FUN_142768d30(object);
}
}   // namespace f4m_142757600

// @f4 0x142757690
namespace f4m_142757690 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142768e00(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142756690(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142757690(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142756690(table, table->entries, keyHash, key, value, extra)) {
        FUN_142768e00(table);
    }
}
}   // namespace f4m_142757690

// @f4 0x142757720
namespace f4m_142757720 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142768f10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142756840(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142757720(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142756840(table, table->entries, keyHash, key, value, extra)) {
        FUN_142768f10(table);
    }
}
}   // namespace f4m_142757720

// @f4 0x1427577b0
namespace f4m_1427577b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142769020(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142756a10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427577b0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142756a10(table, table->entries, keyHash, key, value, extra)) {
        FUN_142769020(table);
    }
}
}   // namespace f4m_1427577b0

// @f4 0x142757840
namespace f4m_142757840 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142769130(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142756c00(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142757840(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142756c00(table, table->entries, keyHash, key, value, extra)) {
        FUN_142769130(table);
    }
}
}   // namespace f4m_142757840

// @f4 0x1427578d0
namespace f4m_1427578d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142769240(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142756d60(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427578d0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142756d60(table, table->entries, keyHash, key, value, extra)) {
        FUN_142769240(table);
    }
}
}   // namespace f4m_1427578d0

// @f4 0x142757960
namespace f4m_142757960 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142769350(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142756f00(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142757960(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142756f00(table, table->entries, keyHash, key, value, extra)) {
        FUN_142769350(table);
    }
}
}   // namespace f4m_142757960

// @f4 0x1427579f0
namespace f4m_1427579f0 {
struct CacheEntry;
struct CacheValue;

struct CacheKey
{
    uint64_t value;
};

struct CacheTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;

    void FUN_1427579f0(const CacheKey& key, const CacheValue& value, bool& inserted);
};

void FUN_141b10830(uint32_t* hash, uint64_t value, uint32_t seed);
bool FUN_142757080(CacheTable* table, CacheEntry* entries, uint32_t hash,
                   const CacheKey& key, const CacheValue& value, bool& inserted);
void FUN_142769460(CacheTable* table);

inline uint32_t HashKey(const CacheKey& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key.value, 0);
    return hash;
}

void CacheTable::FUN_1427579f0(const CacheKey& key, const CacheValue& value, bool& inserted)
{
    uint32_t hash = HashKey(key);
    while (!FUN_142757080(this, entries, hash, key, value, inserted))
        FUN_142769460(this);
}
}   // namespace f4m_1427579f0

// @f4 0x142757a80
namespace f4m_142757a80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142769570(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142757270(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142757a80(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142757270(table, table->entries, keyHash, key, value, extra)) {
        FUN_142769570(table);
    }
}
}   // namespace f4m_142757a80

// @f4 0x142757b10
namespace f4m_142757b10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142769130(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427573e0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142757b10(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427573e0(table, table->entries, keyHash, key, value, extra)) {
        FUN_142769130(table);
    }
}
}   // namespace f4m_142757b10

// @f4 0x142757cc0
namespace f4m_142757cc0 {
void FUN_141b10d00(void* apThis);

void** FUN_142757cc0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_142757cc0

// @f4 0x142757d20
namespace f4m_142757d20 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142757d20(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142757d20

// @f4 0x142757d40
namespace f4m_142757d40 {
void FUN_141b10d00(void* apThis);

void** FUN_142757d40(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_142757d40

// @f4 0x142757d70
namespace f4m_142757d70 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_142757d70(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_142757d70

// @f4 0x142757dd0
namespace f4m_142757dd0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142757dd0: construct the array allocator and base, then return it.
void* FUN_142757dd0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757dd0

// @f4 0x142757df0
namespace f4m_142757df0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142757df0: construct the array allocator and base, then return it.
void* FUN_142757df0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757df0

// @f4 0x142757e10
namespace f4m_142757e10 {
// Constructs an object holding a BSTArrayBase subobject: clears the leading
// scalar fields, then runs the array's constructor and returns this.
void FUN_141b10d00(void* array);

struct Holder {
    void* field00;
    void* field08;
    uint32_t field10;
    uint32_t pad14;
    BSTArrayBase array18;
};

Holder* FUN_142757e10(Holder* self)
{
    self->field00 = nullptr;
    self->field08 = nullptr;
    self->field10 = 0;
    FUN_141b10d00(&self->array18);
    return self;
}
}   // namespace f4m_142757e10

// @f4 0x142757e40
namespace f4m_142757e40 {
struct ArrayStorage {
    void* data;
    uint32_t capacity;
};
struct ArraySize {
    uint32_t count;
};
struct Array {
    ArrayStorage storage;
    ArraySize size;
    Array* FUN_142757e40();
};

ArrayStorage* FUN_141b10fd0(ArrayStorage*);
ArraySize* FUN_141b10d00(ArraySize*);

Array* Array::FUN_142757e40()
{
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&size);
    return this;
}
}   // namespace f4m_142757e40

// @f4 0x142757e60
namespace f4m_142757e60 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142757e60: construct the array allocator and base, then return it.
void* FUN_142757e60(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757e60

// @f4 0x142757e80
namespace f4m_142757e80 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142757e80: construct the array allocator and base, then return it.
void* FUN_142757e80(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757e80

// @f4 0x142757ea0
namespace f4m_142757ea0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142757ea0: construct the array allocator and base, then return it.
void* FUN_142757ea0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757ea0

// @f4 0x142757ec0
namespace f4m_142757ec0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142757ec0: construct the array allocator and base, then return it.
void* FUN_142757ec0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757ec0

// @f4 0x142757ee0
namespace f4m_142757ee0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_142757ee0: construct the array allocator and base, then return it.
void* FUN_142757ee0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_142757ee0
