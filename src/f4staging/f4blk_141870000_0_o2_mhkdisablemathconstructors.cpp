// src/f4staging/f4blk_141870000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141870000
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141870000 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties *m_properties;
  char m_padding[8];
};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) +
                                       m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  hkRelArray<hkcdVertex> m_vertices;
  const hkcdVertex *getVertices() const { return m_vertices.begin(); }
  hkReal getConvexRadius() const { return m_convexRadius; }
  int getNumberOfVertices() const { return m_vertices.m_size; }
};
extern const float DAT_142c4cfe0;
namespace hkcdGsk {
enum GetClosestPointStatus : int;
struct Cache {
  hkUint8 m_vertexIds[4], m_dimAb;
};
struct GetClosestPointInput {
  hkTransformf m_aTb;
  hkPadSpu<unsigned> m_handlePenetration;
  hkSimdFloat32 m_coreCollisionTolerance;
  hkPadSpu<float> m_terminationGrowthRate;
  GetClosestPointInput() {
    m_handlePenetration = 1;
    m_terminationGrowthRate = DAT_142c4cfe0;
    m_coreCollisionTolerance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  }
};
struct GetClosestPointOutput {
  hkSimdFloat32 m_distance;
  hkVector4f m_normalInA, m_pointAinA;
};
GetClosestPointStatus getClosestPoint(const hkcdVertex *, int,
                                      const hkcdVertex *, int,
                                      const GetClosestPointInput &,
                                      Cache *__restrict,
                                      GetClosestPointOutput &);
} // namespace hkcdGsk
class hknpConvexShapeUtil {
public:
  static bool getClosestPoints(const hknpConvexShape *queryCvx,
                               const hknpConvexShape *targetCvx,
                               const hkTransformf &queryToTarget,
                               hkSimdFloat32 *distance,
                               hkVector4f *__restrict normal,
                               hkVector4f *__restrict pointOnTarget);
};

static __forceinline void closestPointOnTriangle(const hkVector4f &point,
                                                 const hkVector4f &a,
                                                 const hkVector4f &b,
                                                 const hkVector4f &c,
                                                 hkVector4f &closest) {
  hkVector4f lower, upper;
  lower.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(),
                 hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
  upper.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(),
                 hkVector4f::getConstant<HK_QUADREAL_MAX>());
  hkVector4f ab, bc, ca, ap, bp, cp;
  ab.setSub(b, a);
  bc.setSub(c, b);
  ca.setSub(a, c);
  ap.setSub(point, a);
  bp.setSub(point, b);
  cp.setSub(point, c);
  hkVector4f face, sideAB, sideBC, sideCA, areas;
  face.setCross(ab, bc);
  sideAB.setCross(ab, ap);
  sideBC.setCross(bc, bp);
  sideCA.setCross(ca, cp);
  hkVector4fUtil::dot3_3vs3(sideAB, face, sideBC, face, sideCA, face, areas);
  if (areas.greater(lower).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    hkSimdFloat32 fraction;
    fraction.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(face.dot<3>(ap),
                                                    face.lengthSquared<3>());
    closest.setSubMul(point, face, fraction);
  } else {
    hkVector4f lengths, projections, fractions;
    hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengths);
    hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
    fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(projections, lengths);
    fractions.setClamped(fractions, lower, upper);
    ap.subMul(ab, fractions.getComponent<0>());
    bp.subMul(bc, fractions.getComponent<1>());
    cp.subMul(ca, fractions.getComponent<2>());
    hkVector4f best;
    best.setSelect(ap.lengthSquared<3>().less(bp.lengthSquared<3>()), ap, bp);
    best.setSelect(best.lengthSquared<3>().less(cp.lengthSquared<3>()), best,
                   cp);
    closest.setSub(point, best);
  }
}

