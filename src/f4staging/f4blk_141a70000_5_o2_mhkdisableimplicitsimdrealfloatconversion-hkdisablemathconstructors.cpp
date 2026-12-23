// src/f4staging/f4blk_141a70000_5_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a75530
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141a75530 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: PC_PDB_2019 0x141a75530 and the shared Havok 2014.1 headers.
// Secondary record names are inferred from the fields used by the controller.
struct hknpBodyId
{
    explicit hknpBodyId(int v) : m_value((uint32_t)v) {}
    uint32_t m_value;
};

struct hknpBody;
struct hknpMotion;

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& angularVelocity) const;
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);

    uint8_t unknown000[0x20];
    hknpBody* m_bodies;
    uint8_t unknown028[0xb8];
    hknpMotion* m_motions;
};

struct hknpBody
{
    hkTransformf m_transform;
    uint8_t unknown040[0x28];
    uint32_t m_motionId;
    uint8_t unknown06c[0x24];
};

struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    uint8_t unknown020[0x60];
};

struct hkaSkeleton
{
    uint8_t unknown000[0x30];
    int m_boneCount;
};

struct hknpRagdoll
{
    uint8_t unknown000[0x18];
    hknpWorld* m_world;
    const hknpBodyId* m_bodyIds;
    uint8_t unknown028[0x18];
    const hkaSkeleton* m_skeleton;
    const int* m_boneToBody;
};

namespace hknpRagdollKeyFrameHierarchyUtility
{
    struct WorkElem
    {
        hkVector4f m_previousPosition;
        hkQuaternionf m_previousRotation;
        hkVector4f m_previousLinearVelocity;
        hkVector4f m_previousAngularVelocity;
    };

    struct PoseData
    {
        hkQsTransformf m_worldFromRoot;
        const hkQsTransformf* m_desiredPoseLocalSpace;
        WorkElem* m_workElements;
    };

    struct RagdollControl
    {
        hknpRagdoll* m_ragdoll;
        hknpWorld* m_rwWorld;
        float m_deltaTime;
        uint8_t unknown014[4];
        const int* m_boneIndexToDataIndexMap;
        const float* m_boneWeights;
    };

    struct ControlData
    {
        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };

    struct Output
    {
        float m_stressSquared;
    };

    namespace
    {
        struct MatrixCache
        {
            hkQsTransformf m_desiredPose;
            hkQsTransformf m_optimalPose;
        };

        // calcComPoseUsingHierarchy (src: PC_PDB_2019 0x141a75e70)
        void calcComPoseUsingHierarchy(const hkQsTransformf* desiredPoseLocalSpace, const RagdollControl& ragdollControl, const ControlData* controlPalette, const hkQsTransformf& worldFromRoot, MatrixCache* matrixCache);
    }

