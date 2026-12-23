// src/f4staging/f4blk_1424e0000_0_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>

// @f4 0x1424e0ea0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424e0ea0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: reasoned (type name in the PDB scope list; fields reasoned from use)
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int uiTriangleFlags;
    unsigned char ucTraversalFlags;
};

// One of the navmesh's element arrays: the element block first, then its capacity and count.
// src: reasoned
template <class T>
struct BSNavmeshArray
{
    T* pBlock;
    unsigned int uiCapacity;
    unsigned int uiCount;
    void* pAllocator;
};

// src: reasoned
struct BSNavmesh
{
    void* pVtbl;
    void* pRefCounted;
    BSNavmeshArray<NiPoint3> Vertices;
    BSNavmeshArray<BSNavmeshTriangle> Triangles;
};

// src: reasoned (type name in the PDB scope list; fields reasoned from use)
struct __declspec(align(8)) BSFastNavmeshVertHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: reasoned (name from the symbol map binding 0x1424c7ba0)
class BSNavmeshMath
{
public:
    static void ClosestPointBetweenSegments(const NiPoint3& arEdgeAPoint0, const NiPoint3& arEdgeAPoint1,
                                            const NiPoint3& arEdgeBPoint0, const NiPoint3& arEdgeBPoint1,
                                            float& arE0t, NiPoint3& arPoint0, float& arE1t, NiPoint3& arPoint1);
};

// src: PC_PDB_2019 0x1424e0ea0
struct ValidPortalLink
{
    struct Edge
    {
        BSFastNavmeshVertHandle Tri;
        unsigned int uiEdge;
    };

    Edge EdgeA;
    Edge EdgeB;
    float fScore;

    float CalculateScore();
};

// src: PC_PDB_2019 0x1424e0ea0
float ValidPortalLink::CalculateScore()
{
    BSNavmesh* pMeshA = EdgeA.Tri.pNavMesh;
    BSNavmesh* pMeshB = EdgeB.Tri.pNavMesh;
    fScore = -FLT_MAX;
    if (pMeshA && pMeshB)
    {
        const BSNavmeshTriangle* pTriA = &pMeshA->Triangles.pBlock[EdgeA.Tri.usTriangle];
        const BSNavmeshTriangle* pTriB = &pMeshB->Triangles.pBlock[EdgeB.Tri.usTriangle];
        if (pTriA && pTriB)
        {
            unsigned int uiNextEdgeA = (int)(EdgeA.uiEdge + 1) % 3;
            const NiPoint3* pA0 = &pMeshA->Vertices.pBlock[pTriA->Vertices[EdgeA.uiEdge]];
            const NiPoint3* pA1 = &pMeshA->Vertices.pBlock[pTriA->Vertices[uiNextEdgeA]];
            unsigned int uiNextEdgeB = (int)(EdgeB.uiEdge + 1) % 3;
            const NiPoint3* pB0 = &pMeshB->Vertices.pBlock[pTriB->Vertices[EdgeB.uiEdge]];
            const NiPoint3* pB1 = &pMeshB->Vertices.pBlock[pTriB->Vertices[uiNextEdgeB]];
            if (pA0 && pA1 && pB0 && pB1)
            {
                NiPoint3 edgeAPoint0 = *pA0;
                NiPoint3 edgeAPoint1 = *pA1;
                NiPoint3 edgeADir;
                edgeADir = edgeAPoint1 - edgeAPoint0;
                float fLengthA = edgeADir.UnitizeGetLength();

                NiPoint3 edgeBPoint0 = *pB0;
                NiPoint3 edgeBPoint1 = *pB1;
                NiPoint3 edgeBDir;
                edgeBDir = edgeBPoint1 - edgeBPoint0;
                float fLengthB = edgeBDir.UnitizeGetLength();

                float fAlignment = fabsf(edgeADir.x * edgeBDir.x + edgeADir.y * edgeBDir.y + edgeADir.z * edgeBDir.z);

                float e0t = FLT_MAX;
                float e1t = FLT_MAX;
                NiPoint3 point0(FLT_MAX, FLT_MAX, FLT_MAX);
                NiPoint3 point1(FLT_MAX, FLT_MAX, FLT_MAX);
                BSNavmeshMath::ClosestPointBetweenSegments(edgeAPoint0, edgeAPoint1, edgeBPoint0, edgeBPoint1,
                                                           e0t, point0, e1t, point1);

                float fDeltaX = point0.x - point1.x;
                float fDeltaY = point0.y - point1.y;
                float fDistance = sqrtf(fDeltaX * fDeltaX + fDeltaY * fDeltaY);
                float fLengthDelta = fabsf(fLengthB - fLengthA);

                if (fLengthDelta > 256.0f || fDistance > 64.0f)
                {
                    fScore = -FLT_MAX;
                }
                else
                {
                    float fLengthScore = 256.0f - fLengthDelta;
                    if (fLengthScore < 0.0f)
                        fLengthScore = 0.0f;
                    float fDistanceScore = 64.0f - fDistance;
                    fScore = fAlignment * 512.0f + fLengthScore + (fDistanceScore < 0.0f ? 0.0f : fDistanceScore);
                }
            }
        }
    }
    return fScore;
}
}   // namespace f4m_1424e0ea0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
