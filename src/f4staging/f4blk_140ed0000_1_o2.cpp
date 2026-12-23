// src/f4staging/f4blk_140ed0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ed1090
namespace f4m_140ed1090 {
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

bool FUN_140ed1090(HashMapCtl* map, BucketNode** table, unsigned int want,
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
}   // namespace f4m_140ed1090

// @f4 0x140ed1100
namespace f4m_140ed1100 {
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

bool FUN_140ed1100(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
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
}   // namespace f4m_140ed1100

// @f4 0x140ed1160
namespace f4m_140ed1160 {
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

bool FUN_140ed1160(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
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
}   // namespace f4m_140ed1160

// @f4 0x140ed11c0
namespace f4m_140ed11c0 {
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

bool FUN_140ed11c0(HashMapCtl* map, BucketNode** table, unsigned int want,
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
}   // namespace f4m_140ed11c0

// @f4 0x140ed1230
namespace f4m_140ed1230 {
struct Inventory;
struct Form;
struct ScrapHeap;

struct ScrapAllocator
{
    ScrapHeap* heap;
    Form** entries;
    uint32_t capacity;

    ScrapAllocator() : heap(0), entries(0), capacity(0) {}
};

struct ReserveFunctor
{
    const void* dispatch;
    ScrapAllocator* allocator;
};

struct InventoryVisitor
{
    ScrapAllocator* allocator;
    bool includeEquipped;
};

extern const char DAT_142c49db8;

void FUN_141b10d00(uint32_t* count);
bool FUN_141b10d50(uint32_t* count, ReserveFunctor* reserve, uint32_t capacity, uint32_t entrySize);
void FUN_14041d820(Inventory* inventory, InventoryVisitor* visitor);
void FUN_141b114b0(ScrapAllocator* allocator);
void FUN_141b10fc0(uint32_t* count);

struct FormArray
{
    ScrapAllocator allocator;
    uint32_t count;

    FormArray() : allocator()
    {
        FUN_141b10d00(&count);
        ReserveFunctor reserve = {&DAT_142c49db8, &allocator};
        FUN_141b10d50(&count, &reserve, 2, sizeof(Form*));
    }

    bool GetAt(uint32_t index, Form*& result) const
    {
        if (index >= count)
            return false;
        result = allocator.entries[index];
        return true;
    }

    void Release(Form** entries)
    {
        if (entries)
        {
            FUN_141b114b0(&allocator);
            count = 0;
        }
        FUN_141b10fc0(&count);
    }
};

bool FUN_140ed1230(Inventory* const* inventory, uint32_t index, Form** result)
{
    bool found = false;
    FormArray forms;
    if (*inventory)
    {
        InventoryVisitor visitor = {&forms.allocator, false};
        FUN_14041d820(*inventory, &visitor);
    }
    if (forms.GetAt(index, *result))
        found = true;
    forms.Release(forms.allocator.entries);
    return found;
}
}   // namespace f4m_140ed1230

// @f4 0x140ed13a0
namespace f4m_140ed13a0 {
// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_140ecea50(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool FUN_140ed13a0(ItemOwner* owner, uint32_t index, void** result)
{
    bool found = false;
    ScrapPointerArray items;
    items.allocator.heap = 0;
    items.allocator.data = 0;
    items.allocator.capacity = 0;
    FUN_141b10d00(&items.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items.allocator);
        FUN_141b10d50(&items.base, functor, 2, 8);
    }
    if (owner->source) {
        ItemCollector collector;
        collector.array = &items;
        collector.flag = false;
        FUN_140ecea50(owner->source, collector);
    }
    if (index < items.base.size) {
        *result = static_cast<void**>(items.allocator.data)[index];
        found = true;
    }
    if (items.allocator.data) {
        FUN_141b114b0(&items.allocator);
        items.base.size = 0;
    }
    FUN_141b10fc0(&items.base);
    return found;
}
}   // namespace f4m_140ed13a0

// @f4 0x140ed1510
namespace f4m_140ed1510 {

// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects items into an array; the flag is passed to the walk.
struct ItemCollector {
    ScrapPointerArray* array;
    bool flag;
};

void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
void FUN_141b114b0(BSScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_140eceb50(void* source, ItemCollector& collector);

struct ItemOwner {
    void* source;
};

bool FUN_140ed1510(ItemOwner* owner, uint32_t index, void** result)
{
    bool found = false;
    ScrapPointerArray items;
    items.allocator.heap = 0;
    items.allocator.data = 0;
    items.allocator.capacity = 0;
    FUN_141b10d00(&items.base);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items.allocator);
        FUN_141b10d50(&items.base, functor, 2, 8);
    }
    if (owner->source) {
        ItemCollector collector;
        collector.array = &items;
        collector.flag = false;
        FUN_140eceb50(owner->source, collector);
    }
    if (index < items.base.size) {
        *result = static_cast<void**>(items.allocator.data)[index];
        found = true;
    }
    if (items.allocator.data) {
        FUN_141b114b0(&items.allocator);
        items.base.size = 0;
    }
    FUN_141b10fc0(&items.base);
    return found;
}
}   // namespace f4m_140ed1510

// @f4 0x140ed15f0
namespace f4m_140ed15f0 {
class RefObject_140ed15f0
{
public:
    virtual void Destroy(uint32_t flags) throw();
    char pad08[0x08];
    int32_t pad10;
};

struct Target_140ed15f0
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
    char pad0c[0xd8 - 0x0c];
    uint32_t id;                // 0xd8
};

struct TargetPtr_140ed15f0
{
    Target_140ed15f0* target;
};

class Provider_140ed15f0
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void GetTarget(TargetPtr_140ed15f0* out);   // 0x20
};

struct Owner_140ed15f0
{
    char pad00[0x48];
    Provider_140ed15f0 provider;    // 0x48

