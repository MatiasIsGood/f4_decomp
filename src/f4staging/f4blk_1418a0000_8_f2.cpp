// src/f4staging/f4blk_1418a0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1418a8510
namespace f4m_1418a8510 {
class hkaBone;
class hkbPhysicsInterface;

// src: RTTI and the skeleton's bone array (m_bones.m_size read at +0x30)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

// src: RTTI (vtable 0x142dc2948) and the ragdoll interface overrides
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;

    inline hkInt16 getNumBones() const
    {
        return static_cast<hkInt16>(getSkeleton()->m_bones.getSize());
    }
};

class hkbRagdollUtils
{
public:
    // src: PC_PDB_2019 0x1418a8510
    static float computeRagdollCenterOfMassFromModelPose(
        hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface,
        const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com);

    // Q14: noalias stands in for the callee's body, which this unit compiles without: the callee only adds to mass
    // through its reference and keeps no pointer to it, so mass is still zero when the ragdoll has no bones.
    // src: PC_PDB_2019 0x1418a87f0
    static __declspec(noalias) void accumulateRagdollBoneCenterOfMassFromModelPose(
        int boneIndex, hkbPhysicsInterface& physicsInterface, const hkbRagdollInterface& ragdollInterface,
        const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com, float& mass);
};

float hkbRagdollUtils::computeRagdollCenterOfMassFromModelPose(
    hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdollInterface,
    const hkQsTransformf* modelPose, const hkQsTransformf& worldFromModel, hkVector4f& com)
{
    com.setZero();

    if (ragdollInterface && physicsInterface)
    {
        float mass = 0.0f;
        const int numBones = ragdollInterface->getNumBones();

        for (int boneIndex = 0; boneIndex < numBones; ++boneIndex)
        {
            accumulateRagdollBoneCenterOfMassFromModelPose(
                boneIndex, *physicsInterface, *ragdollInterface, modelPose, worldFromModel, com, mass);
        }

        if (mass != 0.0f)
        {
            com.mul(hkSimdFloat32(1.0f / mass));
        }

        return mass;
    }

    return 0.0f;
}
}   // namespace f4m_1418a8510

// @f4 0x1418a88f0
namespace f4m_1418a88f0 {
// src: PC_PDB_2019 0x1418a88f0

struct hkVector4f {
    __m128 m_quad;
};

struct hkQsTransformf {
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
};

class hkbPhysicsInterface;
class hkbRagdollInterface;

extern "C" void FUN_1418a8460(int boneIdx, hkbPhysicsInterface* physics, const hkbRagdollInterface* ragdoll, const hkQsTransformf* pose, const hkQsTransformf& worldFromModel, hkVector4f* comOut);
extern "C" void FUN_1416542e0(hkVector4f* out, const hkQsTransformf* a, const hkVector4f* b);

class hkbRagdollUtils {
public:
    static void computeRagdollBalancedCom(hkbPhysicsInterface* physics, const hkbRagdollInterface* ragdoll, const hkQsTransformf* poseModelSpace, const hkQsTransformf& worldFromModel, int leftFootBoneIdx, int rightFootBoneIdx, float poseWeight, hkVector4f& balancedComOut);
};

void hkbRagdollUtils::computeRagdollBalancedCom(hkbPhysicsInterface* physics, const hkbRagdollInterface* ragdoll, const hkQsTransformf* poseModelSpace, const hkQsTransformf& worldFromModel, int leftFootBoneIdx, int rightFootBoneIdx, float poseWeight, hkVector4f& balancedComOut) {
    balancedComOut.m_quad = _mm_setzero_ps();
    if (!ragdoll || !physics) {
        return;
    }
    if (poseWeight < 1.0f) {
        hkVector4f comL;
        hkVector4f comR;
        FUN_1418a8460(leftFootBoneIdx, physics, ragdoll, poseModelSpace, worldFromModel, &comL);
        FUN_1418a8460(rightFootBoneIdx, physics, ragdoll, poseModelSpace, worldFromModel, &comR);
        __m128 avg = _mm_mul_ps(_mm_add_ps(comL.m_quad, comR.m_quad), _mm_set1_ps(0.5f));
        __m128 w = _mm_set1_ps(1.0f - poseWeight);
        balancedComOut.m_quad = _mm_add_ps(_mm_mul_ps(avg, w), balancedComOut.m_quad);
    }
    if (poseWeight > 0.0f) {
        hkVector4f posL;
        hkVector4f posR;
        FUN_1416542e0(&posL, &worldFromModel, &poseModelSpace[leftFootBoneIdx].m_translation);
        FUN_1416542e0(&posR, &worldFromModel, &poseModelSpace[rightFootBoneIdx].m_translation);
        __m128 avg = _mm_mul_ps(_mm_add_ps(posL.m_quad, posR.m_quad), _mm_set1_ps(0.5f));
        __m128 w = _mm_set1_ps(poseWeight);
        balancedComOut.m_quad = _mm_add_ps(_mm_mul_ps(avg, w), balancedComOut.m_quad);
    }
}
}   // namespace f4m_1418a88f0
