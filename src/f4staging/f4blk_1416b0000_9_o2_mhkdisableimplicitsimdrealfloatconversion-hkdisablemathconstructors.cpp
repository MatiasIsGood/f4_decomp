// src/f4staging/f4blk_1416b0000_9_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416b93c0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1416b93c0 {
// src: PC_PDB_2019 0x1416cbe50 (types, fields and inline sites)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// Q14: Inline the stream, size and solver helpers into the contact specialization.
// Our names include byteOffset, the mode labels, applied, row, angularA, angularB, vector intermediates,
// exec and the mode parameters of the inline helpers. The target has no
// recorded locals. Our local names include firstRange, stats, jac, state,
// bytesLeft, wordsLeft, numPoints, manifoldType, solve, cache, modTypes,
// frictionType, xyz, contiguous, local, angVelA, impulseApplied, vel, radius, a,
// temps, stateBytes, stateWords, clipped, impulses and the loop indices.
// Q14: This switch never uses the paired template arm from 0x1416cf310 and 0x1416cefb0. Dropping it breaks the match.

extern const int DAT_142dc0c58[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase {
struct Block;
// Q14: Align ranges to 16 so the linked range includes its full storage.
__declspec(align(16)) class Range {
public:
  Block *m_startBlock;
  hkUint16 m_startByteLocation;
  hkUint16 m_startBlockNumElements;
  int m_numElements;
};
class LinkedRange : public Range {
public:
  LinkedRange *m_next;
};

class Reader {
public:
  void setToRange(const Range *range);
  __forceinline const void *access() const { return m_currentByteLocation; }

protected:
  const void *advanceToNewBlock();

public:
  __forceinline const void *advanceAndAccessNext(int thisElemSize) {
    m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
    if (m_numElementsToReadInThisBlock > 0) {
      // Q14: Update the cursor directly. Return the new block directly on the slow path.
      m_currentByteLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
      return m_currentByteLocation;
    } else {
      return advanceToNewBlock();
    }
  }

  const hkBlockStreamBase::Block *m_currentBlock;
  const char *m_currentByteLocation;
  int m_numElementsToReadInOtherBlocks;
  int m_numElementsToReadInThisBlock;
};
class Modifier : public Reader {
public:
  __forceinline void setToRange(const Range *range) { Reader::setToRange(range); }
  __forceinline void *access() { return const_cast<void *>(Reader::access()); }
  // Blocks are 4 KB; the block header is part of that size.
  __forceinline int getBlockBytesLeft() const {
    return int(hkAddByteOffsetConst(reinterpret_cast<const char *>(m_currentBlock), 0x1000) -
               m_currentByteLocation);
  }
  __forceinline void *batchAdvanceAndAccessNext(unsigned int count, int thisElemSize) {
    const char *nextLocation = hkAddByteOffsetConst(m_currentByteLocation, count * thisElemSize);
    m_currentByteLocation = nextLocation;
    m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - count;
    if (m_numElementsToReadInThisBlock > 0)
      return const_cast<char *>(nextLocation);
    return advanceToNewBlock();
  }

protected:
  void *advanceToNewBlock();

public:
  void *m_allocator;
};
} // namespace hkBlockStreamBase

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T> class hkBlockStream {
public:
  class Modifier : public hkBlockStreamBase::Modifier {};
  class Reader : public hkBlockStreamBase::Reader {
  public:
    template <typename T2> __forceinline const T2 *advanceAndAccessNext(int thisElemSize) {
      return (const T2 *)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
    }
  };
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader {};

// src: PC_PDB_2019
struct hknpSolverStep {
  hkPadSpu<int> m_currentStep;
  hkSimdFloat32 m_intregratePositionFactor;
  hkPadSpu<int> m_flags;

  __forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};

// src: PC_PDB_2019
struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {
  hknpBodyId() {}
  explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
  hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> &handle)
      : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

// src: PC_PDB_2019 hkcdGsk::Cache
namespace hkcdGsk {
struct Cache {
  hkUint8 m_vertexIds[4];
  hkUint8 m_dimAb;
};
} // namespace hkcdGsk
struct hknpManifoldSolverInfo {
  hkHalf m_frictionRhsMultiplier;
  hkUint8 m_manifoldIndex;
  hkUint8 m_flags;
};
struct hknpManifoldCollisionCache {
  hknpBodyId m_bodyA, m_bodyB;
  hkUint8 m_type, m_sizeDiv16;
  // src: PC_PDB_2019 hknpCollisionCache::m_scratch
  union {
    struct {
      hkUint8 m_edgeWeldingInfo, m_propertiesStartOffset;
    } m_gsk;
    struct {
      hkUint8 m_state;
    } m_trigger;
    hkUint16 m_data16;
  } m_scratch;
  hkUint16 m_linearTim, m_qualityFlagsOrTriggerFlags;
  hkcdGsk::Cache m_gskCache;
  hkUint8 m_propertyKeysUsed;
  hkUint16 m_shapeBmaterialId;
  hkUint32 m_propertyOffsets;
  hkUint32 m_separatingNormal;
  hknpManifoldSolverInfo m_manifoldSolverInfo;

  // The normal impulses are stored after the property blocks of the cache.
  __forceinline float *getImpulsesApplied() {
    const int keysUsed = m_propertyKeysUsed & 1;
    const int propertyBytes = (int((m_propertyOffsets & 0xf) * 4) + 15) & ~15;
    const int offset =
        propertyBytes * (1 - keysUsed) + (m_scratch.m_gsk.m_propertiesStartOffset + keysUsed * 4) * 16;
    return hkAddByteOffset(reinterpret_cast<float *>(this), offset);
  }
};

// src: PC_PDB_2019
struct hknpStreamContactJacobian {
  unsigned char m_type;
  unsigned char m_flags;
  unsigned char m_numPoints;
  unsigned char m_frictionType;
  unsigned char m_modTypes;
  unsigned char m_manifoldType;
  unsigned char m_clipImpulseFraction;
  unsigned char m_padding0;
  hknpBodyId m_bodyA;
  hknpBodyId m_bodyB;
  unsigned int m_solverVelIdA;
  unsigned int m_solverVelIdB;
  float m_clipMaxImpulse;
  unsigned int m_padding1;
  hkVector4f m_normal;
  hkPackedUnitVector<3> m_contactPlaneNormal;
  unsigned short m_padding2;
  hknpManifoldCollisionCache *m_manifoldCache;
  hknpStreamContactJacobian &operator=(const hknpStreamContactJacobian &);
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes {
  struct JacModHdr {
    unsigned int m_bodyFlags;
    unsigned char m_modTypes;
    unsigned char m_pad1[11];
  };

  struct JacModSurfaceVel {
    hkVector4f m_deltaRhs;
  };

  struct JacModInertiaFactor {
    hkHalf m_inertiaFactorA[4];
    hkHalf m_inertiaFactorB[4];
  };

  struct JacModMfoldData {
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    unsigned int m_pad[2];
  };
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity {
private:
  float m_linearVelocity[3];
  float m_angularVelocity[3];
  hkHalf m_invInertiaTensor[3];
  hkHalf m_invMassIntertia;

  __forceinline const hkVector4f *vector1() const { return (const hkVector4f *)this + 1; }

public:
  __forceinline const hkVector4f *linearVelocity() const { return (const hkVector4f *)this; }
  __forceinline hkVector4f *linearVelocity() {
    // Q14: Take the address of the linear components before viewing the packed vector.
    float *xyz = m_linearVelocity;
    return reinterpret_cast<hkVector4f *>(xyz);
  }

  __forceinline void getAngularVelocity(hkVector4f &angVelOut) const {
    angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
    angVelOut.zeroComponent<3>();
  }

  __forceinline void getInvInertias(hkVector4f &invInertiasOut) const {
    hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
  }

  __forceinline void setVelocity(const hkVector4f &linVel, const hkVector4f &angVel) {
    hkVector4f angPerm;
    angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
    linearVelocity()->setXYZ_W(linVel, angPerm);
    angPerm.store<2>(&m_angularVelocity[1]);
  }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian {
public:
  hkVector4f m_angular[2];

  __forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian {
public:
  hkVector4f m_linear0;
  hkVector4f m_angular[2];

  __forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
  __forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
public:
  hkUint8 m_solverId;
};
class hknpCsJacAndTempsRange : public hknpCsJacRange {
public:
  hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange {
public:
  int m_totalBytes, m_maxNumPoints;
};
class hknpSolverStepInfo;
struct hknpIdxRange {
  int m_start, m_numElements;
};

// src: PDB 1.10.155 (0x1419996f0), hknpCollisionFlags
struct hknpCollisionFlags : public hkFlags<void, int> {
  hknpCollisionFlags(const int &other) : hkFlags<void, int>(other) {}
  hknpCollisionFlags() {}
  operator int() const { return get(); }
};
class hknpSimulationThreadContext;
namespace StreamContactSolver {
struct ImpulseClipper;
}
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpSolverInfo;
struct hknpManifold;
class hknpModifierSharedData;
class hknpContactJacobian;
struct hknpCollisionCacheDestructReason {
  enum Enum : int;
};
class hknpModifier {
public:
  struct ContactSolverCallbackInput {
    const hknpStreamContactJacobian *m_contactJacobian;
    const hknpStreamContactJacobian *m_contactJacobianInMainMemory;
    hknpManifoldCollisionCache *m_collisionCache;
    int m_manifoldIndex;
    hkUint32 m_wasImpulseClipped;
  };
  struct ManifoldCreatedCallbackInput;
  // src: PDB 1.10.155, virtual slots 1 to 6 (0x1419996f0)
  virtual ~hknpModifier();
  virtual int getEnabledFunctions() = 0;
  virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &tl,
                                       const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA,
                                       const hknpCdBody &cdBodyB,
                                       hknpModifier::ManifoldCreatedCallbackInput *input);
  virtual void manifoldProcessCallback(const hknpSimulationThreadContext &tl,
                                       const hknpModifierSharedData &sharedData, const hknpCdBody &cdBodyA,
                                       const hknpCdBody &cdBodyB, hknpManifold *manifold);
  virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &tl,
                                         const hknpModifierSharedData &sharedData,
                                         const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
                                         hknpManifoldCollisionCache *cache,
                                         hknpCollisionCacheDestructReason::Enum reason);
  virtual void postContactJacobianSetup(const hknpSimulationThreadContext &tl,
                                        const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA,
                                        const hknpCdBodyBase &cdBodyB,
                                        const hknpManifoldCollisionCache *cache, const hknpManifold *manifold,
                                        hknpContactJacobian *jacobian, int mxJacIdx);
  virtual void postContactJacobianReused(const hknpSimulationThreadContext &tl,
                                         const hknpSolverInfo &solverInfo, const hknpCdBodyBase &cdBodyA,
                                         const hknpCdBodyBase &cdBodyB, hknpManifoldCollisionCache *cache,
                                         hknpStreamContactJacobian *jac);
  virtual void postContactSolve(const hknpSimulationThreadContext &tc,
                                const hknpModifier::ContactSolverCallbackInput &input,
                                const hkVector4f &contactImpulses, float frictionFactor);
  virtual void postContactImpulseClipped(const hknpSimulationThreadContext &tc,
                                         const hknpModifier::ContactSolverCallbackInput &input,
                                         const float &sumContactImpulseUnclipped,
                                         const float &sumContactImpulseClipped);
};
class hknpModifierManager {
public:
  enum FunctionType { FUNCTION_POST_CONTACT_SOLVE = 4, FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5 };
  struct ModifierEntry {
    hknpCollisionFlags m_enablingFlags;
    hknpModifier *m_modifier;
  };
  struct ModifierEntries {
    int m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
  };
  __forceinline hkUint32 isFunctionRegistered(int function, hknpCollisionFlags flags) const {
    return m_modifiersPerFunction[function].m_allEnablingFlags & flags.get();
  }
  ModifierEntries m_modifiersPerFunction[10];
};
struct hkCommand {
  hkUint16 m_sizePaddedTo16;
  hkUint8 m_filterBits;
  hkUint8 m_primaryType;
  hkUint16 m_secondaryType;
};
struct hknpBinaryBodyEvent : hkCommand {
  hknpBodyId m_bodyIds[2];
};
struct hknpContactSolverEvent : hknpBinaryBodyEvent {
  const hknpStreamContactJacobian *m_contactJacobian;
  hkUint8 m_manifoldIndex;
  hkUint8 m_contactSolverType;
};
struct hknpMotionWeldTOICommand : hknpContactSolverEvent {
  hknpMotionWeldTOICommand(hknpBodyId bodyA, hknpBodyId bodyB);
};
// src: PC_PDB_2019 hkSecondaryCommandDispatcher inherits the four base slots.
class hkSecondaryCommandDispatcher : public hkReferencedObject {
public:
  virtual void exec(const hkCommand &command);
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher {};
// src: PC_PDB_2019 hknpInplaceTriangleShape and hkBlockStreamBase::Stream
class hknpInplaceTriangleShape {
public:
  __declspec(align(16)) unsigned char m_buffer[240];
};
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
class Stream {
public:
  hkBlockStreamAllocator *m_allocator;
  int m_numTotalElements;
  Stream *m_blockStreamPpu;
  hkBool m_partiallyFreed, m_zeroNewBlocks, m_isLocked, m_spuWronglySentConsumedBlockStreamBack;
  hkInplaceArrayAligned16<Block *, 24, hkContainerHeapAllocator> m_blocks;
};
} // namespace hkBlockStreamBase
template <> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream {};
// src: PC_PDB_2019 hknpSimulationThreadContext
class hknpSimulationThreadContext {
public:
  void *m_world;
  const void *m_qualities;
  hkPadSpu<unsigned int> m_numQualities;
  const void *m_materials;
  hkPadSpu<unsigned int> m_numMaterials;
  const void *m_motionProperties;
  hkPadSpu<hknpModifierManager *> m_modifierManager;
  const void *m_shapeTagCodec;
  int m_contactSolverType;
  hknpInplaceTriangleShape m_triangleShapePrototype0, m_triangleShapePrototype1;
  void *m_triangleShapePrototypes[2];
  void *m_deactivationData;
  hknpSolverStepInfo *m_solverStepInfo;
  void *m_deactivationStepInfo;
  void *m_cellIdxToGlobalSolverId;
  void *m_spaceSplitterData;
  bool m_useHeapMemoryForJacobians;
  void *m_tempAllocator, *m_heapAllocator, *m_jacobianAllocator;
  void *m_jacInjectors[3];
  hkBlockStream<hkCommand> m_commandBlockStream;
  hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
  __forceinline void execCommand(const hkCommand &command) const { m_commandWriter->exec(command); }
};

static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 0x3a0, "command writer");

// src: PC_PDB_2019 0x1416ca400
namespace StreamContactSolver {
enum FrictionType {
  JH_NO_FRICTION = 0,
  JH_FRICTION_3D = 3,
  JH_FRICTION_3D_ITER = 4,
  JH_NUM_FRICTION_TYPES = 5
};

enum ModifierType {
  MODIFIER_NONE = 0x0,
  MODIFIER_MASSCHANGER = 0x1,
  MODIFIER_SURFACEVEL = 0x2,
  MODIFIER_FUNC_BEGIN = 0x4,
  MODIFIER_FUNC_POSTSOLVE = 0x4,
  MODIFIER_FUNC_CLIPPED = 0x8,
  MODIFIER_FUNC_TOI = 0x10,
  MODIFIER_MFOLD_DATA = 0x1c
};

enum JacHeaderFlags {
  JH_NO_FLAGS = 0x0,
  JH_IS_LINK_FLIPPED = 0x1,
  JH_CONVERGE = 0x2,
  JH_ENABLE_STICKY = 0x4,
  JH_SURFACE_VELOCITY_DIRTY = 0x8
};

struct JacAngular {
  hkVector4f m_angular[2];

  __forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
  __forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
};

struct Jac3dFriction {
  hkp1Lin2AngJacobian m_jacDir0;
  hkp1Lin2AngJacobian m_jacDir1;
  hkp2AngJacobian m_jacAng;
  float m_invJac01;
  float m_maxImpulse;
  float m_contactRadius;
  float m_iterativeFriction;
};

struct PairVelocities {
  hkVector4f m_angVelA;
  hkVector4f m_angVelB;
  hkVector4f m_linVelA;
  hkVector4f m_linVelB;
};

struct VelocityAccumulator : public PairVelocities {
  hkVector4f m_invMassA;
  hkVector4f m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;

  template <int ONE_BODY>
  __forceinline void read(const hknpStreamContactJacobian *header, hknpSolverVelocity **sv) {
    // Q14: Resolve both pointers before unpacking each quantity for A and B.
    // Q14: Clear the pointer and all three vectors for a fixed B.
    const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
    m_velA = &sv[flipped][header->m_solverVelIdA];
    m_velB = ONE_BODY ? 0 : &sv[1 - flipped][header->m_solverVelIdB];
    // Q14: Unpack the two resolved velocity pointers in a second read overload.
    read<ONE_BODY>(m_velA, m_velB);
  }

  template <int ONE_BODY> __forceinline void read(hknpSolverVelocity *velA, hknpSolverVelocity *velB) {
    velA->getAngularVelocity(m_angVelA);
    if (ONE_BODY)
      m_angVelB.setZero();
    else
      velB->getAngularVelocity(m_angVelB);
    m_linVelA = *velA->linearVelocity();
    if (ONE_BODY)
      m_linVelB.setZero();
    else
      m_linVelB = *velB->linearVelocity();
    velA->getInvInertias(m_invMassA);
    if (ONE_BODY)
      m_invMassB.setZero();
    else
      velB->getInvInertias(m_invMassB);
    m_iterSumImpulses.setZero();
  }

  template <int ONE_BODY> __forceinline void write(hknpSolverVelocity *velA, hknpSolverVelocity *velB) {
    // Q14: Bind the angular velocity and destination for A by reference.
    const hkVector4f &angVelA = m_angVelA;
    hknpSolverVelocity &a = *velA;
    a.setVelocity(m_linVelA, angVelA);
    if (!ONE_BODY) {
      velB->setVelocity(m_linVelB, m_angVelB);
    }
  }

  // Q14: Forward the stored velocity pointers to the two-argument writer.
  template <int ONE_BODY> __forceinline void write() { write<ONE_BODY>(m_velA, m_velB); }
};

struct SolveStateHdr {
  float frictionFraction;
  float firstNormalImpulse;

  __forceinline float *normalImpulse(int idx) { return &firstNormalImpulse + idx; }
  __forceinline const float *normalImpulse(int idx) const { return &firstNormalImpulse + idx; }
  static __forceinline int sizeOfSolveState(int numPoints) { return (numPoints + 1) * int(sizeof(float)); }
  __forceinline void init(int numPoints) { hkString::memSet4(this, 0, sizeOfSolveState(numPoints) / 4); }
  template <int WRITE_FRICTION> __forceinline void write(hknpManifoldCollisionCache *cache, int numPoints) {
    // Q14: Copy the impulses with an int index and float pointers.
    float *normalImpulses = cache->getImpulsesApplied();
    const float *pimp = &firstNormalImpulse;
    for (int i = 0; i < numPoints; i++)
      normalImpulses[i] = pimp[i];
    if (WRITE_FRICTION)
      cache->m_manifoldSolverInfo.m_frictionRhsMultiplier.setReal<false>(frictionFraction);
  }
};

struct ConvergeState {
  hkSimdFloat32 maxDv;

  __forceinline void reset() { maxDv.setZero(); }
  __forceinline void update(const hkSimdFloat32 &dv) { maxDv.setMax(maxDv, dv); }
};

struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold;
  hkSimdFloat32 maxImpulseToAppply;
  float sumUnclipped;
  float sumClipped;
  unsigned int wasClipped;
  bool hasModifier;
  bool enableSticky;

  template <int CLIP> __forceinline void init(const hknpStreamContactJacobian *header) {
    if (CLIP) {
      // Q14: The clipped cases record the callback bit even when the solve ignores it.
      hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
      sumClipped = 0.0f;
      wasClipped = 0;
      sumUnclipped = 0.0f;
      maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
      hkSimdFloat32 fraction;
      fraction.setFromUint8(header->m_clipImpulseFraction);
      fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
      maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
    }
    enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
  }

  __forceinline void clipBelow(const hkSimdFloat32 &impulseApplied, hkSimdFloat32 &impulse) const {
    hkSimdFloat32 minImp;
    // Q14: Set the lower bound in separate sticky and zero branches.
    if (enableSticky) {
      minImp = -impulseApplied;
    } else {
      minImp.setZero();
    }
    impulse.setMax(minImp, impulse);
  }

  __forceinline void clipAbove(hkSimdFloat32 &impulse) {
    wasClipped |= impulse.isGreater(maxImpulseThreshold);
    hkSimdFloat32 suc;
    suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
    hkSimdFloat32 sc;
    sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
    suc.add(impulse);
    // Q14: Name the comparison mask before selecting the clipped impulse.
    const hkVector4fComparison clipped = impulse.greater(maxImpulseThreshold);
    impulse.setSelect(clipped, maxImpulseToAppply, impulse);
    sc.add(impulse);
    suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
    sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
  }

  template <int CLIP> __forceinline void clip(const hkSimdFloat32 &impulseApplied, hkSimdFloat32 &impulse) {
    clipBelow(impulseApplied, impulse);
    if (CLIP) {
      clipAbove(impulse);
    }
  }
};

struct Stats {
  int iter;
  unsigned int id;
  unsigned int solveJacCallCount;
  unsigned int manifoldCount;
  unsigned int contactPointCount;
  unsigned int contactPairPointCount;
  unsigned int solveSingleNoEarlyOutCount;
  unsigned int contiguousManifoldCount;
  unsigned int staticManifoldCount;
  unsigned int staticContactPointCount;
};

template <typename T> __forceinline T *byteOffset(const void *base, int offset) {
  return (T *)((char *)base + offset);
}

__forceinline int sizeoOfJacFriction(int frictionType) { return DAT_142dc0c58[frictionType]; }

__forceinline int sizeoOfUpToJacAng(int pointIdx) {
  return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
}

__forceinline int sizeoOfUpToFriction(int numPoints) { return sizeoOfUpToJacAng(numPoints); }

__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian *jh) {
  // Q14: Use the end of the angular rows as the start of friction.
  return sizeoOfUpToJacAng(jh->m_numPoints);
}

__forceinline int sizeoOfJacModData(unsigned char modTypes) {
  // Q14: Keep the nonempty branch first, as in getTotalSize (0x1416b3640).
  if (modTypes) {
    return static_cast<int>(
        sizeof(hknpStreamContactSolverTypes::JacModHdr) +
        ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0) +
        ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0) +
        ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
  }
  return 0;
}

__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType) {
  return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
}

__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian *jh) {
  return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
}

