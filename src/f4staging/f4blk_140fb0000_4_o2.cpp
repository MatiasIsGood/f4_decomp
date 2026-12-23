// src/f4staging/f4blk_140fb0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <utility>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "TESForm.h"

// @f4 0x140fb4060
namespace f4m_140fb4060 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class Explosion {
public:
    // src: PC_PDB_2019 Explosion::ExplodedLimb
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;
    };
};

typedef int CompareExplodedLimbs(const Explosion::ExplodedLimb&, const Explosion::ExplodedLimb&);

// src: PC_PDB_2019 0x140fb4060
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<Explosion::ExplodedLimb, CompareExplodedLimbs,
    BSTArrayHeapAllocator, Explosion::ExplodedLimb>(
    const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>& arArray,
    const Explosion::ExplodedLimb& arValue, CompareExplodedLimbs& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_140fb4060

// @f4 0x140fb4100
namespace f4m_140fb4100 {
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::ForEach<<lambda_6b8bcab96e4a6fe27364a0b74a53b3f9> >
// src: PC_PDB_2019 0x140fb4100
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSSoundHandle
{
public:
    bool IsPlaying() const;
    bool FUN_141ac81f0() const; // BSSoundHandle::GetSoundType (bool use)
    unsigned int uiID;
    unsigned int uiFlags;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];
    };
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
};

template <class T, class A> class Array_140fb4100 : public A
{
public:
    unsigned int uiSize; // +0x28
    T* begin() { return uiSize == 0 ? NULL : (T*)A::GetData(); }
    T* end() { return uiSize == 0 ? NULL : (T*)A::GetData() + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda_140fb4100
{
    bool* pbAllStopped;
    BSContainer::ForEachResult operator()(BSSoundHandle& arHandle) const
    {
        if (arHandle.FUN_141ac81f0() && !arHandle.IsPlaying())
            *pbAllStopped = false;
        return (BSContainer::ForEachResult)(*pbAllStopped != false);
    }
};

template BSContainer::ForEachResult Array_140fb4100<BSSoundHandle, BSTSmallArrayHeapAllocator<32> >::ForEach<Lambda_140fb4100>(const Lambda_140fb4100&);
}   // namespace f4m_140fb4100

// @f4 0x140fb41b0
namespace f4m_140fb41b0 {
struct Item_140fb41b0
{
    uint64_t FUN_141ac8600() const; // the item value

    void* data;
};

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray_140fb41b0
{
    Item_140fb41b0* Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item_140fb41b0*>(&heap) : heap; }
    Item_140fb41b0* begin() { return size == 0 ? NULL : Data(); }
    Item_140fb41b0* end() { return size == 0 ? NULL : Data() + size; }

    uint32_t        capacity; // 0x00
    uint32_t        unk04;
    Item_140fb41b0* heap;     // 0x08
    uint8_t         unk10[0x18];
    uint32_t        size;     // 0x28
};

// Raises the running maximum to the largest item value; always returns 1.
uint32_t FUN_140fb41b0(SmallArray_140fb41b0* items, uint64_t** maximum)
{
    for (Item_140fb41b0& item : *items)
    {
        if (item.FUN_141ac8600() > **maximum)
        {
            **maximum = item.FUN_141ac8600();
        }
    }
    return 1;
}
}   // namespace f4m_140fb41b0

// @f4 0x140fb4240
namespace f4m_140fb4240 {
struct SmallArray_140fb4240
{
    uint32_t capacityAndStorage; 
    uint32_t unk04;              
    union
    {
        void** heapEntries;
        uint64_t inlineStorage[2];
    };                           
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t count;              

    void** begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (void**)inlineStorage;
        return heapEntries;
    }

