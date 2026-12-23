// src/f4staging/f4blk_140cf0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140cf6000
namespace f4m_140cf6000 {
struct FixedStr_140cf6000 { void* pData; };
extern "C" {
void FUN_141b41d70(FixedStr_140cf6000* dst, const FixedStr_140cf6000* src);
void FUN_141b41ed0(FixedStr_140cf6000* dst, const FixedStr_140cf6000* src);
}

struct ScatterEntry_140cf6000;
extern "C" void FUN_140cf9430(ScatterEntry_140cf6000* dst, ScatterEntry_140cf6000* next, const uint32_t* key, const FixedStr_140cf6000* value);

struct ScatterEntry_140cf6000 {
    uint32_t key;
    FixedStr_140cf6000 value;
    ScatterEntry_140cf6000* next;
    __forceinline ScatterEntry_140cf6000(ScatterEntry_140cf6000* nextEntry, const uint32_t& newKey, const FixedStr_140cf6000& newValue) {
        key = newKey;
        FUN_141b41d70(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140cf6000;
extern ScatterEntry_140cf6000* FUN_140cfa430(ScatterTable_140cf6000* table, ScatterEntry_140cf6000* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140cf6000 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cf6000* sentinel;
    bool SetAt(ScatterEntry_140cf6000* entries, uint32_t hash, const uint32_t* key, const FixedStr_140cf6000* value);
};

// src: PC_PDB_2019 0x140cf6000
bool ScatterTable_140cf6000::SetAt(ScatterEntry_140cf6000* entries, uint32_t hash, const uint32_t* key, const FixedStr_140cf6000* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cf6000* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cf6000(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cf6000* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141b41ed0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cf6000* freeEntry = FUN_140cfa430(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140cf6000* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140cf9430(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cf6000), entry, sizeof(ScatterEntry_140cf6000));
                        home->next = freeEntry;
                        FUN_140cf9430(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cf6000

// @f4 0x140cf6170
namespace f4m_140cf6170 {
struct ScatterEntry_140cf6170 {
    uint64_t key;
    ScatterEntry_140cf6170* next;

    ScatterEntry_140cf6170(const uint64_t& newKey, ScatterEntry_140cf6170* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140cf6170;
extern ScatterEntry_140cf6170* FUN_140cfa490(ScatterTable_140cf6170* table, ScatterEntry_140cf6170* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140cf6170 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cf6170* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140cf6170* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140cf6170::InsertEntry(ScatterEntry_140cf6170* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cf6170* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cf6170(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cf6170* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140cf6170* freeEntry = FUN_140cfa490(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140cf6170* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140cf6170(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cf6170), entry, sizeof(ScatterEntry_140cf6170));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140cf6170(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cf6170

// @f4 0x140cf62a0
namespace f4m_140cf62a0 {
struct ValObj_140cf62a0 {
    uint64_t data;
};

extern "C" {
void FUN_141b41d70(ValObj_140cf62a0* dst, const ValObj_140cf62a0* src);
void FUN_141b41ed0(ValObj_140cf62a0* dst, const ValObj_140cf62a0* src);
}

struct ScatterEntry_140cf62a0;
extern "C" void FUN_140cf9490(ScatterEntry_140cf62a0* dst, ScatterEntry_140cf62a0* next, const uint64_t* key, const ValObj_140cf62a0* value);

struct ScatterEntry_140cf62a0 {
    uint64_t key;
    ValObj_140cf62a0 value;
    ScatterEntry_140cf62a0* next;

    ScatterEntry_140cf62a0(ScatterEntry_140cf62a0* nextEntry, const uint64_t& newKey, const ValObj_140cf62a0& newValue) {
        key = newKey;
        FUN_141b41d70(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140cf62a0;
extern ScatterEntry_140cf62a0* FUN_140cfa4e0(ScatterTable_140cf62a0* table, ScatterEntry_140cf62a0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140cf62a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cf62a0* sentinel;
    bool SetAt(ScatterEntry_140cf62a0* entries, uint32_t hash, const uint64_t* key, const ValObj_140cf62a0* value);
};

// src: PC_PDB_2019 0x140cf62a0
bool ScatterTable_140cf62a0::SetAt(ScatterEntry_140cf62a0* entries, uint32_t hash, const uint64_t* key, const ValObj_140cf62a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cf62a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cf62a0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cf62a0* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141b41ed0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cf62a0* freeEntry = FUN_140cfa4e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140cf62a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140cf9490(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cf62a0), entry, sizeof(ScatterEntry_140cf62a0));
                        home->next = freeEntry;
                        FUN_140cf9490(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cf62a0

// @f4 0x140cf6410
namespace f4m_140cf6410 {
struct FixedStr_140cf6410 { void* pData; };
extern "C" {
void FUN_141b41d70(FixedStr_140cf6410* dst, const FixedStr_140cf6410* src);

}

struct ScatterEntry_140cf6410;
extern "C" void FUN_140cf9430(ScatterEntry_140cf6410* dst, ScatterEntry_140cf6410* next, const uint32_t* key, const FixedStr_140cf6410* value);

struct ScatterEntry_140cf6410 {
    uint32_t key;
    FixedStr_140cf6410 value;
    ScatterEntry_140cf6410* next;
    __forceinline ScatterEntry_140cf6410(ScatterEntry_140cf6410* nextEntry, const uint32_t& newKey, const FixedStr_140cf6410& newValue) {
        key = newKey;
        FUN_141b41d70(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140cf6410;
extern ScatterEntry_140cf6410* FUN_140cfa430(ScatterTable_140cf6410* table, ScatterEntry_140cf6410* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140cf6410 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cf6410* sentinel;
    int SetAtIfNotPresent(ScatterEntry_140cf6410* entries, uint32_t hash, const uint32_t* key, const FixedStr_140cf6410* value);
};

// src: PC_PDB_2019 0x140cf6410
int ScatterTable_140cf6410::SetAtIfNotPresent(ScatterEntry_140cf6410* entries, uint32_t hash, const uint32_t* key, const FixedStr_140cf6410* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_140cf6410* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140cf6410(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140cf6410* cur = entry;
            do {
                if (cur->key == *key) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140cf6410* freeEntry = FUN_140cfa430(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140cf6410* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140cf9430(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140cf6410), entry, sizeof(ScatterEntry_140cf6410));
                        home->next = freeEntry;
                        FUN_140cf9430(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cf6410

// @f4 0x140cf6570
namespace f4m_140cf6570 {
struct Table_140cf6570
{
    char pad0[0x20];
    void* entries;      // 0x20
};
void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
int FUN_140cf6410(Table_140cf6570* table, void* entries, uint32_t hash, uint32_t* key, void* a, void* b);
void FUN_140cfb730(Table_140cf6570* table);
bool FUN_140cf6570(Table_140cf6570* table, uint32_t* key, void* a, void* b)
{
    uint32_t hashValue;
    FUN_141b107a0(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    int result = FUN_140cf6410(table, table->entries, hash, key, a, b);
    while (result == 0)
    {
        FUN_140cfb730(table);
        result = FUN_140cf6410(table, table->entries, hash, key, a, b);
    }
    return result == 1;
}
}   // namespace f4m_140cf6570

// @f4 0x140cf6610
namespace f4m_140cf6610 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140cf6000(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cfb730(Object* object);

// Retries an operation until it succeeds.
void FUN_140cf6610(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140cf6000(object, object->field_20, value, id, arg, extra))
        FUN_140cfb730(object);
}
}   // namespace f4m_140cf6610

// @f4 0x140cf66a0
namespace f4m_140cf66a0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140cfb840(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140cf6170(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140cf66a0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140cf6170(table, table->entries, keyHash, key, value, extra)) {
        FUN_140cfb840(table);
    }
}
}   // namespace f4m_140cf66a0

// @f4 0x140cf6730
namespace f4m_140cf6730 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140cfb950(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140cf62a0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140cf6730(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140cf62a0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140cfb950(table);
    }
}
}   // namespace f4m_140cf6730

// @f4 0x140cf67c0
namespace f4m_140cf67c0 {
class SortedArray;
class SortedObject;
typedef int (*EntryCompare)(const SortedObject* left, const SortedObject* right);

extern int32_t FUN_140cf51f0(const SortedArray* entries, SortedObject* const& entry, EntryCompare compare);
extern void FUN_140cfa950(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t FUN_140cf67c0(SortedArray* entries, SortedObject* const& entry, EntryCompare compare)
{
    const int32_t index = FUN_140cf51f0(entries, entry, compare);
    if (index != -1)
        FUN_140cfa950(entries, index, entry);
    return index;
}
}   // namespace f4m_140cf67c0

// @f4 0x140cf6c80
namespace f4m_140cf6c80 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSStringT<char,-1,DynamicMemoryManagementPol>>: a BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSScrapArrayAllocator>.
class BSStringTChar1DynamicMemoryManagementPolScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSStringTChar1DynamicMemoryManagementPolScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSStringTChar1DynamicMemoryManagementPolScrapArray* BSStringTChar1DynamicMemoryManagementPolScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
    return this;
}
}   // namespace f4m_140cf6c80

// @f4 0x140cf6cf0
namespace f4m_140cf6cf0 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140cf6cf0 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140cf6cf0* FUN_140cf6cf0(Rec140cf6cf0* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140cf6cf0

// @f4 0x140cf6d20
namespace f4m_140cf6d20 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140cf6d20 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140cf6d20* FUN_140cf6d20(Rec140cf6d20* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140cf6d20

// @f4 0x140cf6d50
namespace f4m_140cf6d50 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140cf6d50(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140cf6d50

// @f4 0x140cf6d70
namespace f4m_140cf6d70 {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

void FUN_141b10d50(ArrayBase_FUN_141b10d00* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

class ScrapArray_140cf6d70 : public BSScrapArrayAllocator
{
public:
    ScrapArray_140cf6d70(uint32_t count);

    ArrayBase_FUN_141b10d00 base;   // 0x18
};

ScrapArray_140cf6d70::ScrapArray_140cf6d70(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(&base, functor, count, 0x10);
}
}   // namespace f4m_140cf6d70

// @f4 0x140cf6de0
namespace f4m_140cf6de0 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140cf6de0 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140cf6de0* FUN_140cf6de0(Rec140cf6de0* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140cf6de0

// @f4 0x140cf6e10
namespace f4m_140cf6e10 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140cf6e10 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140cf6e10* FUN_140cf6e10(Rec140cf6e10* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140cf6e10

// @f4 0x140cf6ed0
namespace f4m_140cf6ed0 {
void FUN_140cf7410(char*);
extern char DAT_142d37ce8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140cf6ed0(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d37ce8;
    if ((arg0 + 0x80) != 0) {
        FUN_140cf7410((arg0 + 0x80));
        *reinterpret_cast<char**>((arg0 + 0x680)) = (arg0 + 0x80);
        return arg0;
    }
    *reinterpret_cast<char**>((arg0 + 0x680)) = 0;
    return arg0;
}
}   // namespace f4m_140cf6ed0
