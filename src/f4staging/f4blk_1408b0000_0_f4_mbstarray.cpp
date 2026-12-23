// src/f4staging/f4blk_1408b0000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1408b0080
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1408b0080 {
// src: PC_PDB_2019 0x1408b0080
#define BSTARRAY_SPECIAL_MEMBERS

struct __declspec(align(8)) NodePosition_1408b0080 {
    NodePosition_1408b0080(const NodePosition_1408b0080& arSource) : uiX(arSource.uiX), uiY(arSource.uiY), uiZ(arSource.uiZ) {}
    uint32_t uiX;
    uint32_t uiY;
    uint32_t uiZ;
};

struct __declspec(align(8)) NodeInfo_1408b0080 {
    NodeInfo_1408b0080(const NodeInfo_1408b0080& arSource)
        : uiCost(arSource.uiCost), usEdge(arSource.usEdge), ucSide(arSource.ucSide), ucFlags(arSource.ucFlags) {}
    uint32_t uiCost;
    uint16_t usEdge;
    uint8_t ucSide;
    uint8_t ucFlags;
};

class CombatNavmeshSearchNode {
public:
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arSource)
        : pNavmesh(arSource.pNavmesh), usTriangle(arSource.usTriangle), Position(arSource.Position), Info(arSource.Info) {}

    void* pNavmesh;
    uint16_t usTriangle;
    NodePosition_1408b0080 Position;
    NodeInfo_1408b0080 Info;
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

template bool BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::AppendTo<CombatNavmeshSearchNode, BSScrapArrayAllocator>(
    BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>&) const;
}   // namespace f4m_1408b0080
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
