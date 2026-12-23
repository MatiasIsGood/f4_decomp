// src/f4staging/f4blk_140cc0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140cc9000
namespace f4m_140cc9000 {
// One slot of the table's entry array; free slots have a null next.
struct Entry_140cc9000 {
    uint32_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t unk14;
    Entry_140cc9000* next;
};

// The four-word value stored in a slot.
struct Value_140cc9000 {
    uint32_t word0;
    uint32_t word1;
    uint32_t word2;
    uint32_t word3;
};

// A hash table over an array of entries.
struct Table_140cc9000 {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry_140cc9000* end;
};

// Removes the entry for the key from the slot array and reports its value.
bool FUN_140cc9000(Table_140cc9000* table, Entry_140cc9000* slots, uint32_t hash, const uint32_t* key, Value_140cc9000** value)
{
    bool found = false;
    if (slots)
    {
        uint64_t index = (table->slotCount - 1) & hash;
        Entry_140cc9000* entry = &slots[index];
        if (entry->next)
        {
            uint32_t wanted = *key;
            Entry_140cc9000* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    found = true;
                    Value_140cc9000* target = *value;
                    target->word0 = entry->value0;
                    target->word1 = entry->value1;
                    target->word2 = entry->value2;
                    target->word3 = entry->value3;
                    Entry_140cc9000* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry_140cc9000), moved, sizeof(Entry_140cc9000));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140cc9000

// @f4 0x140cc91b0
namespace f4m_140cc91b0 {
struct HashBucketEntry {
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    HashBucketEntry* next;
};
struct HashBucketTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t itemCount;
    uint32_t unk0c;
    HashBucketEntry* end;
};
bool FUN_140cc91b0(HashBucketTable* table, HashBucketEntry* buckets,
                   uint32_t hash, const uint32_t* key)
{

    bool removed = false;
    if (buckets) {
        HashBucketEntry* entry = &buckets[hash & (table->bucketCount - 1)];
        if (entry->next) {
            uint32_t wanted = *key;
            HashBucketEntry* prev = nullptr;
            do {
                if (entry->key == wanted) goto found;
                prev = entry;
                entry = entry->next;
            } while (entry != table->end);
            goto notfound;
found:
            removed = true;

            if (entry->next == table->end) {
                if (prev) prev->next = table->end;
                entry->next = nullptr;
            } else {
                HashBucketEntry* next = entry->next;
                entry->next = nullptr;
                memcpy_s(entry, sizeof(HashBucketEntry), next, sizeof(HashBucketEntry));
                next->next = nullptr;
            }
            ++table->itemCount;
            goto done;
notfound:
done: ;

        }
    }
    return removed;

}
}   // namespace f4m_140cc91b0

// @f4 0x140cc9280
namespace f4m_140cc9280 {
struct SceneChannelHandles {
    uint32_t data[4];
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
}

extern "C" {
    int __fastcall FUN_140cc85d0(void* ctx, uint32_t* key, SceneChannelHandles* val, bool* removeFlag);
}

struct ScatterTableEntry {
    uint32_t key;
    SceneChannelHandles val;
    uint32_t pad;
    ScatterTableEntry* next;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterTableEntry* sentinel;
    uint64_t pad18;
    ScatterTableEntry* entries;

