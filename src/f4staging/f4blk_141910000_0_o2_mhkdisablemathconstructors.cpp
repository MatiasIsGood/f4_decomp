// src/f4staging/f4blk_141910000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141910db0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141910db0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hknpCollisionFlags : hkFlags<void, int> {};

struct hknpBody {
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
};

struct hknpBodyQuality {
  int m_priority;
  unsigned m_supportedFlags, m_requestedFlags;
};

struct hknpMotion {
  char m_motionState[56];
  unsigned short m_motionPropertiesId;
};

class hknpMaterial {
public:
  char m_nameAndOwnership[12];
  hknpCollisionFlags m_flags;
};

struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};

struct hknpMotionProperties {
  unsigned m_isExclusive;
  hknpCollisionFlags m_flags;
  char m_parameters[56];
};

class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpCollisionCacheDestructReason {
  enum Enum : int;
};

class hknpManifoldCollisionCache;
struct hknpManifold {
  char m_contactGeometry[144];
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};

class hknpManifoldCollisionCache {
public:
  unsigned m_bodies[2];
  unsigned char m_type, m_sizeDiv16, m_scratch, m_properties;
  unsigned short m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskCache[5];
  unsigned char m_propertyKeysUsed;
  unsigned short m_shapeBmaterialId;
  unsigned m_propertyOffsets;
  unsigned m_separatingNormal;
  unsigned m_manifoldSolverInfo;
  hknpCollisionFlags m_collisionFlags;
  void demoteToCvxCvxCache() {
    m_propertyKeysUsed = 0;
    m_propertyOffsets = 0;
    m_properties = 0;
    m_sizeDiv16 = 2;
  }
  void setFrictionAndRestitution(const hknpMaterial &, const hknpMaterial &);
  void fireManifoldDestroyed(const hknpSimulationThreadContext &, const hknpModifierSharedData &,
                             const hknpCdBodyBase &, const hknpCdBodyBase &,
                             hknpCollisionCacheDestructReason::Enum);
};

class hknpModifier {
public:
  struct ManifoldCreatedCallbackInput {
    hknpManifoldCollisionCache *m_collisionCache;
    hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    hknpManifold *m_manifold;
  };
  virtual ~hknpModifier();
  virtual void getEnabledFunctions();
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBodyBase &,
                                       const hknpCdBodyBase &, ManifoldCreatedCallbackInput &);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBodyBase &,
                                       const hknpCdBodyBase &, hknpManifold &);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &,
                                         const hknpModifierSharedData &, const hknpCdBodyBase &,
                                         const hknpCdBodyBase &, hknpManifoldCollisionCache *, int);
};

struct hknpWeldingModifier {
  virtual ~hknpWeldingModifier();
  struct WeldingInfo {
    unsigned m_qualityFlags;
  };
  virtual void postMeshCollideCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, WeldingInfo &,
                                       const hknpCdBodyBase &, const hknpCdBodyBase &,
                                       hknpManifold *, int);
};

struct hknpModifierManager {
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    unsigned m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  ModifierEntries m_modifiersPerFunction[10];
  hknpWeldingModifier *m_neighborWeldingModifier, *m_motionWeldingModifier,
      *m_triangleWeldingModifier;
  char m_detectors[136];
  hknpCollisionFlags m_globalBodyFlags;
};

