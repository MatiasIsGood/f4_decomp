// src/f4staging/f4blk_142490000_6_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142496400
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142496400 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// Fraction by which a crossing point is pulled towards the next triangle's centre.
static const float fEdgeNudge = 0.01f;

enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_NONE = -1,
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE = 1
};

struct BSNavmeshTriangle
{
    unsigned short usVertices[3];
    unsigned short usTriangles[3];
    unsigned char pad0C[8];
    unsigned char ucFlags;
    unsigned char pad15[3];
};

class BSNavmesh;

struct BSFastNavmeshTriangleHandle
{
    BSNavmesh* pNavmesh;
    unsigned short usTriangle;

    BSFastNavmeshTriangleHandle() {}
    BSFastNavmeshTriangleHandle(const BSFastNavmeshTriangleHandle& arOther) : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle) {}
    BSFastNavmeshTriangleHandle& operator=(const BSFastNavmeshTriangleHandle& arOther)
    {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        return *this;
    }
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriangleHandle
{
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle
{
    NiPoint3 Location;
};

class BSNavmesh
{
public:
    int FindExitEdge(unsigned short ausTriangle, const NiPoint3& arStart, const NiPoint3& arEnd, NiPoint3& arOut);
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch);
    bool GetEdgeVertices(unsigned short ausTriangle, int aiEdge, NiPoint3* apVert0, NiPoint3* apVert1);
    bool ComputeTriangleZForLocation(unsigned short ausTriangle, const NiPoint3& arLocation, float& arZ) const;

    unsigned char pad00[0x10];
    NiPoint3* pVertices;
    unsigned char pad18[0x10];
    BSNavmeshTriangle* pTriangles;
};

class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arA, const NiPoint3& arB, const NiPoint3& arC, const NiPoint3& arD, float& arT);
};

class PathSmootherAddNodeForLargeZDeltaFunctor
{
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType);
};

struct EdgeFilterFunctor_NoLedgesNoWater
{
    unsigned char ucFlags;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType)
    {
        const BSNavmeshTriangle* pFrom = arEdge.pNavmesh ? &arEdge.pNavmesh->pTriangles[arEdge.usTriangle] : 0;
        const BSNavmeshTriangle* pTo = arMatch.pNavmesh ? &arMatch.pNavmesh->pTriangles[arMatch.usTriangle] : 0;
        if (!pFrom || !pTo)
            return false;

        bool bFromBlocked = ((pFrom->ucFlags >> 2) & 1) != 0;
        bool bToBit0 = (pTo->ucFlags & 1) != 0;
        bool bToBlocked = ((pTo->ucFlags >> 2) & 1) != 0;
        bool bToBit4 = ((pTo->ucFlags >> 4) & 1) != 0;
        bool bAllowBit0 = ((ucFlags >> 4) & 1) == 0;
        bool bAllowBit4 = ((ucFlags >> 3) & 1) != 0;

        if (aeType != EDGE_EXTRA_INFO_NONE && aeType != EDGE_EXTRA_INFO_PORTAL)
            return false;
        if (bFromBlocked || bToBlocked)
            return false;
        if (!bAllowBit0 && bToBit0)
            return false;
        if (!bAllowBit4 && bToBit4)
            return false;
        return true;
    }
};

class NavmeshEdgeValidator
{
public:
    virtual void Unk00();
    virtual bool Validate(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch);
};

struct CheckLineOfSightFilterAdapter
{
    NavmeshEdgeValidator* pValidator;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch)
    {
        return !pValidator || pValidator->Validate(arEdge, arMatch);
    }
};

template <class Filter, class AddNode, class LineOfSight>
struct EdgeTraversal3FunctorWrapper
{
    Filter* pFilter;
    AddNode* pAddNode;
    LineOfSight* pLineOfSight;

