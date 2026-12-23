// src/f4staging/f4blk_1414b0000_4_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414b42b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414b42b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(unsigned id) { m_value = id; }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
  hkVector4f getCenterOfMassLocal() const {
    hkVector4f center;
    const hkRotationf &rot = m_transform.getRotation();
    hkSimdFloat32 x = rot.getColumn<0>().getComponent<3>();
    hkSimdFloat32 y = rot.getColumn<1>().getComponent<3>();
    hkSimdFloat32 z = rot.getColumn<2>().getComponent<3>();
    center.set(x, y, z, z);
    return center;
  }
};
struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkUint16 m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& m_owner;
    ReadAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~ReadAccess() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    void* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(const hknpBodyId& id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[int(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[int(id.value())];
        return motion;
    }
    void computeHardKeyFrame(hknpBodyId id, const hkVector4f& position, const hkQuaternionf& orientation,
                             float deltaTime, hkVector4f& linearVelocity, hkVector4f& angularVelocity) const;
};

extern const float DAT_142dba610;
extern const float DAT_142dba614;

// src: PC_PDB_2019 0x1414b42b0
void hknpWorld::computeHardKeyFrame(hknpBodyId id, const hkVector4f& position, const hkQuaternionf& orientation,
                                    float deltaTime, hkVector4f& linearVelocity, hkVector4f& angularVelocity) const {
    ReadAccess read(m_threadSafetyCheck);
    hkSimdFloat32 step, inverseStep;
    step.setFromFloat(deltaTime);
    inverseStep.setReciprocal(step);
    const hknpBody& body = getBody(id);
    const hknpMotion& motion = getMotion(body.m_motionId);

    const hkVector4f local = body.getCenterOfMassLocal();
    const hkVector4f& imaginary = orientation.getImag();
    const hkSimdFloat32 real = orientation.getRealPart();
    hkVector4f cross, center;
    const hkSimdFloat32 weight = real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    center.setMul(imaginary.dot<3>(local), imaginary);
    center.addMul(weight, local);
    cross.setCross(imaginary, local);
    center.addMul(real, cross);
    center.add(center);
    center.add(position);
    linearVelocity.setSub(center, motion.m_centerOfMassAndMassFactor);
    linearVelocity.mul(inverseStep);
    linearVelocity.setW(hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    const hkRotationf* rotation;
    {
        ReadAccess transformRead(m_threadSafetyCheck);
        rotation = &getBody(id).m_transform.getRotation();
    }
    hkQuaternionf current, difference;
    current.set(*rotation);
    difference.setMulInverse(orientation, current);
    difference.normalize<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    if (!difference.hasValidAxis()) {
        angularVelocity.setZero();
        return;
    }
    float angle = difference.getAngle();
    if (angle < DAT_142dba614) {
        angle = 2.0f * hkMath::asin(difference.m_vec.length<3>().getReal());
        if (angle < DAT_142dba610)
            angle = 0.0f;
    }
    hkSimdFloat32 stepAngle;
    stepAngle.setFromFloat(angle);
    difference.getAxis(angularVelocity);
    angularVelocity.mul(stepAngle * inverseStep);
}
}   // namespace f4m_1414b42b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
