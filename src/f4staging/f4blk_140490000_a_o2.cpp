// src/f4staging/f4blk_140490000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x14049a130
namespace f4m_14049a130 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_14049d070(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool FUN_14049a130(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14049d070(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14049a130

// @f4 0x14049a420
namespace f4m_14049a420 {
// The object the lookup runs on.  src: reasoned name
struct LookupOwner {
    uint8_t m_pad00[0x20];
    void* m_field20;  // +0x20
};

// Computes a value from a key.  src: reasoned name
extern "C" void FUN_141b107a0(uint32_t* value, int32_t key, int32_t flag);
// Attempts the lookup with the computed value.  src: reasoned name
extern "C" int32_t FUN_14049a2a0(void* self, void* field20, uint32_t value,
                                 int32_t* key, void* a3, void* a4);
// Advances the owner's state between attempts.  src: reasoned name
extern "C" void FUN_14049d810(void* self);

// Retries the lookup until it succeeds and reports whether it matched exactly.
// src: reasoned name
bool LookupWithRetry(LookupOwner* self, int32_t* key, void* a3, void* a4)
{
    uint32_t computed;
    FUN_141b107a0(&computed, *key, 0);
    uint32_t value = computed;

    int32_t result = FUN_14049a2a0(self, self->m_field20, value, key, a3, a4);
    while (result == 0) {
        FUN_14049d810(self);
        result = FUN_14049a2a0(self, self->m_field20, value, key, a3, a4);
    }

    return result == 1;
}
}   // namespace f4m_14049a420

// @f4 0x14049a4c0
namespace f4m_14049a4c0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140499e50(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14049d920(Object* object);

// Retries an operation until it succeeds.
void FUN_14049a4c0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140499e50(object, object->field_20, value, id, arg, extra))
        FUN_14049d920(object);
}
}   // namespace f4m_14049a4c0

// @f4 0x14049a550
namespace f4m_14049a550 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140499fc0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_14049da30(Object* object);

// Retries an operation until it succeeds.
void FUN_14049a550(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140499fc0(object, object->field_20, value, id, arg, extra))
        FUN_14049da30(object);
}
}   // namespace f4m_14049a550

// @f4 0x14049a5e0
namespace f4m_14049a5e0 {
struct ScriptEntry;
struct ScriptValue;
struct InsertOptions;

struct ScriptTable
{
    uint32_t capacityMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScriptEntry* chainEnd;
    void* allocator;
    ScriptEntry* entries;
};

void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
bool FUN_14049a130(ScriptTable* table, ScriptEntry* entries, uint32_t hash,
                   const uint32_t* key, const InsertOptions* options, ScriptValue* const* value);
void FUN_14049db40(ScriptTable* table);

inline uint32_t HashKey(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14049a5e0(ScriptTable* table, const uint32_t* key,
                   const InsertOptions* options, ScriptValue* const* value)
{
    const uint32_t hash = HashKey(*key);
    while (!FUN_14049a130(table, table->entries, hash, key, options, value))
    {
        FUN_14049db40(table);
    }
}
}   // namespace f4m_14049a5e0

// @f4 0x14049a670
namespace f4m_14049a670 {
struct Obj {
    void* f0;
    void* f8;
    uint32_t f10;
    uint8_t unknown14[4];
    BSTArrayBase base;
};
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14049d380(Obj* self, int a2, int a3);
// Zero-initializes the object, constructs its array base, and configures it.
Obj* FUN_14049a670(Obj* self, int a2, int a3)
{
    self->f0 = 0;
    self->f8 = 0;
    self->f10 = 0;
    FUN_141b10d00(&self->base);
    FUN_14049d380(self, a2, a3);
    return self;
}
}   // namespace f4m_14049a670

// @f4 0x14049a6c0
namespace f4m_14049a6c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a6c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a6c0* FUN_14049a6c0();
};

extern void FUN_141b10d00(void*);

Cls14049a6c0* Cls14049a6c0::FUN_14049a6c0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14049a6c0

