// src/f4staging/f4blk_1414b0000_4_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x1414b4d30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414b4d30 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};
class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpBody {
public:
  hkTransformf m_transform;
  enum Flags {
    STATIC = 1,
    DYNAMIC = 2,
    ACTIVE = 8,
    ACTIVE_OR_STATIC = STATIC | ACTIVE
  };
  hkFlags<Flags, unsigned> m_flags;
  bool testFlags(Flags mask) const {
    const Flags selected = static_cast<Flags>(m_flags.get() & mask);
    return (static_cast<unsigned char>(selected) &
            static_cast<unsigned char>(selected)) != 0;
  }
  char collisionState[0x24];
  hknpMotionId m_motionId;
  char motionState[0x24];
};
class hknpMotion {
public:
  __forceinline void setMaxLinearAccelerationDistancePerStep(float distance) {
    float limit = 1.84467265e19f;
    if (distance > 0.0f)
      limit = hkMath::min2(distance, limit);
    m_maxLinearAccelerationDistancePerStep.setReal<false>(limit);
  }
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  unsigned short m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};

struct WriteAccess {
  hknpThreadSafetyCheck &m_check;
  explicit WriteAccess(hknpThreadSafetyCheck &owner) throw() : m_check(owner) {
    m_check.acquireWriteAccess();
  }
  ~WriteAccess() throw() { m_check.releaseWriteAccess(); }
};
class hknpWorld {
public:
  char m_bodyManagerState[0x20];
  hknpBody *m_bodies;
  char m_bodyAndMotionManagerState[0xb8];
  hknpMotion *m_motions;
  char m_simulationState[0x330 - 0xe8];
  hknpSolverInfo m_solverInfo;
  char m_solverAndSignals[0x538 - 0x470];
  char m_bodyChanged[8];
  char m_settings[0x690 - 0x540];
  hknpThreadSafetyCheck m_threadSafetyCheck;

  // The body index is read after acquiring write access.
  __forceinline hknpBody &accessBody(const hknpBodyId &index) {
    WriteAccess write(m_threadSafetyCheck);
    return m_bodies[int(index.value())];
  }
  __forceinline hknpMotion &accessMotion(hknpMotionId index) {
    WriteAccess write(m_threadSafetyCheck);
    return m_motions[int(index.value())];
  }
  void activateBody(hknpBodyId);
  void
  setBodyCollisionLookAheadDistance(hknpBodyId bodyId, float distance,
                                    const hkVector4f &tempExpansionVelocity);
};

extern void FUN_1414b7050(hknpWorld *, hknpBodyId, const hknpMotion &);
extern void FUN_1414b7110(hknpWorld *, hknpBodyId, const hkVector4f &);
extern void FUN_1414b8940(void *, hknpWorld *, hknpBodyId);

// src: PC_PDB_2019 0x1414b4d30
void hknpWorld::setBodyCollisionLookAheadDistance(
    hknpBodyId bodyId, float distance,
    const hkVector4f &tempExpansionVelocity) {
  m_threadSafetyCheck.acquireWriteAccess();
  m_threadSafetyCheck.acquireReadAccess();
  m_threadSafetyCheck.releaseReadAccess();
  hknpBody &body = accessBody(bodyId);
  hkVector4f zero;
  zero.setZero();
  if ((distance != body.m_transform.getTranslation()(3) ||
       !tempExpansionVelocity.equal(zero)
            .allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) &&
      !(body.m_flags.get() & hknpBody::STATIC)) {
    if (!body.testFlags(hknpBody::ACTIVE_OR_STATIC))
      activateBody(bodyId);
    if (distance > 0.0f) {
      body.m_transform.getTranslation()(3) = distance;
      hknpMotion &motion = accessMotion(body.m_motionId);
      motion.setMaxLinearAccelerationDistancePerStep(
          m_bodies[bodyId.value()].m_transform.getTranslation()(3));
      tempExpansionVelocity.store<3, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(
          motion.m_linearVelocityCage);
      FUN_1414b7050(this, bodyId, motion);
    } else {
      hkVector4f direction;
      direction.setMul(m_solverInfo.m_deltaTime, tempExpansionVelocity);
      FUN_1414b7110(this, bodyId, direction);
    }
    FUN_1414b8940(m_bodyChanged, this, bodyId);
  }
  m_threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b4d30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
