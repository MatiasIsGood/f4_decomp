// src/f4staging/f4blk_141910000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141915740
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141915740 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

struct hknpManifoldUtilVertices {
  hkVector4f m_normalWs, m_uAxisWs, m_vAxisWs, m_pos0Ws;
  hkSimdFloat32 m_minDistance;
  hkVector4f m_distancesB[5];
  hkVector4fComparison m_isValid[12];
  float m_distancesABB[48];
  hk4xVector2f m_verticesB[5];
  float m_verticesABB_u[48], m_verticesABB_v[48];
  hkDebugOnlyMember<int> m_debugNumContactPoints;

  hkSimdFloat32 distanceBetweenSqrd(int vertex, int newBest) const {
    const hkSimdFloat32 du =
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_u[vertex])) -
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_u[newBest]));
    const hkSimdFloat32 dv =
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_v[vertex])) -
        hkSimdFloat32::convert(_mm_set1_ps(m_verticesABB_v[newBest]));
    return du * du + dv * dv;
  }
};

struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const struct hknpShape *m_shape;
  hkAabb16 m_aabb;
  unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
};

struct hknpCdBodyBase {
  const hknpBody *m_body;
  const struct hknpBodyQuality *m_quality;
  const struct hknpMotion *m_motion;
  const hknpShape *m_rootShape;
  const struct hknpMaterial *m_material;
  unsigned m_shapeKey;
};

struct hknpCdBody : hknpCdBodyBase {
  const hknpShape *m_leafShape;
  const hkTransformf *m_transform;
};

struct hknpCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16;
  struct {
    unsigned char m_scratchByte, m_propertyOffsetDiv16;
  } m_scratch;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
};

struct hknpGskCollisionCache : hknpCollisionCache {
  struct {
    unsigned char m_vertexIds[4], m_dimAb;
  } m_gskCache;
  unsigned char m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets, m_separatingNormal;

  int propertyAreaOffset() const { return m_scratch.m_propertyOffsetDiv16 * 16; }
  int propertySizeForRounding() const { return (m_propertyOffsets & 15) * 4 + 15; }
};

struct hknpManifoldCollisionCache : hknpGskCollisionCache {
  unsigned m_manifoldSolverInfo, m_collisionFlags;
  const void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  unsigned char m_fractionOfClippedImpulseToApply, m_numContactPoints;
  unsigned m_scratch2;
  hkVector4f m_integratedFrictionRhs;

  float *getImpulsesApplied() {
    return getImpulsesApplied(propertySizeForRounding());
  }
  float *getImpulsesApplied(int sizeForRounding) {
    int full = m_propertyKeysUsed & 1;
    int partial = sizeForRounding & ~15;
    int offset = propertyAreaOffset() + (1 - full) * partial + full * 64;
    return reinterpret_cast<float *>(hkAddByteOffset(this, offset));
  }
  float *getDistanceOffsets(int sizeForRounding, hkLong stride) {
    return hkAddByteOffset(getImpulsesApplied(sizeForRounding), int(stride * sizeof(float)));
  }
  float *getPreviousFrameRhs(int sizeForRounding, hkLong stride) {
    return hkAddByteOffset(getImpulsesApplied(sizeForRounding), int(stride * 2 * sizeof(float)));
  }
  hkLong paddedCount() const { return hkLong(m_numContactPoints + 3) & ~hkLong(3); }
  int solverPropertiesSize() const { return int(paddedCount() * 12); }
};

struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache {
  hkPackedUnitVector<3> m_normal;
  unsigned short m_faceIndices;
  unsigned char m_bestQuad[4], m_angularTim, m_angularTimPadding, m_startPointIndex;
  unsigned short m_contactCacheLinearTim;
};
extern const unsigned char DAT_143828410[16][4];

