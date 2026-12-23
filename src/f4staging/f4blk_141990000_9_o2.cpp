// src/f4staging/f4blk_141990000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x1419996e0
namespace f4m_1419996e0 {
void FUN_1419996f0();

void FUN_1419996e0(void)
{
    FUN_1419996f0();
    return;
}
}   // namespace f4m_1419996e0

// @f4 0x1419996f0
namespace f4m_1419996f0 {
class hknpSimulationThreadContext;
class hknpModifier;
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpAabbQuery;
struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
class hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpModifierSharedData;
struct hknpShapeQueryInfo;
struct hknpStreamContactJacobian;
class hkpSolverResults;
class hknpWeldingModifier;
class hknpConstraintSolver;
class hknpCollisionDetector;
class hknpCollisionFilter;
namespace hknpCollisionCacheDestructReason
{
    enum Enum;
}

// src: PDB 1.10.155 (base, the preset enumerators, the size, 0x4)
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_STATIC = 0,
        NUM_PRESETS = 1
    };
};

// src: PDB 1.10.155 (base, the preset enumerators, the size, 0x2)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_STATIC = 0,
        PRESET_DYNAMIC = 1,
        PRESET_KEYFRAMED = 2,
        PRESET_FROZEN = 3,
        PRESET_DEBRIS = 4,
        NUM_PRESETS = 5
    };
};

// src: PDB 1.10.155 (the members used, at their offsets, the size, 0x30, gaps named by their offset)
struct hknpSolverStep
{
    hkPadSpu<int> m_currentStep;
    unsigned char unknown004[0xc];
    hkSimdFloat32 m_intregratePositionFactor;
    hkPadSpu<int> m_flags;
    unsigned char unknown024[0xc];
};

// src: PDB 1.10.155 (base, the constructors, operator int, the size, 0x4)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags(const int& other) : hkFlags<void, int>(other) {}
    hknpCollisionFlags() {}
    operator int() const { return get(); }
};

// src: PDB 1.10.155 (the enumerators and members at their offsets, the size, 0x40)
class hknpMotionProperties
{
public:
    enum FlagsEnum
    {
        NEVER_REBUILD_MASS_PROPERTIES = 0x2,
        ENABLE_GRAVITY_MODIFICATION = 0x20000000,
        ENABLE_TIME_FACTOR = 0x40000000,
        FLAGS_MASK = 0xE0000000,
        AUTO_FLAGS_MASK = 0x3F00000
    };

    unsigned int m_isExclusive;                  // 0x00
    hkFlags<FlagsEnum, unsigned int> m_flags;    // 0x04
    float m_gravityFactor;                       // 0x08
    float m_timeFactor;                          // 0x0c
    float m_maxLinearSpeed;                      // 0x10
    float m_maxAngularSpeed;                     // 0x14
    float m_linearDamping;                       // 0x18
    float m_angularDamping;                      // 0x1c
    float m_solverStabilizationSpeedThreshold;  // 0x20
    float m_solverStabilizationSpeedReduction;  // 0x24
    float m_maxDistSqrd;                               // 0x28
    float m_maxRotSqrd;                                // 0x2c
    float m_invBlockSize;                              // 0x30
    short m_pathingUpperThreshold;                     // 0x34
    short m_pathingLowerThreshold;                     // 0x36
    unsigned char m_numDeactivationFrequencyPasses;    // 0x38
    unsigned char m_deactivationVelocityScaleSquare;   // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare; // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;    // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;      // 0x3c
    unsigned char unknown03d[3];                       // 0x3d
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x20)
class hknpSolverVelocity
{
public:
    float m_linearVelocity[3];    // 0x00
    float m_angularVelocity[3];   // 0x0c
    hkHalf m_invInertiaTensor[3]; // 0x18
    hkHalf m_invMassIntertia;     // 0x1e

    void getLinearVelocity(hkVector4f& velOut) const
    {
        velOut = *linearVelocity();
    }

    void getAngularVelocity(hkVector4f& velOut) const
    {
        velOut.load4(m_angularVelocity);
        velOut.zeroComponent<3>();
    }

    void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
    {
        hkVector4f angPerm;
        angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
        hkVector4f widenedLinVel;
        widenedLinVel.setXYZ_W(linVel, angPerm);
        widenedLinVel.store4a(m_linearVelocity);
        angPerm.store<2>(m_angularVelocity + 1);
    }

    hkVector4f* linearVelocity()
    {
        return reinterpret_cast<hkVector4f*>(m_linearVelocity);
    }

    const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x20)
class hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];        // 0x00
    float m_angularVelocity[3];       // 0x0c
    hknpMotionId m_originalMotionId;   // 0x18
    hknpMotionPropertiesId m_motionPropertiesId; // 0x1c
    hkHalf m_angularSpeedLimit;        // 0x1e

    void getLinearVelocity(hkVector4f& velOut) const
    {
        velOut = *linearVelocity();
    }

    void getAngularVelocity(hkVector4f& velOut) const
    {
        velOut.load4(m_angularVelocity);
        velOut.zeroComponent<3>();
    }

    hkVector4f* linearVelocity()
    {
        return reinterpret_cast<hkVector4f*>(m_linearVelocity);
    }

    const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }

    const hknpMotionId& getOriginalMotionId() const
    {
        return m_originalMotionId;
    }

    const hknpMotionPropertiesId& getMotionPropertiesId() const
    {
        return m_motionPropertiesId;
    }


    void setAngularVelocity(const hkVector4f& v)
    {
        v.store3(m_angularVelocity);
    }

    void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
    {
        *linearVelocity() = linVel;
        setAngularVelocity(angVel);
    }
};

