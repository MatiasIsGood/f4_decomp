// src/f4staging/f4blk_140820000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <utility>

// @f4 0x1408270e0
namespace f4m_1408270e0 {
struct Shape_1408270e0;
struct ShapeInfo_1408270e0;
struct TriangleShape_1408270e0;
struct Hit_1408270e0;

// A four-float SIMD vector.
struct Vector4_1408270e0
{
    // Negates all four components by flipping their sign bits.
    void SetNeg(const Vector4_1408270e0& source)
    {
        quad = _mm_xor_ps(source.quad,
            _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_castps_si128(_mm_setzero_ps()), 0x8000, 1), _MM_SHUFFLE(0, 0, 0, 0))));
    }

    __m128 quad;
};

// Three column vectors.
struct Rotation_1408270e0
{
    void SetTranspose(const Rotation_1408270e0& source)
    {
        __m128 first = source.column0.quad;
        __m128 second = source.column1.quad;
        __m128 third = source.column2.quad;

        __m128 low = _mm_unpacklo_ps(first, second);
        __m128 last = _mm_shuffle_ps(_mm_unpackhi_ps(first, second), third, _MM_SHUFFLE(3, 2, 1, 0));
        first = _mm_movelh_ps(low, third);
        second = _mm_shuffle_ps(_mm_movehl_ps(first, low), third, _MM_SHUFFLE(3, 1, 1, 0));
        third = last;

        column0.quad = first;
        column1.quad = second;
        column2.quad = third;
    }

    Vector4_1408270e0 column0;
    Vector4_1408270e0 column1;
    Vector4_1408270e0 column2;
};

