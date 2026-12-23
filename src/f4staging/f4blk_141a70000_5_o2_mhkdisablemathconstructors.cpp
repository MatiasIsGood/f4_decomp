// src/f4staging/f4blk_141a70000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a75e70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141a75e70 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

struct hknpBodyIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
struct hknpBody {
    hkTransformf m_transform;
    char m_collisionAndMotionState[80];

    // Each rotation column carries one center-of-mass coordinate in its fourth lane.
    void getCenterOfMassLocal(hkVector4f &out) const {
        const hkRotationf &r = m_transform.getRotation();
        const hkVector4f colZ = r.getColumn<2>();
        out.set(r.getColumn<0>().getComponent<3>(), r.getColumn<1>().getComponent<3>(), colZ.getComponent<3>(),
                colZ.getComponent<3>());
    }
};

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
  public:
    hknpWorld *m_world;
    hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
};

class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpPhysicsSystem : public hkReferencedObject {
  public:
    void *m_data;
    hknpWorld *m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<unsigned> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem {
  public:
    const hkaSkeleton *m_skeleton;
    hkArray<int> m_boneToBodyMap;

    hknpBodyId getBodyId(int bone) const {
        int index = m_boneToBodyMap[bone];
        return index != -1 ? m_bodyIds[index] : hknpBodyId::invalid();
    }
};

namespace hknpRagdollKeyFrameHierarchyUtility {
struct RagdollControl {
    hknpRagdoll *m_ragdoll;
    hknpWorld *m_rwWorld;
    float m_deltaTime;
    const int *m_boneIndexToDataIndexMap;
    const float *m_boneWeights;
};

struct ControlData {
    float m_hierarchyGain, m_velocityDamping, m_accelerationGain, m_velocityGain;
    float m_positionGain, m_positionMaxLinearVelocity, m_positionMaxAngularVelocity;
    float m_snapGain, m_snapMaxLinearVelocity, m_snapMaxAngularVelocity, m_snapMaxLinearDistance,
        m_snapMaxAngularDistance;
};

struct MatrixCache {
    hkQsTransformf m_desiredPose, m_zeroHierarchyGainPose;
};

// External linkage retains the separately compiled hierarchy calculation.
// src: PC_PDB_2019 0x141a75e70
void calcComPoseUsingHierarchy(const hkQsTransformf *desiredPoseLocalSpace, const RagdollControl &bodydata,
                               const ControlData *controlPalette, const hkQsTransformf &worldFromPose,
                               MatrixCache *mc) {
    const hknpWorld *world = bodydata.m_ragdoll->m_world;
    for (int i = 0; i < bodydata.m_ragdoll->m_skeleton->m_bones.getSize(); ++i) {
        const hknpBodyId id = bodydata.m_ragdoll->getBodyId(i);
        if (!id.isValid())
            continue;
        const int parent = bodydata.m_ragdoll->m_skeleton->m_parentIndices[i];
        const hkQsTransformf &parentWorldPose = parent >= 0 ? mc[parent].m_zeroHierarchyGainPose : worldFromPose;
        mc[i].m_zeroHierarchyGainPose.setMul(parentWorldPose, desiredPoseLocalSpace[i]);
        const hkQsTransformf &zeroPose = mc[i].m_zeroHierarchyGainPose;
        hkQuaternionf poseOrientation = zeroPose.getRotation();
        hkVector4f position = zeroPose.getTranslation();
        const int control = bodydata.m_boneIndexToDataIndexMap ? bodydata.m_boneIndexToDataIndexMap[i] : 0;
        if (control == -1)
            continue;
        hkSimdFloat32 hierarchyGain = hkSimdFloat32::fromFloat(controlPalette[control].m_hierarchyGain);
        if (bodydata.m_boneWeights)
            hierarchyGain.mul(hkSimdFloat32::fromFloat(bodydata.m_boneWeights[i]));
        if (hierarchyGain.isGreaterZero() && parent >= 0) {
            const hknpBodyId parentId = bodydata.m_ragdoll->getBodyId(parent);
            hkQsTransformf parentT;
            if (parentId.isValid())
                parentT.setFromTransformNoScale(world->m_bodyManager.m_bodies[int(parentId.value())].m_transform);
            else
                parentT = desiredPoseLocalSpace[parent];
            hkQsTransformf desiredBasedOnParent;
            desiredBasedOnParent.setMul(parentT, desiredPoseLocalSpace[i]);
            poseOrientation.setSlerp(poseOrientation, desiredBasedOnParent.getRotation(), hierarchyGain);
            position.setInterpolate(position, desiredBasedOnParent.getTranslation(), hierarchyGain);
        }
        hkVector4f comLocal, newCenterOfMassPosition;
        world->m_bodyManager.m_bodies[int(id.value())].getCenterOfMassLocal(comLocal);
        newCenterOfMassPosition.setRotatedDir(poseOrientation, comLocal);
        mc[i].m_desiredPose.m_translation.setAdd(newCenterOfMassPosition, position);
        mc[i].m_desiredPose.m_rotation = poseOrientation;
        mc[i].m_desiredPose.m_scale = hkVector4f::getConstant<HK_QUADREAL_0>();
    }
}
} // namespace hknpRagdollKeyFrameHierarchyUtility
}   // namespace f4m_141a75e70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
