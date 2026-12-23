// src/f4staging/f4blk_140c10000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140c1a0c0
namespace f4m_140c1a0c0 {
// One entry of the hash map: key, value, chain link.
struct Entry140c1a0c0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140c1a0c0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140c1a0c0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140c1a0c0* sentinel;   // 10 (end of chain)

    Entry140c1a0c0* FUN_140c1a0c0(Entry140c1a0c0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140c1a0c0* ScatterTable140c1a0c0::FUN_140c1a0c0(Entry140c1a0c0* entries, uint32_t hash, const uint32_t& key)
{
    Entry140c1a0c0* result = NULL;
    if (entries != NULL)
    {
        Entry140c1a0c0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140c1a0c0

// @f4 0x140c1a120
namespace f4m_140c1a120 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140c1a120(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c1a120(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140c1a120

// @f4 0x140c1a1d0
namespace f4m_140c1a1d0 {
struct Entry140c1a1d0 {
    uint32_t key;
    uint32_t unk04;
    void* value;
    Entry140c1a1d0* next;
};

struct Table140c1a1d0 {
    uint32_t unk00;
    uint32_t capacity;
    uint8_t unk08[0x8];
    Entry140c1a1d0* sentinel;
    uint8_t unk18[0x8];
    Entry140c1a1d0* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks the key up in the table and copies its value out when present.
bool FUN_140c1a1d0(Table140c1a1d0* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    Entry140c1a1d0* found = nullptr;
    if (table->entries) {
        Entry140c1a1d0* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool present = found != nullptr;
    if (present)
        *value = found->value;
    return present;
}
}   // namespace f4m_140c1a1d0

// @f4 0x140c1a260
namespace f4m_140c1a260 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140c1a260(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140c1a260

// @f4 0x140c1a300
namespace f4m_140c1a300 {
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140c1a300_Entry {
    uint64_t val;
    _140c1a300_Entry* next;
};

struct _140c1a300_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140c1a300_Entry* sentinel;
    uint64_t f18;
    _140c1a300_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140c1a300(const uint64_t* key, uint64_t* out);
};

bool _140c1a300_Table::Find_140c1a300(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    FUN_141b10830(&h, *key, 0);
    _140c1a300_Entry* found = 0;
    if (entries) {
        _140c1a300_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140c1a300

// @f4 0x140c1a3a0
namespace f4m_140c1a3a0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c1a3a0 { uint64_t key; ScatterEntry_140c1a3a0* next; };

struct ScatterTable_140c1a3a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c1a3a0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c1a3a0* entries;

    __forceinline ScatterEntry_140c1a3a0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c1a3a0* result = 0;
        if (entries) {
            ScatterEntry_140c1a3a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c1a3a0 {
    uint8_t pad0[0x8];
    ScatterTable_140c1a3a0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140c1a3a0(Owner_140c1a3a0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140c1a3a0

// @f4 0x140c1a430
namespace f4m_140c1a430 {
// BSTScatterTableEntry<int, PipboyInventoryData::ItemEntry*>: one slot of the hash table.
struct IntPipboyInventoryData_ItemEntryEntry {
    uint32_t key;
    void* value;
    IntPipboyInventoryData_ItemEntryEntry* next;
};

// BSTScatterTableKernel for keys int and values PipboyInventoryData::ItemEntry*: the counts of a hash table.
struct IntPipboyInventoryData_ItemEntryEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    IntPipboyInventoryData_ItemEntryEntry* GetNewEntry(IntPipboyInventoryData_ItemEntryEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
IntPipboyInventoryData_ItemEntryEntry* IntPipboyInventoryData_ItemEntryEntryKernel::GetNewEntry(IntPipboyInventoryData_ItemEntryEntry* entries)
{
    IntPipboyInventoryData_ItemEntryEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c1a430

// @f4 0x140c1a490
namespace f4m_140c1a490 {
// BSTScatterTableEntry<BGSComponent*, PipboyObject*>: one slot of the hash table.
struct BGSComponentPipboyObjectEntry {
    void* key;
    void* value;
    BGSComponentPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BGSComponent* and values PipboyObject*: the counts of a hash table.
struct BGSComponentPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSComponentPipboyObjectEntry* GetNewEntry(BGSComponentPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSComponentPipboyObjectEntry* BGSComponentPipboyObjectEntryKernel::GetNewEntry(BGSComponentPipboyObjectEntry* entries)
{
    BGSComponentPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c1a490

// @f4 0x140c1a4f0
namespace f4m_140c1a4f0 {
struct HashEntry_140c1a4f0
{
    uint64_t value;     // 00
    HashEntry_140c1a4f0* next;    // 08
};

struct HashTable_140c1a4f0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c1a4f0* FUN_140c1a4f0(HashTable_140c1a4f0* table, HashEntry_140c1a4f0* entries)
{
    HashEntry_140c1a4f0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c1a4f0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c1a4f0

// @f4 0x140c1a540
namespace f4m_140c1a540 {
struct HashEntry_140c1a540
{
    uint64_t value;     // 00
    HashEntry_140c1a540* next;    // 08
};

struct HashTable_140c1a540
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c1a540* FUN_140c1a540(HashTable_140c1a540* table, HashEntry_140c1a540* entries)
{
    HashEntry_140c1a540* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c1a540* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c1a540

// @f4 0x140c1a590
namespace f4m_140c1a590 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140c1a590(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c1a590

// @f4 0x140c1a5b0
namespace f4m_140c1a5b0 {
// FUN_140c1a5b0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c1a5b0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c1a5b0(const Entry_140c1a5b0* a_it, const Entry_140c1a5b0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c1a5b0* FUN_140c1a5b0(Entry_140c1a5b0* a_begin, Entry_140c1a5b0* a_end)
{
    while (IsEmpty_140c1a5b0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c1a5b0

// @f4 0x140c1a5d0
namespace f4m_140c1a5d0 {
unsigned char FUN_140c1a5d0(void* self)
{
    return 3;
}
}   // namespace f4m_140c1a5d0

// @f4 0x140c1a5e0
namespace f4m_140c1a5e0 {
// Returns the constant byte value.
uint8_t FUN_140c1a5e0()
{
    return 4;
}
}   // namespace f4m_140c1a5e0

// @f4 0x140c1a5f0
namespace f4m_140c1a5f0 {
// Returns the constant byte value.
uint8_t FUN_140c1a5f0()
{
    return 5;
}
}   // namespace f4m_140c1a5f0

// @f4 0x140c1a600
namespace f4m_140c1a600 {
// Type-code accessor for the BSFixedStringCS specialization of
// PipboyPrimitiveValue (virtual slot 4): the string primitive's code is 6.
unsigned char FUN_140c1a600()
{
    return 6;
}
}   // namespace f4m_140c1a600

// @f4 0x140c1a610
namespace f4m_140c1a610 {
template <class T>
class PipboyPrimitiveValue;

template <>
class PipboyPrimitiveValue<bool> {
public:
    virtual bool FUN_140c1a610() const;
};

bool PipboyPrimitiveValue<bool>::FUN_140c1a610() const
{
    return false;
}
}   // namespace f4m_140c1a610

// @f4 0x140c1a620
namespace f4m_140c1a620 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_140c1a620(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c1a620

// @f4 0x140c1a640
namespace f4m_140c1a640 {
struct StandInStruct {
    uint64_t field0;
    uint64_t field8;
};

void FUN_140c1a640(uint64_t* a, StandInStruct* b, uint64_t* c)
{
    uint64_t* ptr = (uint64_t*)b->field0;
    if (ptr != 0)
    {
        *c = ptr[1];
    }
}
}   // namespace f4m_140c1a640

// @f4 0x140c1a660
namespace f4m_140c1a660 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c1a660(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c1a660

// @f4 0x140c1a680
namespace f4m_140c1a680 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140c1a680(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140c1a680

// @f4 0x140c1a6a0
namespace f4m_140c1a6a0 {
void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t flag);

uint32_t FUN_140c1a6a0(void* self, const uint32_t* key)
{
    uint32_t result;
    FUN_141b107a0(&result, *key, 0);
    return result;
}
}   // namespace f4m_140c1a6a0

// @f4 0x140c1a7e0
namespace f4m_140c1a7e0 {
extern "C" void* FUN_1401a61f0(void* self, uint32_t a);

struct Cls_140c1a7e0 {
    uint8_t unk00[0x78];
};

extern "C" int FUN_140c1a7e0(void* a1, void* a2, uint32_t a3, void* a4, uint32_t a5)
{
    void* rsi;
    if (a2 != nullptr) {
        rsi = FUN_1401a61f0(a2, a3);
    } else {
        rsi = nullptr;
    }
    void* rdi;
    if (a4 != nullptr) {
        rdi = FUN_1401a61f0(a4, a5);
    } else {
        rdi = nullptr;
    }
    int result = 0;
    if (rsi != nullptr && rdi != nullptr) {
        void** vtbl1 = *reinterpret_cast<void***>(rsi);
        uint32_t v1 = reinterpret_cast<uint32_t(*)(void*)>(vtbl1[0xf])(rsi);
        void** vtbl2 = *reinterpret_cast<void***>(rdi);
        uint32_t v2 = reinterpret_cast<uint32_t(*)(void*)>(vtbl2[0xf])(rdi);
        if (v2 > v1) {
            return 1;
        }
        if (v1 > v2) {
            result = -1;
        }
    }
    return result;
}
}   // namespace f4m_140c1a7e0

// @f4 0x140c1a900
namespace f4m_140c1a900 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140c1a900(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_140c1a900

// @f4 0x140c1a970
namespace f4m_140c1a970 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140c1a970(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140c1a970(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140c1a970

// @f4 0x140c1ab50
namespace f4m_140c1ab50 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_140c1ab50(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_140c1ab50

// @f4 0x140c1ab80
namespace f4m_140c1ab80 {
struct BSTEventSinkActorEquipManagerEvent_Event;  // BSTEventSink<ActorEquipManagerEvent::Event>

// BSTArray<BSTEventSink<ActorEquipManagerEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorEquipManagerEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorEquipManagerEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorEquipManagerEvent_Event*));
}
}   // namespace f4m_140c1ab80

// @f4 0x140c1abb0
namespace f4m_140c1abb0 {
struct BSTEventSinkPerkValueEvents_PerkValueChangedEvent;  // BSTEventSink<PerkValueEvents::PerkValueChangedEvent>

// BSTArray<BSTEventSink<PerkValueEvents::PerkValueChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkValueEvents_PerkValueChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkValueEvents_PerkValueChangedEvent*));
}
}   // namespace f4m_140c1abb0

// @f4 0x140c1abe0
namespace f4m_140c1abe0 {
struct PipboyObject;  // PipboyObject

// BSTArray<PipboyObject*, BSTArrayHeapAllocator>
struct PipboyObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PipboyObjectPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(PipboyObject*));
}
}   // namespace f4m_140c1abe0

// @f4 0x140c1ac10
namespace f4m_140c1ac10 {
// Does nothing (an empty override or callback).
void FUN_140c1ac10()
{
}
}   // namespace f4m_140c1ac10

// @f4 0x140c1ac20
namespace f4m_140c1ac20 {
void FUN_140c47b80();

void FUN_140c1ac20(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c1ac20

// @f4 0x140c1ac30
namespace f4m_140c1ac30 {
void FUN_140c47b80();

void FUN_140c1ac30(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c1ac30

// @f4 0x140c1ac40
namespace f4m_140c1ac40 {
void FUN_140c47b80();

void FUN_140c1ac40(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c1ac40

// @f4 0x140c1ac50
namespace f4m_140c1ac50 {
void FUN_140c47b80();

void FUN_140c1ac50(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c1ac50

// @f4 0x140c1ac60
namespace f4m_140c1ac60 {
void FUN_140c47b80();

void FUN_140c1ac60(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c1ac60

// @f4 0x140c1ac70
namespace f4m_140c1ac70 {
// The engine's process-wide singleton. Only the fields this unit touches are named.
struct EngineSingleton {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

EngineSingleton* FUN_14006b1f0();

// Returns the pointer stored at offset 0x38 of the process-wide singleton.
void* FUN_140c1ac70()
{
    return FUN_14006b1f0()->unk38;
}
}   // namespace f4m_140c1ac70

// @f4 0x140c1aca0
namespace f4m_140c1aca0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140c1aca0(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c1aca0

// @f4 0x140c1ad00
namespace f4m_140c1ad00 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool FUN_140c1ad00(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140c1ad00

// @f4 0x140c1ae50
namespace f4m_140c1ae50 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_140c1ae50(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_140c1ae50
