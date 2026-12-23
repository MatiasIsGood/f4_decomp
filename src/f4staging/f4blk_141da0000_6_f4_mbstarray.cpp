// src/f4staging/f4blk_141da0000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>

// @f4 0x141da64a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141da64a0 {
#define BSTARRAY_SPECIAL_MEMBERS

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

extern __declspec(thread) int DAT_146a8c9c0;

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class hclClothData : public hkReferencedObject
{
};
class hclClothInstance : public hkReferencedObject
{
};
class hclBSWorld : public hkReferencedObject
{
};
class hkaSkeleton : public hkReferencedObject
{
};

namespace BSContainer
{
    // src: reasoned (the callees return 1 to go on)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The name of the extra data block (a BSFixedString global).
extern BSFixedString DAT_146544208;
// The scatter table's empty-chain sentinel (0xDEADBEEF).
extern uint32_t DAT_1438537d8;

class NiExtraData
{
public:
    NiExtraData(const BSFixedString& arName);
    virtual ~NiExtraData();

    uint32_t uiRefCount; // 0x08
    BSFixedString kName; // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray();

    // the game's map has template copies taking the element's raw pointer (Add<hkbBehaviorGraph*>)
    template <class Arg>
    uint32_t Add(Arg aArg)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(aArg);
        return uiIndex;
    }
};

struct BSTScatterTableDefaultHashPolicy
{
};

// Field names are guesses.
template <class Key, class HashPolicy>
class BSTSet
{
public:
    BSTSet() : uiSize(0), uiFree(0), uiLastFree(0), pSentinel(&DAT_1438537d8), pEntries(0) {}
    ~BSTSet();

    uint64_t uiHashPad;   // 0x00
    uint32_t uiPad;       // 0x08
    uint32_t uiSize;      // 0x0c
    uint32_t uiFree;      // 0x10
    uint32_t uiLastFree;  // 0x14
    void* pSentinel;      // 0x18
    uint64_t uiAllocPad;  // 0x20
    void* pEntries;       // 0x28
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap; // name is a guess
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];
        Page* pNext;
    };

    // src: reasoned
    class const_iterator
    {
    public:
        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}
        const T& operator*() const { return *pPos; }
        bool operator!=(const const_iterator& arOther) const { return pPos != arOther.pPos; }
        const_iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->Items + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Items;
            }
            return *this;
        }

        const T* pPos;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* pPos = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr && pPos >= pCurr->Items + N && pCurr->pNext)
            pPos = pCurr->pNext->Items;
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end()
                                           : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;        // 0x08
    Page** ppTail;      // 0x10
    Page* pCurr;        // 0x18
    Page* pAvail;       // 0x20
    char* pCurrAddPos;  // 0x28
    char* pCurrHeadPos; // 0x30
    unsigned int Size;  // 0x38
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int Mode>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry* pEntries[6];   // 0x00
        Node* pChildren[7];   // 0x30
        unsigned int uiCount; // 0x68
    };

    template <class Functor>
    static BSContainer::ForEachResult IterateNode(const Node* apNode, const Functor& arFunctor)
    {
        unsigned int uiCount = apNode->uiCount;
        if (uiCount) {
            Entry* const* ppEntry = apNode->pEntries;
            Node* const* ppChild = apNode->pChildren;
            for (; uiCount; --uiCount, ++ppEntry, ++ppChild) {
                if (*ppChild && FUN_141da87e0(*ppChild, arFunctor) != BSContainer::kContinue)
                    return BSContainer::kStop;
                if (arFunctor(**ppEntry) != BSContainer::kContinue)
                    return BSContainer::kStop;
            }
            if (*ppChild)
                return FUN_141da87e0(*ppChild, arFunctor);
        }
        return BSContainer::kContinue;
    }
};

template <class Key, class Value, class Entry, class Allocator, unsigned int N, unsigned int Mode>
class BSTBTree : public Allocator, public BSTBTreePolicy<Key, Value, Entry, Allocator, N, Mode>
{
public:
    typedef BSTBTreePolicy<Key, Value, Entry, Allocator, N, Mode> Policy;

    template <class Functor>
    void ForEach(const Functor& arFunctor) const
    {
        if (pRoot)
            Policy::IterateNode(pRoot, arFunctor);
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    typename Policy::Node* pRoot;
    typename Policy::Node* pAvailNodes;
};

template <class Key>
class BSTScrapSet
{
public:
    struct Entry
    {
        Key kKey;
    };

    template <class Functor>
    struct SetForEachConstShimFunctor
    {
        SetForEachConstShimFunctor(Functor& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(const Entry& arEntry) const { return FUN_141da7b10(&rFunctor, arEntry.kKey); }

        Functor& rFunctor;
    };

    template <class Functor>
    void ForEach(Functor& arFunctor) const
    {
        SetForEachConstShimFunctor<Functor> kShim(arFunctor);
        Map.ForEach(kShim);
    }

    BSTBTree<Key, Key, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

class BSClothExtraData : public NiExtraData
{
public:
    BSClothExtraData(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32> const& arClothDataA,
                     BSTScrapSet<hkRefPtr<hkaSkeleton> > const& arSkeletonSet);

    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;              // 0x18
    BSTSet<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy> SkeletonSet;     // 0x30
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;      // 0x60
    hkRefPtr<hclBSWorld> spClothWorld;                                               // 0x78
};

// The constructor's lambda: adds one skeleton to SkeletonSet.
struct lambda_85e82267b551e5ecce0eceadf7e0b186
{
    BSContainer::ForEachResult operator()(const hkRefPtr<hkaSkeleton>& arspSkeleton) const;

    BSClothExtraData* pThis;
};

typedef BSTScrapSet<hkRefPtr<hkaSkeleton> >::SetForEachConstShimFunctor<lambda_85e82267b551e5ecce0eceadf7e0b186> SkeletonShim;
typedef BSTBTree<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton> >::Entry,
                 BSTObjectArenaScrapAlloc, 128, 0> SkeletonTree;

// The game's own copies for this lambda: the lambda body, and BSTBTreePolicy::IterateNode for deeper nodes (found by ADL).
BSContainer::ForEachResult FUN_141da7b10(const lambda_85e82267b551e5ecce0eceadf7e0b186* apClosure,
                                         const hkRefPtr<hkaSkeleton>& arspSkeleton);
BSContainer::ForEachResult FUN_141da87e0(const SkeletonTree::Node* apNode, const SkeletonShim& arFunctor);

// src: PC_PDB_2019 0x141da64a0
BSClothExtraData::BSClothExtraData(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32> const& arClothDataA,
                                   BSTScrapSet<hkRefPtr<hkaSkeleton> > const& arSkeletonSet)
    : NiExtraData(DAT_146544208)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(50), false, 0, 0);
    for (const hkRefPtr<hclClothData>& spClothData : arClothDataA)
        ClothDataA.Add(spClothData.val());

    lambda_85e82267b551e5ecce0eceadf7e0b186 kAddSkeleton = { this };
    arSkeletonSet.ForEach(kAddSkeleton);
}
}   // namespace f4m_141da64a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
