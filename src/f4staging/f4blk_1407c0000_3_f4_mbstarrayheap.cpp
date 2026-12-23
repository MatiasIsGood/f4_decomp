// src/f4staging/f4blk_1407c0000_3_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407c3fc0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1407c3fc0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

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

    // Empties the array (the buffer is kept).
    void clear()
    {
        if (this->QBuffer())
            size = 0;
    }

    // Removes items, keeping the order of the rest.  src: PC_PDB_2019 (kept copies, e.g. 0x1400b4660)
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            clear();
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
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

// src: PC_PDB_2019 (BGSTerrainNode); only the fade update and the flags it reads are used here
class BGSTerrainNode
{
public:
    void UpdateFade();                  // 0x1407c5c20

    void* pUnk00;                      // 0x00
    void* pUnk08;                      // 0x08
    void* pUnk10;                      // 0x10
    void* pUnk18;                      // 0x18
    void* pUnk20;                      // 0x20
    void* pUnk28;                      // 0x28
    void* pUnk30;                      // 0x30
    void* pUnk38;                      // 0x38
    unsigned int uiFlags;               // 0x40 src: reasoned name (state bits; 0x38000 keep the node in the fade list)
};

// The functor the terrain fade update hands to ConditionalRemove.  src: PC_PDB_2019 (<lambda_03b557a20f648fdc90a7d988c219609e>)
struct lambda_03b557a20f648fdc90a7d988c219609e
{
    BSContainer::ForEachResult operator()(BGSTerrainNode* apNode, bool& abShouldDelete) const
    {
        apNode->UpdateFade();
        if ((apNode->uiFlags & 0x38000) == 0)
            abShouldDelete = true;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1407c3fc0
template void BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_03b557a20f648fdc90a7d988c219609e>(
    const lambda_03b557a20f648fdc90a7d988c219609e& aFunctor, bool abRemoveFast);
}   // namespace f4m_1407c3fc0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
