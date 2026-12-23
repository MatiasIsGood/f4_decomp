// src/f4staging/f4blk_142540000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x1425459a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425459a0 {
#define BSTARRAY_SPECIAL_MEMBERS

struct AvoidActorData
{
    AvoidActorData& operator=(const AvoidActorData& arRHS)
    {
        fValue0 = arRHS.fValue0;
        fValue1 = arRHS.fValue1;
        fValue2 = arRHS.fValue2;
        fValue3 = arRHS.fValue3;
        fValue4 = arRHS.fValue4;
        fValue5 = arRHS.fValue5;
        fValue6 = arRHS.fValue6;
        fValue7 = arRHS.fValue7;
        fValue8 = arRHS.fValue8;
        fValue9 = arRHS.fValue9;
        fValue10 = arRHS.fValue10;
        fValue11 = arRHS.fValue11;
        return *this;
    }

    float fValue0;
    float fValue1;
    float fValue2;
    float fValue3;
    float fValue4;
    float fValue5;
    float fValue6;
    float fValue7;
    float fValue8;
    float fValue9;
    float fValue10;
    float fValue11;
};

// One actor that a mover is steering around.
struct AvoidActorInfo
{
    uint32_t uiActorHandle;
    float fRadius;
    float fHeight;
    AvoidActorData kData;
    bool bValid;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiCapacity = Allocator::capacity;
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiIndex, 1, arItem);
        return uiIndex;
    }

    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;

private:
    template <class Arg>
    void ConstructItems(uint32_t auiIndex, uint32_t auiCount, Arg aArg);
};

// src: PC_PDB_2019 0x1425459a0
template <>
template <>
bool BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::CopyTo<AvoidActorInfo, BSScrapArrayAllocator>(BSTArray<AvoidActorInfo, BSScrapArrayAllocator>& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        return true;
    }

    const uint32_t uiCapacity = arDestArray.capacity;
    if (uiCapacity < size) {
        if (!arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(AvoidActorInfo)))
            return false;
    }

    uint32_t uiIndex = 0;
    const uint32_t uiDestSize = arDestArray.size;
    for (auto& rItem : *this) {
        if (uiIndex < uiDestSize)
            arDestArray[uiIndex++] = rItem;
        else
            arDestArray.Add(rItem);
    }
    return true;
}
}   // namespace f4m_1425459a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
