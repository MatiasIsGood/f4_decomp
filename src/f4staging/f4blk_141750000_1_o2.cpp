// src/f4staging/f4blk_141750000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"

// @f4 0x141751150
namespace f4m_141751150 {
extern const hkQuadFloat32 DAT_142dc0030;    // hkIntSpaceUtil::s_aabb16Max: 32767.0f in every lane
extern const hkQuadFloat32 DAT_142c67d70;    // two31, the overflow guard of hkIntVector::setConvertF32toS32

class hknpMotion;

// src: PDB 1.10.155
class __declspec(align(16)) hknpShape
{
public:
    virtual void reserved00();
    virtual void reserved01();
    virtual void reserved02();
    virtual void reserved03();
    virtual void reserved04();
    virtual void reserved05();
    virtual void calcAabb(const hkTransformf& transform, hkAabb* aabbOut) const;
};

// src: PDB 1.10.155
class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;                                  // 0x00
    unsigned int m_flags;                                      // 0x40
    unsigned int m_collisionFilterInfo;                        // 0x44
    const hknpShape* m_shape;                                  // 0x48
    hkAabb16 m_aabb;                                           // 0x50
    unsigned int m_id;                                         // 0x60
    unsigned int m_nextAttachedBodyId;                         // 0x64
    unsigned int m_motionId;                                   // 0x68
    unsigned int m_broadPhaseId;                               // 0x6c
    unsigned short m_materialId;                               // 0x70
    unsigned char m_qualityId;                                 // 0x72
    unsigned char m_timAngle;                                  // 0x73
    unsigned short m_maxTimDistance;                           // 0x74
    unsigned short m_maxContactDistance;                       // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;        // 0x7c
    unsigned char m_spuFlags;                                  // 0x7e
    unsigned char m_shapeSizeDiv16;                            // 0x7f
    unsigned long long m_motionToBodyRotation;                 // 0x80
    unsigned long long m_userData;                             // 0x88
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
    int m_priority;                                    // 0x00
    unsigned int m_supportedFlags;                     // 0x04
    unsigned int m_requestedFlags;                     // 0x08
    float m_contactCachingRelativeMovementThreshold;   // 0x0c
};

// src: PDB 1.10.155
struct hkIntSpaceUtil
{
    hkVector4f m_bitOffsetLow;    // 0x00
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;        // 0x20
    hkVector4f m_bitScaleInv;     // 0x30
    hkAabb m_aabb;                // 0x40
};

