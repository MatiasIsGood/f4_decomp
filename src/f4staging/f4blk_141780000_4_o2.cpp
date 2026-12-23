// src/f4staging/f4blk_141780000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141784880
namespace f4m_141784880 {
struct hknpBody {
  char m_beforeTim[115];
  hkUint8 m_timAngle;
  hkUint16 m_maxTimDistance;
};
class hknpMotion;
class hknpMaterial {
public:
  char properties[80];
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const class hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {};
struct hknpCsContactJacInjector;
class hknpCsUint8Reader;
struct hknpSolverInfo;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpIdxRange;
class hknpSimulationThreadContext;
class hknpContactSolver : public hkReferencedObject {
public:
  virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
  virtual const hknpCsJacRange *
  solveJacobians(const hknpSimulationThreadContext &,
                 const hknpSolverStepInfo &, const hknpSolverStep &,
                 const hknpCsJacRange *, hknpSolverVelocity *__restrict,
                 hknpSolverVelocity *__restrict, const hknpIdxRange &,
                 const hknpIdxRange &);
  virtual int getContactSolverType();
  virtual void createInjectors(int, hknpCsContactJacInjector **);
  virtual void destroyInjectors(hknpCsContactJacInjector **, int);
  virtual void bindInjectors(hknpCsContactJacInjector **,
                             hknpCsContactJacWriter **, int);
  virtual void flushInjectors(hknpCsContactJacInjector **, int);
  virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *,
                            const hknpBody *, const hknpMotion *,
                            const hknpBody *);
};
struct hknpModifierManager {
  char m_modifiers[1384];
  hknpContactSolver *m_constraintSolvers[8];
};
class hknpSimulationThreadContext {
public:
  char worldAndQualities[24];
  const hknpMaterial *m_materials;
  char motionProperties[16];
  hknpModifierManager *m_modifierManager;
};
class hknpInternalCollideSharedData {
public:
  char spaceSplitter[24];
  const hknpSolverInfo *m_solverInfo;
};
struct hknpManifoldCollisionCache {
  union {
    unsigned m_bodyA;
    unsigned m_shapeKey;
  };
  unsigned m_bodyB;
  hkUint8 m_type, m_sizeDiv16, m_scratch[2];
  hkUint16 m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskCache[5];
  hkUint8 m_propertyKeysUsed;
  hkUint16 m_shapeBmaterialId;
  char m_solverProperties[16];
  // The stored block and its byte displacement form the Jacobian address.
  const char *m_contactJacobianBlock;
  hkUint16 m_contactJacobianOffset;
  char m_contactData[14];
  hkVector4f m_integratedFrictionRhs;
};
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache {
  hkPackedUnitVector<3> m_normal;
  hkUint16 m_faceIndices;
  hkUint8 m_bestQuad[4];
  hkUint8 m_angularTim;
  hkUint8 m_angularTimPadding;
  hkUint8 m_startPointIndex;
  hkUint16 m_contactCacheLinearTim;
};
extern void *FUN_14175e7b0(void *);
extern const void *FUN_14175e8e0(void *);
extern void FUN_14175e950(void *);
extern hkResult FUN_1416b6cf0(const hknpSimulationThreadContext *,
                              const hknpSolverInfo &, const void *,
                              hknpManifoldCollisionCache *,
                              const hknpCdBodyBase &, const hknpCdBodyBase &,
                              hknpCsUint8Reader *, hknpCsContactJacInjector *);
class hknpCollisionCacheWriter {
public:
  void *m_stream;
  char *m_currentBlock;
  int m_currentByteOffset, m_currentBlockNumElems;
  hknpManifoldCollisionCache *reserve() {
    return static_cast<hknpManifoldCollisionCache *>(
        m_currentByteOffset + 384 <= 4064
            ? static_cast<void *>(m_currentBlock + 32 + m_currentByteOffset)
            : FUN_14175e7b0(this));
  }
};
class hknpCollisionCacheConsumer {
public:
  void *m_block;
  const char *m_current;
  int m_numElementsInOtherBlocks, m_numElementsToReadInThisBlock;
  const hknpManifoldCollisionCache *advance(int size) {
    const char *next = m_current + size;
    int left = m_numElementsToReadInThisBlock - 1;
    m_numElementsToReadInThisBlock = left;
    if (left > 0)
      m_current = next;
    else
      next = static_cast<const char *>(FUN_14175e8e0(this));
    return reinterpret_cast<const hknpManifoldCollisionCache *>(next);
  }
};
struct hknpJacobianConsumer {
  void *m_blockStream;
  int m_debugOffset;
  void *m_allocator;
  const char *m_currentBlock;
  int m_numElementsToFreeInCurrentBlock;
  void consume(const char *block, int offset) {
    if (block == m_currentBlock)
      ++m_numElementsToFreeInCurrentBlock;
    else {
      if (m_currentBlock)
        FUN_14175e950(this);
      m_currentBlock = block;
      m_numElementsToFreeInCurrentBlock = 1;
    }
    m_debugOffset = offset;
  }
};
struct hknpReuseContactCacheTimers {
  struct TimerCommand {
    const char *name;
    unsigned m_time0, m_time1;
  };
  struct MultiTimer {
    TimerCommand m_timerCommand;
    unsigned m_callCount;
  } m_reuseContactCache;
  hkPadSpu<unsigned> m_compositeNumCachesReused;
};
struct MultiTimerScope {
  hknpReuseContactCacheTimers::MultiTimer &cmd;
  // The monitoring mode stays fixed for the duration of the cache pass.
  hknpReuseContactCacheTimers::TimerCommand m_start;
  __forceinline MultiTimerScope(hknpReuseContactCacheTimers::MultiTimer &c)
      : cmd(c) {
    if (!cmd.m_timerCommand.m_time1)
      m_start.m_time0 = (unsigned)__rdtsc();
  }
  __forceinline void end() {
    if (!cmd.m_timerCommand.m_time1) {
      unsigned end = (unsigned)__rdtsc(), start = m_start.m_time0;
      if (start > end) {
        cmd.m_timerCommand.m_time0 += end - start - 1;
        ++cmd.m_callCount;
      } else {
        cmd.m_timerCommand.m_time0 += end - start;
        ++cmd.m_callCount;
      }
    }
  }
};
class hknpConvexCompositeCollisionDetector {
public:
  static void reuseConvexWithComposite(const hknpSimulationThreadContext &,
                                       const hknpInternalCollideSharedData &,
                                       const hknpCdBody &,
                                       hknpCdBody *__restrict, int,
                                       hknpCollisionCacheConsumer *__restrict,
                                       hknpCollisionCacheWriter *__restrict,
                                       hknpJacobianConsumer *__restrict,
                                       hknpCsContactJacInjector *__restrict,
                                       hknpReuseContactCacheTimers *__restrict);
};

// src: PC_PDB_2019 0x141784880
void hknpConvexCompositeCollisionDetector::reuseConvexWithComposite(
    const hknpSimulationThreadContext &tl,
    const hknpInternalCollideSharedData &sharedData, const hknpCdBody &cdBodyA,
    hknpCdBody *__restrict cdBodyB, int numKeys,
    hknpCollisionCacheConsumer *__restrict srcChildCacheConsumer,
    hknpCollisionCacheWriter *__restrict childCacheWriter,
    hknpJacobianConsumer *__restrict jacobianConsumer,
    hknpCsContactJacInjector *__restrict jacInjector,
    hknpReuseContactCacheTimers *__restrict collideTimers) {
  MultiTimerScope _multiTimerHelper772(collideTimers->m_reuseContactCache);
  collideTimers->m_compositeNumCachesReused += numKeys;
  const hknpManifoldCollisionCache *src =
      reinterpret_cast<const hknpManifoldCollisionCache *>(
          srcChildCacheConsumer->m_current);
  // The writer reserves a separate output range for the cache copy.
  hknpManifoldCollisionCache *__restrict dst = childCacheWriter->reserve();
  int linearTim =
      cdBodyA.m_body->m_maxTimDistance + cdBodyB->m_body->m_maxTimDistance;
  int angularTim = cdBodyA.m_body->m_timAngle + cdBodyB->m_body->m_timAngle;
  while (--numKeys >= 0) {
    int quads = src->m_sizeDiv16;
    hkString::memCpy16NonEmpty(dst, src, quads);
    src = srcChildCacheConsumer->advance(quads * 16);
    hkMath::prefetch128(hkAddByteOffsetConst(src, 256));
    if (dst->m_sizeDiv16 > 2 && dst->m_contactJacobianBlock) {
      const char *block = dst->m_contactJacobianBlock;
      const hkUlong offset = dst->m_contactJacobianOffset;
      hknpConvexConvexManifoldCollisionCache *cache =
          static_cast<hknpConvexConvexManifoldCollisionCache *>(dst);
      const int delta = int(cache->m_angularTim) - angularTim;
      const hkUint8 remaining = delta < 0 ? 0 : static_cast<hkUint8>(delta);
      cache->m_angularTim = remaining;
      cdBodyB->m_shapeKey = dst->m_shapeKey;
      cdBodyB->m_material = &tl.m_materials[dst->m_shapeBmaterialId];
      hknpContactSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
      solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body,
                           cdBodyB->m_motion, cdBodyB->m_body);
      FUN_1416b6cf0(&tl, *sharedData.m_solverInfo, block + offset, dst, cdBodyA,
                    *cdBodyB, 0, jacInjector);
      jacobianConsumer->consume(block, static_cast<int>(offset));
    }
    dst->m_linearTim = static_cast<hkUint16>(
        hkMath::max2(0, int(dst->m_linearTim) - linearTim));
    ++childCacheWriter->m_currentBlockNumElems;
    childCacheWriter->m_currentByteOffset += dst->m_sizeDiv16 * 16;
    dst = childCacheWriter->reserve();
  }
  _multiTimerHelper772.end();
}
}   // namespace f4m_141784880
