// src/f4staging/f4blk_141600000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <utility>
#include "hkPlanarPrelude.h"

// @f4 0x1416060d0
namespace f4m_1416060d0 {
// src: PC_PDB_2019 0x1416060d0

extern "C" const __m128 DAT_143828470;
extern "C" const __m128 DAT_143828570;

class hkTransformf {
public:
    __m128 m_rot[3];
    __m128 m_translation;
};

class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

struct QueryCollector_1416060d0 {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext_1416060d0 {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery_1416060d0 {
    uint8_t unk00[0x88];
    QueryCollector_1416060d0* m_collector;
    uint8_t unk90[0x10];
    hkTransformf m_transform;
    hkAabb m_queryAabb;

    static __forceinline __m128 aabbDistSqVec(const hkAabb& aabb, const hkAabb& queryAabb) {
        __m128 center = _mm_mul_ps(_mm_add_ps(queryAabb.m_min, queryAabb.m_max), DAT_143828570);
        __m128 halfExt = _mm_mul_ps(_mm_sub_ps(queryAabb.m_max, queryAabb.m_min), DAT_143828570);
        __m128 expMin = _mm_sub_ps(aabb.m_min, halfExt);
        __m128 expMax = _mm_add_ps(aabb.m_max, halfExt);
        __m128 clamped = _mm_min_ps(expMax, _mm_max_ps(expMin, center));
        __m128 diff = _mm_sub_ps(center, clamped);
        return _mm_mul_ps(diff, diff);
    }

    static __forceinline __m128 sum3(__m128 v) {
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 x = _mm_shuffle_ps(v, v, 0x00);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector_1416060d0* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(DAT_143828470, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call_1416060d0(const SectionNodeContext_1416060d0* ctx) const;
};
uint32_t GetClosestPointsQuery_1416060d0::call_1416060d0(const SectionNodeContext_1416060d0* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace f4m_1416060d0

// @f4 0x141606b10
namespace f4m_141606b10 {
struct hkVector4_141606b10
{
    __m128 m_quad;
};

struct hkTransform_141606b10
{
    hkVector4_141606b10 m_col0;
    hkVector4_141606b10 m_col1;
    hkVector4_141606b10 m_col2;
    hkVector4_141606b10 m_translation;
};

struct QueryFilterData_141606b10
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_141606b10 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_141606b10 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_141606b10 m_earlyOutHitFraction;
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

void FUN_141603e50(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_141606b10* queryFilterData, void* targetShape, hkTransform_141606b10* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_141606b10(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_141606b10* targetFilterData, void* queryInfo, const hkTransform_141606b10* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_141606b10 targetToQuery;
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

    FUN_141603e50(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_141606b10

// @f4 0x141606e70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141606e70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdStaticTree {
    
    class DynamicStorage6;
    struct Codec3Axis6;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis6* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpExternMeshShapeInternals {
    struct GetClosestPointsToConvexQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[136];
        hknpCollisionQueryCollector* m_collector;
        unsigned char remainingBaseFields[16];
    };
    struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkTransformf m_targetToWorldWithScale;
        hkAabb m_queryAabb;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Compare the closest possible distance between the two bounds to the collector threshold.
// src: PC_PDB_2019 0x141606e70
template<> unsigned int hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled::processNode<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& node) const
{
    hkSimdFloat32 threshold;
    threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
    hkAabb targetAabbWS;
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWS);
    hkVector4f center, halfExtent;
    m_queryAabb.getCenter(center);
    m_queryAabb.getHalfExtents(halfExtent);
    hkVector4f lower, upper;
    lower.setSub(targetAabbWS.m_min, halfExtent);
    upper.setAdd(targetAabbWS.m_max, halfExtent);
    hkVector4f closest;
    closest.setMax(lower, center);
    closest.setMin(upper, closest);
    hkVector4f delta;
    delta.setSub(center, closest);
    const hkSimdFloat32 squaredDistance = delta.lengthSquared<3>();
    return squaredDistance.isLessEqual(threshold * threshold);
}
}   // namespace f4m_141606e70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
