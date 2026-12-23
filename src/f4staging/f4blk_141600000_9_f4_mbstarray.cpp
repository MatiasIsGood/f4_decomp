// src/f4staging/f4blk_141600000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141609cd0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141609cd0 {
// src: PC_PDB_2019 0x141609cd0
#define BSTARRAY_SPECIAL_MEMBERS

class BSAnimationGraphChannel {
public:
    virtual ~BSAnimationGraphChannel();
    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arSource) : pObject(arSource.pObject)
    {
        if (arSource.pObject)
            _InterlockedIncrement(&arSource.pObject->iRefCount);
    }

    T* pObject;
};

typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPointer;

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
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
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

template bool BSTArray<ChannelPointer, BSTArrayHeapAllocator>::AppendTo<ChannelPointer, BSScrapArrayAllocator>(
    BSTArray<ChannelPointer, BSScrapArrayAllocator>&) const;
}   // namespace f4m_141609cd0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
