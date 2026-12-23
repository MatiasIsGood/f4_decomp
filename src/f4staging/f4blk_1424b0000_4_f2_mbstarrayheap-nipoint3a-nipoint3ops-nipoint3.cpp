// src/f4staging/f4blk_1424b0000_4_f2_mbstarrayheap-nipoint3a-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <xmmintrin.h>
#include <float.h>
#include <DirectXMath.h>

// @f4 0x1424b46f0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424b46f0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS


struct BSNavmeshVertex
{
    NiPoint3 location;
};

struct BSNavmeshTriangle
{
    unsigned short vertices[3];
    unsigned short triangles[3];
    unsigned char otherData[12];  // Only the vertex indices are used here.
};

class BSNavmeshMath
{
public:
    static bool IsPointInsideTriangle(const NiPoint3A& arVert0, const NiPoint3A& arVert1, const NiPoint3A& arVert2,
                                      const NiPoint3A& arPoint, float& arDeltaZ, float afMaxDeltaZ, float afTolerance);
    static bool Find2DIntersection(const NiPoint3& arStartA, const NiPoint3& arEndA, const NiPoint3& arStartB,
                                   const NiPoint3& arEndB, NiPoint3* apIntersection);
    static float DistanceFromSegment2D(const NiPoint3& arPoint, const NiPoint3& arStart, const NiPoint3& arEnd);
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    int FindExitEdge(unsigned short aTriIndex, const NiPoint3& arRayStart, const NiPoint3& arRayEnd, NiPoint3& arOUTIntersectionPoint);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;     // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 0x28
};

static_assert(sizeof(BSNavmeshVertex) == 12, "vertex stride");
static_assert(sizeof(BSNavmeshTriangle) == 24, "triangle stride");

// src: PC_PDB_2019 0x1424b46f0
int BSNavmesh::FindExitEdge(unsigned short aTriIndex, const NiPoint3& arRayStart, const NiPoint3& arRayEnd, NiPoint3& arOUTIntersectionPoint)
{
    const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(Triangles.QBuffer())[aTriIndex];
    __declspec(align(16)) NiPoint3A rayEnd(arRayEnd);
    unsigned int uiExitEdge = 0xFFFFFFFF;

    __declspec(align(16)) NiPoint3A verts[3];
    verts[0] = static_cast<const BSNavmeshVertex*>(Vertices.QBuffer())[triangle.vertices[0]].location;
    verts[1] = static_cast<const BSNavmeshVertex*>(Vertices.QBuffer())[triangle.vertices[1]].location;
    verts[2] = static_cast<const BSNavmeshVertex*>(Vertices.QBuffer())[triangle.vertices[2]].location;
    float fMinDistance = FLT_MAX;
    float deltaZ = FLT_MAX;
    if (!BSNavmeshMath::IsPointInsideTriangle(verts[0], verts[1], verts[2], rayEnd, deltaZ, fMinDistance, fMinDistance))
    {
        // Q14: Keep the first intersected edge separate from the nearest-vertex fallback.
        unsigned int hitEdge = 0xFFFFFFFF;
        for (int i = 0; i < 3; ++i)
        {
            // The third vertex and the end of the ray must lie on opposite sides.
            // Q14: Keep the loop index by reference during the side tests.
            const int& edge = i;
            __declspec(align(16)) NiPoint3A up(NiPoint3::UNIT_Z);
            const NiPoint3A& edgeStart = verts[edge];
            const NiPoint3A& edgeEnd = verts[(edge + 1) % 3];
            __m128 normal = DirectX::XMVector3Cross(edgeEnd - edgeStart, up);
            __m128 toOpposite = verts[(edge + 2) % 3] - edgeStart;
            __m128 toEnd = rayEnd - edgeStart;
            float fEndSide = normal.m128_f32[1] * toEnd.m128_f32[1] + normal.m128_f32[0] * toEnd.m128_f32[0];
            float fOppositeSide = toOpposite.m128_f32[1] * normal.m128_f32[1] + toOpposite.m128_f32[0] * normal.m128_f32[0];
            if ((fOppositeSide <= 0.0f) != (fEndSide <= 0.0f)
                && BSNavmeshMath::Find2DIntersection(arRayStart, arRayEnd, edgeStart, edgeEnd, &arOUTIntersectionPoint))
            {
                hitEdge = i;
                break;
            }
        }
        uiExitEdge = hitEdge;
        if ((int)uiExitEdge == -1)
        {
            // When the intersection test misses, use the nearest vertex.
            uiExitEdge = 0xFFFF;
            for (unsigned int j = 0; j < 3; ++j)
            {
                float fDistance = BSNavmeshMath::DistanceFromSegment2D(verts[j], arRayStart, arRayEnd);
                if (fDistance < fMinDistance)
                {
                    uiExitEdge = j;
                    fMinDistance = fDistance;
                }
            }
            arOUTIntersectionPoint = verts[uiExitEdge];
            // Choose the incident edge on the side from which the ray approaches.
            NiPoint3 direction = arRayEnd - arRayStart;
            __declspec(align(16)) NiPoint3A rayStart;
            rayStart = arRayStart;
            NiPoint3A toVertex = verts[uiExitEdge] - rayStart;
            if (toVertex.x * direction.y - toVertex.y * direction.x >= 0.0f)
                uiExitEdge = (uiExitEdge + 2) % 3;
        }
    }
    return uiExitEdge;
}
}   // namespace f4m_1424b46f0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