// hknpMotionUtil::calcSweepExpansion  // src: PC_PDB_2019 0x141750d10
void FUN_141750d10(const hknpBody* body, const hknpMotion& motion, const hkSimdFloat32& collisionTolerance,
                   const hknpSolverInfo& solverInfo, hkVector4f* linExpansion0Out, hkVector4f* const linExpansion1Out,
                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

// hknpMotionUtil::calcFutureAabb  // src: PC_PDB_2019 0x141750ea0
void FUN_141750ea0(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                   const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);

class hknpMotionUtil
{
public:
    static void calcSweptBodyAabb(hknpBody* body, const hknpMotion& motion, const hknpBodyQuality& quality,
                                  const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                  hkIntSpaceUtil& intSpaceUtil);
};

// src: PC_PDB_2019 0x141751150
void hknpMotionUtil::calcSweptBodyAabb(hknpBody* body, const hknpMotion& motion, const hknpBodyQuality& quality,
                                      const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                      hkIntSpaceUtil& intSpaceUtil)
{
    hkSimdFloat32 anyDirectionExpansionOut;
    hkSimdFloat32 linearDirectionExpansionOut;
    hkVector4f linExpansion0Out;
    hkAabb linExpansion1Out;
    hkAabb shapeAabb;

    body->m_shape->calcAabb(body->m_transform, &shapeAabb);

    const hknpShape* shape = body->m_shape;

    FUN_141750d10(body, motion, collisionTolerance, solverInfo, &linExpansion0Out, &linExpansion1Out.m_min,
                  &anyDirectionExpansionOut, &linearDirectionExpansionOut);

    hkSimdFloat32 maxContactDistance;
    maxContactDistance.setAdd(anyDirectionExpansionOut, linearDirectionExpansionOut);
    maxContactDistance.mul(solverInfo.m_distanceToLinearTim);
    maxContactDistance.storeSaturateUint16(&body->m_maxContactDistance);

    hkAabb sweptAabb;

    if ((quality.m_requestedFlags & 0x80) == 0 && (quality.m_requestedFlags & 0x20000) != 0 && body->m_timAngle > 0x12)
    {
        // Time of impact: sweep the shape's aabb along the motion.
        hkSimdFloat32 minSweepDistance;
        minSweepDistance.setFromFloat(body->m_transform.getTranslation()(3));

        hkSimdFloat32 halfTolerance;
        halfTolerance.setMul(collisionTolerance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        minSweepDistance.setMax(minSweepDistance, halfTolerance);

        FUN_141750ea0(*body, shape, motion, solverInfo.m_deltaTime, &linExpansion1Out);

        sweptAabb.m_min.setMin(shapeAabb.m_min, linExpansion1Out.m_min);
        sweptAabb.m_max.setMax(shapeAabb.m_max, linExpansion1Out.m_max);
        sweptAabb.m_max.setAdd(sweptAabb.m_max, minSweepDistance);
        sweptAabb.m_min.setSub(sweptAabb.m_min, minSweepDistance);
    }
    else
    {
        // No sweep: the aabb grows with the linear expansion of the step.
        sweptAabb.m_max.setZero();
        sweptAabb.m_min.setZero();
        sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion0Out);
        sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion1Out.m_min);
        sweptAabb.m_min.setSub(sweptAabb.m_min, anyDirectionExpansionOut);
        sweptAabb.m_min.add(shapeAabb.m_min);

        sweptAabb.m_max.setMax(sweptAabb.m_max, linExpansion0Out);
        sweptAabb.m_max.setMax(sweptAabb.m_max, linExpansion1Out.m_min);
        sweptAabb.m_max.setAdd(sweptAabb.m_max, anyDirectionExpansionOut);
        sweptAabb.m_max.add(shapeAabb.m_max);
    }

    hkVector4f mi;
    mi.setAdd(intSpaceUtil.m_bitOffsetLow, sweptAabb.m_min);

    hkVector4f ma;
    ma.setAdd(intSpaceUtil.m_bitOffsetHigh, sweptAabb.m_max);

    mi.mul(intSpaceUtil.m_bitScale);
    ma.mul(intSpaceUtil.m_bitScale);

    hkVector4f minVal;
    minVal.setZero();

    hkVector4f maxVal;
    maxVal.m_quad = DAT_142dc0030;

    mi.setMax(minVal, mi);
    ma.setMax(minVal, ma);

    mi.setMin(maxVal, mi);
    ma.setMin(maxVal, ma);

    hkIntVector imi;
    imi.m_quad = _mm_xor_si128(_mm_cvttps_epi32(mi.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, mi.m_quad)));

    hkIntVector ima;
    ima.m_quad = _mm_xor_si128(_mm_cvttps_epi32(ma.m_quad),
                               _mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, ma.m_quad)));

    ((hkIntVector&)body->m_aabb).setConvertU32ToU16(imi, ima);
}
}   // namespace f4m_141751150

// @f4 0x141751480
namespace f4m_141751480 {
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    explicit hknpMotionId(int value) : hkHandle(value) {}
};

class hknpMotion
{
  public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    char m_bodyAndSolverState[16];
    unsigned short m_motionPropertiesId, m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};

struct hknpMotionProperties
{
    enum Flag
    {
    };
    typedef hkFlags<Flag, unsigned> Flags;
    unsigned m_isExclusive;
    Flags m_flags;
    float m_gravityFactor;
    char m_dampingAndDeactivation[52];
};

struct hknpMotionPropertiesLibrary
{
    char m_libraryState[40];
    hknpMotionProperties* m_buffer;
};

