// src/f4staging/f4blk_140620000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x140625060
namespace f4m_140625060 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_141b42850(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_140625060(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b42850(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_140625060

// @f4 0x1406250d0
namespace f4m_1406250d0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_141b41ed0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1406250d0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b41ed0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1406250d0

// @f4 0x140625140
namespace f4m_140625140 {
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
bool FUN_140625140(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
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
}   // namespace f4m_140625140

// @f4 0x1406251b0
namespace f4m_1406251b0 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

    bool FUN_1406251b0(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint32_t& value) const;
};

bool HashTable::FUN_1406251b0(HashEntry* buckets, uint32_t hash, const uint64_t& key, uint32_t& value) const
{
    HashEntry* entry;
    Find(entry, buckets, hash, key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1406251b0

// @f4 0x1406252b0
namespace f4m_1406252b0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESActorBase : public TESForm
{
public:
    virtual ~TESActorBase();
};

TESForm* FUN_140152c90(unsigned int aFormID);

bool FUN_1406252b0(TESActorBase** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = FUN_140152c90(aFormID);
        *apSlot = dynamic_cast<TESActorBase*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1406252b0

// @f4 0x140625330
namespace f4m_140625330 {
class TESTopicInfo : public TESForm
{
};

struct TESFile;

TESFile* FUN_140153690(const TESForm* form, int32_t fileIndex);
void FUN_1401549f0(uint32_t* formID, TESFile* file);
TESForm* FUN_140152c90(uint32_t formID);

struct TopicInfoReference
{
    union
    {
        uint32_t formID;
        TESTopicInfo* topic;
    };

    bool FUN_140625330(uint32_t* resolvedID, const TESForm* source);
};

bool TopicInfoReference::FUN_140625330(uint32_t* resolvedID, const TESForm* source)
{
    const uint32_t id = formID;
    *resolvedID = id;
    if (!id || !source)
        return true;

    TESFile* file = FUN_140153690(source, -1);
    FUN_1401549f0(resolvedID, file);
    TESTopicInfo* resolvedTopic = dynamic_cast<TESTopicInfo*>(FUN_140152c90(*resolvedID));
    const bool resolved = resolvedTopic ? true : false;
    topic = resolvedTopic;
    return resolved;
}
}   // namespace f4m_140625330

// @f4 0x1406253b0
namespace f4m_1406253b0 {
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

void FUN_1406253b0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1406253b0

// @f4 0x140625470
namespace f4m_140625470 {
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

void FUN_140625470(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140625470

// @f4 0x140625530
namespace f4m_140625530 {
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

void FUN_140625530(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140625530

// @f4 0x1406255f0
namespace f4m_1406255f0 {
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

void FUN_1406255f0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1406255f0

// @f4 0x1406256b0
namespace f4m_1406256b0 {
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

void FUN_1406256b0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_1406256b0

// @f4 0x140625770
namespace f4m_140625770 {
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

void FUN_140625770(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140625770

// @f4 0x140625830
namespace f4m_140625830 {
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

void FUN_140625830(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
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
}   // namespace f4m_140625830

// @f4 0x1406258f0
namespace f4m_1406258f0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct HashMapValue_1406258f0 {
    uint64_t data;
};

void FUN_141b427e0(HashMapValue_1406258f0* value);

struct HashMapEntry_1406258f0 {
    uint64_t key;
    HashMapValue_1406258f0 value;
    HashMapEntry_1406258f0* next;
};

struct HashMap_1406258f0 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry_1406258f0* sentinel;
    HashMapEntry_1406258f0* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry_1406258f0* entry, HashMapValue_1406258f0* value);

void FUN_1406258f0(HashMap_1406258f0* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry_1406258f0* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                FUN_141b427e0(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry_1406258f0* block = map->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace f4m_1406258f0

// @f4 0x1406259d0
namespace f4m_1406259d0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Entry {
    uint64_t unk00;
    BSFixedString name;
    void* value;
};

typedef void (*EntryCallback)(Entry* entry, BSFixedString* name);

class EntryTable {
public:
    void Clear(EntryCallback callback, bool freeMemory);
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

void EntryTable::Clear(EntryCallback callback, bool freeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t n = count;
        if (n) {
                    do {
                --n;
                if (e->value) {
                    callback(e, &e->name);
                    e->value = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        if (freeMemory) {
            HeapFree(entries);
            count = 0;
            entries = 0;
        }
    } else {
        count = 0;
    }
    unk08 = count;
    unk0c = count;
}
}   // namespace f4m_1406259d0

// @f4 0x140625ab0
namespace f4m_140625ab0 {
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

void FUN_140625ab0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140625ab0

// @f4 0x140625b70
namespace f4m_140625b70 {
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

void FUN_140625b70(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140625b70

// @f4 0x140625c30
namespace f4m_140625c30 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TableEntry {
    uint64_t field_00;
    ArrayHolder* holder;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void FUN_140625c30(Table* table, int unused, bool freeEntries) {
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            TableEntry* entry = entries;
            do {
                --remaining;
                if (entry->field_10) {
                    ArrayHolder* holder = entry->holder;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        FUN_141b10fc0(&holder->base);
                        FUN_141b11250(&holder->allocator);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, holder, false);
                    }
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeEntries) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140625c30

// @f4 0x140625d50
namespace f4m_140625d50 {
// src: RTTI
class TESTopicInfo : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESTopicInfo; returns whether the read worked.
bool FUN_140625d50(Reader* reader, TESTopicInfo** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESTopicInfo*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140625d50

// @f4 0x140625db0
namespace f4m_140625db0 {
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

extern HashEntry* FUN_14062b420(HashTable* table, HashEntry* entries);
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
bool FUN_140625db0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_14062b420(table, entries);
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
}   // namespace f4m_140625db0

// @f4 0x140625f20
namespace f4m_140625f20 {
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

extern "C" ScatterTableEntry* FUN_14062b480(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140625f20(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140625f20(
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
                ScatterTableEntry* freeEntry = FUN_14062b480(this, entries);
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
}   // namespace f4m_140625f20
