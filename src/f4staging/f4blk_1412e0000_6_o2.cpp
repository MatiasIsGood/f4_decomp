// src/f4staging/f4blk_1412e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1412e6000
namespace f4m_1412e6000 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetUniqueID  // src: modding community (Buffout 4 PDB)
    void FUN_140097c20(uint16_t& uniqueID, uint32_t& baseID);
};

namespace GameScript {
namespace {
struct FindBaseObjVisitor;
}
}

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

namespace GameScript {
namespace {
// Finds the base object of the stack with one unique id.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindBaseObjVisitor {
    BSContainer::ForEachResult operator()(ExtraDataList* extra)
    {
        uint16_t id = 0;
        uint32_t baseID = 0;
        extra->FUN_140097c20(id, baseID);
        if (id == uniqueID) {
            found = candidate;
        }
        return found == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESForm* found;
    TESForm* candidate;  // src: reasoned (+0x8)
    uint16_t uniqueID;   // src: reasoned (+0x10)
};
}
}

// Calls the functor on the extra data of each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GameScript::FindBaseObjVisitor>(GameScript::FindBaseObjVisitor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(stack->extra);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1412e6000

// @f4 0x1412e6080
namespace f4m_1412e6080 {
// src: PC_PDB_2019 0x1412e6080
// BGSInventoryItem::ForEachExtraList<GameScript::`anonymous namespace'::FindRefrObjVisitor>

namespace BSContainer { enum ForEachResult { kContinue = 1, kBreak = 0 }; }

class TESObjectREFR;
template <unsigned B, unsigned S> class BSUntypedPointerHandle { public: unsigned int bits; };
template <class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle { public: H h; };

class ExtraDataList {
public:
    void GetUniqueID(unsigned short& aId, unsigned int& aUniqueId) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle(void) const;
};

struct SmartPtr_14000ac90 { void* m_p; };
bool ResolveHandle_14000ac90(unsigned int const* aHandle, SmartPtr_14000ac90& aOut);

class RefCounted { public: void** m_vtable; volatile long m_refCount; };
class TESObjectREFR_impl { public: char m_pad[0x20]; RefCounted m_refCounted; };

class BGSInventoryItemStack {
public:
    char m_pad0[0x10];
    BGSInventoryItemStack* m_next;
    ExtraDataList* m_extra;
};
class BGSInventoryItem {
public:
    void* pObject;
    BGSInventoryItemStack* spStackData;
};

class FindRefrObjVisitor {
public:
    void* m_refr;
    int m_count;
    unsigned short m_key;
};

// src: PC_PDB_2019 0x1412e6080
BSContainer::ForEachResult FUN_1412e6080(BGSInventoryItem const* this_, FindRefrObjVisitor& arFunctor)
{
    BGSInventoryItemStack* stack = this_->spStackData;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    int zero = 0;

    while (stack)
    {
        ExtraDataList* extra = stack->m_extra;
        unsigned short id = (unsigned short)zero;
        unsigned int unique = (unsigned int)zero;
        extra->GetUniqueID(id, unique);
        if (id == arFunctor.m_key)
        {
            SmartPtr_14000ac90 sp;
            unsigned int const* ph = (unsigned int const*)&extra->GetOriginalReferenceHandle();
            sp.m_p = 0;
            ResolveHandle_14000ac90(ph, sp);
            void* found = sp.m_p;
            arFunctor.m_count = zero;
            arFunctor.m_refr = found;
            if (found)
            {
                RefCounted* rc = &((TESObjectREFR_impl*)found)->m_refCounted;
                long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
                if (((prev - 1) & 0x3ff) == 0)
                    ((void (*)(RefCounted*))rc->m_vtable[1])(rc);
            }
        }
        result = (BSContainer::ForEachResult)arFunctor.m_count;
        stack = stack->m_next;
        if (result == BSContainer::kContinue)
            continue;
        break;
    }
    return result;
}
}   // namespace f4m_1412e6080

