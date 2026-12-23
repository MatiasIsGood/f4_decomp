// src/f4staging/f4blk_142490000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1424928e0
namespace f4m_1424928e0 {
// Forward declarations
struct BSPathingRequest {};
struct BSPathingSolution {};
struct IPathSmootherRayCast {};
struct BSFastNavmeshTriLocation {};
struct BSFastNavmeshEdgeHandle {};

// BSScrapArrayAllocator: pScrapHeap(8) + pBuffer(8) + uiAllocSize(4) + pad(4) = 24 bytes
struct BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// BSScrapArray<T> = BSScrapArrayAllocator (24 bytes) + BSTArrayBase (4 bytes)
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};

// Callees
extern "C" {
    void FUN_141b10d00(BSTArrayBase* pArrayBase);
    void FUN_141b10fc0(BSTArrayBase* pArrayBase);
    void FUN_141b114b0(BSScrapArrayAllocator* pAlloc);
    bool FUN_1424929c0(
        void* pThis,
        BSPathingRequest* arRequest,
        BSPathingSolution* arSolution,
        IPathSmootherRayCast* arPreferredRayCast,
        const NiPoint3* arStartLocation,
        const NiPoint3* arGoalLocation,
        BSScrapArray<BSFastNavmeshEdgeHandle>* ignoreBadNodes,
        const BSScrapArray<BSFastNavmeshTriLocation>* arNodes,
        const BSScrapArray<BSFastNavmeshEdgeHandle>* arLinks);
}

// BSPathing::PiecewiseSmoothPath  // src: PC_PDB_2019 0x1424928e0
bool BSPathing_PiecewiseSmoothPath(
    void* pThis,
    BSPathingRequest* arRequest,
    BSPathingSolution* arSolution,
    IPathSmootherRayCast* arPreferredRayCast,
    const NiPoint3* arStartLocation,
    const NiPoint3* arGoalLocation,
    const BSScrapArray<BSFastNavmeshTriLocation>* arNodes,
    const BSScrapArray<BSFastNavmeshEdgeHandle>* arLinks)
{
    BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
    ignoreBadNodes.pScrapHeap = nullptr;
    ignoreBadNodes.pBuffer = nullptr;
    ignoreBadNodes.uiAllocSize = 0;
    BSTArrayBase* pBase = (BSTArrayBase*)((char*)&ignoreBadNodes + 0x18);
    FUN_141b10d00(pBase);
    bool result = FUN_1424929c0(
        pThis,
        arRequest,
        arSolution,
        arPreferredRayCast,
        arStartLocation,
        arGoalLocation,
        &ignoreBadNodes,
        arNodes,
        arLinks);
    if (ignoreBadNodes.pBuffer != nullptr)
    {
        FUN_141b114b0(&ignoreBadNodes);
        ignoreBadNodes.size = 0;
    }
    FUN_141b10fc0(pBase);
    return result;
}
}   // namespace f4m_1424928e0
