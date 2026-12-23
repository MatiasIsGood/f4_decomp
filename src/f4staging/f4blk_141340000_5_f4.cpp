// src/f4staging/f4blk_141340000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141345000
namespace f4m_141345000 {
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
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString, 8 bytes; its destructor and pointer comparison)
class BSFixedString
{
public:
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 (BSTTuple: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

typedef BSTTuple<BSFixedString, unsigned __int64> NamedValue;

// The lambda in BGSGameScriptProfiler.cpp that finds and removes the first entry with a name and value.
class lambda_7722992b5816cc26b2c72b1f6e43764f
{
public:
    BSContainer::ForEachResult operator()(const NamedValue& arEntry, bool& rbRemove) const
    {
        const bool bFound = arEntry.first == rName && arEntry.second == uiValue;
        rbRemove = bFound;
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    const BSFixedString& rName;
    unsigned __int64 uiValue;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x141345000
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

template void BSTArray<NamedValue>::ConditionalRemove<lambda_7722992b5816cc26b2c72b1f6e43764f>(
    const lambda_7722992b5816cc26b2c72b1f6e43764f& aFunctor, bool abRemoveFast);
}   // namespace f4m_141345000