// A rotation and a translation.
struct Transform_1408270e0
{
    // Rotates a direction by the rotation's columns.
    static __m128 RotateDirection(const Rotation_1408270e0& rotation, const Vector4_1408270e0& direction)
    {
        const __m128 x = _mm_shuffle_ps(direction.quad, direction.quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(direction.quad, direction.quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(direction.quad, direction.quad, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 scaled0 = _mm_mul_ps(rotation.column0.quad, x);
        const __m128 scaled1 = _mm_mul_ps(rotation.column1.quad, y);
        const __m128 scaled2 = _mm_mul_ps(rotation.column2.quad, z);
        return _mm_add_ps(_mm_add_ps(scaled0, scaled1), scaled2);
    }

    // Inverts a rigid transform: transposed rotation, and the negated translation rotated by it.
    void SetInverse(const Transform_1408270e0& source)
    {
        rotation.SetTranspose(source.rotation);
        Vector4_1408270e0 negated;
        negated.SetNeg(source.translation);
        translation.quad = RotateDirection(rotation, negated);
    }

    Rotation_1408270e0 rotation;
    Vector4_1408270e0 translation;
};

// Material and filter values of one shape in a query.
struct FilterData_1408270e0
{
    FilterData_1408270e0& operator=(const FilterData_1408270e0& other)
    {
        materialId = other.materialId;
        collisionFilterInfo = other.collisionFilterInfo;
        userData = other.userData;
        return *this;
    }

    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

// A closest-points query for one shape.
struct Query_1408270e0
{
    void* unk00;
    FilterData_1408270e0 filterData;
    uint64_t unk18;
    const Shape_1408270e0* shape;
    uint64_t unk28;
    void* unk30;
};

// Scratch state shared by the query functions.
struct Context_1408270e0
{
    void* unk00;
    void* unk08;
    TriangleShape_1408270e0* queryTriangle;
    TriangleShape_1408270e0* targetTriangle;
};

// The largest hit fraction; collectors start with it.
extern const __m128 DAT_143828670;

// Receives the hits of a query.
struct Collector_1408270e0
{
    Collector_1408270e0() : hints(0)
    {
        earlyOutHitFraction = DAT_143828670;
    }

    virtual void unk00(const Hit_1408270e0& hit) = 0;

    int hints;
    __m128 earlyOutHitFraction;
};

// Forwards hits to another collector with query and target exchanged.  src: RTTI
class hknpFlippedGetClosestPointsQueryCollector : public Collector_1408270e0
{
public:
    hknpFlippedGetClosestPointsQueryCollector(Collector_1408270e0* childCollector) : child(childCollector)
    {
        hints = child->hints;
        earlyOutHitFraction = child->earlyOutHitFraction;
    }

    virtual void unk00(const Hit_1408270e0& hit);

    Collector_1408270e0* child;
};

void FUN_1415807a0(Context_1408270e0* queryContext, const Query_1408270e0& query, const ShapeInfo_1408270e0& queryShapeInfo,
                   const Shape_1408270e0* targetShape, const FilterData_1408270e0& targetShapeFilterData,
                   const ShapeInfo_1408270e0& targetShapeInfo, const Transform_1408270e0& queryToTarget,
                   bool queryAndTargetSwapped, Collector_1408270e0* collector);

static inline void SwapTriangles_1408270e0(TriangleShape_1408270e0*& first, TriangleShape_1408270e0*& second)
{
    TriangleShape_1408270e0* held = first;
    first = second;
    second = held;
}

// Runs a closest-points query with the query shape and the target shape exchanged,
// reporting the hits through a collector that exchanges them back.
void FUN_1408270e0(Context_1408270e0* queryContext, const Query_1408270e0& query, const ShapeInfo_1408270e0& queryShapeInfo,
                   const Shape_1408270e0* targetShape, const FilterData_1408270e0& targetShapeFilterData,
                   const ShapeInfo_1408270e0& targetShapeInfo, const Transform_1408270e0& queryToTarget,
                   bool queryAndTargetSwapped, Collector_1408270e0* collector)
{
    Transform_1408270e0 targetToQuery;
    targetToQuery.SetInverse(queryToTarget);

    Query_1408270e0 flippedQuery = query;
    flippedQuery.shape = targetShape;
    flippedQuery.filterData = targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    SwapTriangles_1408270e0(queryContext->queryTriangle, queryContext->targetTriangle);
    FUN_1415807a0(queryContext, flippedQuery, targetShapeInfo, query.shape, query.filterData, queryShapeInfo,
                  targetToQuery, !queryAndTargetSwapped, &flippedCollector);
    SwapTriangles_1408270e0(queryContext->queryTriangle, queryContext->targetTriangle);
}
}   // namespace f4m_1408270e0

// @f4 0x140827260
namespace f4m_140827260 {
// src: PC_PDB_2019 0x140827260

class hkVector4f_140827260 {
public:
    __m128 m_quad;
    hkVector4f_140827260() {}
    hkVector4f_140827260(const hkVector4f_140827260& o) : m_quad(o.m_quad) {}
    hkVector4f_140827260& operator=(const hkVector4f_140827260& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_140827260 {
public:
    __m128 m_real;
    hkSimdFloat32_140827260() {}
    hkSimdFloat32_140827260(const hkSimdFloat32_140827260& o) : m_real(o.m_real) {}
    hkSimdFloat32_140827260& operator=(const hkSimdFloat32_140827260& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_140827260 {
public:
    hkVector4f_140827260 m_col0;
    hkVector4f_140827260 m_col1;
    hkVector4f_140827260 m_col2;
};

class hkTransformf_140827260 {
public:
    hkMatrix3f_140827260 m_rotation;
    hkVector4f_140827260 m_translation;

    void setInverse(const hkTransformf_140827260& t) {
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

struct hknpQueryFilterData_140827260 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_140827260 {
    void* m_filter;
    hknpQueryFilterData_140827260 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_140827260;
class hknpBody_140827260;
class hknpTriangleShape_140827260;

struct hknpClosestPointsQuery_140827260 : public hknpCollisionQuery_140827260 {
    const hknpShape_140827260* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_140827260* m_body;
};

struct hknpShapeQueryInfo_140827260 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_140827260 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_140827260* m_queryTriangle;
    hknpTriangleShape_140827260* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_140827260 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_140827260 m_earlyOutThreshold;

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

extern "C" void FUN_141523020(
    hknpCollisionQueryContext_140827260* queryContext,
    const hknpClosestPointsQuery_140827260& query,
    const hknpShapeQueryInfo_140827260& queryShapeInfo,
    const hknpShape_140827260* targetShape,
    const hknpQueryFilterData_140827260& targetShapeFilterData,
    const hknpShapeQueryInfo_140827260& targetShapeInfo,
    const hkTransformf_140827260& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_140827260(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_140827260(
    hknpCollisionQueryContext_140827260* queryContext,
    const hknpClosestPointsQuery_140827260& query,
    const hknpShapeQueryInfo_140827260& queryShapeInfo,
    const hknpShape_140827260* targetShape,
    const hknpQueryFilterData_140827260& targetShapeFilterData,
    const hknpShapeQueryInfo_140827260& targetShapeInfo,
    const hkTransformf_140827260& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_140827260 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_140827260 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_140827260* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_141523020(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_140827260(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_140827260

// @f4 0x1408273e0
namespace f4m_1408273e0 {
// src: PC_PDB_2019 0x1408273e0

class hkVector4f_1408273e0 {
public:
    __m128 m_quad;
    hkVector4f_1408273e0() {}
    hkVector4f_1408273e0(const hkVector4f_1408273e0& o) : m_quad(o.m_quad) {}
    hkVector4f_1408273e0& operator=(const hkVector4f_1408273e0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1408273e0 {
public:
    __m128 m_real;
    hkSimdFloat32_1408273e0() {}
    hkSimdFloat32_1408273e0(const hkSimdFloat32_1408273e0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1408273e0& operator=(const hkSimdFloat32_1408273e0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1408273e0 {
public:
    hkVector4f_1408273e0 m_col0;
    hkVector4f_1408273e0 m_col1;
    hkVector4f_1408273e0 m_col2;
};

class hkTransformf_1408273e0 {
public:
    hkMatrix3f_1408273e0 m_rotation;
    hkVector4f_1408273e0 m_translation;

    void setInverse(const hkTransformf_1408273e0& t) {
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

struct hknpQueryFilterData_1408273e0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1408273e0 {
    void* m_filter;
    hknpQueryFilterData_1408273e0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1408273e0;
class hknpBody_1408273e0;
class hknpTriangleShape_1408273e0;

struct hknpClosestPointsQuery_1408273e0 : public hknpCollisionQuery_1408273e0 {
    const hknpShape_1408273e0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1408273e0* m_body;
};

struct hknpShapeQueryInfo_1408273e0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1408273e0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1408273e0* m_queryTriangle;
    hknpTriangleShape_1408273e0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1408273e0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1408273e0 m_earlyOutThreshold;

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

extern "C" void FUN_141602d80(
    hknpCollisionQueryContext_1408273e0* queryContext,
    const hknpClosestPointsQuery_1408273e0& query,
    const hknpShapeQueryInfo_1408273e0& queryShapeInfo,
    const hknpShape_1408273e0* targetShape,
    const hknpQueryFilterData_1408273e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1408273e0& targetShapeInfo,
    const hkTransformf_1408273e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1408273e0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_1408273e0(
    hknpCollisionQueryContext_1408273e0* queryContext,
    const hknpClosestPointsQuery_1408273e0& query,
    const hknpShapeQueryInfo_1408273e0& queryShapeInfo,
    const hknpShape_1408273e0* targetShape,
    const hknpQueryFilterData_1408273e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1408273e0& targetShapeInfo,
    const hkTransformf_1408273e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1408273e0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1408273e0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1408273e0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_141602d80(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_1408273e0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1408273e0

// @f4 0x140827560
namespace f4m_140827560 {
// src: PC_PDB_2019 0x140827560

class hkVector4f_140827560 {
public:
    __m128 m_quad;
    hkVector4f_140827560() {}
    hkVector4f_140827560(const hkVector4f_140827560& o) : m_quad(o.m_quad) {}
    hkVector4f_140827560& operator=(const hkVector4f_140827560& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_140827560 {
public:
    __m128 m_real;
    hkSimdFloat32_140827560() {}
    hkSimdFloat32_140827560(const hkSimdFloat32_140827560& o) : m_real(o.m_real) {}
    hkSimdFloat32_140827560& operator=(const hkSimdFloat32_140827560& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_140827560 {
public:
    hkVector4f_140827560 m_col0;
    hkVector4f_140827560 m_col1;
    hkVector4f_140827560 m_col2;
};

class hkTransformf_140827560 {
public:
    hkMatrix3f_140827560 m_rotation;
    hkVector4f_140827560 m_translation;

    void setInverse(const hkTransformf_140827560& t) {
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

struct hknpQueryFilterData_140827560 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_140827560 {
    void* m_filter;
    hknpQueryFilterData_140827560 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_140827560;
class hknpBody_140827560;
class hknpTriangleShape_140827560;

struct hknpClosestPointsQuery_140827560 : public hknpCollisionQuery_140827560 {
    const hknpShape_140827560* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_140827560* m_body;
};

struct hknpShapeQueryInfo_140827560 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_140827560 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_140827560* m_queryTriangle;
    hknpTriangleShape_140827560* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_140827560 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_140827560 m_earlyOutThreshold;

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

extern "C" void FUN_1414e7050(
    hknpCollisionQueryContext_140827560* queryContext,
    const hknpClosestPointsQuery_140827560& query,
    const hknpShapeQueryInfo_140827560& queryShapeInfo,
    const hknpShape_140827560* targetShape,
    const hknpQueryFilterData_140827560& targetShapeFilterData,
    const hknpShapeQueryInfo_140827560& targetShapeInfo,
    const hkTransformf_140827560& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_140827560(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_140827560(
    hknpCollisionQueryContext_140827560* queryContext,
    const hknpClosestPointsQuery_140827560& query,
    const hknpShapeQueryInfo_140827560& queryShapeInfo,
    const hknpShape_140827560* targetShape,
    const hknpQueryFilterData_140827560& targetShapeFilterData,
    const hknpShapeQueryInfo_140827560& targetShapeInfo,
    const hkTransformf_140827560& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_140827560 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_140827560 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_140827560* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_1414e7050(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_140827560(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_140827560

// @f4 0x1408276e0
namespace f4m_1408276e0 {
template <class T> inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// Rotation columns followed by the translation.
struct RigidTransform {
    __m128 rotation[3];
    __m128 translation;

    // Stores the inverse of a rigid transform: transposed rotation and the
    // negated translation rotated by it.
    void SetToInverse(const RigidTransform& other)
    {
        const __m128 col0 = other.rotation[0];
        const __m128 col1 = other.rotation[1];
        const __m128 col2 = other.rotation[2];
        const __m128 low = _mm_unpacklo_ps(col0, col1);
        rotation[2] = _mm_shuffle_ps(_mm_unpackhi_ps(col0, col1), col2, 0xe4);
        rotation[0] = _mm_movelh_ps(low, col2);
        rotation[1] = _mm_shuffle_ps(_mm_movehl_ps(rotation[0], low), col2, 0xd4);

        __m128i signBits = _mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0);
        __m128 negated = _mm_xor_ps(other.translation, _mm_castsi128_ps(signBits));
        __m128 x = _mm_shuffle_ps(negated, negated, 0x00);
        __m128 y = _mm_shuffle_ps(negated, negated, 0x55);
        __m128 z = _mm_shuffle_ps(negated, negated, 0xaa);
        translation = _mm_add_ps(_mm_add_ps(_mm_mul_ps(rotation[0], x), _mm_mul_ps(rotation[1], y)),
                                 _mm_mul_ps(rotation[2], z));
    }
};

class hknpShape;  // src: RTTI

// src: RTTI (template argument of hkSignal1)
struct hknpMaterialId {
    uint16_t value;

    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        value = other.value;
        return *this;
    }
};

// Material, collision filter info and user data attached to one side of a query.
struct ShapeFilterData {
    hknpMaterialId material;
    uint32_t filterInfo;
    uint64_t userValue;
};

struct ClosestPointsQuery {
    void* filter;
    ShapeFilterData filterData;
    void* unk18;
    const hknpShape* shape;
    void* unk28;
    void* unk30;
};

struct ShapeInfo;

// Vector of the largest float the physics code uses, the default distance limit.
extern __m128 DAT_143828670;

// src: RTTI
class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() : flags(0) { distanceLimit = DAT_143828670; }

    virtual void* Destroy(unsigned int mode);
    virtual void Unk01();
    virtual void Unk02(const void* hit);
    virtual bool Unk03() const;
    virtual int Unk04() const;
    virtual const void* Unk05() const;
    virtual void Unk06();

    uint32_t flags;
    __m128 distanceLimit;
};

// src: RTTI
// Wraps the caller's collector for a query run with its two shapes exchanged.
class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) : childCollector(child)
    {
        flags = childCollector->flags;
        distanceLimit = childCollector->distanceLimit;
    }

    virtual void* Destroy(unsigned int mode);
    virtual void Unk01();
    virtual void Unk02(const void* hit);
    virtual bool Unk03() const;
    virtual int Unk04() const;
    virtual const void* Unk05() const;
    virtual void Unk06();

    hknpCollisionQueryCollector* childCollector;
};

// Per-query scratch state with one buffer for each side of the query.
struct QueryContext {
    void* unk00;
    void* unk08;
    void* querySideData;
    void* targetSideData;
};

void FUN_141543450(QueryContext* context, const ClosestPointsQuery& query, const ShapeInfo& queryShapeInfo,
                   const hknpShape* targetShape, const ShapeFilterData& targetFilterData,
                   const ShapeInfo& targetShapeInfo, const RigidTransform& queryToTarget, bool swapped,
                   hknpCollisionQueryCollector* collector);

// Runs the closest-points query with the query and target shapes exchanged: the
// query is rebuilt around the target shape, the transform inverted, the context's
// side buffers swapped for the call, and hits go through a flipping collector.
void FUN_1408276e0(QueryContext* context, const ClosestPointsQuery& query, const ShapeInfo& queryShapeInfo,
                   const hknpShape* targetShape, const ShapeFilterData& targetFilterData,
                   const ShapeInfo& targetShapeInfo, const RigidTransform& queryToTarget, bool swapped,
                   hknpCollisionQueryCollector* collector)
{
    RigidTransform targetToQuery;
    targetToQuery.SetToInverse(queryToTarget);

    ClosestPointsQuery flippedQuery = query;
    flippedQuery.shape = targetShape;
    flippedQuery.filterData = targetFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    Swap(context->querySideData, context->targetSideData);
    FUN_141543450(context, flippedQuery, targetShapeInfo, query.shape, query.filterData, queryShapeInfo,
                  targetToQuery, !swapped, &flippedCollector);
    Swap(context->querySideData, context->targetSideData);
}
}   // namespace f4m_1408276e0

// @f4 0x140827860
namespace f4m_140827860 {
struct hkVector4_140827860
{
    __m128 m_quad;
};

struct hkTransform_140827860
{
    hkVector4_140827860 m_col0;
    hkVector4_140827860 m_col1;
    hkVector4_140827860 m_col2;
    hkVector4_140827860 m_translation;
};

struct QueryFilterData_140827860
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_140827860 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_140827860 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_140827860 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_140825220(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_140827860* queryFilterData, void* targetShape, hkTransform_140827860* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_140827860(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_140827860* targetFilterData, void* queryInfo, const hkTransform_140827860* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_140827860 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_140825220(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_140827860

// @f4 0x1408279e0
namespace f4m_1408279e0 {
// src: PC_PDB_2019 0x1408279e0

class hkVector4f_1408279e0 {
public:
    __m128 m_quad;
    hkVector4f_1408279e0() {}
    hkVector4f_1408279e0(const hkVector4f_1408279e0& o) : m_quad(o.m_quad) {}
    hkVector4f_1408279e0& operator=(const hkVector4f_1408279e0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1408279e0 {
public:
    __m128 m_real;
    hkSimdFloat32_1408279e0() {}
    hkSimdFloat32_1408279e0(const hkSimdFloat32_1408279e0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1408279e0& operator=(const hkSimdFloat32_1408279e0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1408279e0 {
public:
    hkVector4f_1408279e0 m_col0;
    hkVector4f_1408279e0 m_col1;
    hkVector4f_1408279e0 m_col2;
};

class hkTransformf_1408279e0 {
public:
    hkMatrix3f_1408279e0 m_rotation;
    hkVector4f_1408279e0 m_translation;

    void setInverse(const hkTransformf_1408279e0& t) {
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

struct hknpQueryFilterData_1408279e0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1408279e0 {
    void* m_filter;
    hknpQueryFilterData_1408279e0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1408279e0;
class hknpBody_1408279e0;
class hknpTriangleShape_1408279e0;

struct hknpClosestPointsQuery_1408279e0 : public hknpCollisionQuery_1408279e0 {
    const hknpShape_1408279e0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1408279e0* m_body;
};

struct hknpShapeQueryInfo_1408279e0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1408279e0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1408279e0* m_queryTriangle;
    hknpTriangleShape_1408279e0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1408279e0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1408279e0 m_earlyOutThreshold;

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

extern "C" void FUN_141580ca0(
    hknpCollisionQueryContext_1408279e0* queryContext,
    const hknpClosestPointsQuery_1408279e0& query,
    const hknpShapeQueryInfo_1408279e0& queryShapeInfo,
    const hknpShape_1408279e0* targetShape,
    const hknpQueryFilterData_1408279e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1408279e0& targetShapeInfo,
    const hkTransformf_1408279e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1408279e0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_1408279e0(
    hknpCollisionQueryContext_1408279e0* queryContext,
    const hknpClosestPointsQuery_1408279e0& query,
    const hknpShapeQueryInfo_1408279e0& queryShapeInfo,
    const hknpShape_1408279e0* targetShape,
    const hknpQueryFilterData_1408279e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1408279e0& targetShapeInfo,
    const hkTransformf_1408279e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1408279e0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1408279e0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1408279e0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_141580ca0(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_1408279e0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1408279e0