// src: PC_PDB_2019 0x141915740
int hknpCollision2dUtil_matchContactPointSolverProperties(
    const hknpManifoldUtilVertices &manifoldVerticesInMemory, const hknpCdBody &cdBodyA,
    const hknpCdBody &cdBodyB, hknpConvexConvexManifoldCollisionCache *__restrict manifoldCache,
    int newBestQuad[], int numContactPoints) {
  hkVector4f propertyBuffer[12];
  const int oldSizeForRounding = manifoldCache->propertySizeForRounding();
  hkString::memCpy16NonEmpty(propertyBuffer, manifoldCache->getImpulsesApplied(),
                             manifoldCache->solverPropertiesSize() >> 4);

  const int oldCount = manifoldCache->m_numContactPoints;
  const hkLong oldStride = hkLong(oldCount + 3) & ~hkLong(3);
  const float *impulses = reinterpret_cast<const float *>(propertyBuffer);
  const float *oldDistanceOffset = hkAddByteOffset(impulses, int(oldStride * sizeof(float)));
  const float *oldPrevFrameRhs = hkAddByteOffset(impulses, int(oldStride * 2 * sizeof(float)));

  manifoldCache->m_numContactPoints = static_cast<unsigned char>(numContactPoints);
  hkString::memClear16(manifoldCache->getImpulsesApplied(oldSizeForRounding),
                       manifoldCache->solverPropertiesSize() >> 4);

  const int full = manifoldCache->m_propertyKeysUsed & 1;
  const int sizeForRounding = manifoldCache->propertySizeForRounding();
  const int offsetDiv16 = manifoldCache->m_scratch.m_propertyOffsetDiv16;
  const int partial = sizeForRounding & ~15;
  // The low key bit denotes a full 64-byte property area.
  const int header = (1 - full) * partial + (offsetDiv16 << 4) + (full << 6);
  const int newCount = manifoldCache->m_numContactPoints;
  const hkLong newStride = hkLong(newCount + 3) & ~hkLong(3);
  const unsigned total = header + int(newStride * 12);
  manifoldCache->m_sizeDiv16 = hkUint8(total >> 4);

  float *newImpulses = manifoldCache->getImpulsesApplied(sizeForRounding);
  float *newDistanceOffset = manifoldCache->getDistanceOffsets(sizeForRounding, newStride);
  float *newPrevFrameRhs = manifoldCache->getPreviousFrameRhs(sizeForRounding, newStride);

  const hkLong filter = propertyBuffer[0].greaterZero().getMask() & (hkLong(15) >> (4 - oldCount));
  const unsigned char *remap = DAT_143828410[filter];

  int d = 0;
  for (int i = 0; i < oldCount; ++i) {
    const int s = remap[i];
    const int vertex = manifoldCache->m_bestQuad[s];
    bool found = false;
    for (int search = 0; search < numContactPoints; ++search) {
      if (vertex != newBestQuad[search])
        continue;
      newImpulses[d] = impulses[s];
      newDistanceOffset[d] = oldDistanceOffset[s];
      newPrevFrameRhs[d] = oldPrevFrameRhs[s];
      manifoldCache->m_bestQuad[d++] = static_cast<unsigned char>(vertex);
      newBestQuad[search] = newBestQuad[--numContactPoints];
      for (; search < numContactPoints; ++search) {
        if (vertex == newBestQuad[search])
          newBestQuad[search--] = newBestQuad[--numContactPoints];
      }
      found = true;
      break;
    }

    // For an unmatched vertex, keep the first contact within the radius tolerance.
    if (!found) {
      for (int j = 0; j < numContactPoints; ++j) {
        const int newBest = newBestQuad[j];
        hkSimdFloat32 objRadiusA, objRadiusB, objRadius;
        objRadiusA.load<1>(&cdBodyA.m_body->m_radiusOfComCenteredBoundingSphere);
        objRadiusB.load<1>(&cdBodyB.m_body->m_radiusOfComCenteredBoundingSphere);
        objRadius.setMin(objRadiusA, objRadiusB);
        objRadius.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
        const hkSimdFloat32 dist = manifoldVerticesInMemory.distanceBetweenSqrd(vertex, newBest);
        if (dist.isLess(objRadius * objRadius)) {
          manifoldCache->m_bestQuad[d] = static_cast<unsigned char>(newBest);
          newImpulses[d] = impulses[s];
          newDistanceOffset[d] = oldDistanceOffset[s];
          newPrevFrameRhs[d] = oldPrevFrameRhs[s];
          newBestQuad[j] = newBestQuad[--numContactPoints];
          ++d;
          break;
        }
      }
    }
  }

  for (int i = 0; i < numContactPoints; ++i)
    manifoldCache->m_bestQuad[d++] = static_cast<unsigned char>(newBestQuad[i]);
  return d;
}
}   // namespace f4m_141915740
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