    bool operator()(const BSFastNavmeshEdgeLocation& arEdge, const BSFastNavmeshEdgeHandle& arMatch, EDGE_EXTRA_INFO_TYPE aeType)
    {
        bool bResult = (*pFilter)(arEdge, arMatch, aeType) && (*pAddNode)(arEdge, arMatch, aeType) && (*pLineOfSight)(arEdge, arMatch);
        if (bResult)
            bResult = aeType != EDGE_EXTRA_INFO_LEDGE;
        return bResult;
    }
};

struct FindMatchingEdgeFunctorUseHandles
{
    bool operator()(const BSFastNavmeshEdgeHandle& arEdge, BSFastNavmeshEdgeHandle& arMatch)
    {
        return BSNavmesh::GetMatchingEdge(arEdge, arMatch);
    }
};

class BSNavmeshRaycast
{
public:
    const BSFastNavmeshEdgeLocation& rStartLocation;
    const NiPoint3& rGoalLocation;

};

typedef EdgeTraversal3FunctorWrapper<EdgeFilterFunctor_NoLedgesNoWater, PathSmootherAddNodeForLargeZDeltaFunctor, CheckLineOfSightFilterAdapter> TraverseFunctor;

// src: PC_PDB_2019 0x142496400
bool FUN_142496400(BSNavmeshRaycast& arRay, FindMatchingEdgeFunctorUseHandles& arFindMatchingEdgeFunctor, TraverseFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool bSuccess = arRay.rStartLocation.pNavmesh != 0;
    if (bSuccess)
    {
        NiPoint3 rayStart = arRay.rStartLocation.Location;
        NiPoint3 rayEnd = arRay.rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = arRay.rStartLocation;
        unsigned int uiCount = 0;

        do
        {
            hcurrentEdge.iEdge = hcurrentEdge.pNavmesh->FindExitEdge(hcurrentEdge.usTriangle, rayStart, rayEnd, hcurrentEdge.Location);
            if (hcurrentEdge.iEdge == -1)
                break;
            bSuccess = ++uiCount < 1000;
            if (!bSuccess)
                break;

            EDGE_EXTRA_INFO_TYPE eType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            bSuccess = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, eType);
            if (!bSuccess)
                break;

            if (eType != EDGE_EXTRA_INFO_NONE)
            {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                bSuccess = hmatchingEdge.pNavmesh->GetEdgeVertices(hmatchingEdge.usTriangle, hmatchingEdge.iEdge, &edgeVert0, &edgeVert1);
                if (!bSuccess)
                    break;

                float fsegmentParameter = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f)
                    fsegmentParameter = 1.0f;
                else if (!(fsegmentParameter >= 0.0f))
                    fsegmentParameter = 0.0f;

                NiPoint3 edgeDir = edgeVert1 - edgeVert0;
                rayStart = edgeDir * fsegmentParameter + edgeVert0;

                BSNavmesh* pNavmesh = hmatchingEdge.pNavmesh;
                const BSNavmeshTriangle& rTri = pNavmesh->pTriangles[hmatchingEdge.usTriangle];
                NiPoint3 center = pNavmesh->pVertices[rTri.usVertices[0]];
                center += pNavmesh->pVertices[rTri.usVertices[1]];
                center += pNavmesh->pVertices[rTri.usVertices[2]];
                center *= 0.333333f;
                center -= rayStart;
                center *= fEdgeNudge;
                rayStart += center;

                NiPoint3 toEnd = rayEnd - rayStart;
                if (!(toEnd.y * edgeDir.x - toEnd.x * edgeDir.y > 0.0f))
                    rayEnd = rayStart;
            }

            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.iEdge != -1);

        arOutLocation = hcurrentEdge;
        if (bSuccess)
        {
            arOutLocation.iEdge = -1;
            float ftriZ = rayEnd.z;
            hcurrentEdge.pNavmesh->ComputeTriangleZForLocation(hcurrentEdge.usTriangle, rayEnd, ftriZ);
            arOutLocation.Location = NiPoint3(rayEnd.x, rayEnd.y, ftriZ);
        }
    }
    return bSuccess;
}
}   // namespace f4m_142496400
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
