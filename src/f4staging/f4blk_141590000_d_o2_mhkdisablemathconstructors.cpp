// src/f4staging/f4blk_141590000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14159d630
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159d630 {
// Builds on an earlier contributor's 397 B draft of the sibling 0x1415947f0 (2026-12-04).
// src: PC_PDB_2019 0x14159d630
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hknpCompressedMeshShapeTree, NodeContext> (out of line).
// Same body as this account's matched sibling 0x141596a10 (reused exit fraction variable, second early-out read
// into a local).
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

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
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

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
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
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };

    // Private stand-in: the scaled shape cast query (448 bytes); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children)
        {
            hkAabb local[2];
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, local[0]);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, local[1]);
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(local[0].m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(local[0].m_max, m_halfExtent);
            aabbs[1].m_min.setSub(local[1].m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(local[1].m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exitFraction;
            exitFraction.setMin(tMax1.horizontalMin<3>(), m_collector->m_earlyOutHitFraction);
            const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
            int mask = hit1 ? 2 : 0;
            const hkSimdReal early0 = m_collector->m_earlyOutHitFraction;
            exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
            const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
            mask |= (int)hit0;
            if (mask == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return mask;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

template int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* children);
}   // namespace f4m_14159d630
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