class hknpMotionManager
{
  public:
    void* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char m_motionAllocationState[48];
};

class hknpWorld
{
  public:
    char m_worldBaseAndBodyManager[216];
    hknpMotionManager m_motionManager;
    char m_constraintAndCollisionState[528];
    hknpSolverInfo m_solverInfo;
    char m_worldState[352];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
};

class hknpSimulationThreadContext;
class hknpModifier
{
  public:
    struct VTable
    {
        void* precedingCallbacks[11];
        void (*modifyMotionGravity)(hknpModifier*, const hknpSimulationThreadContext&, hknpMotionId,
                                    hkVector4f&);
    };
    const VTable* vtable;
};

struct ModifierEntry
{
    unsigned m_flags;
    hknpModifier* m_modifier;
};

struct ModifierEntries
{
    unsigned m_allEnablingFlags;
    int m_numModifiers;
    ModifierEntry m_entries[8];
};

struct hknpModifierManager
{
    ModifierEntries m_modifiersPerFunction[10];
};

class hknpSimulationThreadContext
{
  public:
    hknpWorld* m_world;
    char m_shapeData[40];
    hknpModifierManager* m_modifierManager;
};

class hknpSolverVelocity
{
  public:
    union {
        struct
        {
            float m_linearVelocity[3], m_angularVelocity[3];
            hkHalf m_invInertiaTensor[3], m_invMass;
        };
        __m128 m_packed[2];
    };
};

class hknpSolverSumVelocity
{
  public:
    union {
        struct
        {
            float m_linearVelocity[3], m_angularVelocity[3];
            hknpMotionId m_originalMotionId;
            unsigned short m_motionPropertiesId;
            hkHalf m_angularSpeedLimit;
        };
        __m128 m_packed[2];
    };
};

class hknpMotionUtil
{
  public:
    static void gatherSolverVelocities(hknpSimulationThreadContext*, hknpWorld*, const hknpMotionId*, int,
                                       hknpSolverVelocity* __restrict, hknpSolverSumVelocity* __restrict);
};
// src: PC_PDB_2019 0x141751480
void hknpMotionUtil::gatherSolverVelocities(hknpSimulationThreadContext* tl, hknpWorld* world,
                                            const hknpMotionId* motionIds, int numIds,
                                            hknpSolverVelocity* __restrict solverVelsOut,
                                            hknpSolverSumVelocity* __restrict solverSumVelsOut)
{
    hknpMotion* motions = world->m_motionManager.m_motions.begin();
    const hknpMotionProperties* motionPropertiesBuffer = world->m_motionPropertiesLibrary->m_buffer;
    hknpSolverVelocity* velIt = solverVelsOut;
    hknpSolverSumVelocity* sumIt = solverSumVelsOut;
    for (int i = 0; i < numIds; ++i, ++velIt, ++sumIt)
    {
        int motionIndex = motionIds[i].value();
        if (i < numIds - 4)
            _mm_prefetch(reinterpret_cast<const char*>(&motions[motionIds[i + 8].value()]), _MM_HINT_NTA);
        const hknpMotion& motion = motions[motionIndex];
        hkVector4f linVel = motion.m_linearVelocity;
        const hknpMotionProperties& props = motionPropertiesBuffer[motion.m_motionPropertiesId];
        hkVector4f gravityVel;
        gravityVel.setMul(hkSimdFloat32::fromFloat(props.m_gravityFactor),
                          world->m_solverInfo.m_globalAccelerationPerSubStep);

        const ModifierEntries* manager = &tl->m_modifierManager->m_modifiersPerFunction[8];
        const hknpMotionProperties::Flags flags = props.m_flags;
        if (flags.anyIsSet(manager->m_allEnablingFlags))
        {
            hkVector4f gravity;
            gravity.setMul(tl->m_world->m_solverInfo.m_subStepInvDeltaTime, gravityVel);
            int k = 0;
            do
            {
                const ModifierEntry& entry = manager->m_entries[k];
                if (flags.anyIsSet(entry.m_flags))
                    entry.m_modifier->vtable->modifyMotionGravity(entry.m_modifier, *tl,
                                                                  hknpMotionId(motionIndex), gravity);
            } while (++k < manager->m_numModifiers);
            gravityVel.setMul(tl->m_world->m_solverInfo.m_subStepDeltaTime, gravity);
        }
        linVel.add(gravityVel);

        hknpSolverVelocity& vel = *velIt;
        hknpSolverSumVelocity& sum = *sumIt;
        __m128* packedSum = sum.m_packed;
        packedSum[0] = _mm_setzero_ps();
        packedSum[1] = _mm_setzero_ps();

        __m128 angular = _mm_shuffle_ps(motion.m_angularVelocity.m_quad, motion.m_angularVelocity.m_quad, 9);
        hkVector4f packed;
        hkVector4f rotated;
        rotated.m_quad = angular;
        packed.setXYZ_W(linVel, rotated);
        vel.m_packed[0] = packed.m_quad;
        rotated.store<2>(vel.m_angularVelocity + 1);
        for (int c = 0; c < 3; ++c)
            vel.m_invInertiaTensor[c] = motion.m_inverseInertia[c];
        vel.m_invMass = motion.m_inverseInertia[3];

        sum.m_motionPropertiesId = motion.m_motionPropertiesId;
        sum.m_originalMotionId = hknpMotionId(motionIndex);
        hkSimdFloat32 maxRotation = hkSimdFloat32::fromHalf(motion.m_maxRotationToPreventTunneling) *
                                    world->m_solverInfo.m_invDeltaTime;
        maxRotation.store<1, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(&sum.m_angularSpeedLimit);
    }
}
}   // namespace f4m_141751480