// src: PC_PDB_2019 0x141870000
bool hknpConvexShapeUtil::getClosestPoints(
    const hknpConvexShape *queryCvx, const hknpConvexShape *targetCvx,
    const hkTransformf &queryToTarget, hkSimdFloat32 *distance,
    hkVector4f *__restrict normal, hkVector4f *__restrict pointOnTarget) {
  const hkcdVertex *targetVerts = targetCvx->getVertices();
  const hkcdVertex *queryVerts = queryCvx->getVertices();
  const hkReal targetRadiusReal = targetCvx->getConvexRadius();
  const hkReal queryRadiusReal = queryCvx->getConvexRadius();
  const hkSimdFloat32 targetRadius = hkSimdFloat32::fromFloat(targetRadiusReal);
  const hkSimdFloat32 queryRadius = hkSimdFloat32::fromFloat(queryRadiusReal);
  hkSimdFloat32 sumRadii;
  sumRadii.setAdd(queryRadius, targetRadius);
  const int queryCount = queryCvx->getNumberOfVertices();
  const int targetCount = targetCvx->getNumberOfVertices();
  if (queryCount == 1 && targetCount == 3) {
    hkVector4f center, closest, delta;
    center._setTransformedPos(queryToTarget, queryVerts[0]);
    closestPointOnTriangle(center, targetVerts[0], targetVerts[1],
                           targetVerts[2], closest);
    delta.setSub(center, closest);
    const hkSimdFloat32 separation = delta.normalizeWithLength<3>() - sumRadii;
    if (separation.isLess(*distance)) {
      *distance = separation;
      pointOnTarget->setAddMul(closest, delta, targetRadius);
      *normal = delta;
      return true;
    }
    return false;
  }
  hkcdGsk::GetClosestPointInput input;
  input.m_aTb = queryToTarget;
  hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
  hkcdGsk::GetClosestPointOutput output;
  hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
      targetVerts, targetCount, queryVerts, queryCount, input, &cache, output);
  const hkSimdFloat32 separation = output.m_distance - sumRadii;
  hkVector4f position;
  position.setSubMul(output.m_pointAinA, output.m_normalInA, targetRadius);
  if (status <= 4 && separation.isLess(*distance)) {
    *pointOnTarget = position;
    *distance = separation;
    normal->setNeg<4>(output.m_normalInA);
    return true;
  }
  return false;
}
}   // namespace f4m_141870000
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141870610
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141870610 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties *m_properties;
  char m_padding[8];
};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  const T *begin() const {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) +
                                       m_offset);
  }
};
class hknpConvexShape : public hknpShape {
public:
  hkRelArray<hkcdVertex> m_vertices;
  const hkcdVertex *getVertices() const { return m_vertices.begin(); }
  hkReal getConvexRadius() const { return m_convexRadius; }
  int getNumberOfVertices() const { return m_vertices.m_size; }
};
extern const float DAT_142c4cfe0;
namespace hkcdGsk {
enum GetClosestPointStatus : int;
struct Cache {
  union {
    hkUint8 m_vertexIds[4];
    hkUint32 m_packedIds;
  };
  hkUint8 m_dimAb;
  void init() {
    m_packedIds = 0;
    m_dimAb = (1 << 6) | 1;
  }
};
struct GetClosestPointInput {
  hkTransformf m_aTb;
  hkPadSpu<unsigned> m_handlePenetration;
  hkSimdFloat32 m_coreCollisionTolerance;
  hkPadSpu<float> m_terminationGrowthRate;
  GetClosestPointInput() {
    m_aTb.setIdentity();
    m_handlePenetration = 1;
    m_terminationGrowthRate = DAT_142c4cfe0;
    m_coreCollisionTolerance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  }
};
struct GetClosestPointOutput {
  hkSimdFloat32 m_distance;
  hkVector4f m_normalInA, m_pointAinA;
};
GetClosestPointStatus getClosestPoint(const hkcdVertex *, int,
                                      const hkcdVertex *, int,
                                      const GetClosestPointInput &,
                                      Cache *__restrict,
                                      GetClosestPointOutput &);
} // namespace hkcdGsk
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id;
};
struct hknpShapeQueryInfo {
  const hknpBody *m_body;
  const hknpShape *m_rootShape;
  const hknpShape *m_parentShape;
  struct {
    unsigned m_key, m_size;
  } m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
};
struct hknpCollisionResult {
  struct BodyInfo {
    void set(const hknpShapeQueryInfo &shape,
             const hknpQueryFilterData &filter) {
      m_bodyId = shape.m_body ? shape.m_body->m_id : hknpBodyId();
      m_shapeKey = shape.m_shapeKeyPath.m_key;
      m_shapeMaterialId = filter.m_materialId;
      m_shapeCollisionFilterInfo = filter.m_collisionFilterInfo;
      m_shapeUserData = filter.m_userData;
    }
    BodyInfo() {
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hknpCollisionResult() {
    m_position.setZero();
    m_normal.setZero();
    m_hitResult = 0;
  }
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
static __forceinline hkVector4f cross(const hkVector4f &a,
                                      const hkVector4f &b) {
  hkVector4f result;
  result.setCross(a, b);
  return result;
}
static __forceinline hkVector4f difference(const hkVector4f &a,
                                           const hkVector4f &b) {
  hkVector4f result;
  result.setSub(a, b);
  return result;
}
class hknpConvexShapeUtil {
public:
  static bool
  getClosestPoints(const hknpConvexShape *, const hknpQueryFilterData &,
                   const hknpShapeQueryInfo &, const hknpConvexShape *,
                   const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                   const hkTransformf &, hknpCollisionQueryCollector *);
};

template <int Axis>
static __forceinline hkVector4f residual(const hkVector4f &p,
                                         const hkVector4f &edge,
                                         const hkVector4f &fractions) {
  hkVector4f delta;
  delta.setSubMul(p, edge, fractions.getComponent<Axis>());
  return delta;
}
static __forceinline hkVector4f shorter(const hkVector4f &a,
                                        const hkVector4f &b) {
  hkVector4f result;
  result.setSelect(a.lengthSquared<3>().less(b.lengthSquared<3>()), a, b);
  return result;
}
static __forceinline void closestPointOnTriangle(const hkVector4f &point,
                                                 const hkVector4f &a,
                                                 const hkVector4f &b,
                                                 const hkVector4f &c,
                                                 hkVector4f &closest) {
  hkVector4f lower, upper;
  lower.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(),
                 hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
  upper.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(),
                 hkVector4f::getConstant<HK_QUADREAL_MAX>());
  hkVector4f ab, bc, ca, ap, bp, cp;
  ab = difference(b, a);
  bc = difference(c, b);
  ca = difference(a, c);
  ap = difference(point, a);
  bp = difference(point, b);
  cp = difference(point, c);
  hkVector4f face, sideAB, sideBC, sideCA, areas;
  face.setCross(ab, bc);
  sideAB = cross(ab, ap);
  sideBC = cross(bc, bp);
  sideCA = cross(ca, cp);
  hkVector4fUtil::dot3_3vs3(sideAB, face, sideBC, face, sideCA, face, areas);
  if (areas.greater(lower).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    hkSimdFloat32 fraction;
    fraction.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(face.dot<3>(ap),
                                                    face.lengthSquared<3>());
    closest.setSubMul(point, face, fraction);
  } else {
    hkVector4f lengths, projections, fractions;
    hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengths);
    hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
    fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(projections, lengths);
    fractions.setClamped(fractions, lower, upper);
    const hkVector4f distanceAB = residual<0>(ap, ab, fractions);
    const hkVector4f distanceBC = residual<1>(bp, bc, fractions);
    cp = residual<2>(cp, ca, fractions);
    hkVector4f best;
    best = shorter(distanceAB, distanceBC);
    best = shorter(best, cp);
    closest.setSub(point, best);
  }
}

// src: PC_PDB_2019 0x141870610
bool hknpConvexShapeUtil::getClosestPoints(
    const hknpConvexShape *queryCvx,
    const hknpQueryFilterData &queryShapeFilterData,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpConvexShape *targetCvx,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, hknpCollisionQueryCollector *collector) {
  const hkSimdFloat32 threshold = collector->m_earlyOutThreshold;
  hkSimdFloat32 distance;
  hkVector4f normal, position;
  const hkcdVertex *targetVerts = targetCvx->getVertices();
  const hkcdVertex *queryVerts = queryCvx->getVertices();
  const hkReal targetRadiusReal = targetCvx->getConvexRadius();
  const hkReal queryRadiusReal = queryCvx->getConvexRadius();
  const hkSimdFloat32 targetRadius = hkSimdFloat32::fromFloat(targetRadiusReal);
  const hkSimdFloat32 queryRadius = hkSimdFloat32::fromFloat(queryRadiusReal);
  hkSimdFloat32 sumRadii;
  sumRadii.setAdd(queryRadius, targetRadius);
  const int queryCount = queryCvx->getNumberOfVertices();
  const int targetCount = targetCvx->getNumberOfVertices();
  if (queryCount == 1 && targetCount == 3) {
    hkVector4f center, closest, delta;
    center._setTransformedPos(queryToTarget, queryVerts[0]);
    closestPointOnTriangle(center, targetVerts[0], targetVerts[1],
                           targetVerts[2], closest);
    delta.setSub(center, closest);
    distance = delta.normalizeWithLength<3>() - sumRadii;
    if (distance.isGreaterEqual(threshold))
      return false;
    position.setAddMul(closest, delta, targetRadius);
    normal = delta;
  } else {
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = queryToTarget;
    hkcdGsk::Cache cache;
    cache.init();
    hkcdGsk::GetClosestPointOutput output;
    hkcdGsk::GetClosestPointStatus status =
        hkcdGsk::getClosestPoint(targetVerts, targetCount, queryVerts,
                                 queryCount, input, &cache, output);
    distance = output.m_distance - sumRadii;
    if (status > 4 || distance.isGreaterEqual(threshold))
      return false;
    position.setSubMul(output.m_pointAinA, output.m_normalInA, targetRadius);
    normal.setNeg<4>(output.m_normalInA);
  }
  {
    hknpCollisionResult result;
    result.m_fraction = distance.getReal();
    result.m_queryType = 4;
    result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld,
                                         position);
    result.m_normal._setRotatedDir(
        targetShapeInfo.m_shapeToWorld->getRotation(), normal);
    result.m_queryBodyInfo.set(queryShapeInfo, queryShapeFilterData);
    result.m_hitBodyInfo.set(targetShapeInfo, targetShapeFilterData);
    collector->addHit(result);
  }
  return true;
}
}   // namespace f4m_141870610
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
