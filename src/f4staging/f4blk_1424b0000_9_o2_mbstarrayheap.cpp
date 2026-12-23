// src/f4staging/f4blk_1424b0000_9_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1424b92b0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1424b92b0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function and parameter names)
// src: PDB 1.10.155 (class, enumeration, member and layout names of the stand-in types)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template over the kit's allocator and base: QSize, operator[], AddUninitialized and Add
// with their parameters); the inline members with their bodies as the template defines them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (base; the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The lambda of BSNavmesh::GetPrecutIDsForTriangle, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of BSNavmesh::GetPrecutIDsForTriangle: its constructor, its captures in their order and kind, and its call operator)
class lambda_a8f557d92100d7ad574153da7e7675f9
{
public:
    lambda_a8f557d92100d7ad574153da7e7675f9(const unsigned short& _aTriangleIndex, BSScrapArray<unsigned int>& _arOUTPrecutIDsA)
        : aTriangleIndex(_aTriangleIndex), arOUTPrecutIDsA(_arOUTPrecutIDsA)
    {
    }

    BSContainer::ForEachResult operator()(const unsigned int aPrecutID, BSTArray<unsigned short, BSTArrayHeapAllocator>* apTrisA) const;

    const unsigned short& aTriangleIndex;
    BSScrapArray<unsigned int>& arOUTPrecutIDsA;
};

// src: PDB 1.10.155 (the lambda's call operator)
BSContainer::ForEachResult lambda_a8f557d92100d7ad574153da7e7675f9::operator()(const unsigned int aPrecutID, BSTArray<unsigned short, BSTArrayHeapAllocator>* apTrisA) const
{
    const unsigned short& rTriangleIndex = aTriangleIndex; // Q14: a reference to the captured triangle index, kept for the bytes (the PDB lists no such local; without it, or with a value copy instead, the target DIFFERS)
    unsigned int uiIndex = 0xffffffff;
    for (unsigned int uiTriIndex = 0; uiTriIndex < apTrisA->QSize() && uiIndex == 0xffffffff; ++uiTriIndex)
    {
        if ((*apTrisA)[uiTriIndex] == rTriangleIndex)
            uiIndex = uiTriIndex;
    }

    if (uiIndex != 0xffffffff)
        arOUTPrecutIDsA.Add(aPrecutID);

    return BSContainer::Continue;
}
}   // namespace f4m_1424b92b0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
