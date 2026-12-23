// src/f4staging/f4blk_141670000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14167b1e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167b1e0 {
// twin propagate: copied from matched 0x14167a690 (byte-identical normalised body), references renamed positionally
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

int FUN_14167b1e0(AabbCastWrapperExternal& q, const NodeContext* c)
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
}   // namespace f4m_14167b1e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14167b330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14167b330 {
// src: PC_PDB_2019 0x14167b330
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpExternMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x30) is read here.
    struct RayCastQuery
    {
        hkUint8 m_pad0[0x30];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class Codec3Axis6;

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };


    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            const hkSimdReal& earlyOut = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, children[0].m_aabb, entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, children[1].m_aabb, entry1, tMax1);
            hkSimdReal ex[2];
            ex[1].setMin(tMax1.horizontalMin<3>(), earlyOut);
            ex[0].setMin(tMax0.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(ex[0]);
            const bool hit1 = entry1.isLessEqual(ex[1]);
            const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
            if (result == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return result;
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpExternMeshShapeInternals::RayCastQuery> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperExt, hkcdStaticTree::DefaultTreeStorage6>::Member::call<NodeContext6>(
    RayCastWrapperExt& q, const NodeContext6* c)
{
    return q.processChildren<hkcdStaticTree::DefaultTreeStorage6>(c);
}
}   // namespace f4m_14167b330
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
