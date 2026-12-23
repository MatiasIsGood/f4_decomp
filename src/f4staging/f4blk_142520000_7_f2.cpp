// src/f4staging/f4blk_142520000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x142527cb0
namespace f4m_142527cb0 {
// src: PC_PDB_2019 0x142527cb0 (BSPathfinding/BSPathBuilder.cpp, anonymous namespace)
// Classifies a path end location against the last loaded virtual node of the high-level path: off that node, inside
// the goal radius, or only inside the radius widened by the additional radius.

// src: PC_PDB_2019 (BSVirtualPathingNode, 0x38 bytes; the node's location first)
class BSVirtualPathingNode
{
public:
    bool IsVirtualTeleportDoorNode() const;

    NiPoint3 Location;   // 00
    char cNodeData[0x38 - 0x0c];
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>: allocator, then the size)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->GetBuffer())[auiIndex]; }

    unsigned int uiSize;
};

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    unsigned int uiRefCount;                                  // 00 (BSIntrusiveRefCounted)
    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;   // 08
    int iFirstLoadedVirtualNodeIndex;                         // 88
    int iLastLoadedVirtualNodeIndex;                          // 8c
};

// src: PC_PDB_2019 (BSPathingGoal, fields this function needs)
class BSPathingGoal
{
public:
    NiPoint3 Location;      // 00
    char cLocationData[0x44 - 0x0c];
    float fGoalRadius;      // 44
};

// src: PC_PDB_2019 (BSPathingRequest, fields this function needs)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    unsigned int uiRefCount;     // 08 (BSIntrusiveRefCounted)
    char cStart[0x48 - 0x0c];
    BSPathingGoal Goal;          // 48
};

// src: PC_PDB_2019 (anonymous namespace)::CHECK_END_LOCATION_RESULT; enumerator names reasoned
enum CHECK_END_LOCATION_RESULT
{
    CELR_NOT_ON_NODE = 0,
    CELR_WITHIN_ADDITIONAL_RADIUS = 1,
    CELR_WITHIN_GOAL_RADIUS = 2
};

CHECK_END_LOCATION_RESULT CheckEndLocationAgainstHighLevelPath(const BSPathingRequest& arRequest,
                                                               const BSPathingSolution& arPathSoFar,
                                                               unsigned int auiLastLoadedVirtualNode,
                                                               const NiPoint3& arEndLocation, float afAdditionalRadius)
{
    CHECK_END_LOCATION_RESULT eResult = CELR_NOT_ON_NODE;
    if (arPathSoFar.iLastLoadedVirtualNodeIndex == auiLastLoadedVirtualNode) {
        const BSVirtualPathingNode& rNode = arPathSoFar.VirtualPathingNodes[auiLastLoadedVirtualNode];
        float fDeltaX = arEndLocation.x - rNode.Location.x;
        float fDeltaY = arEndLocation.y - rNode.Location.y;
        float fDeltaZ = arEndLocation.z - rNode.Location.z;
        float fRadius = rNode.IsVirtualTeleportDoorNode() ? 10.0f : arRequest.Goal.fGoalRadius;
        float fOuterRadius = fRadius + afAdditionalRadius;
        if (fabsf(fDeltaZ) < 180.0f) {
            float fDistSq = fDeltaY * fDeltaY + fDeltaX * fDeltaX;
            if (fDistSq < fOuterRadius * fOuterRadius) {
                eResult = CELR_WITHIN_ADDITIONAL_RADIUS;
                if (fDistSq < fRadius * fRadius)
                    eResult = CELR_WITHIN_GOAL_RADIUS;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_142527cb0
