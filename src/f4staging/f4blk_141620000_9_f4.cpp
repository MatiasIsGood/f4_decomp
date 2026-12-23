// src/f4staging/f4blk_141620000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_24.h"

// @f4 0x141629b40
namespace f4m_141629b40 {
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

// src: modding community (a BSTArray over the small-array allocator: its flag word at 0x00 marks the local buffer at
// 0x08; otherwise 0x08 holds the heap block)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData()
    {
        unsigned char* pBuffer = Allocator::ExtendedBuffer;
        if (*reinterpret_cast<uint32_t*>(pBuffer) & 0x80000000)
            return reinterpret_cast<T*>(pBuffer + 8);
        return *reinterpret_cast<T**>(pBuffer + 8);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : QData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : QData() + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }
};

class BShkbAnimationGraph
{
public:
    // A speed contour pushed onto the graph: who pushed it (the key) and its contour.
    struct PushedSpeedContourInfo
    {
        const void* pOwner;          // 0x00
        uint64_t uiContourID;        // 0x08
        const void* pContour;        // 0x10
    };
};

typedef BShkbAnimationGraph::PushedSpeedContourInfo PushedSpeedContourInfo;

// The functor (a lambda in the source) that marks every pushed contour with the key's owner and id.
class PushedSpeedContourMatcher
{
public:
    BSContainer::ForEachResult operator()(const PushedSpeedContourInfo& arInfo, bool& rbRemove) const
    {
        rbRemove = rKey.pOwner == arInfo.pOwner && rKey.uiContourID == arInfo.uiContourID;
        return BSContainer::Continue;
    }

    const PushedSpeedContourInfo& rKey;
};

// The graph's pushed speed contours.
struct PushedSpeedContourArray : public BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >
{
    void FUN_141629b40(const PushedSpeedContourMatcher& aFunctor, bool abRemoveFast);
};

// The array's ConditionalRemove with that functor (a lambda in the source, so the instance keeps its address name):
// removes every contour it marks.
// src: PC_PDB_2019 0x141629b40
void PushedSpeedContourArray::FUN_141629b40(const PushedSpeedContourMatcher& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<PushedSpeedContourInfo> it = begin();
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
}   // namespace f4m_141629b40