// @f4 0x1412e6320
namespace f4m_1412e6320 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_1412e6320(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1412e6320

// @f4 0x1412e6390
namespace f4m_1412e6390 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t count;
    uint32_t capacity;
    HashEntry* entries;
    HashEntry* end;

    void Find(HashEntry*& found, HashEntry* buckets, uint32_t hash, const uint64_t& key) const
    {
        found = 0;
        if (buckets)
        {
            HashEntry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
    }

    bool FUN_1412e6390(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint8_t& value) const;
};

bool HashTable::FUN_1412e6390(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint8_t& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1412e6390

// @f4 0x1412e6400
namespace f4m_1412e6400 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_1412e6400(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1412e6400

// @f4 0x1412e64c0
namespace f4m_1412e64c0 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Hash map bucket: key, value, then the chain link (null when the bucket is unused).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header (BSTHashMap layout).
struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t good;        // 0x0c
    MapEntry* sentinel;   // 0x10
    uint64_t allocator;   // 0x18
    MapEntry* entries;    // 0x20
};

// Destroys one entry's key and value.
typedef void (*EntryDestructor)(MapEntry* entry, uint64_t* value);

// Clears the map: destroys every used bucket, optionally frees the bucket block, and resets the counts.
void FUN_1412e64c0(HashMap* map, EntryDestructor destroy, bool freeEntries)
{
    MapEntry* entry = map->entries;
    if (entry)
    {
        uint32_t remaining = map->capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                destroy(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeEntries)
        {
            GameHeapFree(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->good = map->capacity;
}
}   // namespace f4m_1412e64c0

// @f4 0x1412e6580
namespace f4m_1412e6580 {
struct MemoryManager;
struct EntryOwner;
struct EntryKey;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_1412e7130(EntryOwner* owner, EntryKey* key, uint8_t value);

struct TableEntry
{
    EntryKey* key;
    uint8_t value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

inline void FreeEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_1412e6580(EntryTable* table, EntryOwner* owner, bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_1412e7130(owner, entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (releaseStorage)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_1412e6580

// @f4 0x1412e6640
namespace f4m_1412e6640 {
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

extern HashEntry* FUN_1412e7b20(HashTable* table, HashEntry* entries);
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
bool FUN_1412e6640(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_1412e7b20(table, entries);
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
}   // namespace f4m_1412e6640

// @f4 0x1412e67b0
namespace f4m_1412e67b0 {
struct HashEntry
{
    uint64_t key;
    uint8_t value;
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

extern HashEntry* FUN_1412e7b80(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uint8_t* value)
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
bool FUN_1412e67b0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint8_t* value)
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
                HashEntry* freeEntry = FUN_1412e7b80(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1412e67b0

// @f4 0x1412e6920
namespace f4m_1412e6920 {
bool FUN_1412e6640(void* table, void* pTable, unsigned int hash, void* aKey, void* aValue, void* previousValue); // src: PDB 1.10.155 (SetAt)
void FUN_1412e7e40(void* table); // src: PDB 1.10.155 (Rehash)
void FUN_141b10830(unsigned int* crc, unsigned __int64 key, int seed); // src: PDB 1.10.155 (BSCRC32::GenerateCRC)

struct ScatterTable
{
    char reserved[0x20];
    void* pTable;

    // BSTScatterTableBase::SetAtImpl  // src: PDB 1.10.155
    bool FUN_1412e6920(unsigned __int64* aKey, unsigned int* aValue, void* previousValue);
};

bool ScatterTable::FUN_1412e6920(unsigned __int64* aKey, unsigned int* aValue, void* previousValue)
{
    unsigned int crc;
    FUN_141b10830(&crc, *aKey, 0);
    unsigned int hash = crc;
    bool inserted = FUN_1412e6640(this, pTable, hash, aKey, aValue, previousValue);
    while (!inserted)
    {
        FUN_1412e7e40(this);
        inserted = FUN_1412e6640(this, pTable, hash, aKey, aValue, previousValue);
    }
    return inserted;
}
}   // namespace f4m_1412e6920

// @f4 0x1412e69b0
namespace f4m_1412e69b0 {
// Scatter table base: the table pointer lives at offset 0x20. // src: PDB 1.10.155
struct BSTScatterTableBase {
    char reserved[0x20];
    void* pTable; // src: PDB 1.10.155
};

extern "C" {
void FUN_141b10830(unsigned int* out, unsigned __int64 key, int seed);
bool FUN_1412e67b0(void* table, void* pTable, unsigned int crc, void* key, bool* value, void* previousValue);
void FUN_1412e7f50(void* table);
}

// BSTScatterTableBase::SetAtImpl // src: PDB 1.10.155
bool FUN_1412e69b0(BSTScatterTableBase* table, unsigned __int64* aKey, bool* aValue, void* arPreviousValue)
{
    unsigned int crc;
    FUN_141b10830(&crc, *aKey, 0);
    unsigned int hash = crc;

    bool result = FUN_1412e67b0(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    while (!result) {
        FUN_1412e7f50(table);
        result = FUN_1412e67b0(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace f4m_1412e69b0

// @f4 0x1412e6a50
namespace f4m_1412e6a50 {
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
RecordArray* FUN_1412e6a50(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1412e6a50

// @f4 0x1412e6d20
namespace f4m_1412e6d20 {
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

void FUN_1412e7d30(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1412e6d20(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1412e7d30(entry, &entry->owner);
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
}   // namespace f4m_1412e6d20

// @f4 0x1412e6f30
namespace f4m_1412e6f30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412e6f30(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint16_t value2 = *reinterpret_cast<uint16_t*>(arg0);
        uint16_t value3 = *reinterpret_cast<uint16_t*>((value1 + 0x8C));
        if (value3 == value2) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0x8));
            if (value1 != value4) {
                long value5 = _InterlockedIncrement(reinterpret_cast<long*>((value1 + 0x8)));
                *reinterpret_cast<char**>((arg0 + 0x8)) = value1;
                if (value4 != 0) {
                    long value6 = _InterlockedDecrement(reinterpret_cast<long*>((value4 + 0x8)));
                    if (value6 == 0) {
                        char* value7 = *reinterpret_cast<char**>(value4);
                        (*reinterpret_cast<void (***)(char*, uint32_t, char*)>(value4))[0](value4, 1, value1);
                    }
                }
            }
        }
    }
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x8));
    bool value14 = value13 == 0;
    return value14;
}
}   // namespace f4m_1412e6f30

// @f4 0x1412e6f90
namespace f4m_1412e6f90 {
void FUN_1412e6080(void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412e6f90(char* p0, void* p1)
{
    FUN_1412e6080(p1, p0);
    uint32_t v2 = *reinterpret_cast<uint32_t*>((p0 + 0x8));
    return v2;
}
}   // namespace f4m_1412e6f90