// src: PDB 1.10.155 (virtual slots 1 to 13, parameter names, the size, 0x8)
class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_POST_CONTACT_JACOBIAN_REUSED = 3,
        FUNCTION_POST_CONTACT_SOLVE = 4,
        FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5,
        FUNCTION_POST_CONSTRAINT_EXPORT = 6,
        FUNCTION_POST_COMPOSITE_QUERY_AABB = 7,
        FUNCTION_MODIFY_MOTION_GRAVITY = 8,
        FUNCTION_CACHE_DEACTIVATED_OR_REACTIVATED = 9,
        FUNCTION_MAX = 10
    };

    struct ConstraintSolverCallbackInput;
    struct ContactSolverCallbackInput;
    struct ManifoldCreatedCallbackInput;

    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpModifier::ManifoldCreatedCallbackInput* input);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* manifold);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpCollisionCacheDestructReason::Enum reason);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifoldCollisionCache* cache, const hknpManifold* manifold, hknpContactJacobian* jacobian, int mxJacIdx);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpManifoldCollisionCache* cache, hknpStreamContactJacobian* jac);
    virtual void postContactSolve(const hknpSimulationThreadContext& tl, const hknpModifier::ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, float frictionFactor);
    virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const hknpModifier::ContactSolverCallbackInput& input, const float& sumContactImpulseUnclipped, const float& sumContactImpulseClipped);
    virtual void postConstraintExport(const hknpSimulationThreadContext& tl, const hknpModifier::ConstraintSolverCallbackInput& input, hkpSolverResults* solverResults);
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpAabbQuery& aabbQuery, const hknpShapeQueryInfo& queryShapeInfo, const hknpShapeQueryInfo& targetShapeInfo, unsigned int* keys, int numKeys, int maxNumKeys);
    virtual void modifyMotionGravity(const hknpSimulationThreadContext& tl, const hknpMotionId motionId, hkVector4f& gravity);
    virtual void cacheDeactivatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCache* cdCache);
    virtual void cacheReactivatedCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, hknpCollisionCache* cdCache);
};

// src: PDB 1.10.155 (nested members at their offsets, parameter names, the size, 0x618)
class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags; // 0x00
        hknpModifier* m_modifier;           // 0x08
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags; // 0x00
        int m_numModifiers;     // 0x04
        ModifierEntry m_entries[8]; // 0x08
    };

    ModifierEntries m_modifiersPerFunction[10]; // 0x00
    hknpWeldingModifier* m_neighborWeldingModifier; // 0x550
    hknpWeldingModifier* m_motionWeldingModifier;   // 0x558
    hknpWeldingModifier* m_triangleWeldingModifier; // 0x560
    hknpConstraintSolver* m_constraintSolvers[8];   // 0x568
    hknpCollisionDetector* m_collisionDetectors[8]; // 0x5a8
    hkRefPtr<hknpCollisionFilter> m_collisionFilter; // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;           // 0x5f0
    unsigned char m_globalBodyFlagCounts[32];       // 0x5f4

    unsigned int isFunctionRegistered(hknpModifier::FunctionType functionType, hknpCollisionFlags filter) const
    {
        return m_modifiersPerFunction[functionType].m_allEnablingFlags & filter.get();
    }
};

// src: PDB 1.10.155 (the members used, at their offsets, the size, 0x3e0, gaps named by their offset)
class hknpSimulationThreadContext
{
public:
    unsigned char unknown000[0x30];                    // 0x000
    hkPadSpu<hknpModifierManager*> m_modifierManager;  // 0x030
    unsigned char unknown038[0x3e0 - 0x38];            // 0x038
};

// src: PDB 1.10.155 (class name and its one static method, with the restrict qualifiers its decorated name encodes)
class hknpSolverIntegrator
{
public:
    // ?subIntegrateBatch@hknpSolverIntegrator@@SAXPEBVhknpSimulationThreadContext@@AEBUhknpSolverStep@@PEIAVhknpSolverVelocity@@PEIAVhknpSolverSumVelocity@@HAEBUhknpSolverInfo@@PEIBVhknpMotionProperties@@@Z
    static void subIntegrateBatch(hknpSimulationThreadContext const* tl, hknpSolverStep const& solverStep,
                                  hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels, int numSolverVel,
                                  hknpSolverInfo const& solverInfo, hknpMotionProperties const* __restrict motionProperties);
};