    // src: PC_PDB_2019 0x141a75530
    void applyKeyFrame(const PoseData& pose, const RagdollControl& ragdollControl, const ControlData* controlPalette, Output* output)
    {
        hknpWorld* world = ragdollControl.m_ragdoll->m_world;
        const int numBodies = ragdollControl.m_ragdoll->m_skeleton->m_boneCount;
        MatrixCache* matrixCache = hkAllocateStack<MatrixCache>(numBodies);
        calcComPoseUsingHierarchy(pose.m_desiredPoseLocalSpace, ragdollControl, controlPalette, pose.m_worldFromRoot, matrixCache);

        {
            // Q14: Scope the velocity temporaries to the controller loop.
            hkVector4f currentLinearVelocity;
            hkVector4f currentAngularVelocity;
            hkQuaternionf bodyRotation;
            hkVector4f comLocal;
            hkVector4f localAngularVelocity;
            hkSimdFloat32 invDeltaTime = hkSimdFloat32::fromFloat(ragdollControl.m_deltaTime).reciprocal();

            for (int i = 0; i < ragdollControl.m_ragdoll->m_skeleton->m_boneCount; ++i)
            {
                int dataIndex = ragdollControl.m_boneIndexToDataIndexMap ? ragdollControl.m_boneIndexToDataIndexMap[i] : 0;
                int boneBodyIndex = ragdollControl.m_ragdoll->m_boneToBody[i];
                hknpBodyId bodyId = boneBodyIndex != -1 ? ragdollControl.m_ragdoll->m_bodyIds[boneBodyIndex] : hknpBodyId(0x7fffffff);
                int bodyIndex = (int)bodyId.m_value;

                if (dataIndex == -1 || bodyIndex == 0x7fffffff)
                {
                    if (output)
                        output[i].m_stressSquared = 0.0f;
                    continue;
                }

                const ControlData* control = &controlPalette[dataIndex];
                hkSimdFloat32 accelerationGain = hkSimdFloat32::fromFloat(control->m_accelerationGain);
                hkSimdFloat32 velocityGain = hkSimdFloat32::fromFloat(control->m_velocityGain);
                hkSimdFloat32 positionGain = hkSimdFloat32::fromFloat(control->m_positionGain);
                hkSimdFloat32 snapGain = hkSimdFloat32::fromFloat(control->m_snapGain);
                if (ragdollControl.m_boneWeights)
                {
                    hkSimdFloat32 boneWeight = hkSimdFloat32::fromFloat(ragdollControl.m_boneWeights[i]);
                    accelerationGain.mul(boneWeight);
                    velocityGain.mul(boneWeight);
                    positionGain.mul(boneWeight);
                    snapGain.mul(boneWeight);
                }
                hkSimdFloat32 velocityDampingFactor;
                velocityDampingFactor.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::fromFloat(control->m_velocityDamping));

                const MatrixCache& cache = matrixCache[i];
                WorkElem& work = pose.m_workElements[i];
                const hknpBody* bodies = world->m_bodies;
                // Q14: Widen the body index once for the motion and transform lookups.
                const hkLong bodySlot = bodyIndex;
                const int motionIndex = (int)bodies[bodySlot].m_motionId;
                const hknpMotion& motion = world->m_motions[motionIndex];
                const hkQsTransformf& desiredPose = cache.m_desiredPose;
                // Q14: Keep the target position by value while updating the previous frame.
                const hkVector4f desiredPosition = desiredPose.getTranslation();

                hkVector4f desiredLinearVelocity;
                desiredLinearVelocity.setSub(desiredPosition, work.m_previousPosition);
                desiredLinearVelocity.mul(invDeltaTime);
                hkVector4f accelerationDelta;
                hkVector4f positionDeltaVelocity;
                positionDeltaVelocity.setSub(desiredPosition, motion.m_centerOfMassAndMassFactor);
                positionDeltaVelocity.mul(invDeltaTime);

                accelerationDelta.setSub(desiredLinearVelocity, work.m_previousLinearVelocity);
                work.m_previousLinearVelocity = desiredLinearVelocity;
                work.m_previousPosition = desiredPosition;

                currentLinearVelocity.setMul(world->getBodyLinearVelocity(bodyId), velocityDampingFactor);
                accelerationDelta.m_quad = _mm_mul_ps(
                    _mm_load_ps(reinterpret_cast<const float*>(&accelerationDelta)),
                    _mm_load_ps(reinterpret_cast<const float*>(&accelerationGain)));
                currentLinearVelocity.setAdd(currentLinearVelocity, accelerationDelta);
                desiredLinearVelocity.sub(currentLinearVelocity);
                desiredLinearVelocity.mul(velocityGain);
                currentLinearVelocity.setAdd(currentLinearVelocity, desiredLinearVelocity);

                positionDeltaVelocity.sub(currentLinearVelocity);
                positionDeltaVelocity.mul(positionGain);
                hkSimdFloat32 positionMaxLinearVelocity = hkSimdFloat32::fromFloat(control->m_positionMaxLinearVelocity);
                hkSimdFloat32 positionDeltaVelocityLenSq = positionDeltaVelocity.lengthSquared3();
                if (positionDeltaVelocityLenSq.isGreater(positionMaxLinearVelocity * positionMaxLinearVelocity))
                    positionDeltaVelocity.mul(positionMaxLinearVelocity * positionDeltaVelocityLenSq.sqrtInverse());
                currentLinearVelocity.add(positionDeltaVelocity);

                if (snapGain.isGreaterZero())
                {
                    // Q14: The optimal position is local to the linear snap correction.
                    hkVector4f optimalCenterOfMassPosition;
                    const hkRotationf& rotation = world->m_bodies[bodySlot].m_transform.getRotation();
                    const hkSimdFloat32 z = rotation.getColumn<2>().getW();
                    // The W components of the rotation columns hold the local center of mass.
                    comLocal.m_quad = _mm_movelh_ps(
                        _mm_unpacklo_ps(rotation.getColumn<0>().getW().m_real, rotation.getColumn<1>().getW().m_real),
                        _mm_unpacklo_ps(z.m_real, z.m_real));
                    // Q14: Compute the snap limits before applying the center-of-mass translation.
                    optimalCenterOfMassPosition.setRotatedDir(cache.m_optimalPose.getRotation(), comLocal);
                    hkSimdFloat32 snapLimitVelocity;
                    snapLimitVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxLinearDistance) * invDeltaTime * snapGain;
                    hkSimdFloat32 snapMaxLinearVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxLinearVelocity);
                    hkSimdFloat32 snapMaxLinearVelocitySq;
                    snapMaxLinearVelocitySq = snapMaxLinearVelocity * snapMaxLinearVelocity;
                    optimalCenterOfMassPosition.add(cache.m_optimalPose.getTranslation());
                    hkVector4f snapDeltaVelocity;
                    snapDeltaVelocity.m_quad = _mm_sub_ps(
                        optimalCenterOfMassPosition.m_quad,
                        _mm_load_ps(reinterpret_cast<const float*>(&motion.m_centerOfMassAndMassFactor)));
                    snapDeltaVelocity.mul(invDeltaTime);
                    snapDeltaVelocity.m_quad = _mm_sub_ps(
                        _mm_load_ps(reinterpret_cast<const float*>(&snapDeltaVelocity)),
                        currentLinearVelocity.m_quad);
                    snapDeltaVelocity.mul(snapGain);
                    hkSimdFloat32 snapLinearVelocityLenSq = snapDeltaVelocity.lengthSquared3();
                    const hkSimdFloat32 stressSquared = snapLinearVelocityLenSq / snapMaxLinearVelocitySq;
                    if (snapLinearVelocityLenSq.isGreater(snapMaxLinearVelocitySq))
                    {
                        hkSimdFloat32 scale;
                        // Q14: Apply each linear scale within the branch that computes it.
                        if (snapLinearVelocityLenSq.isGreater(snapLimitVelocity * snapLimitVelocity))
                        {
                            scale = (snapMaxLinearVelocitySq / snapLinearVelocityLenSq).sqrt();
                            snapDeltaVelocity.mul(scale);
                        }
                        else
                        {
                            scale = snapMaxLinearVelocity * snapLimitVelocity * snapLinearVelocityLenSq.reciprocal();
                            snapDeltaVelocity.mul(scale);
                        }
                    }
                    if (output)
                        output[i].m_stressSquared = stressSquared.getReal();
                    currentLinearVelocity.add(snapDeltaVelocity);
                }

