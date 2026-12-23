// src/f4staging/f4blk_141540000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141548200
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141548200 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpStaticCompoundShape;
class hknpCompoundShape;
class hknpCollisionQueryContext;
class hknpRayCastQuery;
class hknpShapeTagCodec;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;

// src: Havok 2014.1.0 SDK
struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

class hknpShapeKeyMask : public hkBaseObject {};
class hknpCompoundShapeKeyMask : public hknpShapeKeyMask {};
struct hknpCompoundShapeInternalsKeyMask : hknpCompoundShapeKeyMask {
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_instanceMasks;
    hkArray<unsigned> m_filter;

    hkBool32 getNode(int index) const {
        return (m_filter[index / 32] >> (index % 32)) & 1;
    }
};

struct hknpCollisionQueryCollector : hkBaseObject {
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

template<class Implementation>
struct hknpCompoundShapeInternals {
    template<int Filter> struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;
    };
    template<int Filter> struct RayCast : Accessor<Filter> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
    };
};

namespace hkcdStaticTree {
    class DynamicStorage6;
    class Codec3Axis6;
    template<class Storage> struct Tree {
        struct Slot {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };
        struct NodeContext : Slot {
            const Codec3Axis6* m_node;
        };
    };
}

namespace hkcdTreeQueriesStacks { struct Dynamic; }
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;

// src: Havok 2014.1.0 SDK
inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    hkVector4f dNearTemp, dFarTemp;
    dNearTemp.setMul(relAabb.m_min, ray.m_invDirection);
    dFarTemp.setMul(relAabb.m_max, ray.m_invDirection);
    hkVector4f dNear, dFar;
    dNear.setMin(dNearTemp, dFarTemp);
    dFar.setMax(dNearTemp, dFarTemp);
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, *fractionInOut);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

template<class Stack, int Capacity, int Filter>
struct hkcdTreeQueries {
    enum IfProcessChildrenResult { IPC_NONE, IPC_LEFT, IPC_RIGHT, IPC_BOTH };
    template<class Query> struct BaseWrapper {
        Query& m_query;
    };
    template<class Query> struct VisibilityWrapper : BaseWrapper<Query> {
        hkcdRay m_ray;
        bool m_visible;

    };
    template<class Query, class Tree> struct IfProcessChildren {
        template<class Context> static IfProcessChildrenResult call(Query& q, const Context* c);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> RayCast;
typedef Queries::VisibilityWrapper<RayCast> Wrapper;
typedef Queries::IfProcessChildren<Wrapper, hknpStaticCompoundShapeTree> Children;

// src: PC_PDB_2019 0x141548200
template<> template<> template<>
Queries::IfProcessChildrenResult Children::call<NodeContext>(Wrapper& q, const NodeContext* c)
{
    hkBool32 left;
    if (q.m_visible && (!q.m_query.m_mask || q.m_query.m_mask->getNode(c[0].m_index))) {
        hkSimdFloat32 fraction = q.m_query.m_collector->m_earlyOutThreshold;
        left = hkcdIntersectRayAabb(q.m_ray, c[0].m_aabb, &fraction);
    } else {
        left = 0;
    }
    hkBool32 right;
    if (q.m_visible && (!q.m_query.m_mask || q.m_query.m_mask->getNode(c[1].m_index))) {
        hkSimdFloat32 fraction = q.m_query.m_collector->m_earlyOutThreshold;
        right = hkcdIntersectRayAabb(q.m_ray, c[1].m_aabb, &fraction);
    } else {
        right = 0;
    }
    return static_cast<Queries::IfProcessChildrenResult>((left ? Queries::IPC_LEFT : 0) | (right ? Queries::IPC_RIGHT : 0));
}
}   // namespace f4m_141548200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141548ac0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141548ac0 {
// src: PC_PDB_2019 0x141548ac0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkBitFieldStandIn
{
    hkUint8 m_pad0[0x20];
    const hkUint32* m_words;
    __forceinline hkBool32 get(int idx) const
    {
        return (m_words[idx / 32] >> (idx % 32)) & 1;
    }
};

template <int F>
struct NodeFilter
{
    static __forceinline hkBool32 isEnabled(const hkBitFieldStandIn*, int) { return 1; }
};
template <>
struct NodeFilter<1>
{
    static __forceinline hkBool32 isEnabled(const hkBitFieldStandIn* filter, int idx)
    {
        return !filter || filter->get(idx);
    }
};

class hknpStaticCompoundShapeInternals;

template <typename T>
struct hknpCompoundShapeInternals
{
    template <int FLAGS, typename COLLECTOR>
    struct AabbOverlaps
    {
        enum { USE_FILTER = FLAGS };
        void* m_pad0;
        const hkBitFieldStandIn* m_filter;