class hknpSimulationThreadContext {
public:
  char m_libraries[40];
  hkPadSpu<const hknpMotionProperties *> m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
};
// The cache and output stores leave both input materials live for the friction update.
// The main-memory slot is unused here. Both cache fields receive the same pointer.
// src: PC_PDB_2019 0x141910db0
int setupManifoldAndCvxManifoldCache(
    const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData,
    const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, int delayProcessCallback,
    int numContactPoints, hknpManifoldCollisionCache *__restrict manifoldCache,
    hknpManifoldCollisionCache *cacheOnPpu, unsigned cacheQualityFlags,
    hknpManifold *__restrict manifoldOut, int numManifoldsGenerated) {
  if (numContactPoints) {
    manifoldOut->m_shapeKeyA = cdBodyA.m_shapeKey;
    const hknpMaterial *materialB = cdBodyB.m_material;
    manifoldOut->m_shapeKeyB = cdBodyB.m_shapeKey;
    manifoldOut->m_collisionCache = manifoldCache;
    manifoldOut->m_materialB = materialB;
    manifoldOut->m_collisionCacheInMainMemory = manifoldCache;
    manifoldOut->m_manifoldType = 0;
    manifoldOut->m_useIncreasedIterations = (cacheQualityFlags >> 6) & 1;
    manifoldOut->m_comAOffset.setZero();
    manifoldOut->m_comBOffset.setZero();
    manifoldOut->m_invInertiaAndMassFactorA.setConstant<HK_QUADREAL_1>();
    manifoldOut->m_invInertiaAndMassFactorB.setConstant<HK_QUADREAL_1>();
    ++numManifoldsGenerated;
    manifoldOut->m_isNewManifold = 0;

    hknpCollisionFlags combinedBodyAndMaterialFlags;
    combinedBodyAndMaterialFlags.setAll(
        tl.m_motionProperties[cdBodyA.m_motion->m_motionPropertiesId].m_flags.get());
    combinedBodyAndMaterialFlags.orWith(
        tl.m_motionProperties[cdBodyB.m_motion->m_motionPropertiesId].m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyA.m_material->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyB.m_material->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(tl.m_modifierManager->m_globalBodyFlags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyA.m_body->m_flags.get());
    combinedBodyAndMaterialFlags.orWith(cdBodyB.m_body->m_flags.get());

    if (manifoldCache->m_propertyOffsets == 0xaaa00) {
      manifoldCache->m_propertyOffsets = 0;
      manifoldOut->m_isNewSurface = manifoldOut->m_isNewManifold = 1;
      manifoldCache->m_collisionFlags = combinedBodyAndMaterialFlags;
      manifoldCache->setFrictionAndRestitution(*cdBodyA.m_material, *materialB);
      hknpModifier::ManifoldCreatedCallbackInput callbackInput;
      callbackInput.m_manifold = manifoldOut;
      callbackInput.m_collisionCache = manifoldCache;
      callbackInput.m_collisionCacheInMainMemory = manifoldCache;
      if (tl.m_modifierManager->m_modifiersPerFunction[0].m_allEnablingFlags &
          combinedBodyAndMaterialFlags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &entry =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (entry.m_enablingFlags.get() & combinedBodyAndMaterialFlags.get())
            entry.m_modifier->manifoldCreatedCallback(tl, sharedData, cdBodyA, cdBodyB,
                                                      callbackInput);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
      if (manifoldCache->m_qualityFlagsOrTriggerFlags & 1) {
        manifoldOut->m_collisionCache = 0;
        manifoldOut->m_collisionCacheInMainMemory = 0;
        manifoldCache->fireManifoldDestroyed(
            tl, sharedData, cdBodyA, cdBodyB,
            static_cast<hknpCollisionCacheDestructReason::Enum>(4));
        manifoldCache->demoteToCvxCvxCache();
        return numManifoldsGenerated;
      }
    }

    if (!delayProcessCallback) {
      const hknpBodyQuality &qA = *cdBodyA.m_quality;
      const hknpBodyQuality &qB = *cdBodyB.m_quality;
      unsigned combinedBodyQuality =
          (qA.m_priority >= qB.m_priority ? qA.m_requestedFlags & qB.m_supportedFlags
                                          : qA.m_supportedFlags & qB.m_requestedFlags) &
          ~0x280u;
      const hknpModifierManager *manager = tl.m_modifierManager;
      if (combinedBodyQuality & 0x380) {
        hknpWeldingModifier *modifier = 0;
        if (combinedBodyQuality & 0x80)
          modifier = manager->m_neighborWeldingModifier;
        else if (combinedBodyQuality & 0x100)
          modifier = manager->m_motionWeldingModifier;
        else if (combinedBodyQuality & 0x200)
          modifier = manager->m_triangleWeldingModifier;
        hknpWeldingModifier::WeldingInfo info = {combinedBodyQuality};
        modifier->postMeshCollideCallback(tl, sharedData, info, cdBodyA, cdBodyB, manifoldOut, 1);
      }
      if (tl.m_modifierManager->m_modifiersPerFunction[1].m_allEnablingFlags &
          combinedBodyAndMaterialFlags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[1];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &e =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (e.m_enablingFlags.get() & combinedBodyAndMaterialFlags.get())
            e.m_modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, cdBodyB, *manifoldOut);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
    }
  } else {
    if (manifoldCache->m_propertyOffsets != 0xaaa00) {
      hknpCollisionFlags flags;
      flags.setAll(manifoldCache->m_collisionFlags.get());
      if (tl.m_modifierManager->m_modifiersPerFunction[0].m_allEnablingFlags & flags.get()) {
        const hknpModifierManager::ModifierEntries &modifiersPerFunction =
            tl.m_modifierManager->m_modifiersPerFunction[0];
        int uniqueIterator = 0;
        do {
          const hknpModifierManager::ModifierEntry &e =
              modifiersPerFunction.m_entries[uniqueIterator];
          if (e.m_enablingFlags.get() & flags.get())
            e.m_modifier->manifoldDestroyedCallback(tl, sharedData, cdBodyA, cdBodyB, manifoldCache,
                                                    1);
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
      }
    }
    manifoldCache->demoteToCvxCvxCache();
  }
  return numManifoldsGenerated;
}
}   // namespace f4m_141910db0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
