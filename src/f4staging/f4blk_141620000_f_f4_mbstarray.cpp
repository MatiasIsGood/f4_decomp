// src/f4staging/f4blk_141620000_f_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14162fbb0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14162fbb0 {
// The shared header's own switch: it declares the array base's constructor and the allocator functor's virtual
// destructor and const members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14162fbb0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

class ScrapHeap;

// src: PDB 1.10.155 (members, the constructor, QAllocSize and QBuffer; the constructor and QBuffer with the bodies of
// the game's own copies 0x140013d30 and 0x140036310); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (member, the constructor, comparison, dereference and increment)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    const T* pCurrent;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the copy constructor, QAllocSize, begin, end,
// Add, ConstructItems and InitialReserve with their parameters); the inline members with their bodies as the template
// defines them, ConstructItems declared (the game calls it); an empty array gives null iterators, as the game's own
// copies of begin and end do (0x140709390, 0x1407093b0); InitialReserve after the game's own copy 0x140014730
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& aCopy);

    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    BSTArrayConstIterator<T> begin() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayConstIterator<T> end() const
    {
        if (!size)
            return BSTArrayConstIterator<T>(0);
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->QBuffer()) + size);
    }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0);

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (the size, 0xFC; the members are not used here); a private stand-in until include/ has it
namespace BShkbUtils
{
struct SavedLookAtModifierBoneData
{
    float unknown000[0x3F];
};
}

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A copy of the given array: room for all of
// its items is reserved, then each item is added in turn.
template <>
BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::BSTArray(const BSTArray& aCopy)
{
    InitialReserve(aCopy.size);
    for (const BShkbUtils::SavedLookAtModifierBoneData& item : aCopy)
        Add(item);
}
}   // namespace f4m_14162fbb0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