    void** end()
    {
        if (!count)
            return 0;
        void** entries;
        if (capacityAndStorage & 0x80000000)
            entries = (void**)inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

bool FUN_141ac81f0(void** item);
void FUN_141ac8110(void** item);

int FUN_140fb4240(SmallArray_140fb4240* self)
{
    void** it = self->begin();
    void** end = self->end();
    for (; it != end; ++it)
    {
        if (FUN_141ac81f0(it))
            FUN_141ac8110(it);
    }
    return 1;
}
}   // namespace f4m_140fb4240

// @f4 0x140fb42c0
namespace f4m_140fb42c0 {
struct BodyId_140fb42c0 {
    uint32_t id;
};

struct BTreeNode_140fb42c0 {
    BodyId_140fb42c0 entries[8];
    BTreeNode_140fb42c0* children[9];
    uint32_t count;
};

struct EntryAccum_140fb42c0 {
    BodyId_140fb42c0 entry;
    uint32_t unk04;
    BTreeNode_140fb42c0* rightChild;
};

struct PrevValDetect_140fb42c0 {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree_140fb42c0 {
    bool InsertEntry(BTreeNode_140fb42c0* node, uint32_t& splitFlag, EntryAccum_140fb42c0& outAccum,
                     const BodyId_140fb42c0& key, const BodyId_140fb42c0& val,
                     PrevValDetect_140fb42c0& prevVal, bool failIfPresent);
};

extern "C" {
void FUN_140fb6ae0(BTreeNode_140fb42c0* node, uint32_t idx, uint32_t count);
BTreeNode_140fb42c0* FUN_140fb6330(BTree_140fb42c0* self);
void FUN_140fb5af0(EntryAccum_140fb42c0* accum, BTreeNode_140fb42c0* node, uint32_t idx);
void FUN_140fb62a0(BTreeNode_140fb42c0* dst, uint32_t dstIdx, BTreeNode_140fb42c0* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140fb42c0
bool BTree_140fb42c0::InsertEntry(BTreeNode_140fb42c0* node, uint32_t& splitFlag, EntryAccum_140fb42c0& outAccum,
                                  const BodyId_140fb42c0& key, const BodyId_140fb42c0& val,
                                  PrevValDetect_140fb42c0& prevVal, bool failIfPresent) {
    uint32_t count = node->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        uint32_t k = key.id;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= node->entries[mid].id) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && node->entries[hi].id == k) {
            if (!failIfPresent) {
                prevVal.notFound = 0;
                return true;
            }
            prevVal.notFound = 0;
            return false;
        }
    }

    EntryAccum_140fb42c0 childAccum;
    childAccum.rightChild = 0;
    BTreeNode_140fb42c0* child = node->children[hi];
    if (child) {
        bool ret = InsertEntry(child, splitFlag, childAccum, key, val, prevVal, failIfPresent);
        if (splitFlag == 0) {
            return ret;
        }
    } else {
        childAccum.entry.id = key.id;
        splitFlag = 1;
    }

