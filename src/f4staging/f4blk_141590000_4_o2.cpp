// src/f4staging/f4blk_141590000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1415940d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415940d0 {
// src: PC_PDB_2019 0x1415940d0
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
        __forceinline int processChildren(const NODE_CONTEXT* children) const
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
int hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperUnscaled, hkcdStaticMeshTreeBase::Section>::Member::call<hkcdStaticMeshTreeBase::Section::NodeContext>(
    AabbCastWrapperUnscaled& q, const hkcdStaticMeshTreeBase::Section::NodeContext* c)
{
    return q.processChildren<hkcdStaticMeshTreeBase::Section>(c);
}
}   // namespace f4m_1415940d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415942d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415942d0 {
// src: PC_PDB_2019 0x1415942d0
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
            hkSimdReal exit0; exit0.setMin(tMax0.horizontalMin<3>(), earlyOut);
            hkSimdReal exit1; exit1.setMin(tMax1.horizontalMin<3>(), earlyOut);
            const bool hit0 = entry0.isLessEqual(exit0);
            const bool hit1 = entry1.isLessEqual(exit1);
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
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > RayCastWrapperCms;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperCms, hkcdStaticMeshTreeBase::Section>::Member::call<hkcdStaticMeshTreeBase::Section::NodeContext>(
    RayCastWrapperCms& q, const hkcdStaticMeshTreeBase::Section::NodeContext* c)
{
    return q.processChildren<hkcdStaticMeshTreeBase::Section>(c);
}
}   // namespace f4m_1415942d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415943f0
namespace f4m_1415943f0 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_1415943f0 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_1415943f0 {
    hkAabb_1415943f0 aabb0;
    uint8_t unk20[0x20];
    hkAabb_1415943f0 aabb1;
};

struct TransformHolder_1415943f0 {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector_1415943f0 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_1415943f0 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder_1415943f0* tHolder;
    Collector_1415943f0* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x1415943f0
int32_t IfProcessChildren_1415943f0(Query_1415943f0* q, const TwoNodes_1415943f0* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_1415943f0 aabb0;
    hkAabb_1415943f0 aabb1;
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
}   // namespace f4m_1415943f0

// @f4 0x141594510
namespace f4m_141594510 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141594510)

extern "C" __m128 DAT_143828470;

struct Aabb16_141594510 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_141594510 {
    __m128 f0;
    __m128 f10;
};

struct Node_141594510 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_141594510 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_141594510* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal_141594510 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_141594510* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_141594510* aabb, const __m128* maxDistSq, SimdReal_141594510* outDist);

int FUN_141594510(Query_141594510& q, const Node_141594510* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_141594510 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_141594510 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_141594510 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_141594510 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_141594510

// @f4 0x1415945f0
namespace f4m_1415945f0 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_1415945f0 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_1415945f0 {
    hkAabb_1415945f0 aabb0;
    uint8_t unk20[0x20];
    hkAabb_1415945f0 aabb1;
};

struct Collector_1415945f0 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_1415945f0 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector_1415945f0* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x1415945f0
int32_t IfProcessChildren_1415945f0(Query_1415945f0* q, const TwoNodes_1415945f0* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_1415945f0 aabb0;
    hkAabb_1415945f0 aabb1;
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
}   // namespace f4m_1415945f0

// @f4 0x141594710
namespace f4m_141594710 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141594710)

extern "C" __m128 DAT_143828470;

struct Aabb16_141594710 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_141594710 {
    __m128 f0;
    __m128 f10;
};

struct Node_141594710 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_141594710 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_141594710* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal_141594710 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_141594710* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_141594710* aabb, const __m128* maxDistSq, SimdReal_141594710* outDist);

int FUN_141594710(Query_141594710& q, const Node_141594710* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_141594710 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_141594710 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_141594710 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_141594710 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_141594710

// @f4 0x141594c90
namespace f4m_141594c90 {
struct NodeCtx_141594c90 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_141594c90 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141594c90& ctx);
};

// src: PC_PDB_2019 0x141594c90
int Query_141594c90::Call(const NodeCtx_141594c90& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141594c90

// @f4 0x141594d80
namespace f4m_141594d80 {
struct NodeCtx_141594d80 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_141594d80 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx_141594d80& ctx);
};

// src: PC_PDB_2019 0x141594d80
int Query_141594d80::Call(const NodeCtx_141594d80& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141594d80