// @f4 0x141751730
namespace f4m_141751730 {
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
};

class hknpInternalMotionUtil
{
public:
	template <int M>
	static __forceinline void _integrateMotionTransform(hkMxVectorf<M>& linVel, hkMxVectorf<M>& angVelLocal, hkSimdFloat32Parameter deltaTime, hkMxVectorf<M>& massCenterOut, hknpMotion* __restrict * motionsInOut)
	{
		hkMxSinglef<M> halfDt(deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		angVelLocal.mul(halfDt);
		hkMxSinglef<M> one;
		one.setConstant<HK_QUADREAL_1>();
		angVelLocal.setW(one);

		hkMxQuaternionf<M> orientation;
		orientation.gather<sizeof(hknpMotion)>(&motionsInOut[0]->m_orientation);
		orientation.setMulQ(orientation, static_cast<const hkMxQuaternionf<M>&>(angVelLocal));
		// Q14: per-lane normalize keeps the /GS- register schedule matching the game.
		for (int i = 0; i < M; ++i)
		{
			orientation.m_vec.v[i].normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
		}

		massCenterOut.load<4>(motionsInOut[0]->m_centerOfMassAndMassFactor.getComponentAddress<0>());
		hkMxSinglef<M> dt(deltaTime);
		massCenterOut.addMul(linVel, dt);

		orientation.scatter<sizeof(hknpMotion)>(&motionsInOut[0]->m_orientation);
		massCenterOut.store(motionsInOut[0]->m_centerOfMassAndMassFactor.getComponentAddress<0>());
	}
};

class hknpMotionUtil
{
public:
	static void integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hknpMotion* __restrict motionsInOut);
};

// src: PC_PDB_2019 0x141751730
void hknpMotionUtil::integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hknpMotion* __restrict motionsInOut)
{
	hkMxVectorf<1> linVelMx;
	linVelMx.load<4>(linVel.getComponentAddress<0>());
	hkMxVectorf<1> angVelLocalMx;
	angVelLocalMx.load<4>(angVelLocal.getComponentAddress<0>());
	hkMxVectorf<1> massCenter;
	hknpInternalMotionUtil::_integrateMotionTransform<1>(linVelMx, angVelLocalMx, deltaTime, massCenter, &motionsInOut);
}
}   // namespace f4m_141751730
