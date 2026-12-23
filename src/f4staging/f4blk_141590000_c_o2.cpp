// src/f4staging/f4blk_141590000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x14159c240
namespace f4m_14159c240 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void setChild(int side, Index value) { m_children[side] = value; }
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const {
        return static_cast<hkUlong>(n - m_nodes.begin());
    }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *children[2] = {getNode(sibling->getChild(0)),
                                              getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> hkUlong insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14159c240
hkUlong Tree<DynamicStoragePtr>::insert<unsigned>(const hkAabb &aabb, unsigned data) {
    hkUlong leaf = allocateNode();
    CodecRawUlong *added = getNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, static_cast<hkUlong>(data));
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14159c240

// @f4 0x14159c660
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159c660 {
// src: PC_PDB_2019 0x14159c660
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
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

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryUnscaled
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int AabbCastWrapperUnscaled::processChildren<hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section::NodeContext>(const hkcdStaticMeshTreeBase::Section::NodeContext* children) const
{
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
    const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
    const int result = hit0 | (hit1 ? 2 : 0);
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace f4m_14159c660
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159c860
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159c860 {
// src: PC_PDB_2019 0x14159c860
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

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0xd0) is read here.
    template <int FLAGS>
    struct RayCastQuery
    {
        hkUint8 m_pad0[0xd0];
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > RayCastWrapperCms;

template <>
template <>
template <>
int RayCastWrapperCms::processChildren<hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section::NodeContext>(const hkcdStaticMeshTreeBase::Section::NodeContext* children) const
{
    return hkcdRayCastProcessChildrenStandIn(*this, children);
}
}   // namespace f4m_14159c860
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159c980
namespace f4m_14159c980 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_14159c980 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_14159c980 {
    hkAabb_14159c980 aabb0;
    uint8_t unk20[0x20];
    hkAabb_14159c980 aabb1;
};

struct TransformHolder_14159c980 {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector_14159c980 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_14159c980 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder_14159c980* tHolder;
    Collector_14159c980* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x14159c980
int32_t IfProcessChildren_14159c980(Query_14159c980* q, const TwoNodes_14159c980* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_14159c980 aabb0;
    hkAabb_14159c980 aabb1;
    FUN_1417c3bd0(q->tHolder->transform, &nodes->aabb0, &aabb0);
    FUN_1417c3bd0(q->tHolder->transform, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = FUN_1414e7600(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = FUN_1414e7600(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace f4m_14159c980

// @f4 0x14159caa0
namespace f4m_14159caa0 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x14159caa0)

extern "C" __m128 DAT_143828470;

struct Aabb16_14159caa0 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_14159caa0 {
    __m128 f0;
    __m128 f10;
};

struct Node_14159caa0 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_14159caa0 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_14159caa0* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal_14159caa0 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_14159caa0* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_14159caa0* aabb, const __m128* maxDistSq, SimdReal_14159caa0* outDist);

int FUN_14159caa0(Query_14159caa0& q, const Node_14159caa0* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_14159caa0 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_14159caa0 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_14159caa0 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_14159caa0 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_14159caa0

// @f4 0x14159cb80
namespace f4m_14159cb80 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_14159cb80 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_14159cb80 {
    hkAabb_14159cb80 aabb0;
    uint8_t unk20[0x20];
    hkAabb_14159cb80 aabb1;
};

struct Collector_14159cb80 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_14159cb80 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector_14159cb80* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x14159cb80
int32_t IfProcessChildren_14159cb80(Query_14159cb80* q, const TwoNodes_14159cb80* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_14159cb80 aabb0;
    hkAabb_14159cb80 aabb1;
    FUN_1417c3bd0(q->tDirect, &nodes->aabb0, &aabb0);
    FUN_1417c3bd0(q->tDirect, &nodes->aabb1, &aabb1);
    __m128 dist1;
    __m128 dist0;
    bool hit0 = FUN_1414e7600(q->hfShape, q->t0, q->t1, &aabb0, &maxDSq, &dist0) != 0;
    bool hit1 = FUN_1414e7600(q->hfShape, q->t0, q->t1, &aabb1, &maxDSq, &dist1) != 0;
    int32_t mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
    if (mask == 3) {
        q->order = _mm_ucomilt_ss(dist1, dist0) ? 1 : 0;
    }
    return mask;
}
}   // namespace f4m_14159cb80

// @f4 0x14159cca0
namespace f4m_14159cca0 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x14159cca0)

extern "C" __m128 DAT_143828470;

struct Aabb16_14159cca0 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_14159cca0 {
    __m128 f0;
    __m128 f10;
};

struct Node_14159cca0 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_14159cca0 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_14159cca0* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal_14159cca0 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_14159cca0* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_14159cca0* aabb, const __m128* maxDistSq, SimdReal_14159cca0* outDist);

int FUN_14159cca0(Query_14159cca0& q, const Node_14159cca0* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_14159cca0 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_14159cca0 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_14159cca0 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_14159cca0 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_14159cca0

// @f4 0x14159cf10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14159cf10 {
// src: PC_PDB_2019 0x14159cf10
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>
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

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryUnscaled
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };
}

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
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
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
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
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int AabbCastWrapperUnscaled::processChildren<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree::NodeContext>(const hknpCompressedMeshShapeTree::NodeContext* children) const
{
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
    const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
    const int result = hit0 | (hit1 ? 2 : 0);
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace f4m_14159cf10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
