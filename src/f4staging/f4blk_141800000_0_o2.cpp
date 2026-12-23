// src/f4staging/f4blk_141800000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x1418004f0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418004f0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkcdWingedEdge
{
public:
    struct Triangle;
    struct WingedEdgeVertex { hkVector4f m_position; };
    struct Edge
    {
        WingedEdgeVertex* m_start;
        Edge* m_twin;
        Triangle* m_triangle;
        Edge* m_next;
    };
    struct Triangle
    {
        hkResult calculateTriangleDataWithCheck(const hkVector4f& v1, const hkVector4f& v2, const hkVector4f& v3);
        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
    };
};

// src: PC_PDB_2019 0x1418004f0
hkResult hkcdWingedEdge::Triangle::calculateTriangleDataWithCheck(
    const hkVector4f& v1, const hkVector4f& v2, const hkVector4f& v3)
{
    hkVector4f a;
    a.setSub(v1, v2);
    hkVector4f b;
    b.setSub(v2, v3);
    hkVector4f normal;
    normal.setCross(a, b);
    if (normal.lengthSquared<3>().isLessEqualZero())
    {
        return HK_FAILURE;
    }
    normal.normalize<3>();
    normal.dot<3>(v1).store<1>(&m_distanceToOrigin);
    m_normal = normal;
    return HK_SUCCESS;
}

}   // namespace f4m_1418004f0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418007b0
namespace f4m_1418007b0 {
// src: PC_PDB_2019 0x1418007b0

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f& operator=(const hkVector4f& o) {
        m_quad = o.m_quad;
        return *this;
    }
};

namespace hkcdWingedEdge {
struct Vertex {
    hkVector4f pos;
    hkVector4f q10;
    hkVector4f q20;
    hkVector4f q30;
};
}

struct hkSimplexPoint1418007b0 {
    hkVector4f pos;
    hkVector4f out10;
};

class hkcdConvexPenetrationUtil {
public:
    char f00[0x88];
    hkSimplexPoint1418007b0* p88; // 0x88
    hkSimplexPoint1418007b0* p90; // 0x90
    hkSimplexPoint1418007b0* p98; // 0x98
    int m_numVertices;            // 0xa0

    void getPointForSimplex(const hkVector4f& dir, hkcdWingedEdge::Vertex* __restrict out);

protected:
    void case1To2();
};

void hkcdConvexPenetrationUtil::case1To2() {
    const hkVector4f& dir0 = p98->pos;
    hkcdWingedEdge::Vertex v1;
    getPointForSimplex(dir0, &v1);
    __m128 d1 = _mm_sub_ps(v1.pos.m_quad, p98->pos.m_quad);
    __m128 d1sq = _mm_mul_ps(d1, d1);

    hkVector4f neg;
    neg.m_quad = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0)), dir0.m_quad);

    hkcdWingedEdge::Vertex v2;
    getPointForSimplex(neg, &v2);
    __m128 d2 = _mm_sub_ps(v2.pos.m_quad, p98->pos.m_quad);
    __m128 d2sq = _mm_mul_ps(d2, d2);

    __m128 len1 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d1sq, d1sq, 0x55), _mm_shuffle_ps(d1sq, d1sq, 0x00)), _mm_shuffle_ps(d1sq, d1sq, 0xaa));
    __m128 len2 = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d2sq, d2sq, 0x55), _mm_shuffle_ps(d2sq, d2sq, 0x00)), _mm_shuffle_ps(d2sq, d2sq, 0xaa));
    if (!_mm_ucomilt_ss(len1, len2)) {
        p98->out10 = v1.pos;
        p88->out10 = v1.q10;
        p90->out10 = v1.q20;
    } else {
        p98->out10 = v2.pos;
        p88->out10 = v2.q10;
        p90->out10 = v2.q20;
    }
    m_numVertices = 2;
}
}   // namespace f4m_1418007b0

// @f4 0x1418008e0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418008e0 {
// Bind the reciprocal-square-root constants used by this geometry unit.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkcdWingedEdge
{
public:
    struct Vertex;
};

struct hkcdWingedEdge::Vertex
{
    hkVector4f m_position;
    hkVector4f m_supportA;
    hkVector4f m_supportB;
    hkUint64 m_topologyData;
};

class hkcdConvexPenetrationUtil
{
public:
    hkSimdFloat32 findBestProjection(const hkVector4f& direction, const hkVector4f& origin,
                                     hkcdWingedEdge::Vertex& vertex);

protected:
    void case2To3();

private:
    hkUint8 m_queryState[0x88];
    hkVector4f* m_supportA;
    hkVector4f* m_supportB;
    hkVector4f* m_simplex;
    int m_numVertices;
};

// src: PC_PDB_2019 0x1418008e0
void hkcdConvexPenetrationUtil::case2To3()
{
    hkVector4f edge;
    edge.setSub(m_simplex[0], m_simplex[1]);

    hkVector4f perpendicular;
    hkVector4fUtil::calculatePerpendicularVector(edge, perpendicular);
    hkVector4f cross;
    cross.setCross(edge, perpendicular);
    perpendicular.normalize<3>();
    cross.normalize<3>();

    hkcdWingedEdge::Vertex perpendicularVertex;
    hkcdWingedEdge::Vertex crossVertex;
    const hkSimdFloat32 perpendicularProjection = findBestProjection(perpendicular, m_simplex[0], perpendicularVertex);
    const hkSimdFloat32 crossProjection = findBestProjection(cross, m_simplex[0], crossVertex);

    if (crossProjection.isLess(perpendicularProjection)) {
        m_simplex[2] = perpendicularVertex.m_position;
        m_supportA[2] = perpendicularVertex.m_supportA;
        m_supportB[2] = perpendicularVertex.m_supportB;
    } else {
        m_simplex[2] = crossVertex.m_position;
        m_supportA[2] = crossVertex.m_supportA;
        m_supportB[2] = crossVertex.m_supportB;
    }
    m_numVertices = 3;
}
}   // namespace f4m_1418008e0
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141800b20
namespace f4m_141800b20 {
struct Node_141800b20 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    __m128 unk30;            
};

struct Context_141800b20 {
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    uint64_t unk28;          
    uint64_t unk30;          
    uint64_t unk38;          
    __m128 unk40;            
    uint64_t unk50;          
    uint64_t unk58;          
    uint64_t unk60;          
    uint64_t unk68;          
    uint64_t unk70;          
    uint64_t unk78;          
    uint64_t unk80;          
    Node_141800b20* unk88;   
    Node_141800b20* unk90;   
    Node_141800b20* unk98;   
    uint32_t count;          
};

void FUN_141946f80(Context_141800b20* context, __m128* distance, void* tag, Node_141800b20* node, __m128* results);

int* FUN_141800b20(Context_141800b20* context, int* result, void* tag)
{
    Node_141800b20* node = context->unk98;
    __m128 distance;
    __m128 results[4];

    FUN_141946f80(context, &distance, tag, node, results);

    if (_mm_ucomilt_ss(distance, _mm_shuffle_ps(context->unk40, context->unk40, 0)))
    {
        *result = 1;
    }
    else
    {
        Node_141800b20* first = context->unk98;
        *result = 0;
        first->unk30 = results[0];
        context->unk88->unk30 = results[1];
        context->unk90->unk30 = results[2];
        context->count = 4;
    }
    return result;
}
}   // namespace f4m_141800b20