    bool FUN_140ed15f0(void* arg, int id);
};

bool FUN_140ed1510(TargetPtr_140ed15f0* target, uint32_t id, void* arg) throw();

bool Owner_140ed15f0::FUN_140ed15f0(void* arg, int id)
{
    TargetPtr_140ed15f0 ptr;
    uint32_t targetId = 0;
    ptr.target = 0;
    provider.GetTarget(&ptr);
    if (id == -1)
    {
        if (ptr.target)
            targetId = ptr.target->id;
        id = targetId;
    }
    bool result = FUN_140ed1510(&ptr, id, arg);
    Target_140ed15f0* t = ptr.target;
    if (t && _InterlockedDecrement(&t->refCount) == 0)
        t->Destroy(1);
    return result;
}
}   // namespace f4m_140ed15f0

// @f4 0x140ed1680
namespace f4m_140ed1680 {
struct Result
{
    void* unknown000;
    bool unknown008;
};

void FUN_140ecea50(void* object, Result* result);

bool FUN_140ed1680(void* const& holder, void* value)
{
    void* object = holder;
    if (object != NULL)
    {
        Result result;
        result.unknown000 = value;
        Result* resultPtr = &result;
        result.unknown008 = false;
        FUN_140ecea50(object, resultPtr);
        return result.unknown008;
    }
    return false;
}
}   // namespace f4m_140ed1680

// @f4 0x140ed16c0
namespace f4m_140ed16c0 {
struct Inner_140ed16c0;

struct Query_140ed16c0
{
    void* argument;     // 0x00
    bool result;        // 0x08
};

struct Outer_140ed16c0
{
    bool FUN_140ed16c0(void* argument);

    Inner_140ed16c0* inner;     // 0x00
};

void FUN_140eceb50(Inner_140ed16c0* inner, Query_140ed16c0* query);

bool Outer_140ed16c0::FUN_140ed16c0(void* argument)
{
    if (inner)
    {
        Query_140ed16c0 query;
        query.argument = argument;
        query.result = false;
        FUN_140eceb50(inner, &query);
        return query.result;
    }
    return false;
}
}   // namespace f4m_140ed16c0

// @f4 0x140ed1720
namespace f4m_140ed1720 {
struct Item;

// A BSTArray<Item*> on the heap allocator.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool FUN_140ed1720(Item* const& item);
};

// Returns whether the array holds the given pointer.
bool ItemArray::FUN_140ed1720(Item* const& item)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Item**>(data)[i] == item)
            index = i;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140ed1720

