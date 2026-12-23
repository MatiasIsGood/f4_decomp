// src/f4staging/f4blk_141780000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x141785960
namespace f4m_141785960 {
namespace hkBlockStreamBase {
class Block;
class Stream;
} // namespace hkBlockStreamBase
class hkThreadLocalBlockStreamAllocator;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialId {
  hkUint16 m_value;
};
struct hknpMotionPropertiesId {
  hkUint16 m_value;
};
struct hknpBody {
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
  unsigned m_collisionFilterInfo;
  char m_shapeAndMotion[40];
  hknpMaterialId m_materialId;
};
struct hknpBodyQuality {
  enum FlagsEnum {
    NeighborWelding = 0x80,
    MotionWelding = 0x100,
    TriangleWelding = 0x200,
    WeldingMask = NeighborWelding | MotionWelding | TriangleWelding,
    MergeFriction = 1u << 18
  };
  typedef hkFlags<FlagsEnum, unsigned> Flags;
  int m_priority;
  Flags m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
struct hknpMaterial {
  char m_nameAndSharing[12];
  hknpCollisionFlags m_flags;
  char m_properties[64];
};
struct hknpMotionProperties {
  enum FlagsEnum : int;
  unsigned m_exclusive;
  hkFlags<FlagsEnum, unsigned> m_flags;
  char m_properties[56];
};
class hknpMotion {
public:
  char m_state[56];
  hknpMotionPropertiesId m_motionPropertiesId;
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {};
struct hknpManifoldCollisionCache {
  char m_cacheAndSolverInfo[36];
  hknpCollisionFlags m_collisionFlags;
  hkBlockStreamBase::Block *m_contactJacobianBlock;
  unsigned short m_contactJacobianOffset;
};
struct hknpManifold {
  int m_numPoints;
  float m_minimumDistance;
  hkVector4f m_normal, m_weldNormal;
  float m_distances[4];
  hkVector4f m_positions[4], m_gskPosition;
  unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
  int m_numVerticesOfQuad;
  const hknpMaterial *m_materialB;
  unsigned m_shapeKeyA, m_shapeKeyB;
  hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
  hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
class hknpModifierSharedData;
struct hknpCsContactJacInjector;
struct hknpCollisionCacheDestructReason {
  enum Enum : int;
};

class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpIdxRange;
class hknpSimulationThreadContext;
class hknpConstraintSolver : public hkReferencedObject {
public:
  virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
  virtual const hknpCsJacRange *
  solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &,
                 const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *__restrict,
                 hknpSolverVelocity *__restrict, const hknpIdxRange &, const hknpIdxRange &);
};
class hknpContactConstraintSolver : public hknpConstraintSolver {
public:
  virtual int getContactSolverType();
  virtual void createInjectors(int, hknpCsContactJacInjector **);
  virtual void destroyInjectors(hknpCsContactJacInjector **, int);
  virtual void bindInjectors(hknpCsContactJacInjector **, hknpCsContactJacWriter **, int);
  virtual void flushInjectors(hknpCsContactJacInjector **, int);
  virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *,
                            const hknpMotion *, const hknpBody *);
  virtual void setMergeFriction(hknpCsContactJacInjector *, unsigned);
  virtual void injectJacobian(hknpCsContactJacInjector *, unsigned,
                              const hknpSimulationThreadContext *, const hknpSolverInfo &,
                              const hknpManifoldCollisionCache *, const hknpManifold *,
                              const hknpCdBodyBase &, const hknpCdBodyBase &);
};

class hknpModifier {
public:
  virtual ~hknpModifier();
  struct ManifoldCreatedCallbackInput;
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBody &,
                                       const hknpCdBody &, ManifoldCreatedCallbackInput *);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &,
                                         const hknpModifierSharedData &, const hknpCdBodyBase &,
                                         const hknpCdBodyBase &, hknpManifoldCollisionCache *,
                                         hknpCollisionCacheDestructReason::Enum);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const hknpCdBody &,
                                       const hknpCdBody &, hknpManifold *);
};
class hknpWeldingModifier {
public:
  struct WeldingInfo {
    hknpBodyQuality::Flags m_qualityFlags;
  };
  virtual ~hknpWeldingModifier();
  virtual void postMeshCollideCallback(const hknpSimulationThreadContext &,
                                       const hknpModifierSharedData &, const WeldingInfo &,
                                       const hknpCdBody &, const hknpCdBodyBase &, hknpManifold *,
                                       int);
};
struct hknpModifierManager {
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    int m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  ModifierEntries m_modifiersPerFunction[10];
  hknpWeldingModifier *m_neighborWeldingModifier, *m_motionWeldingModifier,
      *m_triangleWeldingModifier;
  hknpConstraintSolver *m_constraintSolvers[8];
  void *m_collisionDetectors[8], *m_collisionFilter;
  hknpCollisionFlags m_globalBodyFlags;
};
class hknpSimulationThreadContext {
public:
  hkPadSpu<void *> m_world;
  hkPadSpu<const hknpBodyQuality *> m_qualities;
  hkPadSpu<unsigned> m_numQualities;
  hkPadSpu<const hknpMaterial *> m_materials;
  hkPadSpu<unsigned> m_numMaterials;
  hkPadSpu<const hknpMotionProperties *> m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
  const void *m_shapeTagCodec;
  int m_contactSolverType;
};
class hknpModifierSharedData {
public:
  hkPadSpu<void *> m_lastFrameContactData;
  hkPadSpu<void *> m_spaceSplitter;
  hkPadSpu<unsigned> m_spaceSplitterSize;
  hkPadSpu<const hknpSolverInfo *> m_solverInfo;
  hkSimdFloat32 m_collisionTolerance;
};
namespace hkBlockStreamBase {
class RandomAccessConsumer {
protected:
  void consumeCurrentBlock();

public:
  Stream *m_blockStream;
  int m_debugOffset;
  hkThreadLocalBlockStreamAllocator *m_allocator;
  Block *m_currentBlock;
  int m_numElementsToFreeInCurrentBlock;
  void consume(Block *block, int offset) {
    if (block == m_currentBlock)
      ++m_numElementsToFreeInCurrentBlock;
    else {
      if (m_currentBlock)
        consumeCurrentBlock();
      m_currentBlock = block;
      m_numElementsToFreeInCurrentBlock = 1;
    }
    m_debugOffset = offset;
  }
};
} // namespace hkBlockStreamBase
class hkMonitorStream {
public:
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    unsigned m_time0, m_time1;
  };
  struct MultiTimerCommand {
    TimerCommand m_timerCommand;
    unsigned m_callCount;
  };
};
struct hknpCheckContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_checkContactCache;
  hkPadSpu<unsigned> m_maxRotationExceeded, m_maxPositionExceeded;
};
struct hknpCvxCvxCollideTimers {
  hkMonitorStream::MultiTimerCommand m_CvxCvx, m_Gsk;
  hkPadSpu<unsigned> m_rerunGskBecauseOfNormal, m_skippedSinceNoPredictedHit;
};
struct hknpCvxCompositeKeysTimers : hknpCheckContactCacheTimers {
  hkMonitorStream::MultiTimerCommand m_getData, m_getLeafShapes, m_createNewCache;
  hknpCvxCvxCollideTimers m_cvxCvxTimers;
  hkMonitorStream::MultiTimerCommand m_CvxVsPlane, m_buildJac, m_weldingModifier,
      m_processModifiers;
};
struct hknpJacobianConsumer : hkBlockStreamBase::RandomAccessConsumer {};
class hkMultiTimerScopeHelper {
  hkMonitorStream::MultiTimerCommand *m_timer;
  hkMonitorStream::TimerCommand m_scopeTime;

public:
  // The caller keeps each timer enabled or disabled for the entire interval.
  __forceinline explicit hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand *timer)
      : m_timer(timer) {
    if (m_timer->m_timerCommand.m_time1 == 0)
      m_scopeTime.m_time0 = static_cast<unsigned>(__rdtsc());
  }

  __forceinline void end() {
    if (m_timer->m_timerCommand.m_time1 == 0) {
      const unsigned end = static_cast<unsigned>(__rdtsc());
      const unsigned start = m_scopeTime.m_time0;
      m_timer->m_timerCommand.m_time0 += start > end ? end - start - 1 : end - start;
      ++m_timer->m_callCount;
    }
  }
};

