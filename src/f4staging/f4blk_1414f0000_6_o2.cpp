// src/f4staging/f4blk_1414f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1414f69a0
namespace f4m_1414f69a0 {
// src: PC_PDB_2019 0x1414f69a0

class hkVector4f_1414f69a0 {
public:
    __m128 m_quad;
    hkVector4f_1414f69a0() {}
    hkVector4f_1414f69a0(const hkVector4f_1414f69a0& o) : m_quad(o.m_quad) {}
    hkVector4f_1414f69a0& operator=(const hkVector4f_1414f69a0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1414f69a0 {
public:
    __m128 m_real;
    hkSimdFloat32_1414f69a0() {}
    hkSimdFloat32_1414f69a0(const hkSimdFloat32_1414f69a0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1414f69a0& operator=(const hkSimdFloat32_1414f69a0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1414f69a0 {
public:
    hkVector4f_1414f69a0 m_col0;
    hkVector4f_1414f69a0 m_col1;
    hkVector4f_1414f69a0 m_col2;
};

class hkTransformf_1414f69a0 {
public:
    hkMatrix3f_1414f69a0 m_rotation;
    hkVector4f_1414f69a0 m_translation;

    void setInverse(const hkTransformf_1414f69a0& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData_1414f69a0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1414f69a0 {
    void* m_filter;
    hknpQueryFilterData_1414f69a0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1414f69a0;
class hknpBody_1414f69a0;
class hknpTriangleShape_1414f69a0;

struct hknpClosestPointsQuery_1414f69a0 : public hknpCollisionQuery_1414f69a0 {
    const hknpShape_1414f69a0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1414f69a0* m_body;
};

struct hknpShapeQueryInfo_1414f69a0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1414f69a0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1414f69a0* m_queryTriangle;
    hknpTriangleShape_1414f69a0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1414f69a0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1414f69a0 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = DAT_143828670;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void FUN_1414ea740(
    hknpCollisionQueryContext_1414f69a0* queryContext,
    const hknpClosestPointsQuery_1414f69a0& query,
    const hknpShapeQueryInfo_1414f69a0& queryShapeInfo,
    const hknpShape_1414f69a0* targetShape,
    const hknpQueryFilterData_1414f69a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1414f69a0& targetShapeInfo,
    const hkTransformf_1414f69a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1414f69a0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_1414f69a0(
    hknpCollisionQueryContext_1414f69a0* queryContext,
    const hknpClosestPointsQuery_1414f69a0& query,
    const hknpShapeQueryInfo_1414f69a0& queryShapeInfo,
    const hknpShape_1414f69a0* targetShape,
    const hknpQueryFilterData_1414f69a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1414f69a0& targetShapeInfo,
    const hkTransformf_1414f69a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1414f69a0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1414f69a0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1414f69a0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_1414ea740(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_1414f69a0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1414f69a0
