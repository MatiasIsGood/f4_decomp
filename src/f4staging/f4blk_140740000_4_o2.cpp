// src/f4staging/f4blk_140740000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140744100
namespace f4m_140744100 {
void FUN_140744620(void* self, void** value);

void FUN_140744100(void* self, void* value)
{
    void* saved = value;
    FUN_140744620((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140744100

// @f4 0x140744200
namespace f4m_140744200 {
extern "C" {
    void FUN_141b107a0(void* outHash, uint16_t key, int seed);
    bool FUN_1407447f0(void* tbl, void* entries, uint32_t hash, const uint16_t* keyPtr, const void* valPtr, void* outCreated);
    void FUN_140747b60(void* tbl);
}

struct Val_140744200 {
    uint8_t data[6];
};

struct Entry_140744200 {
    uint16_t key;
    Val_140744200 val;
    Entry_140744200* next;
};

struct Table_140744200 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744200* entries;

    void InsertOrGrow(const uint16_t& k, const Val_140744200& v)
    {
        uint32_t h;
        bool created;
        FUN_141b107a0(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_1407447f0(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_140747b60(this);
            } while (!FUN_1407447f0(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_140744200 {
    uint64_t pad0;
    Table_140744200 tbl;
};

struct DstWrap_140744200 {
    Outer_140744200* inner;
};

struct SrcTable_140744200 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744200* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x140744200
    void ForEachImpl_140744200(DstWrap_140744200* dst);
};

void SrcTable_140744200::ForEachImpl_140744200(DstWrap_140744200* dst)
{
    Entry_140744200* cur = NULL;
    Entry_140744200* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_140744200* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_140744200

// @f4 0x140744320
namespace f4m_140744320 {
extern "C" {
    void FUN_141b107a0(void* outHash, uint32_t key, int seed);
    bool FUN_1400345a0(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void FUN_1400363d0(void* tbl);
}

struct Entry_140744320 {
    uint32_t key;
    uint32_t val;
    Entry_140744320* next;
};

struct Table_140744320 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744320* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        FUN_141b107a0(&h, k, 0);
        uint32_t hh = h;
        if (!FUN_1400345a0(this, entries, hh, &k, &v, &created)) {
            do {
                FUN_1400363d0(this);
            } while (!FUN_1400345a0(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_140744320 {
    uint64_t pad0;
    Table_140744320 tbl;
};

struct DstWrap_140744320 {
    Outer_140744320* inner;
};


struct SrcTable_140744320 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_140744320* entries;

    // src: reasoned name
    void ScatterTable_CopyTo_140744320(DstWrap_140744320* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable_140744320::ScatterTable_CopyTo_140744320(DstWrap_140744320* dst)
{
    Entry_140744320* cur = NULL;
    Entry_140744320* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_140744320* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_140744320

// @f4 0x140744440
namespace f4m_140744440 {
struct EntryValue;
struct EntryVisitor;

struct Entry {
    uint32_t key;
    EntryValue* value;
    Entry* next;
};

struct EntryIterator {
    Entry* current;
    Entry* end;

    void SkipEmpty() {
        bool found = false;
        while (!found && current < end) {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance() {
        do {
            ++current;
        } while (current < end && !current->next);
    }
};

struct EntryTable {
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    EntryIterator Begin() const {
        EntryIterator iterator = { 0, 0 };
        if (entries) {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    Entry* End() const {
        return entries ? entries + capacity : 0;
    }

    void FUN_140744440(EntryVisitor* visitor);
};

extern uint32_t FUN_1407421b0(EntryVisitor* visitor, uint32_t key, EntryValue* value);

void EntryTable::FUN_140744440(EntryVisitor* visitor) {
    EntryIterator iterator = Begin();
    Entry* end = End();
    uint32_t status = 1;
    for (; iterator.current != end; iterator.Advance()) {
        if (status != 1)
            break;
        status = FUN_1407421b0(visitor, iterator.current->key, iterator.current->value);
    }
}
}   // namespace f4m_140744440

// @f4 0x1407444e0
namespace f4m_1407444e0 {
struct Entry
{
    uint16_t key;
    void* value;
    Entry* next;
};

struct Iterator
{
    const Entry* current;
    const Entry* limit;

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;

    Iterator Begin() const
    {
        Iterator iterator = {0, 0};
        if (entries)
        {
            iterator.current = entries;
            iterator.limit = entries + capacity;
            bool occupied = false;
            while (!occupied && iterator.current < iterator.limit)
            {
                if (iterator.current->next)
                {
                    occupied = true;
                }
                else
                {
                    ++iterator.current;
                }
            }
        }
        return iterator;
    }

    const Entry* End() const
    {
        const Entry* end = 0;
        if (entries)
        {
            end = entries + capacity;
        }
        return end;
    }
};

struct EntryCopyVisitor;
enum VisitResult
{
    Continue = 1
};

VisitResult FUN_140742300(EntryCopyVisitor* visitor, uint16_t key, void* const& value);

VisitResult FUN_1407444e0(const EntryTable* table, EntryCopyVisitor* visitor)
{
    Iterator iterator = table->Begin();
    const Entry* end = table->End();
    VisitResult result = Continue;
    for (; iterator.current != end && result == Continue; iterator.Advance())
    {
        result = FUN_140742300(visitor, iterator.current->key, iterator.current->value);
    }
    return result;
}
}   // namespace f4m_1407444e0

// @f4 0x140744580
namespace f4m_140744580 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_140741f90(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140744580(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_140741f90(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140744580

// @f4 0x140744620
namespace f4m_140744620 {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void FUN_141b107a0(int* result, uint32_t key, int flag);
bool FUN_1400a79b0(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void FUN_1400b3e50(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void FUN_140744620(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        FUN_141b107a0(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!FUN_1400a79b0(sub, sub->field_20, index, entry, entry, &out)) {
            FUN_1400b3e50(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace f4m_140744620

// @f4 0x140744730
namespace f4m_140744730 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140744730(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                fn(table, table + 2);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 16;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140744730

// @f4 0x1407447f0
namespace f4m_1407447f0 {
struct ScatterEntry_1407447f0 {
    uint16_t key;
    uint16_t value;
    ScatterEntry_1407447f0* next;

    void Set(const uint16_t& newKey, const uint16_t& newValue, ScatterEntry_1407447f0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1407447f0;
extern ScatterEntry_1407447f0* FUN_140747520(ScatterTable_1407447f0* table, ScatterEntry_1407447f0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1407447f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1407447f0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1407447f0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable_1407447f0::InsertEntry(ScatterEntry_1407447f0* entries, uint32_t hash, const uint16_t* key, const uint16_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1407447f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1407447f0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1407447f0* freeEntry = FUN_140747520(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1407447f0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1407447f0), entry, sizeof(ScatterEntry_1407447f0));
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
}   // namespace f4m_1407447f0

// @f4 0x140744980
namespace f4m_140744980 {
struct NiObj_140744980 {
    virtual ~NiObj_140744980();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140744980 {
    NiObj_140744980* ptr;

    __forceinline NiPtr_140744980& operator=(const NiPtr_140744980& other) {
        NiObj_140744980* old = ptr;
        NiObj_140744980* p = other.ptr;
        if (old != p) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140744980(const NiPtr_140744980& other) : ptr(other.ptr) {
        NiObj_140744980* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_140744980 {
    uint16_t key;
    NiPtr_140744980 value;
    ScatterEntry_140744980* next;
    ScatterEntry_140744980(const uint16_t& newKey, const NiPtr_140744980& newValue, ScatterEntry_140744980* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140744980;
extern ScatterEntry_140744980* FUN_140747570(ScatterTable_140744980* table, ScatterEntry_140744980* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140744980 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140744980* sentinel;
    bool SetAt(ScatterEntry_140744980* entries, uint32_t hash, const uint16_t* key, const NiPtr_140744980* value);
};

// src: PC_PDB_2019 0x140744980
bool ScatterTable_140744980::SetAt(ScatterEntry_140744980* entries, uint32_t hash, const uint16_t* key, const NiPtr_140744980* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140744980* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140744980(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140744980* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140744980* freeEntry = FUN_140747570(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140744980* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140744980(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140744980), entry, sizeof(ScatterEntry_140744980));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140744980(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140744980

// @f4 0x140744b50
namespace f4m_140744b50 {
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

extern HashEntry* FUN_1407475d0(HashTable* table, HashEntry* entries);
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
bool FUN_140744b50(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_1407475d0(table, entries);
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
}   // namespace f4m_140744b50

// @f4 0x140744cc0
namespace f4m_140744cc0 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" bool FUN_1407447f0(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_140747b60(void* self);

extern "C" void FUN_140744cc0(void* self, void* a, void* b, void* c)
{
    uint32_t local;
    FUN_141b107a0(&local, *reinterpret_cast<uint16_t*>(a), 0);
    uint32_t r14d = local;
    while (!FUN_1407447f0(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, a, b, c)) {
        FUN_140747b60(self);
    }
}
}   // namespace f4m_140744cc0

// @f4 0x140744d50
namespace f4m_140744d50 {
struct TableValue;
struct InsertPolicy;

struct ScatterEntry
{
    uint16_t key;
    TableValue* value;
    ScatterEntry* next;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool FUN_140744980(ScatterEntry* storage, uint32_t hash, const uint16_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void FUN_140747c70();
    bool FUN_140744d50(const uint16_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::FUN_140744d50(const uint16_t& key, const InsertPolicy& policy, TableValue* const& value)
{
    uint32_t hashResult;
    FUN_141b107a0(&hashResult, key, 0);
    const uint32_t hash = hashResult;

    bool inserted = FUN_140744980(buckets, hash, key, policy, value);
    while (!inserted)
    {
        FUN_140747c70();
        inserted = FUN_140744980(buckets, hash, key, policy, value);
    }
    return inserted;
}
}   // namespace f4m_140744d50

// @f4 0x140744de0
namespace f4m_140744de0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140744b50(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140747d80(Object* object);

// Retries an operation until it succeeds.
void FUN_140744de0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140744b50(object, object->field_20, value, id, arg, extra))
        FUN_140747d80(object);
}
}   // namespace f4m_140744de0

// @f4 0x140744e80
namespace f4m_140744e80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140744e80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140744e80

// @f4 0x140744ea0
namespace f4m_140744ea0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140744ea0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140744ea0
