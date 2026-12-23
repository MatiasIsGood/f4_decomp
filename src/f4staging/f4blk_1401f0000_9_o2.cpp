// src/f4staging/f4blk_1401f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1401f9000
namespace f4m_1401f9000 {
uint64_t FUN_1401f8cd0(uint32_t, uint64_t);
uint64_t FUN_1404b09c0(uint64_t);

extern uint16_t DAT_1458df5dc;

bool FUN_1401f9000()
{
    uint32_t outputValue1;
    bool result;
    const uint16_t value41 = DAT_1458df5dc;
    outputValue1 = 0;
    const uint64_t callResult241 = FUN_1401f8cd0(static_cast<uint32_t>(value41), reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(callResult241 == 0)) {
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(callResult241 + 0x28);
        if (!(value341 == 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value341 + 0x60);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value431 + 0x1a);
            if (!(value471 != 0x5e)) {
                const uint64_t callResult531 = FUN_1404b09c0(value431);
                result = static_cast<uint32_t>(callResult531) != 0;
            } else {
                result = static_cast<bool>(0);
            }
        } else {
            result = static_cast<bool>(0);
        }
    } else {
        result = static_cast<bool>(0);
    }
    return result;
}
}   // namespace f4m_1401f9000

// @f4 0x1401f9060
namespace f4m_1401f9060 {
void* FUN_14022a200();
void FUN_1402469c0(void* manager, void** object);

void FUN_1401f9060()
{
    void* object;
    void* manager = FUN_14022a200();
    FUN_1402469c0(manager, &object);
}
}   // namespace f4m_1401f9060

// @f4 0x1401f9300
namespace f4m_1401f9300 {
extern "C" void* FUN_1402f7880(void* self);
extern "C" void FUN_1402f78f0(void* self, void* arg);

extern "C" void FUN_1401f9300(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xE0);
    if (p != nullptr) {
        void* r = FUN_1402f7880(p);
        if (r != nullptr) {
            FUN_1402f78f0(r, arg);
        }
    }
}
}   // namespace f4m_1401f9300

// @f4 0x1401f9350
namespace f4m_1401f9350 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1401f9350(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1401f9350

// @f4 0x1401f9380
namespace f4m_1401f9380 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1401f9380(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1401f9380

// @f4 0x1401f93a0
namespace f4m_1401f93a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1401f93a0()
{
}
}   // namespace f4m_1401f93a0

// @f4 0x1401f93b0
namespace f4m_1401f93b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1401f93b0()
{
}
}   // namespace f4m_1401f93b0

// @f4 0x1401f93c0
namespace f4m_1401f93c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1401f93c0()
{
}
}   // namespace f4m_1401f93c0

// @f4 0x1401f93d0
namespace f4m_1401f93d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1401f93d0()
{
}
}   // namespace f4m_1401f93d0

// @f4 0x1401f93e0
namespace f4m_1401f93e0 {
extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_1401f93e0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1401f93e0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_1401f93e0
}   // namespace f4m_1401f93e0

// @f4 0x1401f9d40
namespace f4m_1401f9d40 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_1415807a0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9d40(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_1415807a0(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9d40

// @f4 0x1401f9d60
namespace f4m_1401f9d60 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_141602d80(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9d60(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141602d80(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9d60

// @f4 0x1401f9d80
namespace f4m_1401f9d80 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_1414e7050(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9d80(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_1414e7050(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9d80

// @f4 0x1401f9da0
namespace f4m_1401f9da0 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_141543450(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9da0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141543450(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9da0

// @f4 0x1401f9dc0
namespace f4m_1401f9dc0 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_141523020(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9dc0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141523020(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9dc0

// @f4 0x1401f9de0
namespace f4m_1401f9de0 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_141580170(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9de0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141580170(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9de0

// @f4 0x1401f9e00
namespace f4m_1401f9e00 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_141580ca0(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9e00(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_141580ca0(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9e00

// @f4 0x1401f9e20
namespace f4m_1401f9e20 {
// Same code as 0x1414c2f30 (matched). Original name unknown.

void FUN_1414e7230(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH);

void FUN_1401f9e20(void* apA, void* apB, void* apC, void* apD, void* apE, void* apF, void* apG, bool abH)
{
	FUN_1414e7230(apA, apB, apC, apD, apE, apF, apG, abH);
}
}   // namespace f4m_1401f9e20

// @f4 0x1401f9e40
namespace f4m_1401f9e40 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int DAT_142dbe8c0[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1401f9e40
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & DAT_142dbe8c0[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_1401f9e40
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_1401f9e40
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1401f9e40* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1401f9e40
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1401f9e40
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_1401f9e40
{
    Context_1401f9e40(const Context_1401f9e40& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1401f9e40 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1401f9e40
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1401f9e40
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1401f9e40* shape,
                         unsigned int key, ChildShape_1401f9e40* child, void** queryData);
};

struct Walker_1401f9e40
{
    void* dispatcher;                       // 0x00
    ChildListener_1401f9e40* listener;      // 0x08
    ChildShape_1401f9e40* childShape;       // 0x10
};

struct ChildData_1401f9e40
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1401f9e40
{
    ChildData_1401f9e40 lower;
    ChildData_1401f9e40 upper;
};

void FUN_14151e720(ChildShape_1401f9e40* child, ChildData_1401f9e40* data, ChildData_1401f9e40* out0,
                   ChildData_1401f9e40* out1);
void FUN_1415789e0(void* dispatcher, Walker_1401f9e40* walker, Query_1401f9e40* query, Context_1401f9e40* context,
                   const Filter_1401f9e40* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void FUN_1401f9e40(Walker_1401f9e40* walker, const Query_1401f9e40* query, const Context_1401f9e40* context,
                   const Filter_1401f9e40* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1401f9e40* shape = (Shape_1401f9e40*)query->shape;
    ChildCollection_1401f9e40* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1401f9e40 data;
        children->GetChild(i, &data);
        ChildShape_1401f9e40* child = walker->childShape;
        ChildBounds_1401f9e40 bounds;
        FUN_14151e720(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1401f9e40 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1401f9e40 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        FUN_1415789e0(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_1401f9e40
