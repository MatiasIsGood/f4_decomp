// src/f4staging/f4blk_140220000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>

// @f4 0x14022a020
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a020 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0c20;
extern uint32_t DAT_1458e0c78;
extern void FUN_142b5f5a0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a020()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0c78 & initialized) == 0) {
        DAT_1458e0c78 |= initialized;
        DAT_1458e0c20.Initialize();
        FUN_142936bcc(&FUN_142b5f5a0);
    }
    return &DAT_1458e0c20;
}
}   // namespace f4m_14022a020
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a0c0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a0c0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0e80;
extern uint32_t DAT_1458e0ed8;
extern void FUN_142b5f5b0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a0c0()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0ed8 & initialized) == 0) {
        DAT_1458e0ed8 |= initialized;
        DAT_1458e0e80.Initialize();
        FUN_142936bcc(&FUN_142b5f5b0);
    }
    return &DAT_1458e0e80;
}
}   // namespace f4m_14022a0c0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a160
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a160 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0d40;
extern uint32_t DAT_1458e0d98;
extern void FUN_142b5f5c0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a160()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0d98 & initialized) == 0) {
        DAT_1458e0d98 |= initialized;
        DAT_1458e0d40.Initialize();
        FUN_142936bcc(&FUN_142b5f5c0);
    }
    return &DAT_1458e0d40;
}
}   // namespace f4m_14022a160
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a200
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a200 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0fd0;
extern uint32_t DAT_1458e1028;
extern void FUN_142b5f5d0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a200()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e1028 & initialized) == 0) {
        DAT_1458e1028 |= initialized;
        DAT_1458e0fd0.Initialize();
        FUN_142936bcc(&FUN_142b5f5d0);
    }
    return &DAT_1458e0fd0;
}
}   // namespace f4m_14022a200
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a2a0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a2a0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0ce0;
extern uint32_t DAT_1458e0d38;
extern void FUN_142b5f5e0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a2a0()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0d38 & initialized) == 0) {
        DAT_1458e0d38 |= initialized;
        DAT_1458e0ce0.Initialize();
        FUN_142936bcc(&FUN_142b5f5e0);
    }
    return &DAT_1458e0ce0;
}
}   // namespace f4m_14022a2a0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a340
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a340 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0f70;
extern uint32_t DAT_1458e0fc8;
extern void FUN_142b5f5f0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a340()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0fc8 & initialized) == 0) {
        DAT_1458e0fc8 |= initialized;
        DAT_1458e0f70.Initialize();
        FUN_142936bcc(&FUN_142b5f5f0);
    }
    return &DAT_1458e0f70;
}
}   // namespace f4m_14022a340
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a3e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a3e0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0b50;
extern uint32_t DAT_1458e0ba8;
extern void FUN_142b5f600();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a3e0()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0ba8 & initialized) == 0) {
        DAT_1458e0ba8 |= initialized;
        DAT_1458e0b50.Initialize();
        FUN_142936bcc(&FUN_142b5f600);
    }
    return &DAT_1458e0b50;
}
}   // namespace f4m_14022a3e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a480
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14022a480 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState DAT_1458e0bb0;
extern uint32_t DAT_1458e0c08;
extern void FUN_142b5f610();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_14022a480()
{
    const uint32_t initialized = 1;
    if ((DAT_1458e0c08 & initialized) == 0) {
        DAT_1458e0c08 |= initialized;
        DAT_1458e0bb0.Initialize();
        FUN_142936bcc(&FUN_142b5f610);
    }
    return &DAT_1458e0bb0;
}
}   // namespace f4m_14022a480
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a520
namespace f4m_14022a520 {
struct EventArrayStorage;

struct DispatchLock
{
    union
    {
        uint32_t owner;
        volatile uint64_t state;
    };
};

extern DispatchLock DAT_1458e0e20;
extern uint32_t DAT_1458e0e24;
extern EventArrayStorage DAT_1458e0e28;
extern uint32_t DAT_1458e0e38;
extern EventArrayStorage DAT_1458e0e40;
extern uint32_t DAT_1458e0e50;
extern EventArrayStorage DAT_1458e0e58;
extern uint32_t DAT_1458e0e68;
extern bool DAT_1458e0e70;
extern uint32_t DAT_1458e0e78;

void FUN_141b10fd0(EventArrayStorage* storage);
void FUN_141b10d00(uint32_t* count);
void DAT_142b5f620();
int FUN_142936bcc(void (*cleanup)());

DispatchLock* FUN_14022a520()
{
    if (!(DAT_1458e0e78 & 1))
    {
        DAT_1458e0e78 |= 1;
        DAT_1458e0e20.owner = 0;
        DAT_1458e0e24 = 0;
        (void)DAT_1458e0e20.state;
        FUN_141b10fd0(&DAT_1458e0e28);
        FUN_141b10d00(&DAT_1458e0e38);
        FUN_141b10fd0(&DAT_1458e0e40);
        FUN_141b10d00(&DAT_1458e0e50);
        FUN_141b10fd0(&DAT_1458e0e58);
        FUN_141b10d00(&DAT_1458e0e68);
        void (*cleanup)() = DAT_142b5f620;
        DAT_1458e0e70 = false;
        FUN_142936bcc(cleanup);
    }
    return &DAT_1458e0e20;
}
}   // namespace f4m_14022a520