// Q14: Pass the point count and both type bytes directly to the size helper.
__forceinline int sizeOf(int numPoints, unsigned char frictionType, unsigned char modTypes) {
  return sizeoOfUpToModHdr(numPoints, frictionType) + sizeoOfJacModData(modTypes);
}

__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
}

__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL)
                                                ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel)
                                                : 0);
}

__forceinline hknpStreamContactSolverTypes::JacModHdr *getJacModHdr(const hknpStreamContactJacobian *jh) {
  return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
}

__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel *
getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return (hknpStreamContactSolverTypes::JacModSurfaceVel *)((char *)hdr + sizeoOfUpToSurfaceVel(hdr));
}

__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor *
getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *hdr) {
  return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
}

__forceinline void modify(const hknpStreamContactJacobian *header, VelocityAccumulator *accum) {
  if (header->m_modTypes & MODIFIER_MASSCHANGER) {
    const hknpStreamContactSolverTypes::JacModHdr *jmh = getJacModHdr(header);
    const hknpStreamContactSolverTypes::JacModInertiaFactor *jmif = getJacModInertiaFactor(jmh);
    // Q14: Load both scales before either multiply and scale the zero B vector in cases 1 and 9.
    hkVector4f inertiaFactorA;
    inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
    hkVector4f inertiaFactorB;
    inertiaFactorB.load<4>(jmif->m_inertiaFactorB);
    accum->m_invMassA.mul(inertiaFactorA);
    accum->m_invMassB.mul(inertiaFactorB);
  }
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hkVector4f &normal, const JacAngular *aj,
                                              const hkVector4f &linVelA, const hkVector4f &angVelA,
                                              const hkVector4f &linVelB, const hkVector4f &angVelB) {
  hkVector4f c;
  if (ONE_BODY) {
    c = linVelA;
  } else {
    c.setSub(linVelA, linVelB);
  }
  // Q14: Multiply the linear term separately and add it after the angular terms.
  c.mul(normal);
  hkVector4f a;
  a.setMul(aj->m_angular[0], angVelA);
  if (!ONE_BODY) {
    // Q14: Accumulate the second angular product directly in the normal projection.
    a.addMul(aj->m_angular[1], angVelB);
  }
  a.add(c);
  // Q14: Return the named horizontal sum as in calcNormalVelDiff at 0x1416cbe50.
  hkSimdFloat32 vel = a.horizontalAdd<3>();
  return vel;
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header, const JacAngular *aj,
                                              VelocityAccumulator &accum) {
  // Q14: Subtract the projection directly from the target velocity.
  return aj->getRhs() - calcNormalVelDiff<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA,
                                                    accum.m_linVelB, accum.m_angVelB);
}

