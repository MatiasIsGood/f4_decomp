// src/f4staging/f4blk_140af0000_5_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140af5590
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140af5590 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one GetComparisonItems, a file-static function of this unit, passes to this ForEach instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter name; class, base, member, method, parameter and enumerator names, the
// closure's members, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.




class ScrapHeap;

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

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

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, begin, end, ForEach, Add and
// ConstructItems with their parameters); the inline members with their bodies as the template defines them; an empty
// array gives null iterators, as the game's own copies of begin and end do (0x140709390, 0x1407093b0)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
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

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const;

    template <class FirstArgument, class SecondArgument>
    unsigned int Add(FirstArgument aP0, SecondArgument aP1)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        if (index != 0xFFFFFFFF)
            ConstructItems<FirstArgument, SecondArgument>(index, 1, aP0, aP1);
        return index;
    }

private:
    template <class FirstArgument, class SecondArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, FirstArgument aP0, SecondArgument aP1)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0, aP1);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members, the constructor from the two values)
template <class FirstType, class SecondType>
struct BSTTuple
{
    BSTTuple(const FirstType& aFirst, const SecondType& aSecond) : First(aFirst), Second(aSecond) {}

    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (the virtual destructor, the form type member); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x12];
    unsigned char cFormType;
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESBoundObject : public TESObject
{
};

// src: PDB 1.10.155 (member, GetEquippedStackID, IsEquipped and its parameter); a private stand-in until include/ has
// it
class BGSInventoryItem
{
public:
    unsigned int GetEquippedStackID() const;
    bool IsEquipped(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the closure's members, in its order, and its call operator; the closure's name and the call
// operator's parameter name are ours)
struct ComparisonItemFilter
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject->cFormType == apObject->cFormType && arItem.IsEquipped(0))
            aComparisonItems.Add(&arItem, arItem.GetEquippedStackID());
        return BSContainer::Continue;
    }

    const TESBoundObject*& apObject;
    BSScrapArray<BSTTuple<const BGSInventoryItem*, unsigned int> >& aComparisonItems;
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member template; the body is the template's. Each inventory item is passed to the functor, and the
// walk stops early when the functor asks it to.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<ComparisonItemFilter>(
    const ComparisonItemFilter& functor) const
{
    for (const BGSInventoryItem& item : *this)
    {
        if (functor(item) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140af5590
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
