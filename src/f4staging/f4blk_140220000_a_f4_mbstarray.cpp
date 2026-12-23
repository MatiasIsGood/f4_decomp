// src/f4staging/f4blk_140220000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x14022af40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14022af40 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSScrapArrayAllocatorInit : public BSScrapArrayAllocator
{
    BSScrapArrayAllocatorInit()
    {
        heap = 0;
        data = 0;
        capacity = 0;
    }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocatorInit, public BSTArrayBase
{
public:
    BSScrapArray() {}

    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    T* QData() { return static_cast<T*>(data); }
    const T* QData() const { return static_cast<const T*>(data); }

    T* begin() { return size == 0 ? 0 : QData(); }
    T* end() { return size == 0 ? 0 : (QData() + size); }

    uint32_t Add(const T& arValue)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != ~0u)
        {
            T* pSlot = &QData()[uiIndex];
            if (pSlot)
                new (pSlot) T(arValue);
        }
        return uiIndex;
    }

    uint32_t Find(const T& arValue) const
    {
        uint32_t uiResult = ~0u;
        for (uint32_t i = 0; i < size && uiResult == ~0u; ++i)
        {
            if (QData()[i] == arValue)
                uiResult = i;
        }
        return uiResult;
    }
};

struct TESForm
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct FindNodeLambda
{
    BSContainer::ForEachResult operator()(unsigned int aNode) const
    {
        *pbFound = (aNode == (*ppTargetForm)->formID);
        return (*pbFound == false) ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool* pbFound;
    TESForm** ppTargetForm;
};

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned int uiNode;
        unsigned int uiConnector;
    };

    struct TraverseConnectionsOptions
    {
        bool CheckConnection(unsigned int aFrom, const GridConnection& arConnection) const;

        unsigned int IgnoreNode;
        bool WiredOnly;
        bool InputsOnly;
    };

    class PowerGrid
    {
    public:
        bool GatherDirectlyConnected(unsigned int aNode, BSScrapArray<GridConnection>& arOut) const;

        BSContainer::ForEachResult TraverseConnectionsRecursive(
            unsigned int aRoot,
            const TraverseConnectionsOptions& arOptions,
            BSScrapArray<unsigned int>& arProcessedNodes,
            const FindNodeLambda& arFunc);
    };
}

// src: PC_PDB_2019 0x14022af40
BSContainer::ForEachResult PowerUtils::PowerGrid::TraverseConnectionsRecursive(
    unsigned int aRoot,
    const TraverseConnectionsOptions& arOptions,
    BSScrapArray<unsigned int>& arProcessedNodes,
    const FindNodeLambda& arFunc)
{
    BSContainer::ForEachResult eResult = arFunc(aRoot);
    arProcessedNodes.Add(aRoot);

    if (eResult == BSContainer::kContinue)
    {
        BSScrapArray<GridConnection> adjacentAndConnectionA;
        GatherDirectlyConnected(aRoot, adjacentAndConnectionA);

        GridConnection* pIter = adjacentAndConnectionA.begin();
        GridConnection* pEnd = adjacentAndConnectionA.end();
        for (; pIter != pEnd; ++pIter)
        {
            if (arOptions.CheckConnection(aRoot, *pIter)
                && pIter->uiNode != 0
                && arProcessedNodes.Find(pIter->uiNode) == ~0u)
            {
                eResult = TraverseConnectionsRecursive(pIter->uiNode, arOptions, arProcessedNodes, arFunc);
            }
            if (eResult == BSContainer::kStop)
                break;
        }
    }

    return eResult;
}
}   // namespace f4m_14022af40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