                ragdollControl.m_rwWorld->setBodyLinearVelocity(bodyId, currentLinearVelocity);

                bodyRotation.set(world->m_bodies[bodySlot].m_transform.getRotation());

                hkVector4f angleToDesired;
                bodyRotation.estimateAngleTo(desiredPose.getRotation(), angleToDesired);
                hkVector4f desiredAngularVelocity;
                work.m_previousRotation.estimateAngleTo(desiredPose.getRotation(), desiredAngularVelocity);
                work.m_previousRotation = desiredPose.getRotation();
                desiredAngularVelocity.mul(invDeltaTime);

                hkVector4f angularAccelerationDelta;
                angularAccelerationDelta.setSub(desiredAngularVelocity, work.m_previousAngularVelocity);
                work.m_previousAngularVelocity = desiredAngularVelocity;

                // Q14: Keep the damping and acceleration terms separate and align both error reads.
                world->getBodyAngularVelocity(bodyId, localAngularVelocity);
                hkVector4f damped;
                damped.m_quad = _mm_mul_ps(
                    localAngularVelocity.m_quad,
                    velocityDampingFactor.m_real);
                angularAccelerationDelta.m_quad = _mm_mul_ps(
                    angularAccelerationDelta.m_quad,
                    accelerationGain.m_real);
                angularAccelerationDelta.m_quad = _mm_add_ps(
                    angularAccelerationDelta.m_quad,
                    damped.m_quad);
                desiredAngularVelocity.m_quad = _mm_sub_ps(
                    _mm_load_ps(reinterpret_cast<const float*>(&desiredAngularVelocity)),
                    angularAccelerationDelta.m_quad);
                desiredAngularVelocity.m_quad = _mm_mul_ps(
                    desiredAngularVelocity.m_quad,
                    velocityGain.m_real);
                currentAngularVelocity.m_quad = _mm_add_ps(
                    _mm_load_ps(reinterpret_cast<const float*>(&angularAccelerationDelta)),
                    desiredAngularVelocity.m_quad);

