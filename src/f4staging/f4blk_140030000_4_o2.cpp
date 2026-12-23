// src/f4staging/f4blk_140030000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x140034060
namespace f4m_140034060 {
struct SearchValue
{
    uint32_t value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint32_t count;
};

int FUN_140034060(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        uint32_t* entries;
        if (object->unknown000 & 0x80000000)
            entries = (uint32_t*)&object->data;
        else
            entries = (uint32_t*)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_140034060

// @f4 0x1400340c0
namespace f4m_1400340c0 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int FUN_1400340c0(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_1400340c0

// @f4 0x140034120
namespace f4m_140034120 {
struct SearchArray
{
    uint8_t unknown000[8];
    void** entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140034120(SearchArray* array, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = startIndex; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140034120

// @f4 0x140034170
namespace f4m_140034170 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_140034170(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140034170

// @f4 0x1400341c0
namespace f4m_1400341c0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// class key unknown (no RTTI)
class SubGraphData {
public:
    uint8_t bytes[0x70];
};

// src: RTTI (class key)
class IRaceSubGraphDataFunctor {
public:
    virtual BSContainer::ForEachResult operator()(SubGraphData& item) = 0;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<SubGraphData, BSTArrayHeapAllocator>
template <>
class BSTArray<SubGraphData, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

// Calls functor on each item until it asks to stop; returns its last answer.  src: modding community (Buffout 4 PDB)
template <>
BSContainer::ForEachResult BSTArray<SubGraphData, BSTArrayHeapAllocator>::ForEach<IRaceSubGraphDataFunctor>(IRaceSubGraphDataFunctor& functor)
{
    SubGraphData* last = 0;
    SubGraphData* it = 0;
    if (size) {
        it = static_cast<SubGraphData*>(data);
        last = it + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1400341c0

// @f4 0x140034390
namespace f4m_140034390 {
struct RecordBucket {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint8_t metadata[0x1c];
};

struct RecordVisitor {
    virtual uint32_t Visit(void* record) = 0;
};

// src: Fallout 4 1.10.163 x64
void VisitRecordBuckets(RecordBucket* buckets, RecordVisitor** visitor)
{
    uint32_t result = 1;
    for (uint32_t bucket = 0; bucket < 10; ++bucket) {
        if (result != 1)
            break;

        RecordBucket& current = buckets[bucket];
        for (uint32_t index = 0; index < current.array.size; ++index) {
            if (result != 1)
                break;

            result = (*visitor)->Visit(
                static_cast<uint8_t*>(current.allocator.data) +
                static_cast<size_t>(index) * 0x70);
        }
    }
}
}   // namespace f4m_140034390

// @f4 0x140034460
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140034460 {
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

void FUN_140034460(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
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
}   // namespace f4m_140034460
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140034520
namespace f4m_140034520 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1400333c0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140033510(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140034520(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1400333c0(list, key, 0, last);
            if (found != 0) {
                FUN_140033510(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140033510(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140034520

// @f4 0x1400345a0
namespace f4m_1400345a0 {
struct HashEntry
{
    uint32_t key;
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

extern HashEntry* FUN_1400360a0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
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
bool FUN_1400345a0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_1400360a0(table, entries);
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
}   // namespace f4m_1400345a0

// @f4 0x140034710
namespace f4m_140034710 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1400345a0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1400363d0(Object* object);

// Retries an operation until it succeeds.
void FUN_140034710(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1400345a0(object, object->field_20, value, id, arg, extra))
        FUN_1400363d0(object);
}
}   // namespace f4m_140034710

// @f4 0x1400347a0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400347a0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400347a0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400347a0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140034810
namespace f4m_140034810 {
extern "C" void FUN_141b10d00(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* FUN_140034810(S* self)
{
    self->size = 0x80000000;
    FUN_141b10d00(&self->field10);
    return self;
}
}   // namespace f4m_140034810

// @f4 0x140034840
namespace f4m_140034840 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140034840(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140034840

// @f4 0x140034860
namespace f4m_140034860 {
class Unknown140034860Item;

// The allocator of a BSTSmallArray with 8 bytes of local storage: the top bit of the capacity says the items sit in
// the local storage.  src: RTTI (BSTSmallArrayHeapAllocator<8>)
struct Unknown140034860Allocator {
    uint32_t capacity;
    union {
        void* data;
        Unknown140034860Item* local;
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140034860Functor {
    const void* const* vtable;
    Unknown140034860Allocator* allocator;
};

void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10d50(BSTArrayBase* base, Unknown140034860Functor& functor, uint32_t count, uint32_t itemSize);

// A position in an Unknown140034860Array.
struct Unknown140034860Iterator {
    explicit Unknown140034860Iterator(Unknown140034860Item** item) : item(item) {}
    Unknown140034860Item**& Get() { return item; }
    Unknown140034860Item*& operator*() const { return *item; }
    Unknown140034860Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140034860Iterator& other) const { return item != other.item; }

    Unknown140034860Item** item;
};

// A BSTSmallArray<Unknown140034860Item*, 1>.
struct Unknown140034860Array {
    Unknown140034860Array(const Unknown140034860Array& other);

    Unknown140034860Item** Data() const
    {
        Unknown140034860Item** items;
        if (allocator.capacity & 0x80000000) {
            items = const_cast<Unknown140034860Item**>(&allocator.local);
        } else {
            items = static_cast<Unknown140034860Item**>(allocator.data);
        }
        return items;
    }
    Unknown140034860Iterator begin() const
    {
        Unknown140034860Item** first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return Unknown140034860Iterator(first);
    }
    Unknown140034860Iterator end() const
    {
        Unknown140034860Item** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140034860Iterator(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140034860Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, 8);
    }

    void Push(Unknown140034860Item* const& item)
    {
        Unknown140034860Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown140034860Item*(item);
        }
    }

    Unknown140034860Allocator allocator;
    BSTArrayBase base;
};

// Copies other: starts on the local storage, reserves other's count and appends each of its items.
Unknown140034860Array::Unknown140034860Array(const Unknown140034860Array& other)
{
    allocator.capacity = 0x80000000;
    FUN_141b10d00(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_140034860

// @f4 0x140034980
namespace f4m_140034980 {
extern "C" void FUN_141b10d00(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* FUN_140034980(S* self)
{
    self->size = 0x80000000;
    FUN_141b10d00(&self->field10);
    return self;
}
}   // namespace f4m_140034980

// @f4 0x1400349b0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1400349b0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1400349b0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1400349b0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140034a20
namespace f4m_140034a20 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140034a20(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140034a20

// @f4 0x140034a40
namespace f4m_140034a40 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140034a40(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140034a40

// @f4 0x140034c40
namespace f4m_140034c40 {
extern "C" void FUN_141b10d00(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* FUN_140034c40(S* self)
{
    self->size = 0x80000000;
    FUN_141b10d00(&self->field10);
    return self;
}
}   // namespace f4m_140034c40

// @f4 0x140034c70
namespace f4m_140034c70 {
extern "C" void FUN_140034860(void*);
struct S { char b[8]; };
S* FUN_140034c70(S* self)
{
    FUN_140034860(self);
    return self;
}
}   // namespace f4m_140034c70

// @f4 0x140034c90
namespace f4m_140034c90 {
extern "C" void FUN_141b10d00(void*);
struct S { uint32_t size; char pad4[0xc]; char field10; };
S* FUN_140034c90(S* self)
{
    self->size = 0x80000000;
    FUN_141b10d00(&self->field10);
    return self;
}
}   // namespace f4m_140034c90

// @f4 0x140034d20
namespace f4m_140034d20 {
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);
struct S { char b10[0x10]; char f10; char b11[7]; char f18; char b19[0xf]; char f28; };

S* FUN_140034d20(S* self)
{
    char* sub = (char*)self + 0x10;
    FUN_141b10fd0(sub - 0x10);
    FUN_141b10d00(sub);
    FUN_141b10fd0(&self->f18);
    FUN_141b10d00(&self->f28);
    return self;
}
}   // namespace f4m_140034d20

// @f4 0x140034d60
namespace f4m_140034d60 {
struct BGSKeyword;  // BGSKeyword
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSKeyword*, BSScrapArrayAllocator>
struct BGSKeywordPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140034d60();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSKeywordPtrArrayScrap::FUN_140034d60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140034d60

// @f4 0x140034d90
namespace f4m_140034d90 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_140034d90(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_140034d90

// @f4 0x140034dd0
namespace f4m_140034dd0 {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140034dd0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UintArray::FUN_140034dd0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140034dd0

// @f4 0x140034e10
namespace f4m_140034e10 {
// The small container stored either inline or on the heap.  src: reasoned name
struct InlineContainer {
    uint64_t unknown00;
};

// The owning object: the storage flag, the container slot and the trailing
// member destroyed last.  src: reasoned name
struct StorageOwner {
    uint32_t flags;      // 0x00
    uint32_t pad04;      // 0x04
    void* storage;       // 0x08
    uint32_t field10;    // 0x10
};

extern "C" void FUN_141b11be0(StorageOwner* owner);
extern "C" int32_t FUN_141b10fc0(void* member);

// Destroys the inline-or-heap container and the trailing member.  src: reasoned name
int32_t StorageOwner_dtor(StorageOwner* owner)
{
    InlineContainer* container = (owner->flags & 0x80000000) != 0
                                     ? (InlineContainer*)&owner->storage
                                     : (InlineContainer*)owner->storage;
    if (container != 0) {
        FUN_141b11be0(owner);
        owner->field10 = 0;
    }
    return FUN_141b10fc0(&owner->field10);
}
}   // namespace f4m_140034e10

// @f4 0x140034e50
namespace f4m_140034e50 {
extern "C" void FUN_141b114b0(void*);
extern "C" void FUN_141b10fc0(void*);
struct S { char pad00[8]; void* field08; char pad10[8]; uint32_t field18; };
void FUN_140034e50(S* self)
{
    if (self->field08) {
        FUN_141b114b0(self);
        self->field18 = 0;
    }
    return FUN_141b10fc0(&self->field18);
}
}   // namespace f4m_140034e50

// @f4 0x140034e80
namespace f4m_140034e80 {
extern "C" void FUN_140035ce0(void*, void*, uint32_t);
extern "C" void FUN_141b10fc0(void*);
extern "C" void FUN_141b11250(void*);
struct S { BSTArrayHeapAllocator allocator; uint32_t count; };
void FUN_140034e80(S* self)
{
    if (self->allocator.data) {
        uint32_t n = self->count;
        FUN_140035ce0(self, nullptr, n);
        self->allocator.Deallocate();
        self->count = 0;
    }
    FUN_141b10fc0(&self->count);
    return FUN_141b11250(self);
}
}   // namespace f4m_140034e80

// @f4 0x140034ec0
namespace f4m_140034ec0 {
// RaceSubGraphData (512 bytes)
struct RaceSubGraphData {
    // RaceSubGraphData::~RaceSubGraphData  // src: modding community (Buffout 4 PDB)
    void FUN_140031830();

    uint8_t bytes[512];
};
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<RaceSubGraphData, BSTArrayHeapAllocator>
struct RaceSubGraphDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140034ec0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: destroys every item, frees the block, then runs the base destructors.
void RaceSubGraphDataArray::FUN_140034ec0()
{
    if (data) {
        RaceSubGraphData* items = static_cast<RaceSubGraphData*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].FUN_140031830();
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140034ec0

// @f4 0x140034fd0
namespace f4m_140034fd0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct Key {
    uint32_t value;
};

struct Entry {
    uint32_t field_00;
    Key key;
    void* item;
};

struct CountPair {
    uint32_t used;
    uint32_t field_08;
};

struct EntryTable {
    uint32_t field_00;
    CountPair counts;
    uint32_t field_0c;
    uint32_t field_10;
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    Entry* entries;
};

void FUN_1400362b0(Entry* entry, Key* key);

// Releases every entry's item, frees the entry block and resets the counters.
void FUN_140034fd0(EntryTable* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t count = table->counts.used;
        if (count != 0) {
            do {
                --count;
                if (entry->item) {
                    FUN_1400362b0(entry, &entry->key);
                    entry->item = 0;
                }
                ++entry;
            } while (count != 0);
        }
        void* memory = table->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->counts.used = 0;
        table->counts.field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace f4m_140034fd0
