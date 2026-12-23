// src/f4staging/f4blk_140810000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include <intrin.h>
#include <new>

// @f4 0x140814920
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140814920 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Appends a copy of the item.
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

struct BSTransformDeltaEvent;

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

// Only the members used here (the character count's name inferred).
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted
{
public:
    void MoveActorsPostPhysics();

    char pad_000c[0x94];
    unsigned int uiCurrentNumCharactersInScene;   // 0xa0
};

template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template<class T0, template<class> class T1 = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        T0* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
            delete pOld;
    }
    T0* operator->() const { return pPtr; }

    T0* pPtr;
};

typedef BSTSmartPointer<BGSSynchronizedAnimationInstance> InstancePointer;

extern BSTArray<InstancePointer, BSTArrayHeapAllocator> DAT_145a588b8;   // the finished instances

// The functor that moves the actors of running instances and drops the finished ones into the finished list.
// src: PC_PDB_2019 (<lambda_78923bfcb84659ab74c5bdcd6db12aea>)
struct lambda_78923bfcb84659ab74c5bdcd6db12aea
{
    BSContainer::ForEachResult operator()(const InstancePointer& arspInstance, bool& abShouldDelete) const
    {
        const bool bFinished = arspInstance->uiCurrentNumCharactersInScene == 0;
        if (!bFinished)
            arspInstance->MoveActorsPostPhysics();
        else
            DAT_145a588b8.Add(arspInstance);
        abShouldDelete = bFinished;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140814920
template void BSTArray<InstancePointer, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_78923bfcb84659ab74c5bdcd6db12aea>(
    const lambda_78923bfcb84659ab74c5bdcd6db12aea& aFunctor, bool abRemoveFast);
}   // namespace f4m_140814920
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
