// src/f4staging/f4blk_140780000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140784b90
#pragma push_macro("AStarNode_140784b90")
#pragma push_macro("BSFastNavmeshEdgeHandle_140784b90")
#pragma push_macro("BSFastNavmeshTriLocation_140784b90")
#pragma push_macro("BSTObjectArenaHeapAlloc_140784b90")
#pragma push_macro("BSTObjectArena_140784b90")
namespace f4m_140784b90 {
// addr: 0x140784b90
// src: Fallout CopyConstructNodeHelper<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>::Create (PC_PDB_2019 0x140784b90)
// Shared/Pathfinding/Searches/NavMeshSearchClosePoint.cpp
// Reserves an A* node in the arena and copy-constructs it from the stored
// triangle location.

struct NiPoint3_140784b90
{
    float x;    // +0x00
    float y;    // +0x04
    float z;    // +0x08

    NiPoint3_140784b90(const NiPoint3_140784b90& arOther)
        : x(arOther.x), y(arOther.y), z(arOther.z) // member-wise copy
    { }
};

#define BSFastNavmeshTriLocation_140784b90 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation_140784b90
{
    unsigned __int64 iMeshID;        // +0x00
    unsigned short usTriangle;       // +0x08
    unsigned short usPad0A;          // +0x0A
    unsigned int uiPad0C;            // +0x0C
    NiPoint3_140784b90 Location;     // +0x10
    unsigned int uiPad1C;            // +0x1C

    BSFastNavmeshTriLocation_140784b90(const BSFastNavmeshTriLocation_140784b90& arOther)
        : iMeshID(arOther.iMeshID), usTriangle(arOther.usTriangle), Location(arOther.Location) // used fields only
    { }
};

#define BSFastNavmeshEdgeHandle_140784b90 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle_140784b90
{
    unsigned __int64 unk00;          // +0x00
    unsigned __int64 unk08;          // +0x08
    unsigned __int64 unk10;          // +0x10
};

#define AStarNode_140784b90 AStarNode
template <class T, class Edge>
class AStarNode_140784b90
{
public:
    float fCost;                             // +0x00
    float fHeuristic;                        // +0x04
    T NodeData;                              // +0x08
    Edge ParentLink;                         // +0x28
    unsigned __int64 iKey;                   // +0x40
    AStarNode_140784b90* pParentAStarNode;   // +0x48
    AStarNode_140784b90** ppPrevNode;        // +0x50
    AStarNode_140784b90* pNextNode;          // +0x58

    AStarNode_140784b90(const T& arData)
        : fCost(0.0f), fHeuristic(0.0f), NodeData(arData), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) // unlinked
    { }

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

typedef AStarNode_140784b90<BSFastNavmeshTriLocation_140784b90, BSFastNavmeshEdgeHandle_140784b90> NavNode_140784b90;

struct CopyConstructNodeHelper_140784b90;

#define BSTObjectArenaHeapAlloc_140784b90 BSTObjectArenaHeapAlloc
struct BSTObjectArenaHeapAlloc_140784b90
{
};

#define BSTObjectArena_140784b90 BSTObjectArena
template <class T, class Alloc, int Size>
class BSTObjectArena_140784b90
{
    friend NavNode_140784b90* FUN_140784b90(CopyConstructNodeHelper_140784b90* apThis);

private:
    void* Reserve();
};

struct CopyConstructNodeHelper_140784b90
{
    BSTObjectArena_140784b90<NavNode_140784b90, BSTObjectArenaHeapAlloc_140784b90, 512>& rHeap;  // +0x00
    const BSFastNavmeshTriLocation_140784b90& rNode;                                              // +0x08
};

NavNode_140784b90* FUN_140784b90(CopyConstructNodeHelper_140784b90* apThis)
{
    const BSFastNavmeshTriLocation_140784b90& rData = apThis->rNode;
    return new (apThis->rHeap.Reserve()) NavNode_140784b90(rData);
}
}   // namespace f4m_140784b90
#pragma pop_macro("AStarNode_140784b90")
#pragma pop_macro("BSFastNavmeshEdgeHandle_140784b90")
#pragma pop_macro("BSFastNavmeshTriLocation_140784b90")
#pragma pop_macro("BSTObjectArenaHeapAlloc_140784b90")
#pragma pop_macro("BSTObjectArena_140784b90")
