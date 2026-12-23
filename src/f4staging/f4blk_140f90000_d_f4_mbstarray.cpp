// src/f4staging/f4blk_140f90000_d_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f9d3a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f9d3a0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage; the top bit says the local buffer is in use)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size); }

    // Out of line; the instances over anonymous-namespace types bind by address (see below).
    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::QBuffer()));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::QBuffer()));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

class NiAVObject;
class hkbContext;

// src: PC_PDB_2019 (BShkbAnimationGraph)
class BShkbAnimationGraph
{
public:
    NiAVObject* GetTarget() const { return GetTargetImpl(); }

private:
    NiAVObject* GetTargetImpl() const;
};

namespace BShkbAnimationGraphHelpers
{
    BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}

// The target object of the graph a behavior context belongs to.
inline NiAVObject* GetTarget(const hkbContext& arContext)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    return pGraph ? pGraph->GetTarget() : 0;
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ContactListenerData, 88 bytes: an object at 0x30, the owner it belongs to at 0x38)
    struct ContactListenerData
    {
        char cData00[0x30];
        void* pObject;   // 0x30
        void* pOwner;    // 0x38
        char cData40[0x18];
    };

}

// `anonymous namespace'::RevertRagdollState and the two BSTArray<ContactListenerData> removals: their names carry the
// anonymous namespace, so they are bound by address.
void FUN_140f9c940(ContactListenerData& arData, NiAVObject* apTarget);
void FUN_140fa0120(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >* apArray, uint32_t auiIndex, uint32_t auiCount);
void FUN_140fa0370(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >* apArray, uint32_t auiIndex, uint32_t auiCount);

template <>
inline void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::Remove(uint32_t auiIndex, uint32_t auiCount)
{
    FUN_140fa0120(this, auiIndex, auiCount);
}

template <>
inline void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::RemoveFast(uint32_t auiIndex, uint32_t auiCount)
{
    FUN_140fa0370(this, auiIndex, auiCount);
}

// The lambda that reverts and removes the first listener data of an owner (the graph's target is passed when the
// data has no object of its own).
class lambda_ef047d217904173c4d6b9bc3181264e2
{
public:
    BSContainer::ForEachResult operator()(ContactListenerData& arEntry, bool& rbRemove) const
    {
        rbRemove = arEntry.pOwner == pOwner;
        if (rbRemove)
        {
            if (arEntry.pObject)
                FUN_140f9c940(arEntry, 0);
            else
                FUN_140f9c940(arEntry, GetTarget(*pContext));
        }
        return rbRemove ? BSContainer::Stop : BSContainer::Continue;
    }

    void* pOwner;
    const hkbContext* pContext;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140f9d3a0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::ConditionalRemove<lambda_ef047d217904173c4d6b9bc3181264e2>(
    const lambda_ef047d217904173c4d6b9bc3181264e2& aFunctor, bool abRemoveFast);
}   // namespace f4m_140f9d3a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
