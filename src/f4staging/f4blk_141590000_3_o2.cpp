// src/f4staging/f4blk_141590000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141593020
namespace f4m_141593020 {
// src: PC_PDB_2019 0x141593020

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

struct QueryCollector_141593020 {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext_141593020 {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery_141593020 {
    uint8_t unk00[0x128];
    QueryCollector_141593020* m_collector;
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

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector_141593020* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(DAT_143828470, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call_141593020(const SectionNodeContext_141593020* ctx) const;
};
uint32_t GetClosestPointsQuery_141593020::call_141593020(const SectionNodeContext_141593020* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace f4m_141593020

// @f4 0x141593190
namespace f4m_141593190 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_141593190 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_141593190 {
    hkAabb_141593190 aabb0;
    uint8_t unk20[0x20];
    hkAabb_141593190 aabb1;
};

struct TransformHolder_141593190 {
    uint8_t unk00[0x20];
    const void* transform;
};

struct Collector_141593190 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_141593190 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x20];
    TransformHolder_141593190* tHolder;
    Collector_141593190* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
};

// src: PC_PDB_2019 0x141593190
int32_t IfProcessChildren_141593190(Query_141593190* q, const TwoNodes_141593190* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_141593190 aabb0;
    hkAabb_141593190 aabb1;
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
}   // namespace f4m_141593190

// @f4 0x1415932b0
namespace f4m_1415932b0 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x1415932b0)

extern "C" __m128 DAT_143828470;

struct Aabb16_1415932b0 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_1415932b0 {
    __m128 f0;
    __m128 f10;
};

struct Node_1415932b0 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_1415932b0 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_1415932b0* f_e0;
    uint64_t f_e8[23];
    uint32_t f_1a0;
    int f_1a4;
    uint64_t f_1a8;
    uint8_t f_1b0[16];
};

union SimdReal_1415932b0 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_1415932b0* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_1415932b0* aabb, const __m128* maxDistSq, SimdReal_1415932b0* outDist);

int FUN_1415932b0(Query_1415932b0& q, const Node_1415932b0* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_1415932b0 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_1415932b0 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_1415932b0 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_1415932b0 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_1415932b0

// @f4 0x141593390
namespace f4m_141593390 {
extern "C" {
extern __m128 DAT_143828470;
void FUN_1417c3bd0(const void* transform, const void* aabbIn, void* aabbOut);
uint32_t FUN_1414e7600(const void* hfShape, const void* t0, const void* t1, const void* aabb, const __m128* maxDistSq, __m128* outDistSq);
}

struct hkAabb_141593390 {
    __m128 min;
    __m128 max;
};

struct TwoNodes_141593390 {
    hkAabb_141593390 aabb0;
    uint8_t unk20[0x20];
    hkAabb_141593390 aabb1;
};

struct Collector_141593390 {
    __m128 unk00;
    __m128 earlyOutDist;
};

struct Query_141593390 {
    uint8_t unk0[0xb0];
    const void* hfShape;
    uint8_t unkb8[0x28];
    Collector_141593390* collector;
    uint8_t unke8[0xbc];
    int32_t order;
    uint8_t unk1a8[0x8];
    uint8_t t0[0x40];
    uint8_t t1[0x40];
    uint8_t tDirect[0x40];
};

// src: PC_PDB_2019 0x141593390
int32_t IfProcessChildren_141593390(Query_141593390* q, const TwoNodes_141593390* nodes) {
    __m128 maxD = _mm_max_ps(DAT_143828470, q->collector->earlyOutDist);
    __m128 maxDSq = _mm_mul_ps(maxD, maxD);
    hkAabb_141593390 aabb0;
    hkAabb_141593390 aabb1;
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
}   // namespace f4m_141593390

// @f4 0x1415934b0
namespace f4m_1415934b0 {
// src: PC_PDB_2019 0x1415932b0 (twin 0x1415934b0)

extern "C" __m128 DAT_143828470;

struct Aabb16_1415934b0 {
    __m128 m_min;
    __m128 m_max;
};

struct Sub_1415934b0 {
    __m128 f0;
    __m128 f10;
};

struct Node_1415934b0 {
    uint64_t f0[8];
    uint64_t f40[8];
};

struct Query_1415934b0 {
    uint64_t f0[22];
    void* f_b0;
    uint64_t f_b8[5];
    Sub_1415934b0* f_e0;
    uint64_t f_e8[15];
    uint8_t f_1b0[16];
    uint64_t f_170[6];
    uint32_t f_1a0;
    int f_1a4;
};

union SimdReal_1415934b0 {
    __m128 m;
    float f[4];
};

extern "C" void FUN_1417c3bd0(void* ctx, const void* node, Aabb16_1415934b0* out);
extern "C" int FUN_1414e7410(void* obj, const Aabb16_1415934b0* aabb, const __m128* maxDistSq, SimdReal_1415934b0* outDist);

int FUN_1415934b0(Query_1415934b0& q, const Node_1415934b0* c) {
    __m128 d = _mm_max_ps(DAT_143828470, q.f_e0->f10);
    __m128 d2 = _mm_mul_ps(d, d);
    Aabb16_1415934b0 aabb0;
    FUN_1417c3bd0(q.f_1b0, c, &aabb0);
    Aabb16_1415934b0 aabb1;
    FUN_1417c3bd0(q.f_1b0, &c->f40, &aabb1);
    SimdReal_1415934b0 dist0;
    bool ok0 = FUN_1414e7410(q.f_b0, &aabb0, &d2, &dist0) != 0;
    SimdReal_1415934b0 dist1;
    bool ok1 = FUN_1414e7410(q.f_b0, &aabb1, &d2, &dist1) != 0;
    int res = (ok1 ? 2 : 0) | (ok0 ? 1 : 0);
    if (res == 3) {
        q.f_1a4 = (_mm_ucomilt_ss(dist1.m, dist0.m)) ? 1 : 0;
    }
    return res;
}
}   // namespace f4m_1415934b0

// @f4 0x141593a40
namespace f4m_141593a40 {
struct NodeCtx_141593a40 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_141593a40 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_141593a40& ctx);
};

// src: PC_PDB_2019 0x141593a40
int Query_141593a40::Call(NodeCtx_141593a40& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141593a40

// @f4 0x141593b20
namespace f4m_141593b20 {
struct NodeCtx_141593b20 {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query_141593b20 {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    hkBool32 Check(const hkAabb& box) {
        return queryAabb.overlapsUpdateSmallestNonExtraHitAabb(box, smallestNonHitAabb);
    }

    int Call(NodeCtx_141593b20& ctx);
};

// src: PC_PDB_2019 0x141593b20
int Query_141593b20::Call(NodeCtx_141593b20& ctx) {
    hkBool32 h0 = Check(ctx.child0);
    hkBool32 h1 = Check(ctx.child1);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace f4m_141593b20

// @f4 0x141593e00
namespace f4m_141593e00 {
// src: PC_PDB_2019 0x141593e00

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

struct QueryCollector_141593e00 {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext_141593e00 {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery_141593e00 {
    uint8_t unk00[0x128];
    QueryCollector_141593e00* m_collector;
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

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector_141593e00* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(DAT_143828470, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call_141593e00(const SectionNodeContext_141593e00* ctx) const;
};
uint32_t GetClosestPointsQuery_141593e00::call_141593e00(const SectionNodeContext_141593e00* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace f4m_141593e00
