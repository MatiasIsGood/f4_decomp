// src/f4staging/f4blk_1419c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419c0160
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419c0160 {
#define g_vectorfConstants DAT_143828450

struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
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
  unsigned m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId =
        m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() throw() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};

class hkStepInfo;
class hknpCharacterProxy {
public:
  struct ObjectInteraction;
  void integrateWithCollectors(const hkStepInfo &, const hkVector4f &,
                               hknpAllHitsCollector &, hknpAllHitsCollector &,
                               hkArray<ObjectInteraction> *);
  void integrate(const hkStepInfo &, const hkVector4f &);
};
// src: PC_PDB_2019 0x1419c0160
void hknpCharacterProxy::integrate(const hkStepInfo &stepInfo,
                                   const hkVector4f &worldGravity) {
  hknpAllHitsCollector castCollector, startCollector;
  integrateWithCollectors(stepInfo, worldGravity, castCollector, startCollector,
                          0);
}
}   // namespace f4m_1419c0160
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1419c0c20
namespace f4m_1419c0c20 {
struct __declspec(align(16)) hkbPoweredRagdollControlData {
  float m_maxForce, m_tau, m_damping;
  float m_proportionalRecoveryVelocity, m_constantRecoveryVelocity;
};
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant>
    ConstraintId;

class hkpConstraintMotor;
class hkpConstraintData : public hkReferencedObject {
public:
  hkUlong m_userData;
  virtual int getType() const = 0;
};
struct hkpSetLocalTransformsConstraintAtom {
  hkUint16 m_type;
  hkTransformf m_transformA, m_transformB;
};
struct hkpAngMotorConstraintAtom {
  hkUint16 m_type;
  hkBool m_isEnabled;
  hkUint8 m_motorAxis;
  hkInt16 m_initializedOffset, m_previousTargetAngleOffset,
      m_correspondingAngLimitSolverResultOffset;
  float m_targetAngle;
  hkpConstraintMotor *m_motor;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
  struct Atoms {
    hkpSetLocalTransformsConstraintAtom m_transforms;
    char m_setupStabilization[16];
    hkpAngMotorConstraintAtom m_angMotor;
  } m_atoms;
};
class hkpRagdollConstraintData : public hkpConstraintData {};
extern hkpConstraintMotor *FUN_1419302d0(const hkpRagdollConstraintData *);
extern hkpConstraintMotor *FUN_141930300(const hkpRagdollConstraintData *);
extern hkpConstraintMotor *FUN_1419302a0(const hkpRagdollConstraintData *);
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
class WorldReadAccess {
  hknpThreadSafetyCheck &check;

public:
  explicit WorldReadAccess(hknpThreadSafetyCheck &c) : check(c) {
    check.acquireReadAccess();
  }
  ~WorldReadAccess() { check.releaseReadAccess(); }
};
struct hknpConstraint {
  unsigned m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  unsigned m_id;
  unsigned short m_immediateId;
  unsigned char m_flags;
  char m_solverState[33];
};
class hknpWorld;
struct hknpConstraintManager {
  hknpWorld *m_world;
  hknpConstraint *m_constraintBuffer;
  unsigned m_capacity;
};
class hknpWorld {
  char m_bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char m_simulationState[0x690 - 0x138];
  hknpThreadSafetyCheck m_threadSafetyCheck;

public:
  bool isConstraintValid(unsigned id) {
    WorldReadAccess read(m_threadSafetyCheck);
    return id != 0x7fffffff && id < m_constraintManager.m_capacity &&
           m_constraintManager.m_constraintBuffer[id].m_bodyIdA != 0x7fffffff;
  }
  hknpConstraintManager &getConstraintManager() {
    WorldReadAccess read(m_threadSafetyCheck);
    return m_constraintManager;
  }
  hknpConstraint &getConstraint(unsigned id) {
    WorldReadAccess read(m_threadSafetyCheck);
    return getConstraintManager().m_constraintBuffer[id];
  }
  bool isConstraintEnabled(unsigned id) {
    WorldReadAccess read(m_threadSafetyCheck);
    return (getConstraint(id).m_flags & 4) == 0;
  }
};
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hknpRagdoll : public hkReferencedObject {
public:
  void *m_data;
  hknpWorld *m_world;
  hkArray<unsigned> m_bodyIds;
  hkArray<ConstraintId> m_constraintIds;
  const hkaSkeleton *m_skeleton;
  hkArray<int> m_boneToBodyMap;
  ConstraintId getConstraintId(int bone) const {
    int index = m_boneToBodyMap[bone] - 1;
    return index < 0 ? ConstraintId(ConstraintId::InvalidValue)
                     : m_constraintIds[index];
  }
};
class hknpRagdollController : public hkReferencedObject {
public:
  hknpRagdoll *m_ragdoll;
  float m_strength;
  hkArray<hkQsTransformf> m_desiredPose;
  hkArray<float> m_boneStrengths;
};
class hknpRagdollMotorController : public hknpRagdollController {};
class hkbnpRagdollPoweredConstraintController : public hkReferencedObject {
  hknpRagdollMotorController *m_controller;

protected:
  void updateJointMotors(const hkbPoweredRagdollControlData *, const int *,
                         const float *);
  void setMotor(hkpConstraintMotor *, const hkbPoweredRagdollControlData &,
                float) const;
};
// src: PC_PDB_2019 0x1419c0c20
void hkbnpRagdollPoweredConstraintController::updateJointMotors(
    const hkbPoweredRagdollControlData *poweredRagdollControlData,
    const int *poweredRagdollControlDataIndex, const float *boneWeights) {
  hknpRagdoll *ragdoll = m_controller->m_ragdoll;
  hknpWorld *world = ragdoll->m_world;
  int count = ragdoll->m_skeleton->m_bones.getSize();
  for (int i = 0; i < count; ++i) {
    unsigned id = ragdoll->getConstraintId(i).value();
    if (!world->isConstraintValid(id) || !world->isConstraintEnabled(id))
      continue;
    hkpConstraintData *joint = world->getConstraint(id).m_data;
    int index = poweredRagdollControlDataIndex[i];
    const hkbPoweredRagdollControlData *data =
        index == -1 ? 0 : &poweredRagdollControlData[index];
    float weight = boneWeights[i];
    if (data && weight > 0) {
      switch (joint->getType()) {
      case 2:
        setMotor(static_cast<hkpLimitedHingeConstraintData *>(joint)
                     ->m_atoms.m_angMotor.m_motor,
                 *data, weight);
        break;
      case 7: {
        hkpRagdollConstraintData *ragdollJoint =
            static_cast<hkpRagdollConstraintData *>(joint);
        setMotor(FUN_1419302d0(ragdollJoint), *data, weight);
        setMotor(FUN_141930300(ragdollJoint), *data, weight);
        setMotor(FUN_1419302a0(ragdollJoint), *data, weight);
        break;
      }
      }
    }
  }
}
}   // namespace f4m_1419c0c20
