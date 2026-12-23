// src/f4staging/f4blk_1417f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417fe200
namespace f4m_1417fe200 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 unknown000;
};

struct hkcdConvexPenetrationUtil;

struct Solver
{
    virtual void unknown000();
    virtual void unknown008(uint64_t second, const hkVector4f& point,
                            uint64_t fourth, hkcdConvexPenetrationUtil* fifth,
                            hkVector4f* sixth, hkVector4f* seventh,
                            hkVector4f* eighth);
};

struct hkcdConvexPenetrationUtil
{
    uint8_t unknown000[0x50];
    Solver* unknown050;
    uint8_t unknown058[0x18];
    uint64_t unknown070;
    uint64_t unknown078;
};

namespace hkcdWingedEdge
{
    struct Vertex
    {
        hkVector4f unknown000;
        hkVector4f unknown010;
        hkVector4f unknown020;
    };
}

void FUN_1417fe200(hkcdConvexPenetrationUtil* object, const hkVector4f& point,
                   hkcdWingedEdge::Vertex* vertex)
{
    hkVector4f firstPoint;
    hkVector4f secondPoint;
    object->unknown050->unknown008(object->unknown070, point, object->unknown078,
                                   object, &vertex->unknown010, &secondPoint,
                                   &firstPoint);
    vertex->unknown000.unknown000 = _mm_sub_ps(vertex->unknown010.unknown000,
                                               firstPoint.unknown000);
    vertex->unknown020.unknown000 = _mm_shuffle_ps(
        firstPoint.unknown000,
        _mm_unpackhi_ps(firstPoint.unknown000, secondPoint.unknown000),
        0xc4);
}
}   // namespace f4m_1417fe200

// @f4 0x1417fe270
namespace f4m_1417fe270 {
class hkcdWingedEdge
{
public:
    struct Triangle
    {
        float m_normal[4];
        uint8_t m_edge[96];
        float m_distanceToOrigin;
        int m_state;
        int m_pad0;
        int m_pad1;
    };

protected:
    void allocateTriangles(int numRequired, Triangle** newTrianglesBuffer);

    hkPadSpu<float> m_toleranceBorder;
    hkPadSpu<float> m_previousMinimumDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangle;
    hkPadSpu<int> m_numTriangles;
    uint32_t m_pad14;
    uint64_t m_pad18;
    uint8_t m_vertex[3520];
    Triangle* m_freeTriangle[100];
    Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1417fe270
void hkcdWingedEdge::allocateTriangles(int numRequired, Triangle** newTrianglesBuffer)
{
    int numTriangles = 0;
    for (int i = m_numFreeTriangle - 1; numRequired != 0 && i >= 0; --i)
    {
        newTrianglesBuffer[numTriangles++] = m_freeTriangle[i];
        m_numFreeTriangle = m_numFreeTriangle - 1;
        --numRequired;
    }

    for (int t = 0; t < numRequired; ++t)
    {
        int idx = m_numTriangles;
        m_numTriangles = idx + 1;
        newTrianglesBuffer[numTriangles++] = &m_triangles[idx];
    }
}
}   // namespace f4m_1417fe270

// @f4 0x1417fed00
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417fed00 {
#define hkSse_floatTwo DAT_142db9e90

namespace hkcdTriangleUtil
{
    void calcBarycentricCoordinatesNonDegenerate(hkVector4fParameter vP,
        hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
        hkVector4f& result);
}

// src: PC_PDB_2019 0x1417fed00
void hkcdTriangleUtil::calcBarycentricCoordinatesNonDegenerate(hkVector4fParameter vP,
    hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
    hkVector4f& result)
{
    hkVector4f vN;
    {
        hkVector4f vBA, vCA;
        vBA.m_quad = _mm_sub_ps(vB.m_quad, vA.m_quad);
        vCA.m_quad = _mm_sub_ps(vC.m_quad, vA.m_quad);
        vN.setCross(vBA, vCA);
    }

    hkVector4f vPA, vPB, vPC;
    vPA.setSub(vA, vP);
    vPB.setSub(vB, vP);
    vPC.setSub(vC, vP);

    hkVector4f nPC, nPA, nPB;
    hkVector4UtilImpl<hkFloat32>::cross_3vs1(vPC, vPA, vPB, vN, nPC, nPA, nPB);

    hkVector4f bary;
    hkVector4UtilImpl<hkFloat32>::dot3_3vs3(nPC, vPB, nPA, vPC, nPB, vPA, bary);

    hkVector4f barySum;
    {
        const __m128 s0 = _mm_shuffle_ps(bary.m_quad, bary.m_quad, 0x00);
        const __m128 s2 = _mm_shuffle_ps(bary.m_quad, bary.m_quad, 0xaa);
        const __m128 s1 = _mm_shuffle_ps(bary.m_quad, bary.m_quad, 0x55);
        barySum.m_quad = _mm_add_ps(_mm_add_ps(s1, s0), s2);
    }

    hkVector4f baryInvSum;
    baryInvSum.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(barySum);
    result.setMul(bary, baryInvSum);
}
}   // namespace f4m_1417fed00
#pragma pop_macro("hkSse_floatTwo")