// @f4 0x14049a6f0
namespace f4m_14049a6f0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a6f0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a6f0* FUN_14049a6f0();
};

extern void FUN_141b10d00(void*);

Cls14049a6f0* Cls14049a6f0::FUN_14049a6f0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14049a6f0

// @f4 0x14049a720
namespace f4m_14049a720 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_14049d380(Object* object, uint32_t count, uint32_t flags);

Object* FUN_14049a720(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_14049d380(object, count, flags);
    return object;
}
}   // namespace f4m_14049a720

// @f4 0x14049a770
namespace f4m_14049a770 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a770 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a770* FUN_14049a770();
};

extern void FUN_141b10d00(void*);

Cls14049a770* Cls14049a770::FUN_14049a770()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14049a770

// @f4 0x14049a7a0
namespace f4m_14049a7a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14049a7a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls14049a7a0* FUN_14049a7a0();
};

extern void FUN_141b10d00(void*);

Cls14049a7a0* Cls14049a7a0::FUN_14049a7a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_14049a7a0

// @f4 0x14049a7d0
namespace f4m_14049a7d0 {
void FUN_14049a9d0(void* apThis);

void* FUN_14049a7d0(void* apThis)
{
	FUN_14049a9d0(apThis);
	return apThis;
}
}   // namespace f4m_14049a7d0

// @f4 0x14049a850
namespace f4m_14049a850 {
void FUN_14049a9d0(void*);

void* FUN_14049a850(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14049a9d0(ptr);
    return apArg1;
}
}   // namespace f4m_14049a850

// @f4 0x14049a8d0
namespace f4m_14049a8d0 {
void FUN_14049a9d0(void*);

void* FUN_14049a8d0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_14049a9d0(ptr);
    return apArg1;
}
}   // namespace f4m_14049a8d0

// @f4 0x14049a950
namespace f4m_14049a950 {
void FUN_14049a9d0(void* apThis);

void* FUN_14049a950(void* apThis)
{
	FUN_14049a9d0(apThis);
	return apThis;
}
}   // namespace f4m_14049a950

// @f4 0x14049a9d0
namespace f4m_14049a9d0 {
extern char DAT_1436eb460;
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
Table* FUN_14049a9d0(Table* table, uint32_t requested)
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
    table->field_10 = &DAT_1436eb460;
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
}   // namespace f4m_14049a9d0

// @f4 0x14049acf0
namespace f4m_14049acf0 {
class TESForm;
class TESWorldSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESWorldSpace, 74>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(74, this);
}
}   // namespace f4m_14049acf0

// @f4 0x14049ad30
namespace f4m_14049ad30 {
class TESFile;
class TESWorldSpace
{
public:
    struct OFFSET_DATA;
};
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEAVTESFile@@PEAUOFFSET_DATA@TESWorldSpace@@@@6B@)
template <>
NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<TESFile*, TESWorldSpace::OFFSET_DATA*> >, TESFile*, TESWorldSpace::OFFSET_DATA*>(hashSize)
{
}
}   // namespace f4m_14049ad30

// @f4 0x14049ad90
namespace f4m_14049ad90 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142c8a8d8;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_14049ad90(unsigned int buckets_);
};

MapStub *MapStub::FUN_14049ad90(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142c8a8d8;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_14049ad90

// @f4 0x14049af10
namespace f4m_14049af10 {
struct Anonymous_namespace_WorldSkyCellSaveData;  // `anonymous_namespace'::WorldSkyCellSaveData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::WorldSkyCellSaveData, BSScrapArrayAllocator>
struct Anonymous_namespace_WorldSkyCellSaveDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14049af10();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_WorldSkyCellSaveDataArrayScrap::FUN_14049af10()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14049af10

// @f4 0x14049af40
namespace f4m_14049af40 {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_14049af40();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NiPoint3ArrayScrap::FUN_14049af40()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_14049af40

// @f4 0x14049af70
namespace f4m_14049af70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14049af70();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14049af70()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14049af70

// @f4 0x14049afa0
namespace f4m_14049afa0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14049afa0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14049afa0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14049afa0
