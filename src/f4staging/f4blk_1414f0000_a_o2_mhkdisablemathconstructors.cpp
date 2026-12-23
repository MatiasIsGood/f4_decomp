// src/f4staging/f4blk_1414f0000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414facd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414facd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdVertex : public hkVector4f {};
class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
  hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult {
  struct BodyInfo {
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
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() : m_fraction(3.40282e38f), m_queryType(0), m_hitResult(0) {
    m_position.setZero();
    m_normal.setZero();
  }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id;
};
struct hknpShapeKeyPath {
  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

// Each product becomes one lane of the packed dot products. Only XYZ contributes.
static __forceinline void sumComponents(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                        hkVector4f &out) {
  hkMatrix3f rows;
  rows.setCols(a, b, c);
  rows._setTranspose(rows);
  rows.getColumn<0>().m_quad = _mm_add_ps(rows.getColumn<0>().m_quad, rows.getColumn<1>().m_quad);
  rows.getColumn<2>().add(rows.getColumn<0>());
  out = rows.getColumn<2>();
}

static __forceinline void closestResidual(hkVector4f pa, hkVector4f pb, hkVector4f pc, const hkVector4f &ab,
                                          const hkVector4f &bc, const hkVector4f &ca,
                                          const hkVector4f &fractions, hkVector4f &closest) {
  pa.m_quad = _mm_sub_ps(pa.m_quad, _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(fractions.m_quad, fractions.m_quad,
                                                                         _MM_SHUFFLE(0, 0, 0, 0))));
  pb.m_quad = _mm_sub_ps(pb.m_quad, _mm_mul_ps(bc.m_quad, _mm_shuffle_ps(fractions.m_quad, fractions.m_quad,
                                                                         _MM_SHUFFLE(1, 1, 1, 1))));
  pc.m_quad = _mm_sub_ps(pc.m_quad, _mm_mul_ps(ca.m_quad, _mm_shuffle_ps(fractions.m_quad, fractions.m_quad,
                                                                         _MM_SHUFFLE(2, 2, 2, 2))));
  hkVector4f delta;
  const hkSimdFloat32 distB = pb.lengthSquared<3>();
  const hkSimdFloat32 distA = pa.lengthSquared<3>();
  const hkVector4fComparison maskAB = distA.less(distB);
  delta.setSelect(maskAB, pa, pb);
  const hkVector4fComparison maskC = delta.lengthSquared<3>().less(pc.lengthSquared<3>());
  closest.setSelect(maskC, delta, pc);
}

static __forceinline void closestOnTriangle(hkVector4f p, const hkVector4f &a, const hkVector4f &b,
                                            const hkVector4f &c, hkVector4f &closest) {
  hkVector4f lower, upper;
  lower.setXYZ_W(hkVector4f::getZero(), hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
  upper.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkVector4f::getConstant<HK_QUADREAL_MAX>());
  hkVector4f ab, bc, ca, pa, pb, pc;
  ab.m_quad = _mm_sub_ps(b.m_quad, a.m_quad);
  bc.m_quad = _mm_sub_ps(c.m_quad, b.m_quad);
  ca.m_quad = _mm_sub_ps(a.m_quad, c.m_quad);
  pa.m_quad = _mm_sub_ps(p.m_quad, a.m_quad);
  pb.m_quad = _mm_sub_ps(p.m_quad, b.m_quad);
  pc.m_quad = _mm_sub_ps(p.m_quad, c.m_quad);

  // The three signed areas test whether the projection lies inside the triangle.
  hkVector4f face, sideA, sideB, sideC, areas;
  face.setCross(ab, bc);
  sideA.setCross(ab, pa);
  sideB.setCross(bc, pb);
  sideC.setCross(ca, pc);
  {
    hkVector4f prodA, prodB, prodC;
    prodA.setMul(sideA, face);
    prodB.setMul(sideB, face);
    prodC.setMul(sideC, face);
    sumComponents(prodA, prodB, prodC, areas);
  }
  if (areas.greater(lower).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    hkSimdFloat32 denom;
    denom = face.lengthSquared<3>();
    const hkSimdFloat32 &numerator = face.dot<3>(pa);
    hkSimdFloat32 projection;
    projection.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(numerator, denom);
    closest.m_quad = _mm_sub_ps(p.m_quad, _mm_mul_ps(face.m_quad, projection.m_real));
  } else {
    // Project onto all three edges and clamp each fraction to its segment.
    hkVector4f projections, lengths, fractions;
    {
      hkVector4f prodA, prodB, prodC;
      prodA.setMul(ab, ab);
      prodB.setMul(bc, bc);
      prodC.setMul(ca, ca);
      sumComponents(prodA, prodB, prodC, lengths);
    }
    {
      hkVector4f prodA, prodB, prodC;
      prodA.setMul(pa, ab);
      prodB.setMul(pb, bc);
      prodC.setMul(pc, ca);
      sumComponents(prodA, prodB, prodC, projections);
    }
    hkVector4f divisor;
    divisor.m_quad = _mm_load_ps(lengths.m_quad.m128_f32);
    fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(projections, divisor);
    fractions.setClamped(fractions, lower, upper);
    closestResidual(pa, pb, pc, ab, bc, ca, fractions, closest);
    closest.m_quad = _mm_sub_ps(p.m_quad, closest.m_quad);
  }
}

static inline void scaleVertex(hkVector4f &result, const hkVector4f &vertex, const hknpShapeQueryInfo &shape) {
  hkVector4f scaled;
  scaled.setAddMul(shape.m_shapeScaleOffset, shape.m_shapeScale, vertex);
  result.setXYZ_W(scaled, vertex);
}

class hknpConvexShapeUtil {
public:
  static bool getClosestPointsToTriangleWithScale(const hkcdVertex &, const hknpQueryFilterData &,
                                                  const hknpShapeQueryInfo &, const hkcdVertex *,
                                                  const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                                  const hkTransformf &,
                                                  hknpCollisionQueryCollector *__restrict);
};
// src: PC_PDB_2019 0x1414facd0
bool hknpConvexShapeUtil::getClosestPointsToTriangleWithScale(
    const hkcdVertex &queryShapeVertex, const hknpQueryFilterData &queryShapeFilterData,
    const hknpShapeQueryInfo &queryShapeInfo, const hkcdVertex *targetShapeVertices,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, hknpCollisionQueryCollector *__restrict collector) {
  hkVector4f vertex = queryShapeVertex;
  if (queryShapeInfo.m_shapeIsScaled) {
    vertex.mul(queryShapeInfo.m_shapeScale);
    vertex.add(queryShapeInfo.m_shapeScaleOffset);
    vertex.setXYZ_W(vertex, queryShapeVertex);
  }

  hkcdVertex scaled[3];
  if (targetShapeInfo.m_shapeIsScaled) {
    for (int i = 0; i < 3; ++i)
      scaleVertex(scaled[i], targetShapeVertices[i], targetShapeInfo);
    targetShapeVertices = scaled;
  }

  hkVector4f center, closest, delta;
  center._setTransformedPos(queryToTarget, vertex);
  closestOnTriangle(center, targetShapeVertices[0], targetShapeVertices[1], targetShapeVertices[2], closest);
  delta.m_quad = _mm_sub_ps(center.m_quad, closest.m_quad);
  hkSimdFloat32 square = delta.lengthSquared<3>();
  if (square.isLess(collector->m_earlyOutThreshold * collector->m_earlyOutThreshold)) {
    hknpCollisionResult hit;
    hit.m_queryType = 4;
    delta.mul(square.sqrtInverse());
    square.sqrt().store<1>(&hit.m_fraction);
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, closest);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), delta);

    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body.val() ? queryShapeInfo.m_body->m_id : hknpBodyId();
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;

    hit.m_hitBodyInfo.m_bodyId = targetShapeInfo.m_body.val() ? targetShapeInfo.m_body->m_id : hknpBodyId();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
  }
  return false;
}
}   // namespace f4m_1414facd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