// @f4 0x140ed1780
namespace f4m_140ed1780 {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBobbleheadCollected_EventPtrArray& array, BSTEventSinkBobbleheadCollected_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBobbleheadCollected_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1780

// @f4 0x140ed17e0
namespace f4m_140ed17e0 {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Bounty::Event>*, BSTEventSink<Bounty::Event>*>: tells whether two items are the same.
struct BSTEventSinkBounty_EventEqualFunctor {
    bool operator()(const BSTEventSinkBounty_Event* a, const BSTEventSinkBounty_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBounty_EventPtrArray& array, BSTEventSinkBounty_Event*& key, BSTEventSinkBounty_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBounty_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed17e0

// @f4 0x140ed1840
namespace f4m_140ed1840 {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBounty_EventPtrArray& array, BSTEventSinkBounty_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBounty_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1840

// @f4 0x140ed18a0
namespace f4m_140ed18a0 {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ChestLooted::Event>*, BSTEventSink<ChestLooted::Event>*>: tells whether two items are the same.
struct BSTEventSinkChestLooted_EventEqualFunctor {
    bool operator()(const BSTEventSinkChestLooted_Event* a, const BSTEventSinkChestLooted_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkChestLooted_EventPtrArray& array, BSTEventSinkChestLooted_Event*& key, BSTEventSinkChestLooted_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkChestLooted_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed18a0

// @f4 0x140ed1900
namespace f4m_140ed1900 {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkChestLooted_EventPtrArray& array, BSTEventSinkChestLooted_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkChestLooted_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1900

// @f4 0x140ed1960
namespace f4m_140ed1960 {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CorpseEaten::Event>*, BSTEventSink<CorpseEaten::Event>*>: tells whether two items are the same.
struct BSTEventSinkCorpseEaten_EventEqualFunctor {
    bool operator()(const BSTEventSinkCorpseEaten_Event* a, const BSTEventSinkCorpseEaten_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCorpseEaten_EventPtrArray& array, BSTEventSinkCorpseEaten_Event*& key, BSTEventSinkCorpseEaten_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCorpseEaten_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1960

// @f4 0x140ed19c0
namespace f4m_140ed19c0 {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCorpseEaten_EventPtrArray& array, BSTEventSinkCorpseEaten_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCorpseEaten_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed19c0

// @f4 0x140ed1a20
namespace f4m_140ed1a20 {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CriticalHitEvent::Event>*, BSTEventSink<CriticalHitEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkCriticalHitEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkCriticalHitEvent_Event* a, const BSTEventSinkCriticalHitEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCriticalHitEvent_EventPtrArray& array, BSTEventSinkCriticalHitEvent_Event*& key, BSTEventSinkCriticalHitEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCriticalHitEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1a20

// @f4 0x140ed1a80
namespace f4m_140ed1a80 {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCriticalHitEvent_EventPtrArray& array, BSTEventSinkCriticalHitEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCriticalHitEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1a80

// @f4 0x140ed1ae0
namespace f4m_140ed1ae0 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CustomMarkerUpdate::Event>*, BSTEventSink<CustomMarkerUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkCustomMarkerUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkCustomMarkerUpdate_Event* a, const BSTEventSinkCustomMarkerUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkCustomMarkerUpdate_EventPtrArray& array, BSTEventSinkCustomMarkerUpdate_Event*& key, BSTEventSinkCustomMarkerUpdate_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1ae0

// @f4 0x140ed1b40
namespace f4m_140ed1b40 {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkCustomMarkerUpdate_EventPtrArray& array, BSTEventSinkCustomMarkerUpdate_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCustomMarkerUpdate_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1b40

// @f4 0x140ed1ba0
namespace f4m_140ed1ba0 {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DaysJailed::Event>*, BSTEventSink<DaysJailed::Event>*>: tells whether two items are the same.
struct BSTEventSinkDaysJailed_EventEqualFunctor {
    bool operator()(const BSTEventSinkDaysJailed_Event* a, const BSTEventSinkDaysJailed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDaysJailed_EventPtrArray& array, BSTEventSinkDaysJailed_Event*& key, BSTEventSinkDaysJailed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDaysJailed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1ba0

// @f4 0x140ed1c00
namespace f4m_140ed1c00 {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDaysJailed_EventPtrArray& array, BSTEventSinkDaysJailed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDaysJailed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1c00

// @f4 0x140ed1c60
namespace f4m_140ed1c60 {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FatmanDeaths::Event>*, BSTEventSink<FatmanDeaths::Event>*>: tells whether two items are the same.
struct BSTEventSinkFatmanDeaths_EventEqualFunctor {
    bool operator()(const BSTEventSinkFatmanDeaths_Event* a, const BSTEventSinkFatmanDeaths_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFatmanDeaths_EventPtrArray& array, BSTEventSinkFatmanDeaths_Event*& key, BSTEventSinkFatmanDeaths_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFatmanDeaths_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1c60

// @f4 0x140ed1cc0
namespace f4m_140ed1cc0 {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFatmanDeaths_EventPtrArray& array, BSTEventSinkFatmanDeaths_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFatmanDeaths_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1cc0

// @f4 0x140ed1d20
namespace f4m_140ed1d20 {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FinePaid::Event>*, BSTEventSink<FinePaid::Event>*>: tells whether two items are the same.
struct BSTEventSinkFinePaid_EventEqualFunctor {
    bool operator()(const BSTEventSinkFinePaid_Event* a, const BSTEventSinkFinePaid_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFinePaid_EventPtrArray& array, BSTEventSinkFinePaid_Event*& key, BSTEventSinkFinePaid_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFinePaid_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1d20

// @f4 0x140ed1d80
namespace f4m_140ed1d80 {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFinePaid_EventPtrArray& array, BSTEventSinkFinePaid_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFinePaid_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1d80

// @f4 0x140ed1de0
namespace f4m_140ed1de0 {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTEventSink<FirstThirdPersonSwitch::Event>*>: tells whether two items are the same.
struct BSTEventSinkFirstThirdPersonSwitch_EventEqualFunctor {
    bool operator()(const BSTEventSinkFirstThirdPersonSwitch_Event* a, const BSTEventSinkFirstThirdPersonSwitch_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFirstThirdPersonSwitch_EventPtrArray& array, BSTEventSinkFirstThirdPersonSwitch_Event*& key, BSTEventSinkFirstThirdPersonSwitch_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFirstThirdPersonSwitch_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1de0

// @f4 0x140ed1e40
namespace f4m_140ed1e40 {
// Private type for FUN_140ed1e40 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140ed1e40(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140ed1e40

// @f4 0x140ed1ea0
namespace f4m_140ed1ea0 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FusionCoreConsumed::Event>*, BSTEventSink<FusionCoreConsumed::Event>*>: tells whether two items are the same.
struct BSTEventSinkFusionCoreConsumed_EventEqualFunctor {
    bool operator()(const BSTEventSinkFusionCoreConsumed_Event* a, const BSTEventSinkFusionCoreConsumed_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFusionCoreConsumed_EventPtrArray& array, BSTEventSinkFusionCoreConsumed_Event*& key, BSTEventSinkFusionCoreConsumed_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFusionCoreConsumed_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1ea0

// @f4 0x140ed1f00
namespace f4m_140ed1f00 {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFusionCoreConsumed_EventPtrArray& array, BSTEventSinkFusionCoreConsumed_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFusionCoreConsumed_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1f00

// @f4 0x140ed1f60
namespace f4m_140ed1f60 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<FusionCoreEjected::Event>*, BSTEventSink<FusionCoreEjected::Event>*>: tells whether two items are the same.
struct BSTEventSinkFusionCoreEjected_EventEqualFunctor {
    bool operator()(const BSTEventSinkFusionCoreEjected_Event* a, const BSTEventSinkFusionCoreEjected_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkFusionCoreEjected_EventPtrArray& array, BSTEventSinkFusionCoreEjected_Event*& key, BSTEventSinkFusionCoreEjected_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkFusionCoreEjected_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1f60

// @f4 0x140ed1fc0
namespace f4m_140ed1fc0 {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkFusionCoreEjected_EventPtrArray& array, BSTEventSinkFusionCoreEjected_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkFusionCoreEjected_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140ed1fc0