template <int CLIP>
__forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                       float *impulseAppliedPtr, const hkSimdFloat32 &prevImpulse) {
  clipper.clip<CLIP>(prevImpulse, impulse);
  // Q14: Store the updated impulse through a named scalar in both overloads.
  const hkSimdFloat32 impulseApplied = prevImpulse + impulse;
  impulseApplied.store<1>(impulseAppliedPtr);
}

template <int CLIP>
__forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                       float *impulseAppliedPtr) {
  hkSimdFloat32 prevImpulse;
  prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
  clipAndStoreImpulse<CLIP>(clipper, impulse, impulseAppliedPtr, prevImpulse);
}

// src: PC_PDB_2019 0x1416cd8f0 (inline name) and 0x1416ce6e0 (angular row)
// Q14: Pass both angular vectors by reference and broadcast each linear scale.
template <int ONE_BODY>
__forceinline void applyImpulseBroadscast(const hkSimdFloat32 &impulse, const hkVector4f &normal,
                                          const hkVector4f &angularA, const hkVector4f &angularB,
                                          VelocityAccumulator &accum) {
  hkVector4f impA;
  impA.setMul(impulse, accum.m_invMassA);
  hkVector4f impB;
  if (!ONE_BODY) {
    impB.setMul(impulse, accum.m_invMassB);
  }
  hkVector4f linA;
  linA.setBroadcast<3>(impA);
  accum.m_linVelA.addMul(normal, linA);
  if (!ONE_BODY) {
    hkVector4f linB;
    linB.setBroadcast<3>(impB);
    accum.m_linVelB.subMul(normal, linB);
  }
  // Q14: Bind the angular velocity of A by reference just before updating it.
  hkVector4f &angVelA = accum.m_angVelA;
  angVelA.addMul(impA, angularA);
  if (!ONE_BODY) {
    accum.m_angVelB.addMul(impB, angularB);
  }
  // Q14: Assign the sum directly to the accumulator.
  accum.m_iterSumImpulses = accum.m_iterSumImpulses + impulse;
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveNormal(const hknpStreamContactJacobian *header, const JacAngular *aj, int pi,
                               VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                               ConvergeState &converge, Stats &stats) {
  (void)stats;
  hkSimdFloat32 dv = calcNormalVelDiff<ONE_BODY>(header, aj, accum);
  // Q14: Resolve the impulse slot before updating convergence and testing for an early exit.
  float *applied = state->normalImpulse(pi);
  if (CONVERGE)
    converge.update(dv);
  hkSimdFloat32 prevImpulse;
  prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(applied);
  if (EARLY_OUT) {
    hkSimdFloat32 checkdv;
    checkdv.setMax(prevImpulse, dv);
    if (checkdv.isLessEqualZero())
      return;
  }
  // Q14: Reuse the loaded impulse during unclipped convergence. Use the general load path otherwise.
  // Q14: Both arms compute the same values and both run. The match needs the split; either arm alone breaks it.
  // Q14: Bind the angular row by reference after storing each impulse.
  if (CONVERGE && !CLIP) {
    hkSimdFloat32 impulse = dv * aj->getEffMass();
    clipAndStoreImpulse<false>(clipper, impulse, applied, prevImpulse);
    const JacAngular &row = *aj;
    applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, row.m_angular[0], row.m_angular[1], accum);
  } else {
    hkSimdFloat32 impulse = dv * aj->getEffMass();
    clipAndStoreImpulse<CLIP>(clipper, impulse, applied);
    const JacAngular &row = *aj;
    applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, row.m_angular[0], row.m_angular[1], accum);
  }
}

