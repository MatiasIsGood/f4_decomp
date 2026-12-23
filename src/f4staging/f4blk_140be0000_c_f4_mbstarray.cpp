// src/f4staging/f4blk_140be0000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <new>

// @f4 0x140beccf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140beccf0 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (TESObjectREFR: TESForm, then BSHandleRefObject at 0x20; the rest is not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    // Copies the pointer and counts the new reference. The game's copy writes the member twice, once before and once
    // after the count (the form verified for 0x14075fae0 and in AppendTo<NiPointer<BSNavmeshObstacleData>> 0x1424e17d0).
    // Q14: the initializer's store is repeated after the count.
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    T* m_pObject;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

private:
    // src: PC_PDB_2019 (BSTArray::AddUninitialized(), private, no arguments)
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

public:

    // Adds copies of the items to the end of arDestArray.
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.Reserve(size + arDestArray.size))
        {
            bResult = true;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.Add(*it);
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x140beccf0
template bool BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>::AppendTo<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>(
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace f4m_140beccf0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
