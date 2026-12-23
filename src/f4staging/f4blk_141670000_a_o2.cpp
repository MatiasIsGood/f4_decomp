// src/f4staging/f4blk_141670000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14167a690
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167a690 {
// src: PC_PDB_2019 0x14167a690
// ref: Havok 2014.1 treequeries (hkcdtreequeriesinternals.inl AabbCastWrapperExternal::processChildren), hkcdIntersectRayAabb
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpCollisionQueryCollector_
{
    void* vfptr;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct ShapeCastQueryUnscaled
{
    unsigned char pad[0x88];
    hknpCollisionQueryCollector_* m_collector;
};

struct AabbCastWrapperExternal
{
    ShapeCastQueryUnscaled* m_query;
    hkcdRay m_ray;
    hkVector4f m_halfExtent;
    int m_selectResult;
};

struct NodeContext
{
    hkAabb m_aabb;
    int m_index;
    int pad[3];
    const void* m_node;
};

// src: Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-39 (hkcdRayDirectionAabbIntersect), :59-75 (hkcdIntersectRayAabb); copied as plain inline (SDK marks them HK_FORCE_INLINE; not forced here, no SDK #include)
inline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4Parameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkVector4f dNearTemp;  dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;   dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear;  dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;   dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, (hkSimdFloat32::getConstant<HK_QUADREAL_0>()));
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

int FUN_14167a690(AabbCastWrapperExternal& q, const NodeContext* c)
{
    hkAabb e0, e1;
    e0.m_min.setSub(c[0].m_aabb.m_min, q.m_halfExtent);
    e0.m_max.setAdd(c[0].m_aabb.m_max, q.m_halfExtent);
    e1.m_min.setSub(c[1].m_aabb.m_min, q.m_halfExtent);
    e1.m_max.setAdd(c[1].m_aabb.m_max, q.m_halfExtent);

    hkSimdFloat32 fraction0 = q.m_query->m_collector->m_earlyOutThreshold;
    hkSimdFloat32 fraction1 = q.m_query->m_collector->m_earlyOutThreshold;
    int h0 = hkcdIntersectRayAabb(q.m_ray, e0, &fraction0) ? 1 : 0;
    int ret = 0;
    if (hkcdIntersectRayAabb(q.m_ray, e1, &fraction1)) ret = 2;
    ret |= h0;
    if (ret == 3)
        q.m_selectResult = (fraction1.isLess(fraction0) != 0);
    return ret;
}
}   // namespace f4m_14167a690
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167a7e0
namespace f4m_14167a7e0 {
struct NodeCtx_14167a7e0 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167a7e0 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_14167a7e0& ctx);
};

// src: PC_PDB_2019 0x14167a7e0
int Query_14167a7e0::Call(const NodeCtx_14167a7e0& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167a7e0

// @f4 0x14167a8d0
namespace f4m_14167a8d0 {
struct NodeCtx_14167a8d0 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167a8d0 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_14167a8d0& ctx);
};

// src: PC_PDB_2019 0x14167a8d0
int Query_14167a8d0::Call(const NodeCtx_14167a8d0& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167a8d0

// @f4 0x14167aeb0
namespace f4m_14167aeb0 {
struct NodeCtx_14167aeb0 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167aeb0 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_14167aeb0& ctx);
};

// src: PC_PDB_2019 0x14167aeb0
int Query_14167aeb0::Call(NodeCtx_14167aeb0& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167aeb0

// @f4 0x14167af90
namespace f4m_14167af90 {
struct NodeCtx_14167af90 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_14167af90 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_14167af90& ctx);
};

// src: PC_PDB_2019 0x14167af90
int Query_14167af90::Call(NodeCtx_14167af90& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_14167af90