template <int ONE_BODY, int CONTIGUOUS, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  (void)reader;
  const hknpStreamContactJacobian &contact = *header;
  const JacAngular *aj = reinterpret_cast<const JacAngular *>(&contact + 1);
  // Q14: Bind the header by reference. Advance the angular row and point index in the loop update.
  for (int pi = 0; pi < contact.m_numPoints; ++aj, ++pi) {
    solveNormal<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(&contact, aj, pi, accum, clipper, state, converge, stats);
  }
}

// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
template <int ONE_BODY>
__forceinline hkSimdFloat32 calcPairDependency(const hkVector4f &angA0, const hkVector4f &angA1,
                                               const hkVector4f &invMassA, const hkVector4f &angB0,
                                               const hkVector4f &angB1, const hkVector4f &invMassB) {
  hkVector4f va;
  va.setMul(angA0, angA1);
  va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 dep = va.dot<4>(invMassA);
  if (!ONE_BODY) {
    va.setMul(angB0, angB1);
    va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dep.add(va.dot<4>(invMassB));
  }
  return dep;
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                   VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                   ConvergeState &converge, Stats &stats) {
  (void)stats;
  hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY>(header, &aj0[0], accum);
  if (CONVERGE) {
    converge.update(dv0);
  }
  hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY>(header, &aj0[1], accum);
  if (CONVERGE) {
    converge.update(dv1);
  }
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
  applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
  dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA,
                                          aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB),
             impulse0);
  hkSimdFloat32 checkdv1;
  checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
  checkdv1.setMax(checkdv1, dv1);
  if (checkdv1.isLessEqualZero()) {
    return;
  }
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
  applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
}

