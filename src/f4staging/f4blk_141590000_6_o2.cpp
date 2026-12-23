// src/f4staging/f4blk_141590000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <cstdint>

// @f4 0x141596020
namespace f4m_141596020 {
// src: PC_PDB_2019 0x141596020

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

struct QueryCollector_141596020 {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext_141596020 {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery_141596020 {
    uint8_t unk00[0x128];
    QueryCollector_141596020* m_collector;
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

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector_141596020* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(DAT_143828470, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call_141596020(const SectionNodeContext_141596020* ctx) const;
};
uint32_t GetClosestPointsQuery_141596020::call_141596020(const SectionNodeContext_141596020* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace f4m_141596020

// @f4 0x1415962f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415962f0 {
// src: PC_PDB_2019 0x1415962f0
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
int hkcdDynamicQueries64::IfProcessChildren<AabbCastWrapperUnscaled, hknpCompressedMeshShapeTree>::Member::call<hknpCompressedMeshShapeTree::NodeContext>(
    AabbCastWrapperUnscaled& q, const hknpCompressedMeshShapeTree::NodeContext* c)
{
    return q.processChildren<hknpCompressedMeshShapeTree>(c);
}
}   // namespace f4m_1415962f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415964f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415964f0 {
// src: PC_PDB_2019 0x1415964f0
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
int hkcdDynamicQueries64::IfProcessChildren<RayCastWrapperCms, hknpCompressedMeshShapeTree>::Member::call<hknpCompressedMeshShapeTree::NodeContext>(
    RayCastWrapperCms& q, const hknpCompressedMeshShapeTree::NodeContext* c)
{
    return q.processChildren<hknpCompressedMeshShapeTree>(c);
}
}   // namespace f4m_1415964f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141596610
namespace f4m_141596610 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_141596610 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_141596610 {
    hkAabb_141596610 aabb0;
    uint8_t unk20[0x20];
    hkAabb_141596610 aabb1;
};

struct TransformHolder_141596610 {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector_141596610 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_141596610 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder_141596610* tHolder;
    Collector_141596610* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x141596610
int32_t IfProcessChildren_141596610(Query_141596610* q, const TwoNodes_141596610* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_141596610 aabb0;
    hkAabb_141596610 aabb1;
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
}   // namespace f4m_141596610

// @f4 0x141596730
namespace f4m_141596730 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141596730)

extern "C" __m128 DAT_143828470;

struct Aabb16_141596730 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_141596730 {
    __m128 f0;
    __m128 f10;
};

struct Node_141596730 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_141596730 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_141596730* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal_141596730 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_141596730* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_141596730* aabb, const __m128* maxDistSq, SimdReal_141596730* outDist);

int FUN_141596730(Query_141596730& q, const Node_141596730* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_141596730 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_141596730 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_141596730 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_141596730 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_141596730

// @f4 0x141596810
namespace f4m_141596810 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_141596810 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_141596810 {
    hkAabb_141596810 aabb0;
    uint8_t unk20[0x20];
    hkAabb_141596810 aabb1;
};

struct Collector_141596810 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_141596810 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector_141596810* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x141596810
int32_t IfProcessChildren_141596810(Query_141596810* q, const TwoNodes_141596810* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_141596810 aabb0;
    hkAabb_141596810 aabb1;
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
}   // namespace f4m_141596810

// @f4 0x141596930
namespace f4m_141596930 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x141596930)

extern "C" __m128 DAT_143828470;

struct Aabb16_141596930 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_141596930 {
    __m128 f0;
    __m128 f10;
};

struct Node_141596930 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_141596930 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_141596930* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal_141596930 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_141596930* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_141596930* aabb, const __m128* maxDistSq, SimdReal_141596930* outDist);

int FUN_141596930(Query_141596930& q, const Node_141596930* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_141596930 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_141596930 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_141596930 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_141596930 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_141596930