    if (count < 8) {
        FUN_140fb6ae0(node, hi, count);
        new (&node->entries[hi]) BodyId_140fb42c0(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        node->count = count + 1;
        splitFlag = 0;
        return true;
    }

    BTreeNode_140fb42c0* newNode = FUN_140fb6330(this);
    if (hi < 4) {
        FUN_140fb5af0(&outAccum, node, 3);
        uint32_t moveCount = 3 - hi;
        if (moveCount != 0) {
            BodyId_140fb42c0* ep = &node->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(BodyId_140fb42c0),
                      ep, moveCount * sizeof(BodyId_140fb42c0));
            memmove_s((node->children + 2) + hi, moveCount * sizeof(BTreeNode_140fb42c0*),
                      (node->children + 1) + hi, moveCount * sizeof(BTreeNode_140fb42c0*));
        }
        new (&node->entries[hi]) BodyId_140fb42c0(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        memcpy_s(&newNode->entries[0], 4 * sizeof(BodyId_140fb42c0),
                 &node->entries[4], 4 * sizeof(BodyId_140fb42c0));
        memcpy_s(&newNode->children[1], 4 * sizeof(BTreeNode_140fb42c0*),
                 &node->children[5], 4 * sizeof(BTreeNode_140fb42c0*));
    } else {
        uint32_t rIdx = hi - 4;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            FUN_140fb5af0(&outAccum, node, 4);
            uint32_t insIdx = rIdx - 1;
            FUN_140fb62a0(newNode, 0, node, 5, insIdx);
            new (&newNode->entries[insIdx]) BodyId_140fb42c0(childAccum.entry);
            newNode->children[insIdx + 1] = childAccum.rightChild;
            copyStart = rIdx;
        } else {
            outAccum.entry = childAccum.entry;
            outAccum.rightChild = childAccum.rightChild;
        }
        if (copyStart < 4) {
            FUN_140fb62a0(newNode, copyStart, node, copyStart + 4, 4 - copyStart);
        }
    }
    node->count = 4;
    newNode->count = 4;
    newNode->children[0] = outAccum.rightChild;
    outAccum.rightChild = newNode;
    return true;
}
}   // namespace f4m_140fb42c0

// @f4 0x140fb45a0
namespace f4m_140fb45a0 {
// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

struct hknpBodyId
{
    uint32_t serialAndIndex;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;

    void* unk00;
};

template <class Key>
struct BSTScrapSet
{
    struct Entry
    {
        Key key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    // src: reasoned name
    enum
    {
        kMaxEntries = ((NodeSize - sizeof(void*) - sizeof(uint32_t)) / (sizeof(Entry) + sizeof(void*))) & ~1u
    };

