// src/f4staging/f4blk_140190000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x140194040
namespace f4m_140194040 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_140194040(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_140194040

// @f4 0x1401940b0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1401940b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1401940b0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1401940b0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140194170
namespace f4m_140194170 {
// FUN_140194170: clears a hash map. Every occupied entry is passed to a_visitor and unlinked.
// When a_release is set the entry block goes back to the pool. The free and good counts are
// reset to the remaining capacity.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct NameKey
{
    void* data;
};

struct NameEntry
{
    void* value;
    NameKey key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, NameKey* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void FUN_140194170(NameMap* a_map, EntryVisitor a_visitor, bool a_release)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_visitor(entry, &entry->key);
                entry->next = 0;
            }
            ++entry;
        }
        if (a_release) {
            NameEntry* block = a_map->entries;
            if (DAT_1438cce00.state != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace f4m_140194170

// @f4 0x140194230
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140194230 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140194230(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140194230
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401942f0
namespace f4m_1401942f0 {
struct HeldObject_1401942f0;
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry_1401942f0
{
    void* key;                      // 0x00
    HeldObject_1401942f0* value;    // 0x08
    HashEntry_1401942f0* next;      // 0x10
};

// The table: bucket array at 0x20.
struct HashTable_1401942f0
{
    int unk00;
    uint32_t count;      // 0x04
    uint32_t limit;      // 0x08
    uint32_t unk0C;      // 0x0C
    void* end;           // 0x10
    int unk18;
    HashEntry_1401942f0* buckets;   // 0x20
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140195e20(HeldObject_1401942f0* object, uint32_t flags);
void FUN_141b0f450(uint64_t*,int*);
void FUN_141b0f2e0(uint64_t*,OwnedObject*,int);

// Releases every node of the table and optionally frees its bucket array.
void FUN_1401942f0(HashTable_1401942f0* table, void* unused, bool freeBuckets)
{
    HashEntry_1401942f0* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                if (entry->value != 0)
                    FUN_140195e20(entry->value, 1);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeBuckets)
        {
            HashEntry_1401942f0* block = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_1401942f0

// @f4 0x140194400
namespace f4m_140194400 {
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

extern "C" ScatterTableEntry* FUN_140197160(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140194400(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140194400(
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
                ScatterTableEntry* freeEntry = FUN_140197160(this, entries);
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
}   // namespace f4m_140194400

// @f4 0x140194570
namespace f4m_140194570 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140197c90(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140194400(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140194570(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140194400(table, table->entries, keyHash, key, value, extra)) {
        FUN_140197c90(table);
    }
}
}   // namespace f4m_140194570

// @f4 0x1401946c0
namespace f4m_1401946c0 {
void FUN_140194880(void* apThis);

void* FUN_1401946c0(void* apThis)
{
	FUN_140194880(apThis);
	return apThis;
}
}   // namespace f4m_1401946c0

// @f4 0x140194720
namespace f4m_140194720 {
void FUN_140194880(void*);

void* FUN_140194720(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140194880(ptr);
    return apArg1;
}
}   // namespace f4m_140194720

// @f4 0x140194780
namespace f4m_140194780 {
void FUN_140194880(void*);

void* FUN_140194780(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140194880(ptr);
    return apArg1;
}
}   // namespace f4m_140194780

// @f4 0x1401947a0
namespace f4m_1401947a0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1401947a0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1401947a0

// @f4 0x140194820
namespace f4m_140194820 {
void FUN_140194880(void* apThis);

void* FUN_140194820(void* apThis)
{
	FUN_140194880(apThis);
	return apThis;
}
}   // namespace f4m_140194820

// @f4 0x140194880
namespace f4m_140194880 {
extern char DAT_1436d8ca4;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_140194880(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d8ca4;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140194880

// @f4 0x140194ab0
namespace f4m_140194ab0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint64_t unknown018;
    uint64_t unknown020;
    uint32_t unknown028;
};

void FUN_141b6cfb0(Object* object);

Object* FUN_140194ab0(Object* object)
{
    FUN_141b6cfb0(object);
    object->unknown018 = 0;
    object->unknown020 = 0;
    object->unknown028 = 0;
    return object;
}
}   // namespace f4m_140194ab0

// @f4 0x140194bf0
namespace f4m_140194bf0 {
// src: PC_PDB_2019 type information
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);  // src: PC_PDB_2019 0x141b41d70

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 type information
enum ENUM_LOD_MULT : int;

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType(const ArgsType& arOther)
                : eLODFadeMult(arOther.eLODFadeMult), uiLoadLevel(arOther.uiLoadLevel),
                  bPrepareAfterLoad(arOther.bPrepareAfterLoad), bFaceGenModel(arOther.bFaceGenModel),
                  bUseErrorMarker(arOther.bUseErrorMarker), bPerformProcess(arOther.bPerformProcess),
                  bCreateFadeNode(arOther.bCreateFadeNode), bLoadTextures(arOther.bLoadTextures)
            {
            }

            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

// src: PC_PDB_2019 type information
namespace BSResource
{
    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            CArgs(BSFixedString&& aNameText, const typename Traits::ArgsType& arUserArgs);

            typename Traits::ArgsType UserArgs;
            BSFixedString NameText;
        };
    };

    // src: PC_PDB_2019 0x140194bf0
    template <>
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs::CArgs(
        BSFixedString&& aNameText, const BSModelDB::DBTraits::ArgsType& arUserArgs)
        : UserArgs(arUserArgs), NameText(aNameText)
    {
    }
}
}   // namespace f4m_140194bf0

// @f4 0x140194c80
namespace f4m_140194c80 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* data;
};

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;

        ArgsType(const ArgsType& other)
            : eLODFadeMult(other.eLODFadeMult)
            , uiLoadLevel(other.uiLoadLevel)
            , bPrepareAfterLoad(other.bPrepareAfterLoad)
            , bFaceGenModel(other.bFaceGenModel)
            , bUseErrorMarker(other.bUseErrorMarker)
            , bPerformProcess(other.bPerformProcess)
            , bCreateFadeNode(other.bCreateFadeNode)
            , bLoadTextures(other.bLoadTextures)
        {
        }
    };
};
}

namespace BSResource
{
template <class T>
class EntryDB
{
};

template <class TDBTraits, class TEntryDB>
class EntryDBTraits
{
public:
    struct CArgs
    {
        CArgs(const CArgs& arRhs);

        BSModelDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
}

// src: PC_PDB_2019 0x140194c80
BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs::CArgs(const CArgs& arRhs)
    : UserArgs(arRhs.UserArgs)
    , NameText(arRhs.NameText)
{
}
}   // namespace f4m_140194c80

// @f4 0x140194d10
namespace f4m_140194d10 {
// src: PC_PDB_2019 0x140194d10


// Constructor: it builds the shared member at +0x08, clears a pointer-sized member, then constructs
// the array member (element count, then heap allocator).  Neither BSTArrayBase constructor is
// declared in include/BSTArray.h yet, so both are called by placeholder, as that header asks.

void FUN_141b41ca0(void* apThis);   // constructor of the member at +0x08

struct MemberCtor_140194d10
{
	void FUN_141b41ca0();
	void* m_pData;      // +0x00
	MemberCtor_140194d10() { FUN_141b41ca0(); }
};

struct ArrayCountCtor_140194d10
{
	void FUN_141b10fd0();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor_140194d10() { FUN_141b10fd0(); }
};

struct HeapCtor_140194d10
{
	void FUN_141b10d00();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor_140194d10() { FUN_141b10d00(); }
};

struct ArrayPair_140194d10
{
	ArrayCountCtor_140194d10 m_count;   // +0x00
	HeapCtor_140194d10       m_alloc;   // +0x10
};

class C_140194d10
{
public:
	C_140194d10();

	unsigned char m_auPad00[0x08];
	MemberCtor_140194d10 m_m08;        // +0x08
	unsigned long long    m_q10;       // +0x10
	ArrayPair_140194d10   m_arr;       // +0x18
};

C_140194d10::C_140194d10()
	: m_q10(0)
{
}
}   // namespace f4m_140194d10

// @f4 0x140194d70
namespace f4m_140194d70 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void FUN_141b41e40(uint8_t* destination, uint8_t* source);

Object* FUN_140194d70(Object* destination, Object* source)
{
    destination->unknown000 = source->unknown000;
    source->unknown000 = 0;
    FUN_141b41e40(destination->unknown008, source->unknown008);
    destination->unknown010 = source->unknown010;
    source->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace f4m_140194d70

// @f4 0x140194dc0
namespace f4m_140194dc0 {
void FUN_141b41e40(void* object, void* context);

struct Object
{
    void* unknown000;
    uint8_t unknown008[0x8];
    int unknown010;
};

Object* FUN_140194dc0(Object* object, void** source, void* context)
{
    object->unknown000 = *source;
    *source = nullptr;
    FUN_141b41e40(&object->unknown008, context);
    object->unknown010 = -1;
    return object;
}
}   // namespace f4m_140194dc0

// @f4 0x140194e50
namespace f4m_140194e50 {
// A resource location that names a loose file on disk: the vtable, a flag,
// the file name string and two trailing fields.  src: RTTI
// (??_7LooseFileLocation@BSResource@@6B@)
struct LooseFileLocation
{
    void* vtable;       // 0x00
    uint8_t flag08;     // 0x08
    uint8_t pad09[7];
    void* name;         // 0x10 (BSFixedString)
    uint32_t flags18;   // 0x18
    uint8_t flag1c;     // 0x1c
};

extern "C" void* DAT_142c5bbd8[];  // src: RTTI - LooseFileLocation vtable

// Constructs a BSFixedString from a character string.
// src: symbol (??0BSFixedString@@QEAA@PEBD@Z)
extern "C" void FUN_141b41d40(void* string, const char* text);

// Builds a loose-file location for the given path.
extern "C" void* FUN_140194e50(LooseFileLocation* self, const char* path)
{
    self->flag08 = 0;
    self->vtable = DAT_142c5bbd8;
    FUN_141b41d40(&self->name, path);
    self->flags18 = 0x10000;
    self->flag1c = 0;
    return self;
}
}   // namespace f4m_140194e50

// @f4 0x140194e90
namespace f4m_140194e90 {
extern "C" {
    void* FUN_141b7cd40(void* param1, uint32_t param2, const char* param3, const char* param4);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_33;
    uint64_t unk_field_34;
};

TargetObject* FUN_140194e90(TargetObject* self, void* param2) {
    const char* mesh_path = "meshes\\";
    void* result = FUN_141b7cd40(self, 0x104, (const char*)param2, mesh_path);
    ((TargetObject*)self)->unk_field_33 = result;
    return self;
}
}   // namespace f4m_140194e90

// @f4 0x140194fd0
namespace f4m_140194fd0 {
void FUN_142825230(void* apThis);

void* FUN_140194fd0(void* apThis)
{
	FUN_142825230(apThis);
	return apThis;
}
}   // namespace f4m_140194fd0

// @f4 0x140194ff0
namespace f4m_140194ff0 {
struct RefBase_140194ff0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140194ff0 { RefBase_140194ff0* obj; };

struct ScrapArr_140194ff0 {
    Elem_140194ff0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140194ff0();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140194ff0::FUN_140194ff0() {
    Elem_140194ff0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140194ff0