template <int ONE_BODY, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solvePairNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                    VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                    ConvergeState &converge, Stats &stats) {
  (void)reader;
  const JacAngular *aj0 = (const JacAngular *)(header + 1);
  for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2) {
    solvePairNormal<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
  }
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP, int CONVERGE>
__forceinline void solveContactNormals(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *header,
                                       VelocityAccumulator &accum, ImpulseClipper &clipper,
                                       SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  if (USE_PAIR) {
    solvePairNormals<ONE_BODY, EARLY_OUT, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
  } else {
    solveNormals<ONE_BODY, CONTIGUOUS, EARLY_OUT, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
  }
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP>
__forceinline void solveContactNormalsConverge(hknpCsUint8Reader &reader,
                                               const hknpStreamContactJacobian *header,
                                               VelocityAccumulator &accum, ImpulseClipper &clipper,
                                               SolveStateHdr *state, ConvergeState &converge, Stats &stats) {
  converge.reset();
  int z = 0;
  do {
    solveContactNormals<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP, true>(reader, header, accum, clipper, state, converge,
                                                              stats);
    ++z;
  } while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

template <int ONE_BODY>
__forceinline void applyImpulse(const hkSimdFloat32 &impulse, const hkVector4f &linear,
                                const hkVector4f *angular, PairVelocities &vel,
                                const hkVector4f &invMassA, const hkVector4f &invMassB) {
  // Q14: Use a PairVelocities reference and index the angular rows in both friction impulse helpers.
  hkVector4f linfA;
  linfA.setMul(linear, invMassA.getComponent<3>());
  hkVector4f linfB;
  if (!ONE_BODY) {
    linfB.setMul(linear, invMassB.getComponent<3>());
  }
  hkVector4f angfA;
  angfA.setMul(angular[0], invMassA);
  hkVector4f angfB;
  if (!ONE_BODY) {
    angfB.setMul(angular[1], invMassB);
  }
  vel.m_linVelA.addMul(linfA, impulse);
  if (!ONE_BODY) {
    vel.m_linVelB.subMul(linfB, impulse);
  }
  vel.m_angVelA.addMul(angfA, impulse);
  if (!ONE_BODY) {
    vel.m_angVelB.addMul(angfB, impulse);
  }
}

template <int ONE_BODY>
__forceinline void applyAngularImpulse(const hkSimdFloat32 &impulse, const hkVector4f *angular,
                                       PairVelocities &vel, const hkVector4f &invMassA,
                                       const hkVector4f &invMassB) {
  hkVector4f angfA;
  angfA.setMul(angular[0], invMassA);
  hkVector4f angfB;
  if (!ONE_BODY) {
    angfB.setMul(angular[1], invMassB);
  }
  vel.m_angVelA.addMul(angfA, impulse);
  if (!ONE_BODY) {
    vel.m_angVelB.addMul(angfB, impulse);
  }
}

// Q14: Return each friction projection difference directly.
template <int ONE_BODY>
__forceinline hkSimdFloat32 getLinProjVel(const hkp1Lin2AngJacobian &jac, const hkVector4f &velAminusB,
                                          const hkVector4f &angVelA, const hkVector4f &angVelB,
                                          const hkSimdFloat32 &rhs) {
  hkVector4f a;
  a.setMul(angVelA, jac.m_angular[0]);
  // Q14: Use addMul for the second angular term and the linear term in the friction projections.
  if (!ONE_BODY) {
    a.addMul(angVelB, jac.m_angular[1]);
  }
  a.addMul(velAminusB, jac.m_linear0);
  return rhs - a.horizontalAdd<3>();
}

template <int ONE_BODY>
__forceinline hkSimdFloat32 getAngProjVel(const hkp2AngJacobian &jac, const hkVector4f &angVelA,
                                          const hkVector4f &angVelB, const hkSimdFloat32 &rhs) {
  hkVector4f a;
  a.setMul(angVelA, jac.m_angular[0]);
  if (!ONE_BODY) {
    a.addMul(angVelB, jac.m_angular[1]);
  }
  return rhs - a.horizontalAdd<3>();
}

template <int ONE_BODY>
__forceinline void calc3dFrictionVelDiffs(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                          const Jac3dFriction *jf, VelocityAccumulator &accum,
                                          hkSimdFloat32 &dv0, hkSimdFloat32 &dv1, hkSimdFloat32 &dva) {
  // Q14: Form the two-body velocity difference with setSub.
  hkVector4f velAminusB;
  if (ONE_BODY) {
    velAminusB = accum.m_linVelA;
  } else {
    velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
  }
  // Q14: Bind both angular velocities before the surface-velocity test.
  const hkVector4f &angVelA = accum.m_angVelA;
  const hkVector4f &angVelB = accum.m_angVelB;
  if (jh->m_modTypes & MODIFIER_SURFACEVEL) {
    const hkVector4f &surface = getJacModSurfaceVel(getJacModHdr(jh))->m_deltaRhs;
    // Q14: Bind the surface vector before projecting its three components.
    // Q14: Initialize both tangent targets with the sum and product operators. Keep setAddMul for spin.
    const hkSimdFloat32 rhs0 =
        jf->m_jacDir0.getRhsSr() + surface.getComponent<0>() * step.m_intregratePositionFactor;
    dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, angVelA, angVelB, rhs0);
    const hkSimdFloat32 rhs1 =
        jf->m_jacDir1.getRhsSr() + surface.getComponent<1>() * step.m_intregratePositionFactor;
    dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, angVelA, angVelB, rhs1);
    hkSimdFloat32 rhsa;
    rhsa.setAddMul(jf->m_jacAng.getRhsSr(), surface.getComponent<2>(), step.m_intregratePositionFactor);
    dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, angVelA, angVelB, rhsa);
  } else {
    dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, angVelA, angVelB, jf->m_jacDir0.getRhsSr());
    dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, angVelA, angVelB, jf->m_jacDir1.getRhsSr());
    dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, angVelA, angVelB, jf->m_jacAng.getRhsSr());
  }
}

