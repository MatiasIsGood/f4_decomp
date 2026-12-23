// src/f4staging/f4blk_140f50000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x140f5e5c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f5e5c0 {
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

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        DestructItems(auiIndex, auiCount);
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
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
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

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
    }
};

class ActorKnowledge;

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

// src: PC_PDB_2019 (DetectionListener; vtable 0x142d42200, reference counted)
class DetectionListener : public NiRefObject
{
public:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge);   // slot 2
    virtual void Unknown03();                                                   // slot 3 (not called here)
    virtual void DetectionListenerRemoved(ActorKnowledge* apKnowledge);         // slot 4
};

// src: PC_PDB_2019 (NiPointer<DetectionListener>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The closure of the lambda in ActorKnowledge::UpdateDetectionListeners (0x140f5dbc0): it asks each listener for its
// priority, keeps the highest, and removes the listeners that are done (or all of them when bclearAll is set).
// src: PC_PDB_2019 (<lambda_9a28fc3d2bfe9d49e552d8df59f24232>; captures in order of use)
struct lambda_9a28fc3d2bfe9d49e552d8df59f24232
{
    BSContainer::ForEachResult operator()(NiPointer<DetectionListener>& aspListener, bool& abShouldDelete) const
    {
        const DETECTION_PRIORITY ePriority = aspListener->DetectionUpdated(spthis);
        if (ePriority == DETECTION_PRIORITY_NONE || bclearAll)
        {
            aspListener->DetectionListenerRemoved(pthis);
            abShouldDelete = true;
        }
        else if (ePriority > eHighestPriority)
        {
            eHighestPriority = ePriority;
        }
        return BSContainer::kContinue;
    }

    NiPointer<ActorKnowledge>& spthis;
    bool& bclearAll;
    ActorKnowledge* const pthis;
    DETECTION_PRIORITY& eHighestPriority;
};

// src: PC_PDB_2019 0x140f5e5c0
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::ConditionalRemove<lambda_9a28fc3d2bfe9d49e552d8df59f24232>(
    const lambda_9a28fc3d2bfe9d49e552d8df59f24232& aFunctor, bool abRemoveFast);
}   // namespace f4m_140f5e5c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
