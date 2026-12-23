// src/f4staging/f4blk_140540000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x140545610
namespace f4m_140545610 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_140005f30(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_140545610(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_140005f30(sink->target, node, index);
    }
}
}   // namespace f4m_140545610

// @f4 0x140545700
namespace f4m_140545700 {
struct PoolNode {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    PoolNode* next;
};

struct PoolBucket {
    uint32_t lock;
    uint32_t field_04;
    PoolNode* head;
    PoolNode** tail;

    bool PopHead(PoolNode*& node) {
        PoolNode* first = head;
        if (first == 0) {
            return false;
        }
        node = first;
        head = first->next;
        first->next = 0;
        return true;
    }
};

struct BucketPool {
    PoolBucket buckets[64];
    uint32_t cursor;
};

struct PoolOwner {
    void* target;
};

extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
void FUN_1405506b0(void* target, PoolNode* node, uint32_t index);

// Takes the next bucket in round-robin order, then drains its list one node at a time.
void FUN_140545700(BucketPool* pool, PoolOwner* owner) {
    uint32_t index;
    do {
        index = pool->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&pool->cursor), (index + 1) & 0x3f, index) != index);

    PoolBucket* bucket = &pool->buckets[index];
    PoolNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&bucket->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        bool popped = bucket->PopHead(node);
        if (popped && bucket->head == 0) {
            bucket->tail = &bucket->head;
        }

        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&bucket->lock), 0);

        if (!popped) {
            break;
        }
        FUN_1405506b0(owner->target, node, index);
    }
}
}   // namespace f4m_140545700

// @f4 0x1405457f0
namespace f4m_1405457f0 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_140006a20(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_1405457f0(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_1405457f0

// @f4 0x140545910
namespace f4m_140545910 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void FUN_1400041b0(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int FUN_140545910(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        FUN_1400041b0(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_140545910

// @f4 0x140545ad0
namespace f4m_140545ad0 {
class SortCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedArray {
public:
    uint32_t FUN_14053c860(SortCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void FUN_14053cb30(SortCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void FUN_140545ad0(SortCompare& compare);

    void* data;         // 00
    uint32_t capacity;  // 08
    uint32_t pad0c;     // 0c
    uint32_t size;      // 10
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedArray::FUN_140545ad0(SortCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = FUN_14053c860(compare, 0, last);
            if (0 < pivot) {
                FUN_14053cb30(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                FUN_14053cb30(compare, pivot + 1, last);
            }
        }
    }
}
}   // namespace f4m_140545ad0

// @f4 0x140545b50
namespace f4m_140545b50 {
class ScrapSortCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedScrapArray {
public:
    uint32_t FUN_14053c950(ScrapSortCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void FUN_14053cbc0(ScrapSortCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void FUN_140545b50(ScrapSortCompare& compare);

    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedScrapArray::FUN_140545b50(ScrapSortCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = FUN_14053c950(compare, 0, last);
            if (0 < pivot) {
                FUN_14053cbc0(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                FUN_14053cbc0(compare, pivot + 1, last);
            }
        }
    }
}
}   // namespace f4m_140545b50

// @f4 0x140545bd0
namespace f4m_140545bd0 {
class ScrapListCompare;

// src: reasoned name. An array sorted in place with a quicksort over index ranges.
class SortedScrapList {
public:
    uint32_t FUN_14053ca60(ScrapListCompare& compare, uint32_t low, uint32_t high);  // partitions [low, high], returns the pivot
    void FUN_14053cc50(ScrapListCompare& compare, uint32_t low, uint32_t high);        // sorts [low, high] recursively
    void FUN_140545bd0(ScrapListCompare& compare);

    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
    uint32_t pad14;     // 14
    uint32_t size;      // 18
};

// Sorts the whole array: the first quicksort step is done here, the halves recursively.
void SortedScrapList::FUN_140545bd0(ScrapListCompare& compare)
{
    if (size > 1) {
        uint32_t last = size - 1;
        if (0 < last) {
            uint32_t pivot = FUN_14053ca60(compare, 0, last);
            if (0 < pivot) {
                FUN_14053cc50(compare, 0, pivot - 1);
            }
            if (pivot < size - 1) {
                FUN_14053cc50(compare, pivot + 1, last);
            }
        }
    }
}
}   // namespace f4m_140545bd0

// @f4 0x140545c50
namespace f4m_140545c50 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

// src: PC_PDB_2019 (the key-only storage policy of a scatter-table set)
struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// A set's entry holds the key only (16 bytes: key, next).
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}
    const Value& GetValue() const { return key; }
    void SetValue(const Value&) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->GetValue());
                        pCurrent->SetValue(aValue);
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSFixedString, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTSetKeyValuePolicy> >, 8>
    StringSetTraits_t;
typedef BSTScatterTableKernel<StringSetTraits_t> StringSetKernel_t;

// src: PC_PDB_2019 0x140545c50
template bool StringSetKernel_t::SetAt<StringSetKernel_t::NoOpPreviousValueFunctor>(
    StringSetKernel_t::Entry* apTable, unsigned int auiHashValue, const StringSetKernel_t::Key& aKey, const StringSetKernel_t::Value& aValue, StringSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_140545c50

// @f4 0x140545da0
namespace f4m_140545da0 {
struct KeyObject;
struct TableValue;
struct Entry;

struct ObjectTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void FUN_141b10830(uint32_t* hash, const KeyObject* key, uint32_t seed);
bool FUN_140545c50(ObjectTable* table, Entry* entries, uint32_t hash, const KeyObject* const& key,
                   const TableValue& value, void* insertionResult);
void FUN_1405504b0(ObjectTable* table);

inline uint32_t HashObjectKey(const KeyObject* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

void FUN_140545da0(ObjectTable* table, const KeyObject* const& key,
                   const TableValue& value, void* insertionResult)
{
    const uint32_t hash = HashObjectKey(key);
    while (!FUN_140545c50(table, table->entries, hash, key, value, insertionResult))
        FUN_1405504b0(table);
}
}   // namespace f4m_140545da0

// @f4 0x140545ee0
namespace f4m_140545ee0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140534a10(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140545ee0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140534a10(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140545ee0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140545ee0

// @f4 0x140545fb0
namespace f4m_140545fb0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140535120(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140545fb0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140535120(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140545fb0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140545fb0
