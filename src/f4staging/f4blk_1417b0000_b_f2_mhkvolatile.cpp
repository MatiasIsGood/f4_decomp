// src/f4staging/f4blk_1417b0000_b_f2_mhkvolatile.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417bb6c0
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417bb6c0 {
#define g_vectorfConstants DAT_143828450
#define HKVOLATILE_SPECIAL_MEMBERS
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02f18; // monitor stream TLS slot

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        char *cursor = end;
        char *cap = limit;
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            const unsigned ticks = static_cast<unsigned>(__rdtsc());
            command->ticks = ticks;
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0),
        m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
class hknpShape : public hkReferencedObject {
public:
  virtual int getType() const;
  virtual int calcSize() const;
  virtual void calcAabb(const hkTransformf &, hkAabb &) const;
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUlong m_userData;
  void *m_properties;
  hknpShape(hkUint8 dispatchType, float radius) {
    m_properties = 0;
    m_flags = 1;
    m_numShapeKeyBits = 0;
    m_dispatchType = dispatchType;
    m_convexRadius = radius;
    m_userData = 0;
  }
};
template <class T> struct hkRelArray {
  hkUint16 m_size, m_offset;
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
  hknpConvexShape(int numVertices, float radius) : hknpShape(1, radius) {
    m_vertices.m_offset = 16;
    m_vertices.m_size = static_cast<hkUint16>(numVertices);
  }
  hkVector4f *getVertices() { return m_vertices.begin(); }
};
class hknpSphereShape : public hknpConvexShape {
public:
  hknpSphereShape(const hkVector4f &center, float radius)
      : hknpConvexShape(4, radius) {
    m_flags = 0x111;
    hkVector4f *v = getVertices();
    v[0] = center;
    v[1] = center;
    v[2] = center;
    v[3] = center;
    v[0].setInt24W(0);
    v[1].setInt24W(0);
    v[2].setInt24W(0);
    v[3].setInt24W(0);
  }
  static __forceinline hknpSphereShape *createInPlace(const hkVector4f &center, float radius,
                                        void *buffer) {
    hknpSphereShape *sphere = new (buffer) hknpSphereShape(center, radius);
    sphere->setMemorySizeAndFlags(0);
    return sphere;
  }
};
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape *shape, const hkPadSpu<float> &maxDistance)
        : m_shape(shape), m_maxDistance(maxDistance), m_body(0)
    {
    }
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    const void *m_body;
};
struct hknpShapeKeyPath
{
    unsigned m_key;
    unsigned m_size;
};
extern const hkVector4f DAT_142c5b760;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0.0f), m_shapeIsScaled(0), m_shapeScaleMode(0)
    {
        m_shapeKeyPath.m_key = 0xffffffff;
        m_shapeKeyPath.m_size = 0;
        m_shapeScale = DAT_142c5b760;
        m_shapeScaleOffset.setZero();
    }
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o, const hkTransformf *toWorld)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(toWorld), m_shapeKeyMask(0),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale), m_shapeScaleOffset(o.m_shapeScaleOffset)
    {
    }
    hkPadSpu<const void *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpPointQuery : hknpCollisionQuery {
    hkVector4f m_point;
    hkPadSpu<float> m_maxDistance;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
};
extern void FUN_1415789e0(const hknpCollisionQueryDispatcherBase *self, hknpCollisionQueryContext *queryContext,
                          const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo,
                          const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
                          const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                          bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
class hknpShapeUtil {
public:
    static void queryPointUsingSphereShape(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpShape *,
        const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x1417bb6c0
void hknpShapeUtil::queryPointUsingSphereShape(hknpCollisionQueryContext *queryContext,
    const hknpPointQuery &query, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector) {
    hkAabb aabb;
    targetShape->calcAabb(*targetShapeInfo.m_shapeToWorld, aabb);
    const float radius = hkMath::max2(0.0f, query.m_maxDistance);
    hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(radius);
    hkVector4f closest;
    closest.setMin(query.m_point, aabb.m_max);
    closest.setMax(closest, aabb.m_min);
    hkSimdFloat32 squaredDistance = closest.distanceToSquared(query.m_point);
    hkVector4fComparison inside;
    inside.setAnd(aabb.m_min.lessEqual(query.m_point), query.m_point.lessEqual(aabb.m_max));
    squaredDistance.zeroIfTrue(inside.horizontalAnd<3>());
    if (squaredDistance.isGreater(maxDist * maxDist)) return;

    __declspec(align(16)) char sphereShapeBuffer[256];
    hknpSphereShape *sphere = hknpSphereShape::createInPlace(query.m_point, 0.0f, sphereShapeBuffer);
    hknpClosestPointsQuery gcpQuery(sphere, query.m_maxDistance);
    gcpQuery.m_filter = query.m_filter;
    gcpQuery.m_filterData.m_materialId = query.m_filterData.m_materialId;
    gcpQuery.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    gcpQuery.m_filterData.m_userData = query.m_filterData.m_userData;
    hknpShapeQueryInfo queryShapeInfo;
    queryShapeInfo.m_rootShape = sphere;

    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    monitor->timer("TtGetClosestPoints");
    hknpShapeQueryInfo queryInfo(queryShapeInfo, &hkTransformf::getIdentity());
    queryInfo.m_shapeConvexRadius = gcpQuery.m_shape->m_convexRadius;
    hknpShapeQueryInfo targetInfo(targetShapeInfo, targetShapeInfo.m_shapeToWorld);
    targetInfo.m_shapeConvexRadius = targetShape->m_convexRadius;
    hkTransformf queryToTarget;
    {
        int i = 3;
        do
        {
            hkVector4f c0 = targetInfo.m_shapeToWorld->getRotation().getColumn<0>();
            hkVector4f c1 = targetInfo.m_shapeToWorld->getRotation().getColumn<1>();
            hkVector4f c2 = targetInfo.m_shapeToWorld->getRotation().getColumn<2>();
            { const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad); const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4); const hkQuadFloat32 tc0 = _mm_movelh_ps(tmp, c2.m_quad); const hkQuadFloat32 tc1 = _mm_shuffle_ps(_mm_movehl_ps(tc0, tmp), c2.m_quad, 0xd4); c1.m_quad = tc1; c0.m_quad = tc0; c2.m_quad = ctmp; }
            const hkVector4f &b = queryInfo.m_shapeToWorld->getColumn(i);
            const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0);
            const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55);
            const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa);
            const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
            const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
            const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
            queryToTarget.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
        } while (--i >= 0);
        hkVector4f h;
        h.setSub(queryInfo.m_shapeToWorld->getTranslation(), targetInfo.m_shapeToWorld->getTranslation());
        queryToTarget.getTranslation()._setRotatedInverseDir(targetInfo.m_shapeToWorld->getRotation(), h);
    }
    hkSimdFloat32 threshold = hkSimdFloat32::fromFloat(gcpQuery.m_maxDistance);
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, threshold);
    FUN_1415789e0(queryContext->m_dispatcher, queryContext, gcpQuery, queryInfo, targetShape,
        targetShapeFilterData, targetInfo, queryToTarget, false, collector);
    monitor->timer("Et");
}
}   // namespace f4m_1417bb6c0
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("g_vectorfConstants")
