// src/f4staging/f4blk_142840000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142848080
namespace f4m_142848080 {
struct Entry_142848080 {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry_142848080* next;
};

struct Iter_142848080 {
    Entry_142848080* cur;
    Entry_142848080* end;

    Iter_142848080(Entry_142848080* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_142848080 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_142848080* entries;

    Iter_142848080 Begin() const {
        return Iter_142848080(entries, cap);
    }

    Entry_142848080* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40_142848080 {
    uint8_t raw[0x28];
};

struct Holder_142848080 {
    uint8_t pad00[0x78];
    Elem40_142848080* arr;
};

struct Visitor_142848080 {
    Holder_142848080* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall FUN_142846f10(void* ctx, uint64_t key, Elem40_142848080* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse_142848080(Table_142848080* table, Visitor_142848080* vis) {
    Iter_142848080 it = table->Begin();
    Entry_142848080* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40_142848080* arr = vis->holder->arr;
        uint64_t k = it.cur->key;
        cont = FUN_142846f10(vis->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_142848080

// @f4 0x142848130
namespace f4m_142848130 {
struct Visitor;
uint32_t FUN_142846a60(Visitor* visitor, void* key, uint32_t value);

// One slot of the map: the key, its value and the chain link, which is null while the slot is free.
struct MapEntry {
    void* key;
    uint32_t value;
    MapEntry* next;
};

// Walks the used slots of a map.
struct MapIterator {
    MapIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    MapIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    MapEntry* entry;
    MapEntry* end;
};

// Scatter table from pointers to numbers.  src: modding community (BSTScatterTable layout)
struct PointerMap {
    void FUN_142848130(Visitor* visitor);

    MapIterator begin()
    {
        MapIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    MapEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    MapEntry* sentinel;
    uint64_t unk18;
    MapEntry* entries;
};

// Passes every key and value of the map to the visitor until it answers something other than 1 (go on).
void PointerMap::FUN_142848130(Visitor* visitor)
{
    MapIterator it = begin();
    MapEntry* last = end();
    uint32_t result = 1;
    for (; it.entry != last && result == 1; ++it) {
        result = FUN_142846a60(visitor, it.entry->key, it.entry->value);
    }
}
}   // namespace f4m_142848130

// @f4 0x1428481d0
namespace f4m_1428481d0 {
// FUN_1428481d0 - name unknown (accepted placeholder, Q9).
// Iterates a sparse table of entries, invoking the callback for each occupied one.

extern "C" int FUN_1428473f0(void* a, void* b, uint64_t c);

struct Entry {
    uint64_t object;
    uint32_t index;
    uint32_t unk0c;
    uint64_t handle;
};

struct Table {
    uint32_t unk00;
    uint32_t count;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

struct Context {
    void* provider;
    void* sink;
};

void FUN_1428481d0(Table* table, Context* ctx)
{
    Entry* begin = table->entries;
    Entry* it = nullptr;
    Entry* scanEnd = nullptr;
    if (begin)
    {
        it = begin;
        scanEnd = begin + table->count;
        while (it < scanEnd && (it->handle == 0 ? (++it, true) : false))
        {
        }
    }

    Entry* loopEnd = nullptr;
    if (begin)
        loopEnd = begin + table->count;

    int keepGoing = 1;
    if (it == loopEnd)
        goto finished;

process:
    if (keepGoing != 1)
        goto finished;
    {
        uint64_t object = it->object;
        uint64_t base = *(uint64_t*)((char*)ctx->provider + 0x78);
        keepGoing = FUN_1428473f0(ctx->sink, (void*)object, base + (uint64_t)it->index * 40);
    }

    do
    {
        ++it;
    } while (it < scanEnd && it->handle == 0);

    if (it != loopEnd)
        goto process;

finished:
    ;
}
}   // namespace f4m_1428481d0

// @f4 0x1428483a0
namespace f4m_1428483a0 {
struct Entry_1428483a0 {
    uint64_t key;
    uint32_t val;
    uint32_t padVal;
    Entry_1428483a0* next;
};

struct Iter_1428483a0 {
    Entry_1428483a0* cur;
    Entry_1428483a0* end;

    Iter_1428483a0(Entry_1428483a0* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table_1428483a0 {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry_1428483a0* entries;

    Iter_1428483a0 Begin() const {
        return Iter_1428483a0(entries, cap);
    }

    Entry_1428483a0* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Elem40_1428483a0 {
    uint8_t raw[0x28];
};

struct Holder_1428483a0 {
    uint8_t pad00[0x78];
    Elem40_1428483a0* arr;
};

struct Visitor_1428483a0 {
    Holder_1428483a0* holder;
    void* ctx;
};

extern "C" uint32_t __fastcall FUN_142846710(void* ctx, uint64_t key, Elem40_1428483a0* elem);

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: reasoned name
void Traverse_1428483a0(Table_1428483a0* table, Visitor_1428483a0* vis) {
    Iter_1428483a0 it = table->Begin();
    Entry_1428483a0* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        Elem40_1428483a0* arr = vis->holder->arr;
        uint64_t k = it.cur->key;
        cont = FUN_142846710(vis->ctx, k, arr + it.cur->val);
        it.Advance();
    }
}
}   // namespace f4m_1428483a0

// @f4 0x142848450
namespace f4m_142848450 {
struct Pair_142848450 {
    void* object;
    void* argument;
};
struct Object_142848450 {
    char pad00[0x20];
    char member[1];  // 20
};
void* FUN_1428483a0(void* member, Pair_142848450* pair);

// Calls FUN_1428483a0 on the member at +0x20 with the object and argument as a pair.
void* FUN_142848450(Object_142848450* object, void* argument)
{
    Pair_142848450 pair;
    pair.object = object;
    pair.argument = argument;
    return FUN_1428483a0(object->member, &pair);
}
}   // namespace f4m_142848450

// @f4 0x142848480
namespace f4m_142848480 {
struct Pair_142848480 {
    void* object;
    void* argument;
};
struct Object_142848480 {
    char pad00[0x20];
    char member[1];  // 20
};
void* FUN_142848080(void* member, Pair_142848480* pair);

// Calls FUN_142848080 on the member at +0x20 with the object and argument as a pair.
void* FUN_142848480(Object_142848480* object, void* argument)
{
    Pair_142848480 pair;
    pair.object = object;
    pair.argument = argument;
    return FUN_142848080(object->member, &pair);
}
}   // namespace f4m_142848480

// @f4 0x1428484b0
namespace f4m_1428484b0 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x50];
    char member[1];  // 50
};
void* FUN_142847fd0(void* member, Pair_1428484b0* pair);

// Calls FUN_142847fd0 on the member at +0x50 with the object and argument as a pair.
void* FUN_1428484b0(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return FUN_142847fd0(object->member, &pair);
}
}   // namespace f4m_1428484b0

// @f4 0x1428484e0
namespace f4m_1428484e0 {
struct Pair_1428484e0 {
    void* object;
    void* argument;
};
struct Object_1428484e0 {
    char pad00[0x50];
    char member[1];  // 50
};
void* FUN_1428481d0(void* member, Pair_1428484e0* pair);

// Calls FUN_1428481d0 on the member at +0x50 with the object and argument as a pair.
void* FUN_1428484e0(Object_1428484e0* object, void* argument)
{
    Pair_1428484e0 pair;
    pair.object = object;
    pair.argument = argument;
    return FUN_1428481d0(object->member, &pair);
}
}   // namespace f4m_1428484e0

// @f4 0x142848510
namespace f4m_142848510 {
struct Pair_1428484b0 {
    void* object;
    void* argument;
};
struct Object_1428484b0 {
    char pad00[0x50];
    char member[1];  // 50
};
void* FUN_142848280(void* member, Pair_1428484b0* pair);

// Calls FUN_142848280 on the member at +0x50 with the object and argument as a pair.
void* FUN_142848510(Object_1428484b0* object, void* argument)
{
    Pair_1428484b0 pair;
    pair.object = object;
    pair.argument = argument;
    return FUN_142848280(object->member, &pair);
}
}   // namespace f4m_142848510

// @f4 0x142848540
namespace f4m_142848540 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool FUN_142848540(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_142848540

// @f4 0x1428485b0
namespace f4m_1428485b0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1428485b0
{
    void* key;                      // 0x00
    uint32_t value;                 // 0x08
    uint32_t unk0c;
    MapEntry_1428485b0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1428485b0
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_1428485b0* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_1428485b0;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_142846500(EntryOwner_1428485b0* owner, void* key, uint32_t value);
void FUN_141b0f450(uint64_t* global, int* flag);
struct OwnedObject;
void FUN_141b0f2e0(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void FUN_1428485b0(HashMap_1428485b0* map, EntryOwner_1428485b0* owner, bool freeBuckets)
{
    MapEntry_1428485b0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_142846500(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1428485b0

// @f4 0x142848670
namespace f4m_142848670 {
// src: reasoned name unknown; kept as the placeholder (BSTScatterTableBase<...TriShape*, unsigned int...>::KillTable).
// Empties a TriShape -> id table, releasing each key through the renderer when the owner asks for it, and frees
// the storage when requested.

namespace BSGraphics
{
    class TriShape;
}

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend struct Table142848670;
};

extern MemoryManager DAT_1438cc980;   // the engine memory manager
extern unsigned int DAT_1438cce00;    // its initialisation state

class Renderer142848670
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void ReleaseTriShape(BSGraphics::TriShape* apShape);
};

extern Renderer142848670* DAT_145c08f08;

struct Owner142848670
{
    uint8_t unk00[0xa8];
    bool bReleaseShapes;
};

// The KillTable functor (a lambda capturing its owner).
struct Killer142848670
{
    void operator()(BSGraphics::TriShape* apKey, unsigned int) const
    {
        if (pOwner->bReleaseShapes)
            DAT_145c08f08->ReleaseTriShape(apKey);
    }

    Owner142848670* pOwner;
};

struct Entry142848670
{
    BSGraphics::TriShape* key;
    unsigned int value;
    Entry142848670* pNext;
};

struct Table142848670
{
    static void Free(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMemory, false);
    }

    void FUN_142848670(Killer142848670& aFunctor, bool abFreeMemory);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* unk10;
    Entry142848670* pSentinel;
    Entry142848670* pTable;
};

void Table142848670::FUN_142848670(Killer142848670& aFunctor, bool abFreeMemory)
{
    Entry142848670* entry = pTable;
    if (entry)
    {
        uint32_t remaining = uiSize;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            Free(pTable);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace f4m_142848670

// @f4 0x142848740
namespace f4m_142848740 {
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

extern HashEntry* FUN_1428497a0(HashTable* table, HashEntry* entries);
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
bool FUN_142848740(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_1428497a0(table, entries);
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
}   // namespace f4m_142848740

// @f4 0x1428488b0
namespace f4m_1428488b0 {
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

extern HashEntry* FUN_142849800(HashTable* table, HashEntry* entries);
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
bool FUN_1428488b0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_142849800(table, entries);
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
}   // namespace f4m_1428488b0

// @f4 0x142848a20
namespace f4m_142848a20 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142849a10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142848740(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142848a20(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142848740(table, table->entries, keyHash, key, value, extra)) {
        FUN_142849a10(table);
    }
}
}   // namespace f4m_142848a20

// @f4 0x142848ab0
namespace f4m_142848ab0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142849b20(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1428488b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142848ab0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1428488b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_142849b20(table);
    }
}
}   // namespace f4m_142848ab0

// @f4 0x142848b50
namespace f4m_142848b50 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c6b140[];
extern void FUN_141b114f0(void*);
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeAlignedArrayFor60ByteEntries(uint8_t* fields, uint32_t count) {
    FUN_141b114f0(fields);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c6b140, fields};
    FUN_141b10d50(entries, callback, count, 0x60);
    return fields;
}
}   // namespace f4m_142848b50

// @f4 0x142848bb0
namespace f4m_142848bb0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b114f0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142848bb0(RecordArray* self)
{
    FUN_141b114f0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142848bb0

// @f4 0x142848d40
namespace f4m_142848d40 {
void FUN_141b10fc0(void* base);
void FUN_141b11790(void* allocator);
void FUN_141b11720(void* allocator);

// src: REASONED; Releases the array storage and bases.
void FUN_142848d40(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        FUN_141b11720(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x10);
    FUN_141b11790(array);
}
}   // namespace f4m_142848d40

// @f4 0x142848f40
namespace f4m_142848f40 {
// The block of a BSTArray whose allocator is not identified yet (its free and destructor are 0x141b11720 / 0x141b11790).
struct PooledArrayAllocator142848f40 {
    void* data;
    uint32_t capacity;
};

// A heap-allocated BSTArray owned through the global pool (twin of 0x140831990 with another allocator type).
struct PooledArray142848f40 {
    PooledArrayAllocator142848f40 allocator;
    BSTArrayBase count;
};

void FUN_141b11720(PooledArrayAllocator142848f40* allocator);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b11790(PooledArrayAllocator142848f40* allocator);
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor of a pooled array)
PooledArray142848f40* DestroyPooledArray_142848f40(PooledArray142848f40* array, uint32_t flags)
{
    if (array->allocator.data) {
        FUN_141b11720(&array->allocator);
        array->count.size = 0;
    }
    FUN_141b10fc0(&array->count);
    FUN_141b11790(&array->allocator);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, array, 0);
    }
    return array;
}
}   // namespace f4m_142848f40

// @f4 0x142848fc0
namespace f4m_142848fc0 {
extern const unsigned char DAT_143097de8[];  // BSPackedCombinedSharedGeomDataExtra vftable  // src: RTTI
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned DAT_1438cce00;               // MemoryManager initFence

// BSPackedCombinedSharedGeomDataExtra  // src: PDB 1.10.155
struct BSPackedCombinedSharedGeomDataExtra
{
    const unsigned char* vftable;  // +0
    char pad[0xb0 - 8];
    void* pGeomDataIDA;            // +0xb0
};

extern void FUN_141b0f450(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void FUN_142843260(void* self);                           // ~BSPackedCombinedGeomDataExtra  // src: PDB 1.10.155

// BSPackedCombinedSharedGeomDataExtra::`scalar deleting destructor'  // src: PDB 1.10.155
BSPackedCombinedSharedGeomDataExtra* FUN_142848fc0(BSPackedCombinedSharedGeomDataExtra* self, int flags)
{
    void* pGeomDataIDA = self->pGeomDataIDA;
    self->vftable = DAT_143097de8;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, pGeomDataIDA, false);
    FUN_142843260(self);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_142848fc0
