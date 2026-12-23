// src/f4staging/f4blk_1414c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <utility>
#include <xmmintrin.h>

// @f4 0x1414c60e0
namespace f4m_1414c60e0 {
struct hkVector4_1414c60e0
{
    __m128 m_quad;
};

struct hkTransform_1414c60e0
{
    hkVector4_1414c60e0 m_col0;
    hkVector4_1414c60e0 m_col1;
    hkVector4_1414c60e0 m_col2;
    hkVector4_1414c60e0 m_translation;
};

struct QueryFilterData_1414c60e0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c60e0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c60e0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c60e0 m_earlyOutHitFraction;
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

void FUN_1414c2fb0(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c60e0* queryFilterData, void* targetShape, hkTransform_1414c60e0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1414c60e0(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c60e0* targetFilterData, void* queryInfo, const hkTransform_1414c60e0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c60e0 targetToQuery;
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

    FUN_1414c2fb0(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c60e0

// @f4 0x1414c6260
namespace f4m_1414c6260 {
struct hkVector4_1414c6260
{
    __m128 m_quad;
};

struct hkTransform_1414c6260
{
    hkVector4_1414c6260 m_col0;
    hkVector4_1414c6260 m_col1;
    hkVector4_1414c6260 m_col2;
    hkVector4_1414c6260 m_translation;
};

struct QueryFilterData_1414c6260
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c6260 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c6260 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c6260 m_earlyOutHitFraction;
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

void FUN_1414c2f50(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c6260* queryFilterData, void* targetShape, hkTransform_1414c6260* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1414c6260(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c6260* targetFilterData, void* queryInfo, const hkTransform_1414c6260* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c6260 targetToQuery;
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

    FUN_1414c2f50(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c6260

// @f4 0x1414c63e0
namespace f4m_1414c63e0 {
struct hkVector4_1414c63e0
{
    __m128 m_quad;
};

struct hkTransform_1414c63e0
{
    hkVector4_1414c63e0 m_col0;
    hkVector4_1414c63e0 m_col1;
    hkVector4_1414c63e0 m_col2;
    hkVector4_1414c63e0 m_translation;
};

struct QueryFilterData_1414c63e0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c63e0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c63e0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c63e0 m_earlyOutHitFraction;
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

void FUN_1414c2f70(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c63e0* queryFilterData, void* targetShape, hkTransform_1414c63e0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1414c63e0(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c63e0* targetFilterData, void* queryInfo, const hkTransform_1414c63e0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c63e0 targetToQuery;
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

    FUN_1414c2f70(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c63e0

// @f4 0x1414c6560
namespace f4m_1414c6560 {
struct hkVector4_1414c6560
{
    __m128 m_quad;
};

struct hkTransform_1414c6560
{
    hkVector4_1414c6560 m_col0;
    hkVector4_1414c6560 m_col1;
    hkVector4_1414c6560 m_col2;
    hkVector4_1414c6560 m_translation;
};

struct QueryFilterData_1414c6560
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c6560 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c6560 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c6560 m_earlyOutHitFraction;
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

void FUN_1414c2f90(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c6560* queryFilterData, void* targetShape, hkTransform_1414c6560* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1414c6560(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c6560* targetFilterData, void* queryInfo, const hkTransform_1414c6560* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c6560 targetToQuery;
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

    FUN_1414c2f90(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c6560

// @f4 0x1414c66e0
namespace f4m_1414c66e0 {
struct hkVector4_1414c66e0
{
    __m128 m_quad;
};

struct hkTransform_1414c66e0
{
    hkVector4_1414c66e0 m_col0;
    hkVector4_1414c66e0 m_col1;
    hkVector4_1414c66e0 m_col2;
    hkVector4_1414c66e0 m_translation;
};

struct QueryFilterData_1414c66e0
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c66e0 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c66e0 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c66e0 m_earlyOutHitFraction;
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

void FUN_1414c3030(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c66e0* queryFilterData, void* targetShape, hkTransform_1414c66e0* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1414c66e0(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c66e0* targetFilterData, void* queryInfo, const hkTransform_1414c66e0* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c66e0 targetToQuery;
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

    FUN_1414c3030(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c66e0

// @f4 0x1414c6860
namespace f4m_1414c6860 {
struct hkVector4_1414c6860
{
    __m128 m_quad;
};

struct hkTransform_1414c6860
{
    hkVector4_1414c6860 m_col0;
    hkVector4_1414c6860 m_col1;
    hkVector4_1414c6860 m_col2;
    hkVector4_1414c6860 m_translation;
};

struct QueryFilterData_1414c6860
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_1414c6860 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_1414c6860 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_1414c6860 m_earlyOutHitFraction;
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

void FUN_1414c2ff0(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_1414c6860* queryFilterData, void* targetShape, hkTransform_1414c6860* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_1414c6860(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_1414c6860* targetFilterData, void* queryInfo, const hkTransform_1414c6860* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_1414c6860 targetToQuery;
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

    FUN_1414c2ff0(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_1414c6860

// @f4 0x1414c6a10
namespace f4m_1414c6a10 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;

struct TlsBlock_1414c6a10 {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void FUN_1414c6a10(void* self, uint32_t value)
{
    TlsBlock_1414c6a10* tls = static_cast<TlsBlock_1414c6a10*>(TlsGetValue(DAT_145b02960));
    void** obj = static_cast<void**>(tls->unk58);
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, self, value);
}
}   // namespace f4m_1414c6a10

// @f4 0x1414c6b30
namespace f4m_1414c6b30 {
// src: PC_PDB_2019 0x1414c6b30

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void FUN_1414c5a30(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c6b30 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUN_1414c5a30(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        FUN_1414c5a30(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c6b30
}   // namespace f4m_1414c6b30

// @f4 0x1414c6d60
namespace f4m_1414c6d60 {
// src: PC_PDB_2019 0x1414c6d60

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void FUN_1414c5a80(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c6d60 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUN_1414c5a80(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        FUN_1414c5a80(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c6d60
}   // namespace f4m_1414c6d60

// @f4 0x1414c6f90
namespace f4m_1414c6f90 {
// src: PC_PDB_2019 0x1414c6f90

inline void* operator new(size_t, void* p) throw() { return p; }

template <typename T>
class hkPadSpu {
public:
    T m_storage;

    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    void operator=(T v) { m_storage = v; }
    operator T() const { return m_storage; }
    T val() const { return m_storage; }
    T operator->() const { return m_storage; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f;

class hkVector4f {
public:
    __m128 m_quad;

    
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }
    void setRotatedDir(const hkMatrix3f& r, const hkVector4f& v);

    template <int I>
    __forceinline void setBroadcast(const hkVector4f& v)
    {
        m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
    }
    __forceinline void setMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkVector4f& b)
    {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, b.m_quad));
    }
    __forceinline void add(const hkVector4f& a)
    {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }
    template <int N>
    __forceinline void setNeg(const hkVector4f& v);
};

template <>
__forceinline void hkVector4f::setNeg<3>(const hkVector4f& v)
{
    __m128i zero = _mm_setzero_si128();
    __m128i sign16 = _mm_insert_epi16(zero, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign16, _MM_SHUFFLE(1, 0, 0, 0)));
    m_quad = _mm_xor_ps(v.m_quad, mask);
}

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    __forceinline void transpose()
    {
        const __m128 tmp0 = _mm_unpacklo_ps(m_col0.m_quad, m_col1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(m_col0.m_quad, m_col1.m_quad);
        m_col2.m_quad = _mm_shuffle_ps(tmp2, m_col2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
        const __m128 c2 = m_col2.m_quad;
        m_col0.m_quad = _mm_movelh_ps(tmp0, c2);
        m_col1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_col0.m_quad, tmp0), c2, _MM_SHUFFLE(3, 1, 1, 0));
    }
};

static __forceinline void Transpose3(hkVector4f& a, hkVector4f& b, hkVector4f& c)
{
    const __m128 tmp = _mm_unpacklo_ps(a.m_quad, b.m_quad);
    const __m128 tmp2 = _mm_unpackhi_ps(a.m_quad, b.m_quad);
    a.m_quad = _mm_movelh_ps(tmp, c.m_quad);
    b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(a.m_quad, tmp), c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
    c.m_quad = _mm_shuffle_ps(tmp2, c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
}

class hkRotationf : public hkMatrix3f {};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hknpShape;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpShapeKeyMask;
struct hknpCollisionResult;

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    hkPadSpu<uint32_t> m_collisionFilterInfo;
    hkPadSpu<uint64_t> m_userData;

    __forceinline void operator=(const hknpQueryFilterData& o)
    {
        m_materialId = o.m_materialId;
        m_collisionFilterInfo = o.m_collisionFilterInfo.val();
        m_userData = o.m_userData.val();
    }
};

struct hknpCollisionQuery {
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

extern "C" const hkSimdFloat32 DAT_143828670;

class hkBaseObject {
public:
    virtual ~hkBaseObject() throw() {}
    virtual void __first_virtual_table_function__() {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector() throw()
        : m_hints(0)
    {
        m_earlyOutThreshold = DAT_143828670;
    }

    virtual void reset() = 0;
    virtual void addHit(const struct hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector {
public:
    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedShapeCastQueryCollector(hknpCollisionQueryCollector* child, const hkVector4f& castDirWS) throw()
    {
        m_castDirectionWS = castDirWS;
        m_childCollector = child;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedShapeCastQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector* m_childCollector;

    __forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child) throw()
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }

    virtual ~hknpFlippedGetClosestPointsQueryCollector() throw() {}
    virtual void reset();
    virtual void addHit(const struct hknpCollisionResult& hit);
    virtual bool hasHit() const;
};

template <typename T>
static inline void hkSwap_local(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

extern "C" void FUN_1414c5ad0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace hknpCastShapeFuncs_1414c6f90 {

void shapeCastFlipped(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f r0 = queryToTarget.m_rotation.m_col0;
    hkVector4f r1 = queryToTarget.m_rotation.m_col1;
    hkVector4f r2 = queryToTarget.m_rotation.m_col2;
    Transpose3(r0, r1, r2);

    hknpShapeCastQuery flippedQuery(query);
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_shape = targetShape;

    const hkVector4f& qDir = query.m_ray.m_direction;
    hkVector4f xb; xb.setBroadcast<0>(qDir);
    hkVector4f yb; yb.setBroadcast<1>(qDir);
    hkVector4f zb; zb.setBroadcast<2>(qDir);
    hkVector4f rotatedDir;
    rotatedDir.setMul(xb, r0);
    rotatedDir.addMul(yb, r1);
    zb.setMul(r2, zb);
    rotatedDir.add(zb);
    flippedQuery.m_ray.m_direction.setNeg<3>(rotatedDir);
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData(query.m_filterData);

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->m_rotation, qDir);

    hknpFlippedShapeCastQueryCollector flipBackCollector(collector, castDirectionWS);

    if (startCollector) {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUN_1414c5ad0(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    } else {
        FUN_1414c5ad0(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo, queryToTarget, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkSwap_local(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

} // namespace hknpCastShapeFuncs_1414c6f90
}   // namespace f4m_1414c6f90