template <int ONE_BODY>
__forceinline void solve3dFrictionOrig(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                       const Jac3dFriction *jf, const hkSimdFloat32 &maxImpulse,
                                       VelocityAccumulator &accum, SolveStateHdr *state) {
  hkSimdFloat32 dv0, dv1, dva;
  calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

  // Q14: Read the angular mass directly from W as in 0x1416c9ab0.
  // Q14: Copy the projected angular velocity difference before scaling it in place with setMul.
  hkSimdFloat32 angularImp = dva;
  angularImp.setMul(jf->m_jacAng.m_angular[0].getComponent<3>(), angularImp);

  // Q14: Load the off-diagonal coefficient as a scalar.
  hkSimdFloat32 invJac01;
  invJac01.load<1>(&jf->m_invJac01);
  hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
  hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

  // Q14: Use setMul for the squared impulse limit.
  hkSimdFloat32 maxSquared;
  maxSquared.setMul(maxImpulse, maxImpulse);
  hkSimdFloat32 impSquared = imp0 * imp0 + imp1 * imp1 + angularImp * angularImp;

  if (impSquared.isGreater(maxSquared)) {
    if (maxSquared.isEqualZero()) {
      state->frictionFraction = 0.0f;
      return;
    }

    hkSimdFloat32 frictionRadius;
    // Q14: Read the radius through a reference for the limit and again for the final impulse.
    const float &radius = jf->m_contactRadius;
    frictionRadius.load<1>(&radius);
    hkSimdFloat32 angVel = dva * frictionRadius;
    // Q14: Halve the squared linear speed before squaring the angular speed.
    // Q14: Pass the half constant by value to getConstant.
    hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
    linVelSqr.mul(hkSimdFloat32::getConstant(HK_QUADREAL_INV_2));
    hkSimdFloat32 angVelSqr = angVel * angVel;

    hkSimdFloat32 relLinFrictionImportance;
    relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
    relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    // Q14: Read both lower bounds with the template overload.
    relLinFrictionImportance.setMax(relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    // Q14: As in solve3dFrictionOrig<1> (0x1416c9ab0), form the linear term again at normalization.
    const hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
    // Q14: Reuse the inverse length as the linear friction multiplier.
    hkSimdFloat32 linFrictionMultiplier = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

    hkSimdFloat32 relAngFrictionImportance =
        hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
    relAngFrictionImportance.setMax(relAngFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

    hkSimdFloat32 maxAngFriction;
    maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

    linFrictionMultiplier.mul(relLinFrictionImportance * maxImpulse);
    linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

    hkSimdFloat32 angFrictionImpulse;
    angFrictionImpulse.setAbs(angularImp);
    hkSimdFloat32 angFrictionMultiplier;
    angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
    angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

    imp0 = imp0 * linFrictionMultiplier;
    imp1 = imp1 * linFrictionMultiplier;
    angularImp = angularImp * angFrictionMultiplier;

    if (step.isLastIteration()) {
      hkSimdFloat32 minMultiplier;
      minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
      minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
      hkSimdFloat32 maxMultiplier;
      maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
      hkSimdFloat32 multiplier;
      multiplier.setMin(minMultiplier, maxMultiplier);
      multiplier.store<1>(&state->frictionFraction);
    }
  } else {
    state->frictionFraction = 1.0f;
  }

  hkSimdFloat32 contactRadius;
  const float &radius = jf->m_contactRadius;
  contactRadius.load<1>(&radius);
  applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum, accum.m_invMassA,
                         accum.m_invMassB);
  applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum, accum.m_invMassA,
                         accum.m_invMassB);
  angularImp.mul(contactRadius);
  applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum, accum.m_invMassA,
                                accum.m_invMassB);
}