    // Iterates scatter-table entries with a visitor callback and erases flagged items.
    // src: PC_PDB_2019 0x140cc9280
    void ConditionalRemoveImpl(void* ctx);
};

void ScatterTable::ConditionalRemoveImpl(void* ctx) {
    ScatterTableEntry* cur = 0;
    ScatterTableEntry* end = 0;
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
    ScatterTableEntry* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    __declspec(align(16)) SceneChannelHandles val;
    while (cur != end2 && cont == 1) {
        bool removeItem = false;
        val = cur->val;
        uint32_t key = cur->key;
        cont = FUN_140cc85d0(ctx, &key, &val, &removeItem);
        if (removeItem) {
            ScatterTableEntry* next = cur->next;
            if (next) {
                ScatterTableEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32::GenerateCRC(h, cur->key, 0);
                    ScatterTableEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_140cc9280

// @f4 0x140cc9420
namespace f4m_140cc9420 {
struct SceneChannel_140cc9420 {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
};

struct OuterCtx_140cc9420 {
    void* arg0;
};

struct SubCtx_140cc9420 {
    void* arg0;
    bool* flagPtr;
    SceneChannel_140cc9420** chanPtr;
};

extern "C" {
extern uint8_t DAT_145a6ce70;
void __fastcall FUN_140cc9280(void* subTable, SubCtx_140cc9420* subCtx);
void __fastcall FUN_140cd4640(void* cache, SceneChannel_140cc9420* chan);
void __fastcall FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry_140cc9420 {
    uint32_t key;
    uint32_t pad04;
    SceneChannel_140cc9420* val;
    IterEntry_140cc9420* next;
};

struct IterScatterTable_140cc9420 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry_140cc9420* sentinel;
    uint64_t pad18;
    IterEntry_140cc9420* entries;

    // Updates scene channels and releases and removes any that become empty.
    // src: PC_PDB_2019 0x140cc9420
    void PurgeEmptyChannels(OuterCtx_140cc9420* ctx);
};

void IterScatterTable_140cc9420::PurgeEmptyChannels(OuterCtx_140cc9420* ctx) {
    IterEntry_140cc9420* cur = 0;
    IterEntry_140cc9420* end = 0;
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
    IterEntry_140cc9420* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        SceneChannel_140cc9420* chan = cur->val;
        bool flag = false;
        SubCtx_140cc9420 sub = { ctx->arg0, &flag, &chan };
        FUN_140cc9280(&chan->pad08, &sub);
        if (chan->capacity - chan->freeCount == 0) {
            FUN_140cd4640(&DAT_145a6ce70, chan);
            IterEntry_140cc9420* next = cur->next;
            if (next) {
                IterEntry_140cc9420* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    FUN_141b107a0(&h, cur->key, 0);
                    IterEntry_140cc9420* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_140cc9420

// @f4 0x140cc96b0
namespace f4m_140cc96b0 {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct Holder {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t count;
    uint32_t field10;
    uint32_t field14;
    uint8_t pad18[0x10];
    Entry* entries;
};

void FUN_140c4c720(void* left, void* right);
void FUN_140ccac00(void* target, void* context);

void FUN_140cc96b0(Holder* holder, Holder* other)
{
    if (holder == other)
        return;

    Entry* entry = other->entries;
    if (entry != 0) {
        uint32_t remaining = other->count;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                FUN_140c4c720(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->count = 0;
    }

    uint32_t total = other->count;
    other->field10 = total;
    other->field14 = total;

    Holder* source = other;
    Holder** slot = &source;
    FUN_140ccac00(&holder->field08, &slot);
}
}   // namespace f4m_140cc96b0

// @f4 0x140cc9750
namespace f4m_140cc9750 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140cc9750(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc9750

// @f4 0x140cc97a0
namespace f4m_140cc97a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140cc97a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc97a0

// @f4 0x140cc97f0
namespace f4m_140cc97f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140cc97f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc97f0

// @f4 0x140cc9840
namespace f4m_140cc9840 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140cc9840(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc9840

// @f4 0x140cc9890
namespace f4m_140cc9890 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140cc9890(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc9890

// @f4 0x140cc98e0
namespace f4m_140cc98e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140cc98e0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cc98e0

// @f4 0x140cc9930
namespace f4m_140cc9930 {
void FUN_140ccac00(void* self, void** value);

void FUN_140cc9930(void* self, void* value)
{
    void* saved = value;
    FUN_140ccac00((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9930

// @f4 0x140cc9950
namespace f4m_140cc9950 {
void FUN_140ccad10(void* self, void** value);

void FUN_140cc9950(void* self, void* value)
{
    void* saved = value;
    FUN_140ccad10((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9950

// @f4 0x140cc99b0
namespace f4m_140cc99b0 {
void FUN_140ccadc0(void* self, void** value);

void FUN_140cc99b0(void* self, void* value)
{
    void* saved = value;
    FUN_140ccadc0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc99b0

// @f4 0x140cc9a90
namespace f4m_140cc9a90 {
void FUN_140ccaeb0(void* self, void** value);

void FUN_140cc9a90(void* self, void* value)
{
    void* saved = value;
    FUN_140ccaeb0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9a90

// @f4 0x140cc9b20
namespace f4m_140cc9b20 {
void FUN_140ccafa0(void* self, void** value);

void FUN_140cc9b20(void* self, void* value)
{
    void* saved = value;
    FUN_140ccafa0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9b20

// @f4 0x140cc9b70
namespace f4m_140cc9b70 {
void FUN_140ccb050(void* self, void** value);

void FUN_140cc9b70(void* self, void* value)
{
    void* saved = value;
    FUN_140ccb050((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140cc9b70

// @f4 0x140cc9b90
namespace f4m_140cc9b90 {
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

int FUN_140cc84c0(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140cc9b90(EntryTable* table, Visitor* visitor)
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
        result = FUN_140cc84c0(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140cc9b90

// @f4 0x140cc9c30
namespace f4m_140cc9c30 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int FUN_140cc8090(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int FUN_140cc9c30(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = FUN_140cc8090(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace f4m_140cc9c30

// @f4 0x140cc9ce0
namespace f4m_140cc9ce0 {
// Subtracts the current delta from the value of every used entry in the table.

struct SlotTarget
{
    void* f00; void* f08; void* f10; void* f18;
    void* f20; void* f28; float value;
};

struct SlotEntry
{
    void* key;              // 0x00
    SlotTarget* target;     // 0x08
    void* used;             // 0x10
};

struct SlotTable
{
    unsigned int capacity;  // 0x00
    unsigned int count;     // 0x04
    void* f08; void* f10; void* f18;
    SlotEntry* entries;     // 0x20
};

static bool IsFree(const SlotEntry* cur, const SlotEntry* end)
{
    return cur < end && cur->used == 0;
}

void FUN_140cc9ce0(SlotTable* table, const float* const* amount)
{
    SlotEntry* end = nullptr;
    SlotEntry* entry = nullptr;
    SlotEntry* limit = nullptr;

    if (table->entries)
    {
        limit = table->entries + table->count;
        entry = table->entries;
        while (IsFree(entry, limit))
            ++entry;
    }

    if (table->entries)
        end = table->entries + table->count;

    if (entry == end)
        return;

    const float* delta = *amount;
    do
    {
        entry->target->value -= *delta;
        do
        {
            ++entry;
        } while (entry < limit && entry->used == 0);
    } while (entry != end);
}
}   // namespace f4m_140cc9ce0

// @f4 0x140cc9d60
namespace f4m_140cc9d60 {
extern "C" int FUN_140cc5040(void* argument, uint32_t* id, void* value);

#pragma pack(push, 4)
// The four-component payload.
// src: reasoned name
struct Vec4 {
    float x, y, z, w;
};

// One node: an id, a 16-byte value and the marker that ends a run.
// src: reasoned name
struct Node {
    uint32_t id;      // +0x00
    Vec4 value;       // +0x04
    uint32_t unknown; // +0x14
    void* endMark;    // +0x18
};

// The list: a 32-bit count at +0x04 and the node array at +0x20.
// src: reasoned name
struct NodeList {
    char pad0[4];
    uint32_t count;  // +0x04
    char pad8[0x18];
    Node* data;  // +0x20
};
#pragma pack(pop)

// Feeds every marked node to the callback until it stops accepting.
// src: reasoned name
void ProcessNodes(NodeList* list, void* argument)
{
    Node* data = list->data;
    Node* node = NULL;
    Node* end = NULL;
    if (data != NULL) {
        end = data + list->count;
        node = data;
        for (;;) {
            bool stop = node >= end || node->endMark != NULL;
            if (stop)
                break;
            ++node;
        }
    }
    Node* limit = NULL;
    if (data != NULL)
        limit = data + list->count;

    int keepGoing = 1;
    if (node == limit)
        return;
    do {
        if (keepGoing != 1)
            break;
        __m128 value;
        memcpy(&value, &node->value, sizeof(value));
        uint32_t id = node->id;
        keepGoing = FUN_140cc5040(argument, &id, &value);
        do {
            ++node;
            if (node >= end)
                break;
        } while (node->endMark == NULL);
    } while (node != limit);
}
}   // namespace f4m_140cc9d60

// @f4 0x140cc9fd0
namespace f4m_140cc9fd0 {
extern "C" {
    void FUN_141b107a0(uint32_t* outHash, uint32_t key, int seed);
    void FUN_140cd4640(void* mgr, void* val);
    extern char DAT_145a6ce70[];
}

struct InnerEntry_140cc9fd0 {
    uint32_t key;
    uint32_t pad04;
    void* val;
    InnerEntry_140cc9fd0* next;
};

struct InnerTable_140cc9fd0 {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    InnerEntry_140cc9fd0* sentinel;
    uint64_t pad20;
    InnerEntry_140cc9fd0* entries;

    bool Remove(const uint32_t& key, void*& outVal) {
        uint32_t h;
        FUN_141b107a0(&h, key, 0);
        InnerEntry_140cc9fd0* pEntries = entries;
        if (!pEntries) {
            return false;
        }
        InnerEntry_140cc9fd0* cur = &pEntries[(capacity - 1) & h];
        if (!cur->next) {
            return false;
        }
        uint32_t k = key;
        InnerEntry_140cc9fd0* prev = 0;
        do {
            if (cur->key == k) {
                InnerEntry_140cc9fd0* next = cur->next;
                InnerEntry_140cc9fd0* sent = sentinel;
                outVal = cur->val;
                if (next == sent) {
                    if (prev) {
                        prev->next = sent;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(InnerEntry_140cc9fd0), next, sizeof(InnerEntry_140cc9fd0));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != sentinel);
        return false;
    }
};

struct OuterEntry_140cc9fd0 {
    uint64_t key;
    InnerTable_140cc9fd0* val;
    OuterEntry_140cc9fd0* next;
};

struct KeyWrap_140cc9fd0 {
    const uint32_t* pKey;
};

struct OuterTable_140cc9fd0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    OuterEntry_140cc9fd0* entries;

    void RemoveFromAllInner(KeyWrap_140cc9fd0* wrap);
};

// Iterates outer scatter-table entries, removes *wrap->pKey from each inner table, and releases removed values.
// src: reasoned name
void OuterTable_140cc9fd0::RemoveFromAllInner(KeyWrap_140cc9fd0* wrap) {
    OuterEntry_140cc9fd0* cur = NULL;
    OuterEntry_140cc9fd0* end = NULL;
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
    OuterEntry_140cc9fd0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        void* removed = NULL;
        if (cur->val->Remove(*wrap->pKey, removed)) {
            FUN_140cd4640(DAT_145a6ce70, removed);
        }
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_140cc9fd0