// The helper's name is ours; its body is the one at the game's own copy of it
// @f4-second-body 0x14199bb20
static inline void hknpSolverIntegrator_stabilize(const hknpSolverInfo& solverInfo, const hknpMotionProperties* motionProperties,
    const hkSimdFloat32& velLenSqrd, hkVector4f& velInOut)
{
    hkSimdFloat32 invVelLen = velLenSqrd.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 velLen = invVelLen * velLenSqrd;
    hkSimdFloat32 velocityThreshold;
    velocityThreshold.load<1>(&motionProperties->m_solverStabilizationSpeedThreshold);
    hkSimdFloat32 velocityReduction;
    velocityReduction.load<1>(&motionProperties->m_solverStabilizationSpeedReduction);
    velocityReduction = velocityReduction * solverInfo.m_subStepDeltaTime;
    hkSimdFloat32 velProjected;
    velProjected.setMin(velocityReduction, velLen);
    hkVector4f velDir;
    velDir.setMul(velInOut, invVelLen);
    hkVector4f dampledLinVel;
    dampledLinVel.setMul(velDir, velLen - velProjected);
    velInOut.setSelect(velLen.greater(velocityThreshold), velInOut, dampledLinVel);
}

// src: PC_PDB_2019 0x1419996f0
void hknpSolverIntegrator::subIntegrateBatch(hknpSimulationThreadContext const* tl, hknpSolverStep const& solverStep,
                                             hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels,
                                             int numSolverVel, hknpSolverInfo const& solverInfo,
                                             hknpMotionProperties const* __restrict motionProperties)
{
    for (int batchIndex = 0; batchIndex < numSolverVel; ++batchIndex)
    {
        hkVector4f linVel;
        solverVels->getLinearVelocity(linVel);
        hkVector4f angVel;
        solverVels->getAngularVelocity(angVel);
        hkVector4f sumLinVel;
        sumVels->getLinearVelocity(sumLinVel);
        hkVector4f sumAngVel;
        sumVels->getAngularVelocity(sumAngVel);

        linVel.sub(sumLinVel);
        angVel.sub(sumAngVel);

        const hknpMotionProperties* mp = &motionProperties[sumVels->getMotionPropertiesId().m_value];
        hkSimdFloat32 linVelSqrd = linVel.lengthSquared<3>();

        hknpSolverIntegrator_stabilize(solverInfo, mp, linVelSqrd, linVel);

        hkSimdFloat32 maxLinearVel;
        maxLinearVel.load<1>(&mp->m_maxLinearSpeed);
        if (!linVelSqrd.isLessEqual(maxLinearVel * maxLinearVel))
        {
            linVel.zeroIfTrue(linVel.notEqual(linVel));
            linVel.setClampedToMaxLength(linVel, maxLinearVel);
        }

        hkSimdFloat32 maxAngularVel;
        maxAngularVel.load<1>(&mp->m_maxAngularSpeed);
        hkSimdFloat32 angSpeedLimit;
        angSpeedLimit.setFromHalf(sumVels->m_angularSpeedLimit);
        maxAngularVel.setMin(maxAngularVel, angSpeedLimit);
        if (!angVel.lengthSquared<3>().isLessEqual(maxAngularVel * maxAngularVel))
        {
            angVel.zeroIfTrue(angVel.notEqual(angVel));
            angVel.setClampedToMaxLength(angVel, maxAngularVel);
        }

        sumLinVel.addMul(linVel, solverInfo.m_integrateVelocityFactor);
        sumAngVel.addMul(angVel, solverInfo.m_integrateVelocityFactor);
        sumVels->setVelocity(sumLinVel, sumAngVel);

        hkSimdFloat32 gravityFactor;
        gravityFactor.load<1>(&mp->m_gravityFactor);
        hkVector4f gravity;
        gravity.setMul(gravityFactor, solverInfo.m_globalAccelerationPerSubStep);

        if (tl && tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY, mp->m_flags.get()))
        {
            hknpModifierManager* gravityManager = tl->m_modifierManager;
            int uniqueIterator = 0;
            do
            {
                if (gravityManager->m_modifiersPerFunction[hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY].m_entries[uniqueIterator].m_enablingFlags.get() & mp->m_flags.get())
                {
                    hknpModifier* modifier = gravityManager->m_modifiersPerFunction[hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY].m_entries[uniqueIterator].m_modifier;
                    modifier->modifyMotionGravity(*tl, sumVels->getOriginalMotionId(), gravity);
                }
            } while (++uniqueIterator < gravityManager->m_modifiersPerFunction[hknpModifier::FUNCTION_MODIFY_MOTION_GRAVITY].m_numModifiers);
        }

        sumLinVel.add(linVel);
        angVel.add(sumAngVel);
        sumLinVel.add(gravity);
        solverVels->setVelocity(sumLinVel, angVel);

        ++solverVels;
        ++sumVels;
    }
}
}   // namespace f4m_1419996f0

// @f4 0x141999ae0
namespace f4m_141999ae0 {
void FUN_14199bb80(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h,
                   void* i, void* j, void* k, int32_t l, int32_t m);

// Forwards all its arguments.  src: reasoned name
void FUN_141999ae0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h,
                   void* i, void* j, void* k, int32_t l, int32_t m)
{
    FUN_14199bb80(a, b, c, d, e, f, g, h, i, j, k, l, m);
}
}   // namespace f4m_141999ae0