template <int ONE_BODY>
__forceinline void solve3dFriction(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                                   const Jac3dFriction *jf, VelocityAccumulator &accum,
                                   SolveStateHdr *state) {
  hkSimdFloat32 maxImpulse;
  if (jh->m_frictionType == JH_FRICTION_3D_ITER) {
    // Q14: Broadcast the iterative coefficient with setFromFloat.
    hkSimdFloat32 iterFrict;
    iterFrict.setFromFloat(jf->m_iterativeFriction);
    maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
  } else {
    maxImpulse.load<1>(&jf->m_maxImpulse);
  }
  solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
}

template <int CONTIGUOUS, int ONE_BODY, int USE_PAIR, int EARLY_OUT, int CLIP>
__forceinline void solveContact(const hknpSolverStep &step, hknpCsUint8Reader &reader,
                                const hknpStreamContactJacobian *header, hknpSolverVelocity **const sv,
                                ImpulseClipper &clipper, SolveStateHdr *state, Stats &stats) {
  clipper.init<CLIP>(header);
  VelocityAccumulator accum;
  accum.read<ONE_BODY>(header, sv);
  modify(header, &accum);
  ConvergeState converge;
  solveContactNormals<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP, false>(
      reader, header, accum, clipper, state, converge, stats);
  if (header->m_frictionType != JH_NO_FRICTION) {
    const Jac3dFriction *friction = byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header));
    solve3dFriction<ONE_BODY>(step, header, friction, accum, state);
  }
  if (header->m_flags & JH_CONVERGE) {
    solveContactNormalsConverge<CONTIGUOUS, ONE_BODY, USE_PAIR, EARLY_OUT, CLIP>(
        reader, header, accum, clipper, state, converge, stats);
  }
  accum.write<ONE_BODY>();
  // Q14: Advance the reader inside each specialization so a trap skips advancement.
  reader.advanceAndAccessNext<hknpStreamContactJacobian>(
      sizeOf(header->m_numPoints, header->m_frictionType, header->m_modTypes));
}

static __forceinline void skipContact(hknpCsUint8Reader &reader, const hknpStreamContactJacobian *jac,
                                      Stats &) {
  const bool contiguous = !(jac->m_type & 2);
  hknpStreamContactJacobian local;
  if (!contiguous) {
    local = *jac;
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(local));
  }
  const hknpStreamContactJacobian *header = contiguous ? jac : &local;
  for (int i = 0; i < jac->m_numPoints; ++i)
    if (!contiguous)
      reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(JacAngular));
  if (header->m_frictionType && !contiguous)
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeof(Jac3dFriction));
  if (!contiguous) {
    // Q14: Read the modifier byte directly from the header for the fragment test and size.
    if (header->m_modTypes)
      reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeoOfJacModData(header->m_modTypes));
  } else {
    reader.advanceAndAccessNext<hknpStreamContactJacobian>(
        sizeOf(header->m_numPoints, header->m_frictionType, header->m_modTypes));
  }
}

// Q14: Index both callback loops directly and test the enabling bits with get() and the body mask.
static __forceinline void firePostSolveModifiers(const hknpSimulationThreadContext &tc,
                                                 const hknpStreamContactJacobian *jh,
                                                 const hknpStreamContactJacobian *jhInMainMemory,
                                                 const ImpulseClipper &clipper, const SolveStateHdr *state) {
  if (jh->m_modTypes < MODIFIER_FUNC_BEGIN)
    return;
  const hknpStreamContactSolverTypes::JacModHdr *jmh = getJacModHdr(jh);
  hknpModifier::ContactSolverCallbackInput callbackInput;
  callbackInput.m_contactJacobian = jh;
  callbackInput.m_contactJacobianInMainMemory = jhInMainMemory;
  callbackInput.m_collisionCache = jh->m_manifoldCache;
  callbackInput.m_manifoldIndex = 0;
  // Q14: Read the clipping flag directly for the input and the callback tests.
  callbackInput.m_wasImpulseClipped = clipper.wasClipped;
  if ((jh->m_modTypes & MODIFIER_FUNC_CLIPPED) && clipper.wasClipped &&
      tc.m_modifierManager->isFunctionRegistered(hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED,
                                                 jmh->m_bodyFlags)) {
    const hknpModifierManager::ModifierEntries &entries =
        tc.m_modifierManager
            ->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
    int i = 0;
    do {
      if (entries.m_entries[i].m_enablingFlags.get() & jmh->m_bodyFlags) {
        entries.m_entries[i].m_modifier->postContactImpulseClipped(tc, callbackInput, clipper.sumUnclipped,
                                                                   clipper.sumClipped);
      }
    } while (++i < entries.m_numModifiers);
  }
  if ((jh->m_modTypes & MODIFIER_FUNC_TOI) && jh->m_manifoldType == 2 && clipper.wasClipped) {
    hknpMotionWeldTOICommand event(jh->m_bodyA, jh->m_bodyB);
    event.m_contactJacobian = callbackInput.m_contactJacobian;
    event.m_manifoldIndex = hkUint8(callbackInput.m_manifoldIndex);
    event.m_contactSolverType = 0;
    tc.execCommand(event);
  }
  if ((jh->m_modTypes & MODIFIER_FUNC_POSTSOLVE) && tc.m_modifierManager->isFunctionRegistered(
                                  hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE, jmh->m_bodyFlags)) {
    hkVector4f contactImpulses;
    // Q14: Clear the callback vector before the point count switch.
    contactImpulses.setZero();
    // Q14: Name the first impulse through the const accessor and the point count before the load switch.
    const float *impulses = state->normalImpulse(0);
    const int numPoints = jh->m_numPoints;
    switch (numPoints) {
    case 0:
      break;
    case 1:
      contactImpulses.load<1, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    case 2:
      contactImpulses.load<2, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    case 3:
      contactImpulses.load<3, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    default:
      contactImpulses.load<4, HK_IO_NATIVE_ALIGNED>(impulses);
      break;
    }
    const hknpModifierManager::ModifierEntries &entries =
        tc.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE];
    int i = 0;
    do {
      if (entries.m_entries[i].m_enablingFlags.get() & jmh->m_bodyFlags) {
        entries.m_entries[i].m_modifier->postContactSolve(tc, callbackInput, contactImpulses,
                                                          state->frictionFraction);
      }
    } while (++i < entries.m_numModifiers);
  }
}