    struct Node
    {
        Entry entries[kMaxEntries];
        Node* children[kMaxEntries + 1];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += kMaxEntries;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x140fb45a0
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace)
{
    EntryAccum accum;
    unsigned int promoted = 0;
    Node* oldRoot = root;
    PreviousValueInvokedDetect<Functor> detect(functor);
    bool result = InsertEntry(oldRoot, promoted, accum, key, value, detect, replace);
    if (promoted)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        root = newRoot;
    }
    size += detect.added;
    return result;
}

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0> BodyIdTreePolicy;

template bool BodyIdTreePolicy::InsertEntry<BodyIdTreePolicy::NoOpFunctor>(BodyIdTreePolicy::Node*&, const hknpBodyId&, const hknpBodyId&, BodyIdTreePolicy::NoOpFunctor&, bool);
}   // namespace f4m_140fb45a0

// @f4 0x140fb4680
namespace f4m_140fb4680 {
extern "C" void *FUN_141b138a0(void *pool, unsigned int size);
extern "C" void FUN_140fb45a0(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_140fb4680 {
    char pad_a[0x20];
    PoolNode_140fb4680 *next;
    char pad_b[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_140fb4680 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_140fb4680 *slot;
    PoolNode_140fb4680 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_140fb4680(SlotPool_140fb4680 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_140fb4680 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_140fb4680 *)FUN_141b138a0(pool, 0x80);
            pool->node_count += 0x8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    FUN_140fb45a0(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_140fb4680

// @f4 0x140fb4720
namespace f4m_140fb4720 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_140fb4720(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140fb4720

// @f4 0x140fb4780
namespace f4m_140fb4780 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4_140fb4780(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_140fb4780

// @f4 0x140fb47e0
namespace f4m_140fb47e0 {
// src: PC_PDB_2019 0x140fb47e0

// Stand-in declarations for the classes this unit needs; include/ does not define them yet.

// A Havok body identifier: a 32-bit handle.
struct hknpBodyId
{
    unsigned int uiValue;
};

// A set of scrap entries keyed by a handle.
template <typename Key>
struct BSTScrapSet
{
    struct Entry
    {
        unsigned int uiKey;
    };
};

// Arena allocator the B-tree policy derives from.
struct BSTObjectArenaScrapAlloc
{
};

// B-tree policy over a fixed-size node.
template <typename Key, typename Value, typename Entry, typename Alloc, unsigned int uiNodeSize, unsigned int uiFlags>
struct BSTBTreePolicy : Alloc
{
    struct Node
    {
        Entry Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    // Functor that does nothing: Search only reports whether the key is present.
    struct NoOpFunctor
    {
    };

private:
    template <typename Functor>
    static bool Search(Node const* apNode, Key const& arKey, Functor& arFunctor);
};

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapBodyBTree;

// Looks a body id up in the B-tree, descending through the child at the lower bound.
template <>
template <>
bool ScrapBodyBTree::Search<ScrapBodyBTree::NoOpFunctor>(ScrapBodyBTree::Node const* apNode,
                                                         hknpBodyId const& arKey,
                                                         ScrapBodyBTree::NoOpFunctor& arFunctor)
{
    ScrapBodyBTree::Node* node = const_cast<ScrapBodyBTree::Node*>(apNode);
    do
    {
        unsigned int count = node->uiUsedEntries;
        unsigned int low = 0;
        unsigned int index = node->uiUsedEntries;
        if (count != 0)
        {
            unsigned int target = arKey.uiValue;
            while (low < index)
            {
                unsigned int mid = (low + index) / 2;
                if (target <= node->Entries[mid].uiKey)
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->Entries[index].uiKey == target)
                return true;
        }
        node = node->pNodes[index];
    } while (node);
    return false;
}
}   // namespace f4m_140fb47e0

// @f4 0x140fb4860
namespace f4m_140fb4860 {
struct Arg;
void FUN_140fb4680(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_140fb4860(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_140fb4680(a, b, c, d, false);
}
}   // namespace f4m_140fb4860

// @f4 0x140fb4880
namespace f4m_140fb4880 {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FUN_140fb3fc0(const SortedArray* entries, const ArrayEntry& entry, EntryCompare compare);
extern void FUN_140fb6150(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_140fb4880(SortedArray* entries, const ArrayEntry& entry, EntryCompare compare)
{
    const int32_t index = FUN_140fb3fc0(entries, entry, compare);
    if (index != -1)
        FUN_140fb6150(entries, index, entry);
    return index;
}
}   // namespace f4m_140fb4880

// @f4 0x140fb48c0
namespace f4m_140fb48c0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_140fb2ee0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140fb48c0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_140fb2ee0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140fb48c0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140fb48c0

// @f4 0x140fb49a0
namespace f4m_140fb49a0 {
extern "C" void FUN_140699cc0(void* self);

struct Cls_140fb49a0 {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" bool FUN_140fb49a0(void** slot, void** src, void** dst)
{
    Cls_140fb49a0* rdi = static_cast<Cls_140fb49a0*>(*src);
    if (rdi != nullptr) {
        _InterlockedIncrement(&rdi->refCount);
    }
    Cls_140fb49a0* rbx = static_cast<Cls_140fb49a0*>(*slot);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool sil = false;
    void** r14 = dst;
    Cls_140fb49a0* rax = static_cast<Cls_140fb49a0*>(
        _InterlockedCompareExchangePointer(slot, rdi, rbx));
    Cls_140fb49a0* rcx = static_cast<Cls_140fb49a0*>(*r14);
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        *r14 = rax;
        if (rcx != nullptr) {
            FUN_140699cc0(rcx);
        }
    }
    if (*r14 == rbx) {
        if (rbx != rdi) {
            if (rdi != nullptr) {
                _InterlockedIncrement(&rdi->refCount);
            }
            if (rbx != nullptr) {
                FUN_140699cc0(rbx);
            }
        }
        sil = true;
    }
    if (rbx != nullptr) {
        FUN_140699cc0(rbx);
    }
    if (rdi != nullptr) {
        FUN_140699cc0(rdi);
    }
    return sil;
}
}   // namespace f4m_140fb49a0

// @f4 0x140fb4a50
namespace f4m_140fb4a50 {
struct hkVector4_140fb4a50
{
    __m128 m_quad;
};

struct hkTransform_140fb4a50
{
    hkVector4_140fb4a50 m_col0;
    hkVector4_140fb4a50 m_col1;
    hkVector4_140fb4a50 m_col2;
    hkVector4_140fb4a50 m_translation;
};

struct QueryFilterData_140fb4a50
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140fb4a50 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140fb4a50 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140fb4a50 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_140fb1f20(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140fb4a50* queryFilterData, void* targetShape, hkTransform_140fb4a50* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_140fb4a50(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140fb4a50* targetFilterData, void* queryInfo, const hkTransform_140fb4a50* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140fb4a50 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_140fb1f20(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140fb4a50

// @f4 0x140fb4ca0
namespace f4m_140fb4ca0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140fb4ca0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140fb4ca0

// @f4 0x140fb4cc0
namespace f4m_140fb4cc0 {
void FUN_141b10d00(void*);

void* FUN_140fb4cc0(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140fb4cc0

// @f4 0x140fb4cf0
namespace f4m_140fb4cf0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_140fb4cf0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4cf0

// @f4 0x140fb4d40
namespace f4m_140fb4d40 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_140fb4d40(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4d40

// @f4 0x140fb4d90
namespace f4m_140fb4d90 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_140fb4d90(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4d90

// @f4 0x140fb4de0
namespace f4m_140fb4de0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_140fb4de0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140fb4de0

// @f4 0x140fb4e30
namespace f4m_140fb4e30 {
void FUN_141b10d00(void*);

void* FUN_140fb4e30(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace f4m_140fb4e30

// @f4 0x140fb4f40
#pragma push_macro("g_vectorfConstants")
namespace f4m_140fb4f40 {
#define g_vectorfConstants DAT_143828450

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
    BodyId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
    MaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    BodyId m_bodyId;
    MaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = BodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = MaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};
struct CollectorMethods;
extern const CollectorMethods DAT_142c4a7d8;
extern const CollectorMethods DAT_142c4a818;
extern const CollectorMethods DAT_142c65fe8;
class hknpCollisionQueryCollector {
protected:
  const CollectorMethods *methods;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : methods(&DAT_142c4a7d8), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
protected:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  __forceinline hknpClosestHitCollector() {
    methods = &DAT_142c4a818;
    m_hit.reset();
    reset();
  }
  __forceinline void reset() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.reset();
    m_hasHit = false;
  }
};



struct BSPointerHandle {
    unsigned handle;
    BSPointerHandle(const BSPointerHandle &aOther) : handle(aOther.handle) {}
};
extern const BSPointerHandle DAT_1438cce04;

class Explosion {
public:
    char pad000[0x590];
    BSPointerHandle hOwner;
};

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &);
struct SmartPtr_14000ac90 {
    TESObjectREFR *p;
    __forceinline SmartPtr_14000ac90(BSPointerHandle ahHandle) : p(0) { ResolveHandle_14000ac90(&ahHandle.handle, *this); }
    ~SmartPtr_14000ac90() { if (p) p->DecRefCount(); }
};

class hknpBSWorld;
extern const CollectorMethods DAT_142d551e8;

class ExplosionClosestHitCollector : public hknpClosestHitCollector {
public:
    ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld);
    const Explosion *pExplosion;
    const TESObjectREFR *pExplosionOwner;
    const hknpBSWorld &rWorld;
};

// src: PC_PDB_2019 0x140fb4f40
ExplosionClosestHitCollector::ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld)
    : pExplosion(apExplosion), rWorld(arWorld) {
    methods = &DAT_142d551e8;
    SmartPtr_14000ac90 spOwner(apExplosion ? BSPointerHandle(apExplosion->hOwner) : BSPointerHandle(DAT_1438cce04));
    pExplosionOwner = spOwner.p;
}
}   // namespace f4m_140fb4f40
#pragma pop_macro("g_vectorfConstants")
