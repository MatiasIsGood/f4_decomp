// src/f4staging/f4blk_1407d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1407d4690
namespace f4m_1407d4690 {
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
    // A copy of its own: an iterator passed by value goes out as a copy in memory (the call to RemoveFast shows it).
    BSTArrayIterator(const BSTArrayIterator& arOther) : pEntry(arOther.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it.  src: PC_PDB_2019 (size N + 8)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return uiLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    // Removes items, keeping the order.
    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            const unsigned int uiMoveCount = size - auiIndex - auiCount;
            MoveItems(this->QBuffer(), auiIndex, auiIndex + auiCount, uiMoveCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(const iterator& aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter);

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

// The functor BGSWaterAudio hands to ConditionalRemove: drops the one point it was given and stops.  src: PC_PDB_2019
// (<lambda_aa0ff58c8be2cc8e97e483cf68e38931>; capture name inferred)
struct lambda_aa0ff58c8be2cc8e97e483cf68e38931
{
    BSContainer::ForEachResult operator()(NiPoint3& arPoint, bool& abShouldDelete) const
    {
        abShouldDelete = &arPoint == rpPoint;
        return abShouldDelete ? BSContainer::kStop : BSContainer::kContinue;
    }

    NiPoint3*& rpPoint;
};

// src: PC_PDB_2019 0x1407d4690
template void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108> >::ConditionalRemove<const lambda_aa0ff58c8be2cc8e97e483cf68e38931>(
    const lambda_aa0ff58c8be2cc8e97e483cf68e38931& aFunctor, bool abRemoveFast);
}   // namespace f4m_1407d4690
