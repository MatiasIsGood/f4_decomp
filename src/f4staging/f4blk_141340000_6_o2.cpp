// src/f4staging/f4blk_141340000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141346140
namespace f4m_141346140 {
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

extern "C" ScatterTableEntry* FUN_141347df0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141346140(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141346140(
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
                ScatterTableEntry* freeEntry = FUN_141347df0(this, entries);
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
}   // namespace f4m_141346140

// @f4 0x1413462b0
namespace f4m_1413462b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141345e60(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141348280(Object* object);

// Retries an operation until it succeeds.
void FUN_1413462b0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141345e60(object, object->field_20, value, id, arg, extra))
        FUN_141348280(object);
}
}   // namespace f4m_1413462b0

// @f4 0x141346340
namespace f4m_141346340 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141348390(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141345fd0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141346340(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141345fd0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141348390(table);
    }
}
}   // namespace f4m_141346340

// @f4 0x1413463d0
namespace f4m_1413463d0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1413484a0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141346140(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1413463d0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141346140(table, table->entries, keyHash, key, value, extra)) {
        FUN_1413484a0(table);
    }
}
}   // namespace f4m_1413463d0

// @f4 0x1413464f0
namespace f4m_1413464f0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1413464f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1413464f0

// @f4 0x141346560
namespace f4m_141346560 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_141346560(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_141346560(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_141346560

// @f4 0x1413465e0
namespace f4m_1413465e0 {
void FUN_141b41d70(void*);
void* FUN_1413465e0(void* apArg1, void* apArg2)
{
    FUN_141b41d70(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_1413465e0

// @f4 0x141346610
namespace f4m_141346610 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_141346610(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_141346610

// @f4 0x1413466a0
namespace f4m_1413466a0 {
// GameScript::ProfileCallQueryTranslator::ProfileCallQueryTranslator
// src: PC_PDB_2019 0x1413466a0

extern "C" const unsigned char DAT_142d90d58[];
extern "C" unsigned char DAT_145adcf70[];

namespace BSScript {

struct TypeInfo {
    union {
        int eRawType;
        void* pComplexTypeInfo;
    } uData;
};

struct Variable {
    Variable() {
        VarType.uData.pComplexTypeInfo = nullptr;
        VarType.uData.eRawType = 0;
        uiValue = 0;
    }

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

namespace Internal {

struct IFuncCallQuery {
    void* __vftable;
    unsigned int uiRefCount;
    char pad[4];
};

}  // namespace Internal
}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) {
        if (rhs.pPtr != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pPtr->uiRefCount));
    }

    T* pPtr;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* pData;
};

namespace GameScript {

struct ProfileCallQueryTranslator_vtbl;

class ProfileCallQueryTranslator {
public:
    ProfileCallQueryTranslator(const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& akQuery);

private:
    const ProfileCallQueryTranslator_vtbl* __vftable;
    BSTSmartPointer<BSScript::Internal::IFuncCallQuery> kQuery;
    bool bQueryCalled;
    BSScript::Variable kSelfVar;
    BSFixedString sScriptName;
    BSFixedString sStateName;
    BSFixedString sFunctionName;
};

ProfileCallQueryTranslator::ProfileCallQueryTranslator(
    const BSTSmartPointer<BSScript::Internal::IFuncCallQuery>& akQuery)
    : __vftable(reinterpret_cast<const ProfileCallQueryTranslator_vtbl*>(&DAT_142d90d58)),
      kQuery(akQuery),
      bQueryCalled(false),
      kSelfVar(),
      sScriptName(*(const BSFixedString*)DAT_145adcf70),
      sStateName(*(const BSFixedString*)DAT_145adcf70),
      sFunctionName(*(const BSFixedString*)DAT_145adcf70)
{
}

}  // namespace GameScript
}   // namespace f4m_1413466a0

// @f4 0x141346710
namespace f4m_141346710 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d90d20[];
void FUN_141b41d70(void*, void*);
void FUN_1426f0fb0(Object2*, void*, void*, void*);

void* FUN_141346710(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m0 = DAT_142d90d20;
    Object2* sub = (Object2*)&apArg1->m8;
    sub->m0 = 0;
    (*(int*)&sub->m0) = 0;
    (&sub->m8)[0] = 0;
    FUN_1426f0fb0(sub, apArg2, apArg3, apArg4);
    FUN_141b41d70(&apArg1->m18, apArg3);
    FUN_141b41d70(&apArg1->m20, apArg4);
    FUN_141b41d70(&apArg1->m28, apArg5);
    return apArg1;
}
}   // namespace f4m_141346710

// @f4 0x141346810
namespace f4m_141346810 {
struct PairedStringEntry {
    char data[0x10];
};

struct PairedStringArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b41e60(PairedStringEntry* entry);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys every element, frees the block and tears down the array
// src: reasoned name (BSTArray destructor)
void FUN_141346810(PairedStringArray* array)
{
    PairedStringEntry* entry = static_cast<PairedStringEntry*>(array->allocator.data);
    if (entry) {
        uint32_t count = array->base.size;
        if (count) {
            uint64_t remaining = count;
            do {
                FUN_141b41e60(entry);
                ++entry;
            } while (--remaining);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}
}   // namespace f4m_141346810

// @f4 0x141346960
namespace f4m_141346960 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1413480f0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141346960(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1413480f0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141346960

// @f4 0x141346a20
namespace f4m_141346a20 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_141348100(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_141346a20(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_141348100(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_141346a20

// @f4 0x141346af0
namespace f4m_141346af0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_141348110(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_141346af0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_141348110(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_141346af0

// @f4 0x141346cd0
namespace f4m_141346cd0 {
struct SharedResource
{
    virtual void Destroy(uint32_t deleteStorage);
    long referenceCount;
};

struct ResourceValue
{
    uint32_t type;
    uintptr_t payload;
};

struct StringHandle
{
    const char* text;
};

struct ResourceRecord
{
    uintptr_t unknown00;
    SharedResource* resource;
    uintptr_t unknown10;
    ResourceValue value;
    StringHandle name;
    StringHandle path;
    StringHandle category;
};

void FUN_141b41e60(StringHandle* string);
void FUN_1426f0960(ResourceValue* value);

void FUN_141346cd0(ResourceRecord* record)
{
    FUN_141b41e60(&record->category);
    FUN_141b41e60(&record->path);
    FUN_141b41e60(&record->name);
    FUN_1426f0960(&record->value);

    SharedResource* resource = record->resource;
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0)
        resource->Destroy(1);
}
}   // namespace f4m_141346cd0

// @f4 0x141346d30
namespace f4m_141346d30 {
void FUN_141b41e60(char*);
void FUN_1426f0960(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141346d30(char* p0)
{
    FUN_141b41e60((p0 + 0x28));
    FUN_141b41e60((p0 + 0x20));
    FUN_141b41e60((p0 + 0x18));
    FUN_1426f0960((p0 + 0x8));
}
}   // namespace f4m_141346d30

// @f4 0x141346f40
namespace f4m_141346f40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cf38f0(void*, void*, void*);

int FUN_141346f40(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_141cf38f0(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141346f40

// @f4 0x141346f90
namespace f4m_141346f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cf38f0(void*, void*, void*);

int FUN_141346f90(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_141cf38f0(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141346f90

// @f4 0x141346fe0
namespace f4m_141346fe0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cf38f0(void*, void*, void*);

int FUN_141346fe0(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_141cf38f0(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_141346fe0
