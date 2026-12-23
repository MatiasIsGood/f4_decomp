// src/f4staging/f4blk_141540000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14154d030
namespace f4m_14154d030 {
struct hknpStaticCompoundShapeTree;
class hknpStaticCompoundShapeInternals;
class hknpCompoundShape;

// src: RTTI
struct hknpShapeKeyMask
{
    virtual ~hknpShapeKeyMask();
};

// src: RTTI; member names describe the compound instance mask.
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_childMasks;
    hkArray<unsigned int> m_instanceBits;
};

// src: PC_PDB_2019 0x14154d030
template <class Internals>
struct hknpCompoundShapeInternals
{
    template <int FilterShapeKeys>
    struct ClosestPointsToConvexQuery
    {
        const hknpCompoundShape* m_shape;
        const hknpCompoundShapeKeyMask* m_shapeKeyMask;

        template <class Tree, class Node>
        hkBool32 filterNode(const Node& node) const
        {
            return !m_shapeKeyMask ||
                   ((m_shapeKeyMask->m_instanceBits[node.m_index / 32] >> (node.m_index % 32)) & 1);
        }
    };
};

// src: PC_PDB_2019 0x14154d030
namespace hkcdStaticTree
{
class DynamicStorage6;
struct Codec3Axis6;

template <class Storage>
class Tree
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : Slot
    {
        const Codec3Axis6* m_node;
    };
};
}

// src: PC_PDB_2019 0x14154d030
namespace hkcdTreeQueriesStacks
{
struct Dynamic;
}

// src: PC_PDB_2019 0x14154d030
template <class Stack, int StackCapacity, int Flags>
struct hkcdTreeQueries
{
    template <class Query>
    struct BaseWrapper
    {
        Query& m_query;
    };

    template <class Query>
    struct ClosestFromAabbWrapper : BaseWrapper<Query>
    {
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_extents;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        template <class Tree, class Node>
        int processChildren(const Node* nodes);
    };
};

// src: PC_PDB_2019 0x14154d030
inline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb, const hkVector4f& center,
                                            const hkVector4f& extents)
{
    hkVector4f min, max, closest, delta;
    min.setSub(aabb.m_min, extents);
    max.setAdd(aabb.m_max, extents);
    closest.setMax(min, center);
    closest.setMin(max, closest);
    delta.setSub(center, closest);
    return delta.lengthSquared<3>();
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext CompoundNodeContext;

// src: PC_PDB_2019 0x14154d030
template <>
template <>
template <>
int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> >::
    processChildren<hknpStaticCompoundShapeTree, CompoundNodeContext>(const CompoundNodeContext* nodes)
{
    const hkSimdFloat32 d0 = AabbAabbDistanceSquared(nodes[0].m_aabb, m_center, m_extents);
    const hkSimdFloat32 d1 = AabbAabbDistanceSquared(nodes[1].m_aabb, m_center, m_extents);

    const int rt =
        (d0.isLessEqual(m_distanceSquared) ? (m_query.filterNode<hknpStaticCompoundShapeTree>(nodes[0]) != 0) : 0) |
        (d1.isLessEqual(m_distanceSquared) ? (m_query.filterNode<hknpStaticCompoundShapeTree>(nodes[1]) ? 2 : 0) : 0);
    if (rt == 3)
        m_selectResult = static_cast<bool>(d1 < d0);
    return rt;
}
}   // namespace f4m_14154d030

// @f4 0x14154d3b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14154d3b0 {
// src: PC_PDB_2019 0x14154d3b0
// hkcdTreeQueries<Dynamic,64,0>::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>>
// ::processChildren<hknpStaticCompoundShapeTree> (out of line).
// Havok 2014.1 unit (hknpStaticCompoundShape): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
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

class hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x38) is read here.
    template <int N>
    struct RayCast
    {
        hkUint8 m_pad0[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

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

// Private stand-in for the body of RayCastWrapperExternal::processChildren: slab-test the ray against both child
// AABBs (bit i of the result: child i hit) and remember which child is nearer when both are hit.
template <typename WRAPPER, typename NODE_CONTEXT>
__forceinline int hkcdRayCastProcessChildrenStandIn(const WRAPPER& w, const NODE_CONTEXT* children)
{
    const hkSimdReal& earlyOut = w.m_query->m_collector->m_earlyOutHitFraction;
    hkSimdReal entry0, entry1;
    hkVector4 tMax0, tMax1;
    hkcdRayAabbEntryStandIn(w.m_ray, children[0].m_aabb, entry0, tMax0);
    hkcdRayAabbEntryStandIn(w.m_ray, children[1].m_aabb, entry1, tMax1);
    hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
    hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
    const bool hit0 = entry0.isLessEqual(exit0);
    const bool hit1 = entry1.isLessEqual(exit1);
    const int result = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (result == 3)
    {
    w.m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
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

};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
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
            return hkcdRayCastProcessChildrenStandIn(*this, children);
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0>> RayCastWrapperExt;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext6;

template <>
template <>
template <>
int RayCastWrapperExt::processChildren<hknpStaticCompoundShapeTree, NodeContext6>(const NodeContext6* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_14154d3b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
