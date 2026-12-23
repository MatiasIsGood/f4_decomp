// src/f4staging/f4blk_140030000_2_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140032f90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140032f90 {
// src: PC_PDB_2019 0x140032f90
#define BSTARRAY_SPECIAL_MEMBERS

class BGSKeyword;

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(local) : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    __forceinline unsigned int QAllocSize() const { return uiCapacity & 0x7fffffff; }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->QAllocSize() < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
    }

    __forceinline T* QData() const { if (this->Allocator::data) return static_cast<T*>(this->Allocator::data); return 0; }
    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (data() + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >::AppendTo<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >(
    BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >&) const;
}   // namespace f4m_140032f90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
