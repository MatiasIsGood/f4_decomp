// src/f4staging/f4blk_140f90000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"

// @f4 0x140f91f80
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f91f80 {
#define BSTARRAY_SPECIAL_MEMBERS

struct Item
{
    void* p;
};

typedef Item Elem;

struct SmallItemArray : BSTSmallArrayHeapAllocator<16>, BSTArrayBase
{
    __forceinline uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    __forceinline Elem* QBuffer()
    {
        return (QAllocFlags() & 0x80000000) ? reinterpret_cast<Elem*>(ExtendedBuffer + 8)
                                            : *reinterpret_cast<Elem**>(ExtendedBuffer + 8);
    }
    void Swap(SmallItemArray& b);
    __forceinline void PushBack(Elem const& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
            index = AddUninitialized(functor, QAllocFlags() & 0x7FFFFFFF, sizeof(Elem));
        }
        if (index != 0xFFFFFFFF)
        {
            Elem* slot = QBuffer() + index;
            if (slot)
                *slot = value;
        }
    }
};

template <class T>
__forceinline T BSMin(T x, T y)
{
    return x < y ? x : y;
}

template <class T>
__forceinline T BSMax(T x, T y)
{
    return x > y ? x : y;
}

void SmallItemArray::Swap(SmallItemArray& b)
{
    uint32_t minSize = BSMin(size, b.size);
    uint32_t maxSize = BSMax(size, b.size);

    for (uint32_t i = 0; i < minSize; ++i)
    {
        Elem* pB = b.QBuffer();
        Elem* pA = QBuffer();
        Elem tmp = pB[i];
        pB[i] = pA[i];
        pA[i] = tmp;
    }

    bool aBigger = size > b.size;
    for (uint32_t i = minSize; i < maxSize; ++i)
    {
        if (aBigger)
            b.PushBack(QBuffer()[i]);
        else
            PushBack(b.QBuffer()[i]);
    }

    for (uint32_t i = minSize; i < maxSize; ++i)
    {
        if (aBigger)
            --size;
        else
            --b.size;
    }
}
}   // namespace f4m_140f91f80
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