// Q14: Keep both stream setups and the contact loop together in the inline range helper.
// src: PC_PDB_2019 0x1416d90f0
static __forceinline void solveJacRanges(const hknpSimulationThreadContext &tc, const hknpSolverStepInfo &stepInfo,
                    const hknpSolverStep &solverStep, const hknpCsContactJacRange *jacRange,
                    hknpSolverVelocity *solverVelA, hknpSolverVelocity *solverVelB,
                    const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB) {
  hknpCsUint8Reader reader;
  reader.setToRange(jacRange);
  hknpSolverVelocity *sv[2] = {solverVelA, solverVelB};
  hkBlockStream<unsigned char>::Modifier stateModifier;
  // Q14: Bind the temporary range by reference before setting up the modifier.
  const hkBlockStreamBase::Range &temps = jacRange->m_tempsRange;
  stateModifier.setToRange(&temps);
  // src: PC_PDB_2019 0x1416d6580 takes an unused Stats reference in this build.
  Stats stats;
  // Only cases 0 and 1 initialize the clipping totals and flag.
  ImpulseClipper clipper;
  const hknpStreamContactJacobian *jac = static_cast<const hknpStreamContactJacobian *>(reader.access());
  SolveStateHdr *state = static_cast<SolveStateHdr *>(stateModifier.access());
  do {
    hknpManifoldCollisionCache *cache = jac->m_manifoldCache;
    // Q14: Name the point count and the number of words left in the block.
    const int numPoints = jac->m_numPoints;
    const int bytesLeft = stateModifier.getBlockBytesLeft();
    // Q14: Name the record size in bytes for the boundary test and in words for the final advance.
    const int stateBytes = SolveStateHdr::sizeOfSolveState(numPoints);
    if (bytesLeft < stateBytes) {
      const int wordsLeft = bytesLeft / 4;
      state = static_cast<SolveStateHdr *>(stateModifier.batchAdvanceAndAccessNext(wordsLeft, 4));
    }
    if (solverStep.m_flags.val() & 1)
      state->init(jac->m_numPoints);
    // Q14: Name the manifold type and the full solve condition, then switch on the type byte.
    const unsigned char manifoldType = jac->m_manifoldType;
    const bool solve = manifoldType != 3 && (manifoldType == 0 || solverStep.isLastIteration());
    if (solve) {
      switch (jac->m_type) {
      case 0:
        solveContact<1, 0, 0, 1, 1>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 1:
        solveContact<1, 1, 0, 1, 1>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      // Q14: Give each unsupported type its own breakpoint arm in numeric order.
      case 2:
        __debugbreak();
        break;
      case 3:
        __debugbreak();
        break;
      case 4:
        __debugbreak();
        break;
      case 5:
        __debugbreak();
        break;
      case 6:
        __debugbreak();
        break;
      case 7:
        __debugbreak();
        break;
      case 8:
        solveContact<1, 0, 0, 1, 0>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 9:
        solveContact<1, 1, 0, 1, 0>(solverStep, reader, jac, sv, clipper, state, stats);
        break;
      case 10:
        __debugbreak();
        break;
      case 11:
        __debugbreak();
        break;
      case 12:
        __debugbreak();
        break;
      case 13:
        __debugbreak();
        break;
      default:
        __debugbreak();
        break;
      }
    } else {
      skipContact(reader, jac, stats);
    }
    if ((solverStep.m_flags.val() & 2) && jac->m_manifoldType != 3) {
      firePostSolveModifiers(tc, jac, jac, clipper, state);
      if (cache)
        state->write<1>(cache, jac->m_numPoints);
    }
    const int stateWords = SolveStateHdr::sizeOfSolveState(jac->m_numPoints) / 4;
    state = static_cast<SolveStateHdr *>(stateModifier.batchAdvanceAndAccessNext(stateWords, 4));
    jac = static_cast<const hknpStreamContactJacobian *>(reader.access());
  } while (jac);
}
} // namespace StreamContactSolver

extern "C" void hknpCheckKeycode();
extern "C" void hknpProcessFlyingColors(hkBool *success);
extern hkBool DAT_145b03128;

class hknpConstraintSolver : public hkReferencedObject {
public:
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &tc,
                                                 const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep,
                                                 const hknpCsJacRange *jacRange, hknpSolverVelocity *__restrict solverVelA,
                                                 hknpSolverVelocity *__restrict solverVelB,
                                                 const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};

class hknpContactConstraintSolver : public hknpConstraintSolver {};
class hknpStreamContactSolverBase : public hknpContactConstraintSolver, public hknpStreamContactSolverTypes {};
class hknpStreamContactSolver : public hknpStreamContactSolverBase {
public:
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &tc,
                                                 const hknpSolverStepInfo &stepInfo, const hknpSolverStep &solverStep,
                                                 const hknpCsJacRange *jacRange, hknpSolverVelocity *__restrict solverVelA,
                                                 hknpSolverVelocity *__restrict solverVelB,
                                                 const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};

// src: PC_PDB_2019 0x1416b93c0
const hknpCsJacRange *hknpStreamContactSolver::solveJacobians(const hknpSimulationThreadContext &tc,
                                                              const hknpSolverStepInfo &stepInfo,
                                                              const hknpSolverStep &solverStep,
                                                              const hknpCsJacRange *jacRange,
                                                              hknpSolverVelocity *__restrict solverVelA,
                                                              hknpSolverVelocity *__restrict solverVelB,
                                                              const hknpIdxRange &motionEntryA,
                                                              const hknpIdxRange &motionEntryB) {
    using namespace StreamContactSolver;
    if (!DAT_145b03128) {
        hknpCheckKeycode();
        hknpProcessFlyingColors(&DAT_145b03128);
        if (!DAT_145b03128) {
            return 0;
        }
    }

    const hknpCsJacRange *firstRange = jacRange;
    while (jacRange && jacRange->m_solverId == firstRange->m_solverId) {
        solveJacRanges(tc, stepInfo, solverStep, static_cast<const hknpCsContactJacRange *>(jacRange),
                       solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const hknpCsJacRange *>(jacRange->m_next);
    }
    return jacRange;
}
}   // namespace f4m_1416b93c0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
