// src/f4staging/f4blk_141870000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141870d40
#pragma push_macro("g_vectorfConstants")
namespace f4m_141870d40 {
#define g_vectorfConstants DAT_143828450

class hknpShape;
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
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id;
};
class hkcdVertex : public hkVector4f {};
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hknpShape : public hkReferencedObject {
public:
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  hkUint16 m_flags;
  hkUint8 m_numShapeKeyBits, m_dispatchType;
  hkReal m_convexRadius;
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
    m_terminationGrowthRate = 1.4f;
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
  static bool getClosestPointsUsingConvexHull(
      const hknpShape *, const hknpQueryFilterData &,
      const hknpShapeQueryInfo &, const hknpShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x141870d40
bool hknpConvexShapeUtil::getClosestPointsUsingConvexHull(
    const hknpShape *queryShape,
    const hknpQueryFilterData &queryShapeFilterData,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, hknpCollisionQueryCollector *collector) {
  int numQueryVertices = queryShape->getNumberOfSupportVertices();
  hkcdVertex *queryBuffer = hkAllocateStack<hkcdVertex>(numQueryVertices);
  const hkcdVertex *queryVertices =
      queryShape->getSupportVertices(queryBuffer, numQueryVertices);
  int numTargetVertices = targetShape->getNumberOfSupportVertices();
  hkcdVertex *targetBuffer = hkAllocateStack<hkcdVertex>(numTargetVertices);
  const hkcdVertex *targetVertices =
      targetShape->getSupportVertices(targetBuffer, numTargetVertices);
  hkcdGsk::GetClosestPointInput input;
  input.m_aTb = queryToTarget;
  hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
  hkcdGsk::GetClosestPointOutput output;
  hkcdGsk::GetClosestPointStatus status =
      hkcdGsk::getClosestPoint(targetVertices, numTargetVertices, queryVertices,
                               numQueryVertices, input, &cache, output);
  hkSimdFloat32 distance =
      output.m_distance - hkSimdFloat32::fromFloat(queryShape->m_convexRadius +
                                                   targetShape->m_convexRadius);
  hkDeallocateStack(targetBuffer, numTargetVertices);
  hkDeallocateStack(queryBuffer, numQueryVertices);
  if (status > 4 || distance.isGreaterEqual(collector->m_earlyOutThreshold))
    return false;
  hkVector4f position, normal;
  position.setSubMul(output.m_pointAinA, output.m_normalInA,
                     hkSimdFloat32::fromFloat(targetShape->m_convexRadius));
  normal.setNeg<4>(output.m_normalInA);
  hknpCollisionResult result;
  result.m_position.setZero();
  result.m_normal.setZero();
  result.m_fraction = distance.getReal();
  result.m_queryType = 4;
  result.m_hitResult = 0;
  result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld,
                                       position);
  result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(),
                                 normal);
  result.m_queryBodyInfo.m_bodyId =
      queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId();
  result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
  result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
  result.m_queryBodyInfo.m_shapeCollisionFilterInfo =
      queryShapeFilterData.m_collisionFilterInfo;
  result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
  result.m_hitBodyInfo.m_bodyId =
      targetShapeInfo.m_body ? targetShapeInfo.m_body->m_id : hknpBodyId();
  result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
  result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
  result.m_hitBodyInfo.m_shapeCollisionFilterInfo =
      targetShapeFilterData.m_collisionFilterInfo;
  result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
  collector->addHit(result);
  return true;
}
}   // namespace f4m_141870d40
#pragma pop_macro("g_vectorfConstants")