// @f4 0x14022a5c0
namespace f4m_14022a5c0 {
struct Node {
    uint8_t pad0[0x30];
    Node* next;
    uint8_t pad38[0x30];
    int state;
};

struct Pool {
    uint8_t pad0[0x8];
    int count;
    uint8_t padc[0xc];
    Node* freeList;
};

bool FUN_14022a640(Pool* self, Node* node, int* out, void* a, void* b);

bool FUN_14022a5c0(Pool* self, Node** pp, void* a, void* b)
{
    Node* n = *pp;
    int removed = 0;
    bool r = FUN_14022a640(self, n, &removed, a, b);
    if (removed != 0) {
        if (n->state == 0) {
            Node* nx = n->next;
            if (nx) {
                *pp = nx;
                Node* head = self->freeList;
                n->next = head;
                (&n->state)[0] = 0;
                self->freeList = n;
            }
        }
    }
    self->count -= r;
    return r;
}
}   // namespace f4m_14022a5c0

// @f4 0x14022a640
namespace f4m_14022a640 {
class ScrapHeap;
class TESObjectREFR;

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };
};

struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase
{
};

template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct NoOpFunctor
    {
    };

    struct Node
    {
        EntryType Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

private:
    static void ShiftLeft(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
    void HandleUnderflow(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    void RemoveEntryFromNonLeaf(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    template <class Functor>
    bool RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor);
};

// src: PC_PDB_2019 0x14022a640
template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
template <class Functor>
bool BSTBTreePolicy<Key, Value, EntryType, Allocator, SIZE, FLAGS>::RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor)
{
    bool bRemoved = false;
    unsigned int uiLow = 0;
    unsigned int uiUsed = apNode->uiUsedEntries;
    unsigned int uiHigh = uiUsed;
    while (uiLow < uiHigh)
    {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        if (arKey <= apNode->Entries[uiMid].Elem)
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    Node* pChild = apNode->pNodes[uiHigh];
    if (uiHigh < uiUsed && apNode->Entries[uiHigh].Elem == arKey)
    {
        if (pChild == NULL)
        {
            --uiUsed;
            ShiftLeft(apNode, uiHigh, uiUsed);
            apNode->uiUsedEntries = uiUsed;
            aruiHeightModified = uiUsed < 3;
        }
        else
        {
            RemoveEntryFromNonLeaf(apNode, pChild, aruiHeightModified, uiHigh);
            if (aruiHeightModified)
                HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
        }
        bRemoved = true;
    }
    else if (pChild)
    {
        bRemoved = RemoveEntry(pChild, aruiHeightModified, arKey, arFunctor);
        if (aruiHeightModified)
            HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
    }
    return bRemoved;
}

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ReferenceTreePolicy;
template bool ReferenceTreePolicy::RemoveEntry<ReferenceTreePolicy::NoOpFunctor>(Node*, unsigned int&, TESObjectREFR* const&, NoOpFunctor&);
}   // namespace f4m_14022a640

// @f4 0x14022a780
namespace f4m_14022a780 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool FUN_14022a780(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::FUN_14022a780(const uint32_t* key)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *key;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace f4m_14022a780

// @f4 0x14022a800
namespace f4m_14022a800 {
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

extern HashEntry* FUN_1402438b0(HashTable* table, HashEntry* entries);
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
bool FUN_14022a800(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_1402438b0(table, entries);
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
}   // namespace f4m_14022a800

// @f4 0x14022a970
namespace f4m_14022a970 {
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

extern "C" ScatterTableEntry* FUN_140243910(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_14022a970(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_14022a970(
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
                ScatterTableEntry* freeEntry = FUN_140243910(this, entries);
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
}   // namespace f4m_14022a970

// @f4 0x14022aae0
namespace f4m_14022aae0 {
struct KeyPair_14022aae0 { uint32_t a; uint32_t b; };

struct ScatterEntry_14022aae0 {
    KeyPair_14022aae0 key;
    ScatterEntry_14022aae0* next;
    ScatterEntry_14022aae0(const KeyPair_14022aae0& newKey, ScatterEntry_14022aae0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_14022aae0;
extern ScatterEntry_14022aae0* FUN_140243970(ScatterTable_14022aae0* table, ScatterEntry_14022aae0* entries);
extern void FUN_141b10830(uint32_t* outHash, KeyPair_14022aae0 key, uint32_t seed);

struct ScatterTable_14022aae0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14022aae0* sentinel;
    bool SetAt(ScatterEntry_14022aae0* entries, uint32_t hash, const KeyPair_14022aae0* key);
};

// src: PC_PDB_2019 0x14022aae0
bool ScatterTable_14022aae0::SetAt(ScatterEntry_14022aae0* entries, uint32_t hash, const KeyPair_14022aae0* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_14022aae0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_14022aae0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_14022aae0* cur = entry;
            do {
                if (cur->key.a == key->a && cur->key.b == key->b) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_14022aae0* freeEntry = FUN_140243970(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_14022aae0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_14022aae0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_14022aae0), entry, sizeof(ScatterEntry_14022aae0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_14022aae0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14022aae0

// @f4 0x14022ac20
namespace f4m_14022ac20 {
struct Arg;
void FUN_14018dac0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_14022ac20(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_14018dac0(a, b, c, d, false);
}
}   // namespace f4m_14022ac20

// @f4 0x14022ac40
namespace f4m_14022ac40 {
struct FormMapEntry
{
    uint32_t formId;
    void* value;
    FormMapEntry* next;
};

struct FormMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    FormMapEntry* chainEnd;
    void* allocator;
    FormMapEntry* entries;
};

void FUN_141b107a0(uint32_t* hash, uint32_t formId, uint32_t seed);
void FUN_14024a140(FormMap* map);
bool FUN_14022a800(FormMap* map, FormMapEntry* entries, uint32_t hash,
                  const uint32_t* formId, void* const* value, void* insertionContext);

void FUN_14022ac40(FormMap* map, const uint32_t* formId, void* const* value,
                   void* insertionContext)
{
    uint32_t computedHash;
    FUN_141b107a0(&computedHash, *formId, 0);
    const uint32_t hash = computedHash;

    while (!FUN_14022a800(map, map->entries, hash, formId, value, insertionContext))
        FUN_14024a140(map);
}
}   // namespace f4m_14022ac40

// @f4 0x14022acd0
namespace f4m_14022acd0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14024a250(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14022a970(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14022acd0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14022a970(table, table->entries, keyHash, key, value, extra)) {
        FUN_14024a250(table);
    }
}
}   // namespace f4m_14022acd0

// @f4 0x14022ad60
namespace f4m_14022ad60 {
struct HashEntry;
struct InsertPolicy;

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_14022aae0(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, const InsertPolicy* policy, bool* inserted);
void FUN_14024a360(HashTable* table);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

void FUN_14022ad60(HashTable* table, const uint64_t* key,
                   const InsertPolicy* policy, bool* inserted)
{
    const uint32_t hash = HashKey(*key);

    while (!FUN_14022aae0(table, table->entries, hash, key, policy, inserted))
    {
        FUN_14024a360(table);
    }
}
}   // namespace f4m_14022ad60

// @f4 0x14022adf0
namespace f4m_14022adf0 {
template <class T, class Allocator> class BSTArray;
class SortedEntry;
typedef BSTArray<SortedEntry*, BSTArrayHeapAllocator> SortedEntries;

int FUN_140221670(const SortedEntries& entries, SortedEntry* const& entry,
                  void* context, bool& found);
void FUN_1402446e0(SortedEntries& entries, uint32_t index, SortedEntry* const& entry);

// src: binary search followed by insertion of a pointer at the returned index.
int InsertSortedEntry(SortedEntries& entries, SortedEntry* const& entry, void* context)
{
    bool found;
    int index = FUN_140221670(entries, entry, context, found);
    if (index != -1)
        FUN_1402446e0(entries, index, entry);
    return index;
}
}   // namespace f4m_14022adf0

// @f4 0x14022ae40
namespace f4m_14022ae40 {
struct Registry;
struct VisitContext;

struct RegistryEntry
{
    void* dispatch;
    void* owner;
    uint32_t flags;
    uint32_t id;
};

struct ObjectHandle
{
    uint32_t value;
};

struct ScratchArrayBase
{
    void* heap;
    ObjectHandle* entries;
    uint32_t size;
};

struct ScratchArray : ScratchArrayBase
{
    uint32_t insertionState;
};

struct ScratchAllocator
{
    const void* dispatch;
    ScratchArrayBase* array;
};

extern const void* DAT_142c49db8[];
void FUN_141b10d00(uint32_t* state);
uint32_t FUN_141b10d80(uint32_t* state, ScratchAllocator* allocator, uint32_t size, uint32_t elementSize);
void FUN_141b10fc0(uint32_t* state);
void FUN_141b114b0(ScratchArrayBase* array);
bool FUN_140241910(Registry* registry, RegistryEntry* entry);
void FUN_14022af40(Registry* registry, uint32_t id, const ObjectHandle& handle, ScratchArray* handles, VisitContext* context);

bool FUN_14022ae40(Registry* registry, RegistryEntry* entry, const ObjectHandle& handle, VisitContext* context)
{
    if (FUN_140241910(registry, entry))
    {
        ScratchArray handles;
        handles.heap = 0;
        handles.entries = 0;
        handles.size = 0;
        FUN_141b10d00(&handles.insertionState);
        if (handle.value)
        {
            ScratchAllocator allocator = { DAT_142c49db8, &handles };
            uint32_t index = FUN_141b10d80(&handles.insertionState, &allocator, handles.size, sizeof(ObjectHandle));
            if (index != UINT32_MAX)
            {
                ObjectHandle* destination = handles.entries + index;
                if (destination)
                    *destination = handle;
            }
        }
        FUN_14022af40(registry, entry->id, handle, &handles, context);
        if (handles.entries)
        {
            FUN_141b114b0(&handles);
            handles.insertionState = 0;
        }
        FUN_141b10fc0(&handles.insertionState);
        return true;
    }
    return false;
}
}   // namespace f4m_14022ae40