// The monitor-stream argument occupies the unused slot before the collision
// bodies. Its pointee is never accessed.

// src: PC_PDB_2019 0x141785960
void _buildJacobiansForManifold(const hknpSimulationThreadContext &tl,
                                const hknpModifierSharedData &sharedData, int delayProcessCallback,
                                hknpManifold *manifolds, const int numManifolds,
                                hkMonitorStream *mStream, const hknpCdBody &cdBodyA,
                                hknpCdBody *__restrict cdBodyB,
                                hknpJacobianConsumer *jacobianConsumer,
                                hknpCsContactJacInjector *jacInjector,
                                hknpCvxCompositeKeysTimers *collideTimers) {
  const hknpBodyQuality &qa = *cdBodyA.m_quality;
  const hknpBodyQuality &qb = *cdBodyB->m_quality;
  hknpBodyQuality::Flags quality;
  if (qa.m_priority >= qb.m_priority)
    quality = qb.m_supportedFlags.get() & qa.m_requestedFlags.get();
  else
    quality = qb.m_requestedFlags.get() & qa.m_supportedFlags.get();

  if (delayProcessCallback) {
    const hknpModifierManager *manager = tl.m_modifierManager;
    hknpCollisionFlags flags;
    flags.setAll(
        tl.m_motionProperties[cdBodyA.m_motion->m_motionPropertiesId.m_value].m_flags.get() |
        tl.m_motionProperties[cdBodyB->m_motion->m_motionPropertiesId.m_value].m_flags.get() |
        tl.m_materials[cdBodyA.m_body->m_materialId.m_value].m_flags.get() |
        tl.m_materials[cdBodyB->m_body->m_materialId.m_value].m_flags.get() |
        cdBodyA.m_body->m_flags.get() | cdBodyB->m_body->m_flags.get() |
        manager->m_globalBodyFlags.get());

    if (quality.anyIsSet(hknpBodyQuality::WeldingMask)) {
      hkMultiTimerScopeHelper _multiTimerHelper75(&collideTimers->m_weldingModifier);
      hknpWeldingModifier *weld = 0;
      if (quality.anyIsSet(hknpBodyQuality::NeighborWelding))
        weld = manager->m_neighborWeldingModifier;
      else if (quality.anyIsSet(hknpBodyQuality::MotionWelding))
        weld = manager->m_motionWeldingModifier;
      else if (quality.anyIsSet(hknpBodyQuality::TriangleWelding))
        weld = manager->m_triangleWeldingModifier;
      hknpWeldingModifier::WeldingInfo info = {quality};
      weld->postMeshCollideCallback(tl, sharedData, info, cdBodyA, *cdBodyB, manifolds,
                                    numManifolds);
      _multiTimerHelper75.end();
    }

    if (tl.m_modifierManager->m_modifiersPerFunction[1].m_allEnablingFlags & flags.get()) {
      hkMultiTimerScopeHelper _multiTimerHelper83(&collideTimers->m_processModifiers);
      int i = 0;
      do {
        cdBodyB->m_shapeKey = manifolds[i].m_shapeKeyB;
        cdBodyB->m_material = manifolds[i].m_materialB;
        const hknpModifierManager::ModifierEntries &list =
            tl.m_modifierManager->m_modifiersPerFunction[1];
        int j = 0;
        do {
          const hknpModifierManager::ModifierEntry &entry = list.m_entries[j];
          if (entry.m_enablingFlags.anyIsSet(flags.get()))
            entry.m_modifier->manifoldProcessCallback(tl, sharedData, cdBodyA, *cdBodyB,
                                                      &manifolds[i]);
        } while (++j < list.m_numModifiers);
      } while (++i < numManifolds);
      _multiTimerHelper83.end();
    }
  }

  hkMultiTimerScopeHelper _multiTimerHelper111(&collideTimers->m_buildJac);

  const hknpSolverInfo &solverInfo = *sharedData.m_solverInfo;
  hknpContactConstraintSolver *solver =
      static_cast<hknpContactConstraintSolver *>(tl.m_modifierManager->m_constraintSolvers[0]);
  solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body, cdBodyB->m_motion,
                       cdBodyB->m_body);

  cdBodyB->m_material = manifolds[0].m_materialB;
  unsigned mergeCount = 0;
  for (int i = 0; i < numManifolds; ++i) {
    hknpManifold &manifold = manifolds[i];
    hknpManifoldCollisionCache *cache = manifold.m_collisionCache;
    if (!tl.m_contactSolverType && cache && cache->m_contactJacobianBlock)
      jacobianConsumer->consume(cache->m_contactJacobianBlock, cache->m_contactJacobianOffset);
    if (cache && cache->m_collisionFlags.anyIsSet(0x200)) {
      cache->m_contactJacobianBlock = 0;
      cache->m_contactJacobianOffset = 0;
      continue;
    }
    const hknpMaterial *material = manifold.m_materialB;
    if (material == cdBodyB->m_material && quality.anyIsSet(hknpBodyQuality::MergeFriction)) {
      unsigned remaining = numManifolds - i - 1;
      if (mergeCount != remaining) {
        mergeCount = remaining;
        solver->setMergeFriction(jacInjector, remaining);
      }
    }
    cdBodyB->m_shapeKey = manifold.m_shapeKeyB;
    cdBodyB->m_material = material;
    solver->injectJacobian(jacInjector, 1, &tl, solverInfo, cache, &manifold, cdBodyA, *cdBodyB);
  }
  _multiTimerHelper111.end();
}
}   // namespace f4m_141785960