        template <typename NODE_CONTEXT>
        __forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& n) const
        {
            int f = FLAGS;
            if (f) { if (m_filter && !m_filter->get(n.m_sharedData)) return 0; }
            return 1;
        }
    };
};

class hkcdStaticTree
{
public:
    class Codec3Axis6;
    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };
    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct Slot
        {
            hkAabb m_aabb;
            int m_sharedData;
            int m_pad24[3];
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

template <typename QUERY, typename TREE>
struct IfProcessNode
{
    template <typename NODE_CONTEXT>
    static __forceinline hkBool32 call(const QUERY& q, const NODE_CONTEXT& n)
    {
        return q.isNodeEnabled(n);
    }
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline hkBool32 processNode(const NODE_CONTEXT& n)
        {
            hkBool32 hit = 0;
            if (this->m_query->isNodeEnabled(n)) { hit = m_aabb.overlapsUpdateSmallestNonExtraHitAabb(n.m_aabb, m_nearMissAabb); }
            return hit;
        }
        hkAabb m_aabb;
        hkAabb m_nearMissAabb;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* children)
            {
    hkBool32 h0 = q.template processNode<hknpStaticCompoundShapeTree>(children[0]);
    hkBool32 h1 = q.template processNode<hknpStaticCompoundShapeTree>(children[1]);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
            }
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator>> > NearMissWrapper;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<NearMissWrapper, hknpStaticCompoundShapeTree>::Default::call<hknpStaticCompoundShapeTree::NodeContext>(
    NearMissWrapper& q, const hknpStaticCompoundShapeTree::NodeContext* children)
{
    hkBool32 h0 = q.template processNode<hknpStaticCompoundShapeTree>(children[0]);
    hkBool32 h1 = q.template processNode<hknpStaticCompoundShapeTree>(children[1]);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141548ac0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141548ba0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141548ba0 {
// src: PC_PDB_2019 0x141548ba0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkBitFieldStandIn
{
    hkUint8 m_pad0[0x20];
    const hkUint32* m_words;
    __forceinline hkBool32 get(int idx) const
    {
        return (m_words[idx / 32] >> (idx % 32)) & 1;
    }
};

template <int F>
struct NodeFilter
{
    static __forceinline hkBool32 isEnabled(const hkBitFieldStandIn*, int) { return 1; }
};
template <>
struct NodeFilter<1>
{
    static __forceinline hkBool32 isEnabled(const hkBitFieldStandIn* filter, int idx)
    {
        return !filter || filter->get(idx);
    }
};

class hknpCollisionQueryCollector;
class hknpStaticCompoundShapeInternals;

template <typename T>
struct hknpCompoundShapeInternals
{
    template <int FLAGS, typename COLLECTOR>
    struct AabbOverlaps
    {
        enum { USE_FILTER = FLAGS };
        void* m_pad0;
        const hkBitFieldStandIn* m_filter;

        template <typename NODE_CONTEXT>
        __forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& n) const
        {
            int f = FLAGS;
            if (f) { if (m_filter && !m_filter->get(n.m_sharedData)) return 0; }
            return 1;
        }
    };
};

class hkcdStaticTree
{
public:
    class Codec3Axis6;
    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };
    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        struct Slot
        {
            hkAabb m_aabb;
            int m_sharedData;
            int m_pad24[3];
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

template <typename QUERY, typename TREE>
struct IfProcessNode
{
    template <typename NODE_CONTEXT>
    static __forceinline hkBool32 call(const QUERY& q, const NODE_CONTEXT& n)
    {
        return q.isNodeEnabled(n);
    }
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline hkBool32 processNode(const NODE_CONTEXT& n)
        {
            hkBool32 hit = 0;
            if (this->m_query->isNodeEnabled(n)) { hit = m_aabb.overlapsUpdateSmallestNonExtraHitAabb(n.m_aabb, m_nearMissAabb); }
            return hit;
        }
        hkAabb m_aabb;
        hkAabb m_nearMissAabb;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* children)
            {
    hkBool32 h0 = q.template processNode<hknpStaticCompoundShapeTree>(children[0]);
    hkBool32 h1 = q.template processNode<hknpStaticCompoundShapeTree>(children[1]);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
            }
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector> > NearMissWrapper;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<NearMissWrapper, hknpStaticCompoundShapeTree>::Default::call<hknpStaticCompoundShapeTree::NodeContext>(
    NearMissWrapper& q, const hknpStaticCompoundShapeTree::NodeContext* children)
{
    hkBool32 h0 = q.template processNode<hknpStaticCompoundShapeTree>(children[0]);
    hkBool32 h1 = q.template processNode<hknpStaticCompoundShapeTree>(children[1]);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141548ba0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141548f40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141548f40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpStaticCompoundShape;
class hknpCompoundShape;
class hknpCollisionQueryContext;
class hknpRayCastQuery;
class hknpShapeTagCodec;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;

// src: Havok 2014.1.0 SDK
struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

class hknpShapeKeyMask : public hkBaseObject {};
class hknpCompoundShapeKeyMask : public hknpShapeKeyMask {};
struct hknpCompoundShapeInternalsKeyMask : hknpCompoundShapeKeyMask {
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_instanceMasks;
    hkArray<unsigned> m_filter;

    hkBool32 getNode(int index) const {
        return (m_filter[index / 32] >> (index % 32)) & 1;
    }
};

struct hknpCollisionQueryCollector : hkBaseObject {
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

template<class Implementation>
struct hknpCompoundShapeInternals {
    template<int Filter> struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;
    };
    template<int Filter> struct RayCast : Accessor<Filter> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
    };
};

namespace hkcdStaticTree {
    class DynamicStorage6;
    class Codec3Axis6;
    template<class Storage> struct Tree {
        struct Slot {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };
        struct NodeContext : Slot {
            const Codec3Axis6* m_node;
        };
    };
}

namespace hkcdTreeQueriesStacks { struct Dynamic; }
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;

// src: Havok 2014.1.0 SDK
inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    hkVector4f dNearTemp, dFarTemp;
    dNearTemp.setMul(relAabb.m_min, ray.m_invDirection);
    dFarTemp.setMul(relAabb.m_max, ray.m_invDirection);
    hkVector4f dNear, dFar;
    dNear.setMin(dNearTemp, dFarTemp);
    dFar.setMax(dNearTemp, dFarTemp);
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, *fractionInOut);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

template<class Stack, int Capacity, int Filter>
struct hkcdTreeQueries {
    enum IfProcessChildrenResult { IPC_NONE, IPC_LEFT, IPC_RIGHT, IPC_BOTH };
    template<class Query> struct BaseWrapper {
        Query& m_query;
    };
    template<class Query> struct VisibilityWrapper : BaseWrapper<Query> {
        hkcdRay m_ray;
        bool m_visible;

    };
    template<class Query, class Tree> struct IfProcessChildren {
        template<class Context> static IfProcessChildrenResult call(Query& q, const Context* c);
        struct Default {
            template<class Context> static int call(Query& q, const Context* c);
        };
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> RayCast;
typedef Queries::VisibilityWrapper<RayCast> Wrapper;
typedef Queries::IfProcessChildren<Wrapper, hknpStaticCompoundShapeTree> Children;

// src: PC_PDB_2019 0x141548f40
template<> template<> template<>
int Children::Default::call<NodeContext>(Wrapper& q, const NodeContext* c)
{
    hkBool32 left;
    if (q.m_visible && (!q.m_query.m_mask || q.m_query.m_mask->getNode(c[0].m_index))) {
        hkSimdFloat32 fraction = q.m_query.m_collector->m_earlyOutThreshold;
        left = hkcdIntersectRayAabb(q.m_ray, c[0].m_aabb, &fraction);
    } else {
        left = 0;
    }
    hkBool32 right;
    if (q.m_visible && (!q.m_query.m_mask || q.m_query.m_mask->getNode(c[1].m_index))) {
        hkSimdFloat32 fraction = q.m_query.m_collector->m_earlyOutThreshold;
        right = hkcdIntersectRayAabb(q.m_ray, c[1].m_aabb, &fraction);
    } else {
        right = 0;
    }
    return (left ? Queries::IPC_LEFT : 0) | (right ? Queries::IPC_RIGHT : 0);
}
}   // namespace f4m_141548f40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
