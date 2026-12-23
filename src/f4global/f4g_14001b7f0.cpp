#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"

class BSNavmesh;

// src: PDB 1.10.155
class BSNavmeshInfo
{
public:
    unsigned char unk00[0x40]; // 0x00: unknown fields up to 0x40 (layout from the PC development build)
    BSNavmesh* pNavMesh;       // 0x40
};

// src: PDB 1.10.155
struct __declspec(align(8)) BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
};

// src: PDB 1.10.155
struct __declspec(align(8)) BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;            // 0x10
};

// src: PDB 1.10.155
struct __declspec(align(8)) BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;         // 0x18
};

// src: PDB 1.10.155
struct BSNavmeshRaycast
{
    const BSFastNavmeshEdgeLocation* rStartLocation; // 0x00
    const NiPoint3* rGoalLocation;                   // 0x08
};

// src: PDB 1.10.155
struct FindMatchingEdgeFunctorUseHandles
{
};

// src: PDB 1.10.155
// Q14: both functor arguments are addressed at the same home space slot in the original, so one object is passed for
// both: the traversal functor derives from the edge functor.
struct NullEdgeTraversalFunctor : FindMatchingEdgeFunctorUseHandles
{
};

// BSPathingLocation::BSPathingLocation (src: PDB 1.10.155)
BSPathingLocation* FUN_142489110(BSPathingLocation* pThis, const NiPoint3& arLocation, const BSPathingLocation& arOther);
// BSPathingLocation::~BSPathingLocation (src: PDB 1.10.155)
void FUN_1424891c0(BSPathingLocation* pThis);
// BSPathingLocation::operator= (src: PDB 1.10.155)
void FUN_1424891f0(BSPathingLocation* pThis, const BSPathingLocation* apOther);
// BSPathingLocation::ResolveNavMeshInfo (src: PDB 1.10.155)
void FUN_142489a90(BSPathingLocation* pThis);
// BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, NullEdgeTraversalFunctor> (src: PDB 1.10.155)
// Q14: noalias on the declaration; with it the scheduler keeps the rGoalLocation store ahead of the two loads and the
// traverse functor's address after them, as in the original.
bool __declspec(noalias) FUN_14001c290(BSNavmeshRaycast* pThis, const FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor,
                   const NullEdgeTraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation);
// BSNavmesh::ComputeTriangleZForLocation (src: PDB 1.10.155)
void FUN_1424b3360(BSNavmesh* pThis, unsigned short usTriangle, NiPoint3* apLocation, float* apZ);

namespace
{
    // src: PC_PDB_2019 0x14001b7f0
    void FindClosestDirectPathPoint(const BSPathingLocation& arStartLoc, const NiPoint3& arTargetPos,
                                    BSPathingLocation& arOUTTargetLoc)
    {
        BSNavmeshRaycast rayCast;
        BSFastNavmeshEdgeLocation startEdgeLocation;
        BSFastNavmeshEdgeLocation intersectionEdgeLocation;
        NullEdgeTraversalFunctor traverseFunctor;

        startEdgeLocation.pNavMesh = arStartLoc.pNavMesh->pNavMesh;
        rayCast.rGoalLocation = &arTargetPos;
        startEdgeLocation.Location = arStartLoc.Location;
        startEdgeLocation.usTriangle = arStartLoc.usTriangle;
        rayCast.rStartLocation = &startEdgeLocation;
        startEdgeLocation.iEdgeIndex = -1;

        if (!FUN_14001c290(&rayCast, traverseFunctor, traverseFunctor, intersectionEdgeLocation))
        {
            FUN_1424b3360(intersectionEdgeLocation.pNavMesh, intersectionEdgeLocation.usTriangle,
                          &intersectionEdgeLocation.Location, &intersectionEdgeLocation.Location.z);
        }

        BSPathingLocation newLocation;
        BSPathingLocation* pNewLocation = FUN_142489110(&newLocation, intersectionEdgeLocation.Location, arStartLoc);
        FUN_1424891f0(&arOUTTargetLoc, pNewLocation);
        FUN_1424891c0(&newLocation);
        FUN_142489a90(&arOUTTargetLoc);
    }
}
