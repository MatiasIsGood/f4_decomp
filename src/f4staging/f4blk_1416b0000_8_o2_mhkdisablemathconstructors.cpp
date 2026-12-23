// src/f4staging/f4blk_1416b0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x1416b88f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416b88f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpModifierManager;
class hknpCsContactJacWriter;
struct hknpStreamContactJacobian;
struct hknpCollisionFlags {
  unsigned m_storage;
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
};
class hknpMaterial {
public:
  void *m_name;
  unsigned m_isExclusive;
  hknpCollisionFlags m_flags;
  unsigned char m_triggerType, m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction, m_staticFriction, m_restitution;
  enum CombinePolicy { GeometricMean, Minimum, Maximum };
  hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy,
      m_restitutionCombinePolicy;
  hkHalf m_weldingTolerance;
  float m_maxContactImpulse, m_fractionOfClippedImpulseToApply;
  static __forceinline hkSimdFloat32
  getCombinedDynamicFriction(const hknpMaterial &matA,
                             const hknpMaterial &matB) {
    hknpMaterial::CombinePolicy policy = hkMath::max2(
        matA.m_frictionCombinePolicy, matB.m_frictionCombinePolicy);
    hkSimdFloat32 friction, fa, fb;
    {
      __m128 bits = _mm_castsi128_ps(_mm_cvtsi32_si128(
          static_cast<unsigned>(matA.m_dynamicFriction.getStorage()) << 16));
      fa = hkSimdFloat32::convert(_mm_shuffle_ps(bits, bits, 0));
    }
    {
      __m128 bits = _mm_castsi128_ps(_mm_cvtsi32_si128(
          static_cast<unsigned>(matB.m_dynamicFriction.getStorage()) << 16));
      fb = hkSimdFloat32::convert(_mm_shuffle_ps(bits, bits, 0));
    }
    if (!policy)
      friction = (fa * fb).sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    else if (policy == 1)
      friction.setMin(fa, fb);
    else
      friction.setMax(fa, fb);
    return friction;
  }
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const void *m_quality;
  const hknpMotion *m_motion;
  const void *m_rootShape;
  const hknpMaterial *m_material;
};
class hknpSimulationThreadContext {
public:
  void *m_world, *m_qualities;
  unsigned m_numQualities;
  void *m_materials;
  unsigned m_numMaterials;
  void *m_motionProperties;
  hknpModifierManager *m_modifierManager;
};
struct hknpManifoldCollisionCache {
  unsigned m_bodyA, m_bodyB;
  unsigned char m_type, m_sizeDiv16, m_scratch, m_propertyBufferOffset;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
  unsigned char m_gskCache[5], m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets, m_separatingNormal;
  hkHalf m_frictionRhsMultiplier;
  unsigned char m_manifoldIndex, m_flags;
  hknpCollisionFlags m_collisionFlags;
  void *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
  hkHalf m_friction, m_staticFrictionExtra, m_restitution, m_maxImpulse;
  unsigned char m_fractionOfClippedImpulseToApply, m_numContactPoints;
  unsigned m_scratch2;
  hkVector4f m_integratedFrictionRhs;
  float *appliedImpulses() {
    int used = m_propertyKeysUsed & 1;
    int size = (m_propertyBufferOffset + used * 4) * 16 +
               (1 - used) * (((m_propertyOffsets & 15) * 4 + 15) & ~15);
    return reinterpret_cast<float *>(hkAddByteOffset(this, size));
  }
  int pointStride() const { return (m_numContactPoints + 3) & ~3; }
};
struct hknpManifold {
  hkVector4f m_contactData[8], m_gskPosition;
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface,
      m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset;
};
namespace hknpStreamContactSolverTypes {
struct BuildConfig {
  hkVector4f m_comA, m_comB;
  hkRotationf m_orientA, m_orientB;
  hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
  hkHalf m_maxImpulse;
  unsigned char m_clipImpulseFraction;
  hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
  hknpCollisionFlags m_bodyFlags;
  unsigned short m_qualityFlags;
  const hknpModifierManager *m_modManager;
  const hknpSimulationThreadContext *m_tc;
};
struct BuildState {
  hkVector4f m_mergeFrict[4];
};
struct ConstraintState {
  hkVector4f m_invInertiaA, m_invInertiaB;
  hkVector4f *m_integratedFrictionRhs;
  float *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
  __forceinline void initMass(const hknpMotion &motionA,
                              const hknpMotion &motionB) {
    m_invInertiaA.load<4>(motionA.m_inverseInertia);
    m_invInertiaB.load<4>(motionB.m_inverseInertia);
  }
};
} // namespace hknpStreamContactSolverTypes
struct hknpCsContactJacInjector {
  hknpCsContactJacWriter *m_writer;
  hknpStreamContactSolverTypes::BuildConfig m_buildConfig;
  hknpStreamContactSolverTypes::BuildState m_buildState;
};
extern const float DAT_14382c7c8, DAT_14382c7c4, DAT_142c75d78;
class hknpStreamContactSolver {
public:
  static void buildJacobian(const hknpSolverInfo &, const hknpManifold *,
                            const hknpStreamContactSolverTypes::BuildConfig &,
                            hknpStreamContactSolverTypes::BuildState &,
                            hknpStreamContactSolverTypes::ConstraintState &,
                            const hknpCdBodyBase &, const hknpCdBodyBase &,
                            hknpCsContactJacWriter *);
  static hknpStreamContactJacobian *buildJacobianCacheless(
      const hknpManifold &, const hknpSolverInfo &, const hknpModifierManager *,
      float, float, float, hknpCollisionFlags, unsigned short,
      const hknpBody *__restrict, const hknpMotion *, const hknpMaterial *,
      const hknpBody *__restrict, const hknpMotion *, const hknpMaterial *,
      hknpCsContactJacWriter *);
  virtual void injectJacobian(hknpCsContactJacInjector *, unsigned,
                              const hknpSimulationThreadContext *,
                              const hknpSolverInfo &,
                              const hknpManifoldCollisionCache *,
                              const hknpManifold *, const hknpCdBodyBase &,
                              const hknpCdBodyBase &);
};
// src: PC_PDB_2019 0x1416b88f0
void hknpStreamContactSolver::injectJacobian(
    hknpCsContactJacInjector *injector, unsigned hintUsingSameBodiesFlag,
    const hknpSimulationThreadContext *tc, const hknpSolverInfo &solverInfo,
    const hknpManifoldCollisionCache *manifoldCache,
    const hknpManifold *manifold, const hknpCdBodyBase &cdBodyA,
    const hknpCdBodyBase &cdBodyB) {
  hknpCsContactJacInjector &jacInjector = *injector;
  if (manifold->m_collisionCache) {
    hknpStreamContactSolverTypes::BuildConfig &cfg = jacInjector.m_buildConfig;
    const hknpModifierManager *manager = tc->m_modifierManager;
    unsigned short quality = manifoldCache->m_qualityFlagsOrTriggerFlags;
    hknpCollisionFlags flags = manifoldCache->m_collisionFlags;
    float exponentialRecovery = DAT_14382c7c8;
    float linearRecovery = DAT_14382c7c4;
    switch (int(manifold->m_manifoldType)) {
    case 0:
      cfg.m_maxImpulse = manifoldCache->m_maxImpulse;
      cfg.m_clipImpulseFraction =
          manifoldCache->m_fractionOfClippedImpulseToApply;
      cfg.m_friction = manifoldCache->m_friction;
      cfg.m_staticFrictionExtra = manifoldCache->m_staticFrictionExtra;
      cfg.m_frictionRhsMultiplier = manifoldCache->m_frictionRhsMultiplier;
      cfg.m_bodyFlags = flags;
      cfg.m_qualityFlags = quality;
      break;
    case 1:
      cfg.m_maxImpulse.setZero();
      cfg.m_clipImpulseFraction = 255;
      cfg.m_friction.setZero();
      cfg.m_staticFrictionExtra.setZero();
      cfg.m_frictionRhsMultiplier.setZero();
      cfg.m_bodyFlags = flags;
      cfg.m_qualityFlags = quality;
      break;
    case 2:
      cfg.m_maxImpulse.setZero();
      cfg.m_clipImpulseFraction = 255;
      cfg.m_friction = manifoldCache->m_friction;
      cfg.m_staticFrictionExtra = manifoldCache->m_staticFrictionExtra;
      cfg.m_frictionRhsMultiplier = manifoldCache->m_frictionRhsMultiplier;
      cfg.m_bodyFlags = flags;
      cfg.m_qualityFlags = quality;
      break;
    case 3:
      cfg.m_maxImpulse.setZero();
      cfg.m_clipImpulseFraction = 255;
      cfg.m_friction.setZero();
      cfg.m_staticFrictionExtra.setZero();
      cfg.m_frictionRhsMultiplier.setZero();
      cfg.m_bodyFlags.m_storage = 0;
      cfg.m_qualityFlags = 0;
      break;
    }
    cfg.m_comA.add(manifold->m_comAOffset);
    cfg.m_comB.add(manifold->m_comBOffset);
    cfg.m_tc = tc;
    cfg.m_modManager = manager;
    cfg.m_linearRecoveryVel =
        hkSimdFloat32::convert(_mm_set1_ps(linearRecovery));
    cfg.m_exponentialRecoveryVel =
        hkSimdFloat32::convert(_mm_set1_ps(exponentialRecovery));
    hknpStreamContactSolverTypes::ConstraintState cs;
    hknpManifoldCollisionCache *cache = manifold->m_collisionCache;
    cs.initMass(*cdBodyA.m_motion, *cdBodyB.m_motion);
    cs.m_integratedFrictionRhs = &cache->m_integratedFrictionRhs;
    cs.m_distanceOffsets =
        hkAddByteOffset(cache->appliedImpulses(), cache->pointStride() * 4);
    cs.m_prevFrameRhss =
        hkAddByteOffset(cache->appliedImpulses(), cache->pointStride() * 8);
    cs.m_appliedImpulses = cache->appliedImpulses();
    buildJacobian(solverInfo, manifold, cfg, jacInjector.m_buildState, cs,
                  cdBodyA, cdBodyB, jacInjector.m_writer);
  } else {
    const hknpMaterial *b = cdBodyB.m_material, *a = cdBodyA.m_material;
    float friction = hknpMaterial::getCombinedDynamicFriction(*a, *b).getReal();
    float maxImpulse =
        hkMath::min2(a->m_maxContactImpulse, b->m_maxContactImpulse);
    float fraction = hkMath::min2(a->m_fractionOfClippedImpulseToApply,
                                  a->m_fractionOfClippedImpulseToApply);
    unsigned char quantized =
        static_cast<unsigned char>(fraction * DAT_142c75d78);
    hknpCollisionFlags flags = {0};
    buildJacobianCacheless(*manifold, solverInfo, tc->m_modifierManager,
                           friction, maxImpulse, float(quantized), flags, 0,
                           cdBodyA.m_body, cdBodyA.m_motion, a, cdBodyB.m_body,
                           cdBodyB.m_motion, b, jacInjector.m_writer);
  }
}
}   // namespace f4m_1416b88f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