                hkVector4f positionDeltaAngularVelocity;
                positionDeltaAngularVelocity.setMul(angleToDesired, invDeltaTime);
                positionDeltaAngularVelocity.sub(currentAngularVelocity);
                positionDeltaAngularVelocity.mul(positionGain);
                hkSimdFloat32 positionMaxAngularVelocity = hkSimdFloat32::fromFloat(control->m_positionMaxAngularVelocity);
                hkSimdFloat32 positionDeltaAngularVelocityLenSq = positionDeltaAngularVelocity.lengthSquared3();
                if (positionDeltaAngularVelocityLenSq.isGreater(positionMaxAngularVelocity * positionMaxAngularVelocity))
                    positionDeltaAngularVelocity.mul(positionMaxAngularVelocity * positionDeltaAngularVelocityLenSq.sqrtInverse());
                currentAngularVelocity.add(positionDeltaAngularVelocity);

                if (snapGain.isGreaterZero())
                {
                    // Q14: Square the speed limit after computing the angular correction.
                    hkVector4f snapAngle;
                    hkSimdFloat32 snapMaxAngularVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxAngularVelocity);
                    bodyRotation.estimateAngleTo(cache.m_optimalPose.getRotation(), snapAngle);
                    hkSimdFloat32 snapLimitAngularVelocity;
                    snapLimitAngularVelocity = hkSimdFloat32::fromFloat(control->m_snapMaxAngularDistance) * invDeltaTime * snapGain;
                    hkVector4f snapDeltaAngularVelocity;
                    snapDeltaAngularVelocity.setMul(snapAngle, invDeltaTime);
                    snapDeltaAngularVelocity.sub(currentAngularVelocity);
                    snapDeltaAngularVelocity.mul(snapGain);
                    hkSimdFloat32 snapMaxAngularVelocitySq;
                    snapMaxAngularVelocitySq = snapMaxAngularVelocity * snapMaxAngularVelocity;
                    hkSimdFloat32 snapAngularVelocityLenSq = snapDeltaAngularVelocity.lengthSquared3();
                    const hkSimdFloat32 stressSquared = snapAngularVelocityLenSq / snapMaxAngularVelocitySq;
                    if (snapAngularVelocityLenSq.isGreater(snapMaxAngularVelocitySq))
                    {
                        hkSimdFloat32 scale;
                        if (snapAngularVelocityLenSq.isGreater(snapLimitAngularVelocity * snapLimitAngularVelocity))
                            scale = (snapMaxAngularVelocitySq / snapAngularVelocityLenSq).sqrt();
                        else
                            scale = snapMaxAngularVelocity * snapLimitAngularVelocity * snapAngularVelocityLenSq.reciprocal();
                        snapDeltaAngularVelocity.mul(scale);
                    }
                    if (output)
                        output[i].m_stressSquared += stressSquared.getReal();
                    currentAngularVelocity.add(snapDeltaAngularVelocity);
                }

                ragdollControl.m_rwWorld->setBodyAngularVelocity(bodyId, currentAngularVelocity);
            }
        }
        hkDeallocateStack(matrixCache, numBodies);
    }
}
}   // namespace f4m_141a75530
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
