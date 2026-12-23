// src/f4staging/f4blk_141920000_6_o2_mhkdisablemathconstructors-hkmasktocmpfdat142dd4fd0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dd4fd0
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x1419262a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1419262a0 {
// src: PC_PDB_2019 0x1419262a0 (hknpMxContactSolverSetup::buildContactJacobianForSingleManifold<3>)
// src: Adapted from the existing project checkpoint for this template specialization.
// src: kit header hknpSolverInfo.h (includes hkPlanarPrelude.h); Havok 2014.1.0 SDK (hkMonitorStream.h, hkMonitorStream.inl)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_MASKTOCMP_F
#define HK_MASKTOCMP_F DAT_142dd4fd0
#endif

extern const hkFloat32 DAT_143833eb0[];

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK hkMonitorStream.h, hkMonitorStream.inl
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = static_cast<hkUint32>(ticks);
        }
    };

    __forceinline static hkMonitorStream& getInstance()
    {
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

namespace hkBlockStreamBase { struct Block; }
struct hknpBodyIdBaseDiscriminant {};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdBaseDiscriminant {};
struct hknpMaterialIdBaseDiscriminant {};
struct hknpSolverIdDiscriminant {};

class hknpShape;
class hknpModifierManager;

// src: PC_PDB_2019
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(InvalidValue) {}
    explicit __forceinline hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
};

struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    explicit __forceinline hknpMotionId(int value) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(value) {}
};

struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
    __forceinline hknpMotionPropertiesId() {}
    explicit __forceinline hknpMotionPropertiesId(int value) : hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>(value) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    __forceinline hknpMaterialId() {}
    explicit __forceinline hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};

struct hknpCollisionFlags : public hkFlags<void, int> {};
struct hkPackedUnitVector8 { unsigned int m_packed; };

namespace hkcdGsk
{
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };
}

class hknpBodyQuality
{
public:
    enum FlagsEnum {};
    int m_priority;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_supportedFlags;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

struct hknpCollisionCacheType { enum Enum {}; };

struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;
    unsigned char m_sizeDiv16;
    __declspec(align(2)) unsigned char m_scratch[2];
    unsigned short m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hknpManifoldCollisionCache;

struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;
    unsigned char m_propertyKeysUsed;
    hknpMaterialId m_shapeBmaterialId;
    unsigned int m_propertyOffsets;
    hkPackedUnitVector8 m_separatingNormal;

    __forceinline hknpManifoldCollisionCache* promoteTo(int maxNumPoints);
};

struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};
    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

struct hknpContactPointSolverProperties
{
    float m_impulsesAppliedBuffer[4];
    float m_distanceOffset[4];
    float m_prevFrameRhs[4];

    static __forceinline int getSizeOfBuffer(int numPoints)
    {
        return ((numPoints + 3) & ~3) * static_cast<int>(sizeof(float));
    }

    __forceinline float* getImpulsesApplied()
    {
        return m_impulsesAppliedBuffer;
    }

    __forceinline float* getDistanceOffsets(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints));
    }

    __forceinline float* getPrevFrameRhss(int numPoints)
    {
        return hkAddByteOffset(m_impulsesAppliedBuffer, getSizeOfBuffer(numPoints) * 2);
    }
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    hkBlockStreamBase::Block* m_contactJacobianBlock;
    unsigned short m_contactJacobianOffset;
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    hkHalf m_restitution;
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char m_numContactPoints;
    __declspec(align(4)) unsigned char m_scratch2[4];
    hkVector4f m_integratedFrictionRhs;

    __forceinline int getPropertiesBufferOffset() const
    {
        return m_scratch[1] << 4;
    }

    __forceinline int getPropertyOffset(unsigned char key) const
    {
        int index = (m_propertyOffsets >> (key * 4)) & 0xf;
        return index * 4;
    }

    __forceinline int getModifierPropertiesSize() const
    {
        int isFull = m_propertyKeysUsed & 1;
        int sizeIfNotFull = (getPropertyOffset(0) + 15) & ~15;
        return isFull * 64 + (1 - isFull) * sizeIfNotFull;
    }

    __forceinline hknpContactPointSolverProperties* getSolverProperties() const
    {
        return hkAddByteOffset(
            reinterpret_cast<hknpContactPointSolverProperties*>(const_cast<hknpManifoldCollisionCache*>(this)),
            getPropertiesBufferOffset() + getModifierPropertiesSize());
    }

    __forceinline float* getImpulsesApplied() const
    {
        return getSolverProperties()->getImpulsesApplied();
    }

    __forceinline float* getDistanceOffsets() const
    {
        return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
    }

    __forceinline float* getPrevFrameRhss() const
    {
        return getSolverProperties()->getPrevFrameRhss(m_numContactPoints);
    }
};

__forceinline hknpManifoldCollisionCache* hknpGskCollisionCache::promoteTo(int maxNumPoints)
{
    (void)maxNumPoints;
    hknpManifoldCollisionCache* cache = static_cast<hknpManifoldCollisionCache*>(this);
    m_sizeDiv16 = sizeof(hknpManifoldCollisionCache) / 16;
    hkString::memClear16(reinterpret_cast<char*>(this) + sizeof(hknpGskCollisionCache), 7);
    cache->m_fractionOfClippedImpulseToApply = 0xff;
    m_scratch[1] = sizeof(hknpManifoldCollisionCache) / 16;
    m_propertyOffsets = 0xaaa00;
    cache->m_maxImpulse.setMax();
    return cache;
}

class hknpMaterial
{
public:
    const char* m_name;
    unsigned int m_isExclusive;
    hknpCollisionFlags m_flags;
    unsigned char pad_0010[0x40];
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    unsigned char m_aabb[0x10];
    hknpBodyId m_id;
    unsigned char pad_0064[0x2c];
};

struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];

    __forceinline hkSimdFloat32 getDistance(int i) const
    {
        hkSimdFloat32 r;
        r.load<1>(&m_distances[i]);
        return r;
    }

    __forceinline hkSimdFloat32 getMinimumDistance() const
    {
        return hkSimdFloat32::fromFloat(m_minimumDistance);
    }
};

struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType {};
};

template <int P>
struct hknpPaddedManifold : public hknpManifoldBase
{
    hkVector4f m_gskPosition;
    hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char m_useIncreasedIterations;
    unsigned char m_isNewSurface;
    unsigned char m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned int m_shapeKeyA;
    unsigned int m_shapeKeyB;
    hknpManifoldCollisionCache* m_collisionCache;
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA;
    hkVector4f m_invInertiaAndMassFactorB;
};

struct hknpManifold : public hknpPaddedManifold<0> {};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
    __forceinline void getInverseInertiaLocal(hkVector4f& out) const
    {
        out.load<4>(m_inverseInertia);
    }
};

struct hknpCdBodyBase
{
    const hknpBody* m_body;
    const hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;
    const hkTransformf* m_transform;
};

class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;

    __forceinline const hkVector4f* linearVelocity() const
    {
        return reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getLinearVelocity(hkVector4f& out) const
    {
        out = *reinterpret_cast<const hkVector4f*>(m_linearVelocity);
    }
    __forceinline void getAngularVelocity(hkVector4f& out) const
    {
        out.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        out.zeroComponent<3>();
    }
};

struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    unsigned char pad_0028[8];
    hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

struct hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned char m_padding[1];
        hknpCollisionFlags m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    template <int N>
    struct ContactPointData
    {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N];
        float m_rhs[N];
        unsigned char pad_0018[8];
    };
};

template <int N>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    unsigned char pad_0038[8];
    float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[N];

    template <int M>
    __forceinline void packManifoldAngular(int manifoldIdx, int contactIdx, const hkMxVector<M>& angular0, const hkMxVector<M>& angular1)
    {
        hkMxHalf8<M> packedAngularJac;
        packedAngularJac.pack(angular0, angular1);
        packedAngularJac.template scatter<sizeof(hknpContactJacobianTypes::ContactPointData<N>)>(m_contactPointData[contactIdx].m_angular[manifoldIdx]);
    }

    __forceinline void unpackManifoldAngular(int manifoldIdx, hkMxVector<4>* angular0, hkMxVector<4>* angular1) const
    {
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[0].m_angular[manifoldIdx], &angular0->m_vec.v[0], &angular1->m_vec.v[0]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[1].m_angular[manifoldIdx], &angular0->m_vec.v[1], &angular1->m_vec.v[1]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[2].m_angular[manifoldIdx], &angular0->m_vec.v[2], &angular1->m_vec.v[2]);
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(m_contactPointData[3].m_angular[manifoldIdx], &angular0->m_vec.v[3], &angular1->m_vec.v[3]);
    }
};

typedef hknpMxContactJacobianBase<1> hknpContactJacobian;

class hknpSimulationThreadContext
{
public:
    unsigned char pad_0000[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
};

class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_MANIFOLD_CREATED_OR_DESTROYED = 0,
        FUNCTION_MANIFOLD_PROCESS = 1,
        FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2,
        FUNCTION_MAX = 10
    };

    virtual ~hknpModifier();
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void postContactJacobianSetup(
        const hknpSimulationThreadContext&,
        const hknpSolverInfo&,
        const hknpCdBodyBase&,
        const hknpCdBodyBase&,
        const hknpManifoldCollisionCache*,
        const hknpManifold*,
        hknpContactJacobian*,
        int);
};

class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };

    ModifierEntries m_modifiersPerFunction[10];
    unsigned char pad_0550[0xa0];
    hknpCollisionFlags m_globalBodyFlags;
    unsigned char m_globalBodyFlagCounts[32];

    __forceinline unsigned int isFunctionRegistered(hknpModifier::FunctionType fn, hknpCollisionFlags flags) const
    {
        return static_cast<unsigned int>(m_modifiersPerFunction[fn].m_allEnablingFlags & flags.get());
    }

    __forceinline hknpCollisionFlags getCombinedBodyFlagsSafe(const hknpCdBodyBase& a, const hknpCdBodyBase& b) const
    {
        const int fA = a.m_body ? a.m_body->m_flags.get() : 0;
        const int fB = b.m_body ? b.m_body->m_flags.get() : 0;
        const int mA = a.m_material ? a.m_material->m_flags.get() : 0;
        const int mB = b.m_material ? b.m_material->m_flags.get() : 0;
        hknpCollisionFlags out;
        out.setAll(m_globalBodyFlags.get() | fA | fB | mA | mB);
        return out;
    }
};

struct hknpSpaceSplitter
{
    static __forceinline unsigned char isLinkFlipped(unsigned char cellIndexA, unsigned char cellIndexB)
    {
        return static_cast<unsigned char>(static_cast<unsigned int>(static_cast<int>(cellIndexB) - static_cast<int>(cellIndexA)) >> 31);
    }
};

namespace
{
    struct AngFrictionTempStruct
    {
        hkVector4f m_friction0cross0;
        hkVector4f m_friction1cross0;
        hkVector4f m_normal0;
        hkVector4f m_friction0cross1;
        hkVector4f m_friction1cross1;
        hkVector4f m_normal1;
    };
}

class hknpMxContactSolverSetup
{
public:
    struct BuildConfig
    {
        hkRotationf m_wRmotionA;
        hkRotationf m_wRmotionB;
        unsigned int m_mergeFriction;
        int m_numPoints;
        float m_previousImpulses;
        hkVector4f m_contactAvgPosition;
        hkVector4f m_contactAvgNormal;
        hkVector4f m_M2;

        __forceinline void _resetAvgPoint()
        {
            m_numPoints = 1;
            m_previousImpulses = 0.0f;
            m_contactAvgPosition.setZero();
            m_M2.setZero();
            m_contactAvgNormal.setZero();
        }
    };

    template <int MODE>
    static __forceinline void _buildContactJacobianForSingleManifold(
        const hknpSimulationThreadContext* tl,
        const hknpSolverInfo& solverInfo,
        const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
        const hknpManifold* manifold,
        BuildConfig* __restrict buildConfig,
        const hknpCdBodyBase& cdBodyA,
        const hknpSolverSumVelocity* solverSumVelAStream,
        const hknpCdBodyBase& cdBodyB,
        const hknpSolverSumVelocity* solverSumVelBStream,
        hknpMxContactJacobianBase<1>* __restrict mxJacobian,
        hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
        int indexOfManifoldInJacobian);

    template <int MODE>
    static void buildContactJacobianForSingleManifold(
        const hknpSimulationThreadContext* tl,
        const hknpSolverInfo& solverInfo,
        const hknpManifoldCollisionCache* collisionCache,
        const hknpManifold* manifold,
        BuildConfig* __restrict buildConfig,
        const hknpCdBody& cdBodyA,
        const hknpSolverSumVelocity* solverSumVelAStream,
        const hknpCdBody& cdBodyB,
        const hknpSolverSumVelocity* solverSumVelBStream,
        hknpMxContactJacobianBase<1>* __restrict mxJacobian,
        hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
        int indexOfManifoldInJacobian);
};

// src: PC_PDB_2019 0x14191f7e0 (hknpMxContactSolverSetup.inl)
extern void hknpCalculateCorrectedDistances(
    const hkVector4f& velocities,
    const hkVector4f& distance,
    hkVector4f& distanceOffset,
    hkVector4f& prevFrameRhs,
    const hknpSolverInfo* solverInfo,
    int addToPrevFrameRhs);

// src: PC_PDB_2019 0x14191f8f0 (hknpMxContactSolverSetup.inl)
template <int NUM_POINTS, int MODE>
static __forceinline void hknpContactSolverSetup_setRhsSubLastVelocity(
    const hkVector4f& linear0,
    const hkMxVectorf<NUM_POINTS>& angular0,
    const hkMxVectorf<NUM_POINTS>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkVector4f c;
    c.setSub(mALastLinearVelocity, mBLastLinearVelocity);
    hkMxSingle<NUM_POINTS> aLast; aLast.setVector(mALastAngularVelocity);
    hkMxSingle<NUM_POINTS> bLast; bLast.setVector(mBLastAngularVelocity);
    hkMxVector<NUM_POINTS> b;
    b.setMul(angular1, bLast);
    hkMxVector<NUM_POINTS> a;
    a.setAddMul(b, angular0, aLast);
    hkMxSingle<NUM_POINTS> sc; sc.setVector(c);
    hkMxSingle<NUM_POINTS> l0; l0.setVector(linear0);
    a.addMul(l0, sc);
    hkVector4f vel;
    a.template horizontalAdd<3>(vel);
    updatedRhs.setAdd(rhs, vel);
}

// src: PC_PDB_2019 0x14191f9e0, 0x141920040, 0x141920850, 0x141920eb0 (hknpMxContactSolverSetup.inl)
template <int MODE>
static __forceinline void hknpContactSolverSetup_buildFrictionJacobian(
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    char* manifoldCacheBuffer,
    const hknpMxContactSolverSetup::BuildConfig& buildConfig,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* mxJacobianOnPpu,
    int indexOfManifoldInJacobian,
    const hknpMotion& motionA,
    const hknpMotion& motionB,
    const hkVector4f& avgPosition,
    const hkVector4f& avgNormalInWorld,
    const hkSimdFloat32& contactRadius,
    const hkSimdFloat32& previousNormalImpulse)
{
    (void)mxJacobianOnPpu;
    (void)indexOfManifoldInJacobian;
    (void)previousNormalImpulse;

    hkVector4f friction0Lin0;
    hkVector4f friction1Lin0;
    hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(avgNormalInWorld, friction0Lin0, friction1Lin0);

    hknpContactFrictionJacobian* fj = &mxJacobian->m_friction[0];
    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;

    hkVector4f sumInvInertia;
    hkVector4f invInertiaB;
    motionA.getInverseInertiaLocal(sumInvInertia);
    motionB.getInverseInertiaLocal(invInertiaB);

    hkSimdFloat32 maxFrictionImpulse;
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            hkSimdFloat32 frictionRhsMultiplier;
            frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
            hkSimdFloat32 friction;
            friction.load<1>(&manifoldCache->m_friction);
            hkSimdFloat32 extraStatic;
            extraStatic.load<1>(&manifoldCache->m_staticFrictionExtra);
            friction.addMul(extraStatic, frictionRhsMultiplier);
            hkSimdFloat32 prevImpulsePerStep = hkSimdFloat32::fromFloat(solverInfo.m_invNumSteps) * hkSimdFloat32::fromFloat(solverInfo.m_invNumMicroSteps) * previousNormalImpulse;
            friction.mul(prevImpulsePerStep);
            maxFrictionImpulse = friction;
        }
        else
        {
            maxFrictionImpulse.setZero();
        }
    }
    else
    {
        hkVector4f invInertia;
        invInertia.setAdd(sumInvInertia, invInertiaB);
        hkSimdFloat32 effMass;
        effMass.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(invInertia.getW());
        hkSimdFloat32 accPerSubStep;
        accPerSubStep.load<1>(&solverInfo.m_nominalGravityLength);
        accPerSubStep = accPerSubStep * solverInfo.m_subStepDeltaTime;
        hkSimdFloat32 friction;
        if (cdCacheForFrictionAndRestitutionOnly)
        {
            friction.load<1>(&cdCacheForFrictionAndRestitutionOnly->m_friction);
        }
        else
        {
            friction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        }
        maxFrictionImpulse = friction * (accPerSubStep * effMass);
        manifoldCache = reinterpret_cast<hknpManifoldCollisionCache*>(manifoldCacheBuffer);
    }

    maxFrictionImpulse.store<1>(&fj->m_maxFrictionImpulse[0]);

    const hkSimdFloat32 minDistance = manifold->getMinimumDistance();
    hkVector4f comA;
    hkVector4f comB;
    comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
    comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
    hkVector4f massCenterRelative0;
    massCenterRelative0.setSub(avgPosition, comA);
    massCenterRelative0.addMul(manifold->m_normal, minDistance);
    hkVector4f massCenterRelative1;
    massCenterRelative1.setSub(avgPosition, comB);

    contactRadius.store<1>(&fj->m_frictionRadius[0]);

    AngFrictionTempStruct frictionTorqueDirections;
    frictionTorqueDirections.m_friction0cross0.setCross(massCenterRelative0, friction0Lin0);
    frictionTorqueDirections.m_friction1cross0.setCross(massCenterRelative0, friction1Lin0);
    frictionTorqueDirections.m_normal0 = avgNormalInWorld;
    frictionTorqueDirections.m_friction0cross1.setCross(friction0Lin0, massCenterRelative1);
    frictionTorqueDirections.m_friction1cross1.setCross(friction1Lin0, massCenterRelative1);
    frictionTorqueDirections.m_normal1.setNeg<4>(avgNormalInWorld);

    hkMxVector<3> frictionTorqueDirsA;
    hkMxVector<3> frictionTorqueDirsB;
    frictionTorqueDirsA.moveLoad(&frictionTorqueDirections.m_friction0cross0);
    frictionTorqueDirsB.moveLoad(&frictionTorqueDirections.m_friction0cross1);
    hkMxVector<3> angA;
    hkMxVector<3> angB;
    hkMxVectorUtil::rotateInverseDirection(
        reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionA),
        frictionTorqueDirsA,
        angA);
    hkMxVectorUtil::rotateInverseDirection(
        reinterpret_cast<const hkMxTransformf&>(buildConfig.m_wRmotionB),
        frictionTorqueDirsB,
        angB);

    angA.zeroComponent<3>();
    angB.zeroComponent<3>();

    hkMxHalf8<3> frictionAng;
    frictionAng.pack(angA, angB);
    frictionAng.scatter<16>(fj->m_friction0Ang01);

    mxJacobian->m_manifoldData[0].m_frictionEnabled = 1;
    hkHalf8Util::pack<HK_ROUND_TRUNCATE, HK_IO_SIMD_ALIGNED>(friction0Lin0, friction1Lin0, fj->m_friction01Lin0);

    hkMxVector<3> frictionAngA;
    hkMxVector<3> frictionAngB;
    frictionAngA.setMul(angA, angA);
    frictionAngB.setMul(angB, angB);
    hkMxSingle<3> iia; iia.setVector(sumInvInertia);
    hkMxSingle<3> iib; iib.setVector(invInertiaB);
    frictionAngA.mul(iia);
    frictionAngB.mul(iib);
    frictionAngA.add(frictionAngB);

    sumInvInertia.setAdd(sumInvInertia, invInertiaB);
    hkVector4f t;
    frictionAngA.getVector<0>(t); t.setW(sumInvInertia); frictionAngA.setVector<0>(t);
    frictionAngA.getVector<1>(t); t.setW(sumInvInertia); frictionAngA.setVector<1>(t);
    frictionAngA.getVector<2>(t); t.zeroComponent<3>(); t.mul(contactRadius); frictionAngA.setVector<2>(t);

    hkVector4f jacDiag;
    frictionAngA.horizontalAdd<4>(jacDiag);
    jacDiag.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());

    hkVector4f frictionEffMass;
    frictionEffMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacDiag);

    hkVector4f frictionRhs = manifoldCache->m_integratedFrictionRhs;
    hkSimdFloat32 frictionAngularRhs = frictionRhs.getComponent<3>();

    hkVector4f prevStepAngularVelocityInWorldA;
    hkVector4f prevStepAngularVelocityInWorldB;
    hkSimdFloat32 frictionRhsMultiplier;
    if (MODE == 0)
    {
        prevStepAngularVelocityInWorldA._setRotatedDir(buildConfig.m_wRmotionA, motionA.m_previousStepAngularVelocity);
        prevStepAngularVelocityInWorldB._setRotatedDir(buildConfig.m_wRmotionB, motionB.m_previousStepAngularVelocity);
        hkVector4f deltaRhs;
        deltaRhs.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        hkVector4f deltaRhsA;
        deltaRhsA.setCross(prevStepAngularVelocityInWorldA, massCenterRelative0);
        hkVector4f deltaRhsB;
        deltaRhsB.setCross(prevStepAngularVelocityInWorldB, massCenterRelative1);
        deltaRhs.add(deltaRhsA);
        deltaRhs.sub(deltaRhsB);
        frictionRhs.addMul(deltaRhs, solverInfo.m_deltaTime);
        frictionRhsMultiplier.setFromHalf(manifoldCache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
        frictionRhs.mul(frictionRhsMultiplier);
    }

    frictionRhs.subMul(avgNormalInWorld, frictionRhs.dot<3>(avgNormalInWorld));
    const hkSimdFloat32 frictionRhsForSolver0 = frictionRhs.dot<3>(friction0Lin0) * solverInfo.m_frictionRhsFactor;
    const hkSimdFloat32 frictionRhsForSolver1 = frictionRhs.dot<3>(friction1Lin0) * solverInfo.m_frictionRhsFactor;

    if (MODE == 0)
    {
        hkVector4f diffAngularVelocity;
        diffAngularVelocity.setSub(prevStepAngularVelocityInWorldA, prevStepAngularVelocityInWorldB);
        frictionAngularRhs = frictionAngularRhs + diffAngularVelocity.dot<3>(avgNormalInWorld) * solverInfo.m_deltaTime;
        frictionAngularRhs.mul(frictionRhsMultiplier);
        frictionRhs.setXYZ_W(frictionRhs, frictionAngularRhs);
    }
    const hkSimdFloat32 frictionRhsForSolver2 = frictionAngularRhs * solverInfo.m_frictionRhsFactor;

    frictionEffMass.store<3>(fj->m_frictionEffMass);
    frictionRhsForSolver0.store<1>(&fj->m_frictionRhs[0]);
    frictionRhsForSolver1.store<1>(&fj->m_frictionRhs[1]);
    frictionRhsForSolver2.store<1>(&fj->m_frictionRhs[2]);

    if (MODE == 0)
    {
        manifoldCache->m_integratedFrictionRhs = frictionRhs;
    }
}

template <int MODE>
__forceinline void hknpMxContactSolverSetup::_buildContactJacobianForSingleManifold(
    const hknpSimulationThreadContext* tl,
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* cdCacheForFrictionAndRestitutionOnly,
    const hknpManifold* manifold,
    BuildConfig* __restrict buildConfig,
    const hknpCdBodyBase& cdBodyA,
    const hknpSolverSumVelocity* solverSumVelAStream,
    const hknpCdBodyBase& cdBodyB,
    const hknpSolverSumVelocity* solverSumVelBStream,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
    int indexOfManifoldInJacobian)
{
    (void)tl;
    (void)cdCacheForFrictionAndRestitutionOnly;
    (void)solverSumVelAStream;
    (void)solverSumVelBStream;
    (void)mxJacobianOnPpu;
    (void)indexOfManifoldInJacobian;

    const int numPoints = manifold->m_numPoints;
    if (numPoints == 0)
    {
        return;
    }

    hknpContactJacobianTypes::HeaderData* __restrict header = &mxJacobian->m_manifoldData[0];

    hknpManifoldCollisionCache* manifoldCache = manifold->m_collisionCache;
    __declspec(align(16)) char manifoldCacheBuffer[192];
    if (manifoldCache)
    {
        if (MODE == 0)
        {
            header->m_collisionCacheInMainMemory = manifold->m_collisionCacheInMainMemory;
            manifoldCache->m_manifoldSolverInfo.m_manifoldIndex = 0;
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            hkSimdFloat32 maxImpulse;
            maxImpulse.setFromHalf(manifoldCache->m_maxImpulse);
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header->m_fractionOfClippedImpulseToApply = manifoldCache->m_fractionOfClippedImpulseToApply;
        }
        else if (MODE == 1)
        {
            header->m_collisionCacheInMainMemory = 0;
        }
    }
    else
    {
        hkString::memSet16<192>(manifoldCacheBuffer, &hkVector4f::getZero());
        manifoldCache = reinterpret_cast<hknpGskCollisionCache*>(manifoldCacheBuffer)->promoteTo(4);
        if (MODE == 0 || MODE == 1)
        {
            hkSimdFloat32 maxImpulse;
            unsigned char fractionOfClippedImpulseToApply;
            if (cdCacheForFrictionAndRestitutionOnly)
            {
                maxImpulse.setFromHalf(cdCacheForFrictionAndRestitutionOnly->m_maxImpulse);
                fractionOfClippedImpulseToApply = cdCacheForFrictionAndRestitutionOnly->m_fractionOfClippedImpulseToApply;
            }
            else
            {
                maxImpulse = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
                fractionOfClippedImpulseToApply = 0xff;
            }
            hkVector4f averageFactor;
            averageFactor.setSub(manifold->m_invInertiaAndMassFactorA, manifold->m_invInertiaAndMassFactorB);
            hkSimdFloat32 massChangerData = averageFactor.getComponent<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            maxImpulse.store<1>(&mxJacobian->m_maxImpulsePerStep[0]);
            header->m_fractionOfClippedImpulseToApply = fractionOfClippedImpulseToApply;
            massChangerData.store<1>(&mxJacobian->m_massChangerData[0]);
            header->m_collisionCacheInMainMemory = 0;
        }
    }

    hkVector4f normalInWorld = manifold->m_normal;
    mxJacobian->m_useIncreasedIterations |= manifold->m_useIncreasedIterations;

    const hknpMotion& motionA = *cdBodyA.m_motion;
    const hknpMotion& motionB = *cdBodyB.m_motion;

    hkVector4f invInertiaA;
    hkVector4f invInertiaB;
    motionA.getInverseInertiaLocal(invInertiaA);
    motionB.getInverseInertiaLocal(invInertiaB);
    invInertiaA.mul(manifold->m_invInertiaAndMassFactorA);
    invInertiaB.mul(manifold->m_invInertiaAndMassFactorB);

    const hkUint8 maxNum = hkMath::max2(mxJacobian->m_maxNumContactPoints, static_cast<hkUint8>(numPoints));
    header->m_numContactPoints = static_cast<hkUint8>(numPoints);
    mxJacobian->m_maxNumContactPoints = maxNum;

    if (MODE == 0 || MODE == 1)
    {
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdA = motionA.m_solverId;
        const hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> solverIdB = motionB.m_solverId;
        const hknpBodyId bodyIndexA = cdBodyA.m_body ? cdBodyA.m_body->m_id : hknpBodyId();
        const unsigned char cellIndexA = motionA.m_cellIndex;
        const unsigned char cellIndexB = motionB.m_cellIndex;
        header->m_solverVelIdA = solverIdA.value();
        header->m_solverVelIdB = solverIdB.value();
        header->m_bodyIdA = bodyIndexA;
        header->m_bodyIdB = cdBodyB.m_body ? cdBodyB.m_body->m_id : hknpBodyId();
        header->m_cellIndexA = cellIndexA;
        header->m_cellIndexB = cellIndexB;
        header->m_shapeKeyA = manifold->m_shapeKeyA;
        header->m_shapeKeyB = manifold->m_shapeKeyB;
        header->m_isLinkFlipped = hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB);
    }

    {
        hkVector4f comA;
        comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
        hkVector4f pos0minusCom;
        pos0minusCom.setSub(manifold->m_positions[0], comA);
        pos0minusCom.dot<3>(manifold->m_normal).store<1>(&header->m_contactPointMinusComA_DotNormal);
        mxJacobian->m_linear0[0] = normalInWorld;
    }

    hkSimdFloat32 contactRadius;
    if (MODE != 3)
    {
        contactRadius.setZero();
    }

    hkVector4f deltaRhsLinOnly;
    if (MODE == 0)
    {
        hkVector4f deltaLin;
        deltaLin.setSub(motionA.m_previousStepLinearVelocity, motionB.m_previousStepLinearVelocity);
        deltaRhsLinOnly.setAll(deltaLin.dot<3>(normalInWorld));
    }

    unsigned int delayFriction = 0;
    if (MODE != 3)
    {
        delayFriction = buildConfig->m_mergeFriction;
    }

    hkVector4f jacInvMass;
    hkVector4f deltaRhs;
    {
        hkVector4f comA;
        hkVector4f comB;
        hkMxSingle<1> mxComA;
        hkMxSingle<1> mxComB;
        hkVector4f sumInvInertia;
        hkMxSingle<1> sumi;

        for (int i = 0; i < numPoints; ++i)
        {
            hkMxVector<1> tmpMul;
            tmpMul.moveLoad(&reinterpret_cast<const hkVector4f*>(DAT_143833eb0)[4 - numPoints + i]);
            hkMxSingle<1> nrm;
            nrm.setVector(normalInWorld);
            hkMxVector<1> normalInWorldMx;
            normalInWorldMx.setMul(tmpMul, nrm);

            hkMxVector<1> position;
            position.moveLoad(&manifold->m_positions[i]);

            if (MODE != 3)
            {
                delayFriction &= manifold->getDistance(i).isGreater(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
            }

            hkVector4f posVec;
            position.getVector<0>(posVec);
            hkVector4f normal;
            normalInWorldMx.getVector<0>(normal);

            int num = buildConfig->m_numPoints;
            if (num == 1)
            {
                hkSimdFloat32 prevImp;
                prevImp.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                buildConfig->m_contactAvgPosition = posVec;
                buildConfig->m_numPoints = 2;
                prevImp.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = normal;
            }
            else
            {
                hkSimdFloat32 previousImpulses;
                previousImpulses.load<1>(&buildConfig->m_previousImpulses);
                hkSimdFloat32 previousImpulses2;
                previousImpulses2.load<1>(&manifoldCache->getImpulsesApplied()[i]);
                hkVector4f previousNormal = buildConfig->m_contactAvgNormal;
                const hkVector4f previousPos = buildConfig->m_contactAvgPosition;
                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(num);
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                num++;
                hkVector4f delta_1;
                delta_1.setSub(posVec, previousPos);
                hkVector4f mu;
                mu.setAddMul(previousPos, delta_1, invNum);
                hkVector4f delta;
                delta.setSub(posVec, mu);
                hkVector4f m2;
                m2.setAddMul(buildConfig->m_M2, delta_1, delta);
                previousImpulses.add(previousImpulses2);
                previousNormal.add(normal);

                buildConfig->m_numPoints = num;
                buildConfig->m_contactAvgPosition = mu;
                buildConfig->m_M2 = m2;
                previousImpulses.store<1>(&buildConfig->m_previousImpulses);
                buildConfig->m_contactAvgNormal = previousNormal;
            }

            hkMxVector<1> massCenterRelative0;
            hkMxVector<1> massCenterRelative1;
            hkMxVector<1> cross0;
            hkMxVector<1> cross1;
            hkMxVector<1> angular0;
            hkMxVector<1> angular1;
            comA.setAdd(motionA.getCenterOfMassInWorld(), manifold->m_comAOffset);
            comB.setAdd(motionB.getCenterOfMassInWorld(), manifold->m_comBOffset);
            mxComA.setVector(comA);
            mxComB.setVector(comB);
            massCenterRelative0.setSub(position, mxComA);
            massCenterRelative1.setSub(position, mxComB);
            cross0.setCross(massCenterRelative0, normalInWorldMx);
            cross1.setCross(normalInWorldMx, massCenterRelative1);

            // src: hkPlanarPrelude.h, hkVector4f::_setRotatedInverseDir.
            // Q14: Transpose the three rotation columns. Multiply X and Y before broadcasting Z.
            {
                hkVector4f c0 = buildConfig->m_wRmotionA.getColumn<0>();
                hkVector4f c1 = buildConfig->m_wRmotionA.getColumn<1>();
                hkVector4f c2 = buildConfig->m_wRmotionA.getColumn<2>();
                const hkQuadFloat32 xyLow = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
                const hkQuadFloat32 xyHigh = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
                const hkQuadFloat32 rowZ = _mm_shuffle_ps(xyHigh, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
                c0.m_quad = _mm_movelh_ps(xyLow, c2.m_quad);
                c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, xyLow), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                const hkQuadFloat32 direction = cross0.m_vec.v[0].m_quad;

                const hkQuadFloat32 crossX = _mm_shuffle_ps(direction, direction, _MM_SHUFFLE(0, 0, 0, 0));
                const hkQuadFloat32 crossY = _mm_shuffle_ps(direction, direction, _MM_SHUFFLE(1, 1, 1, 1));
                const hkQuadFloat32 termX = _mm_mul_ps(c0.m_quad, crossX);
                const hkQuadFloat32 termY = _mm_mul_ps(c1.m_quad, crossY);

                const hkQuadFloat32 crossZ = _mm_shuffle_ps(direction, direction, _MM_SHUFFLE(2, 2, 2, 2));
                const hkQuadFloat32 termZ = _mm_mul_ps(rowZ, crossZ);
                angular0.m_vec.v[0].m_quad = _mm_add_ps(_mm_add_ps(termX, termY), termZ);
            }

            hkMxVectorUtil::rotateInverseDirection(reinterpret_cast<const hkMxTransformf&>(buildConfig->m_wRmotionB), cross1, angular1);
            angular0.zeroComponent<3>();
            angular1.zeroComponent<3>();

            if (MODE == 0)
            {
                hkMxSingle<1> lastAng0;
                lastAng0.setVector(motionA.m_previousStepAngularVelocity);
                hkMxSingle<1> lastAng1;
                lastAng1.setVector(motionB.m_previousStepAngularVelocity);
                hkMxVector<1> mulA;
                mulA.setMul(angular0, lastAng0);
                hkMxVector<1> mulB;
                mulB.setMul(angular1, lastAng1);
                mulA.add(mulB);
                hkVector4f drhs;
                mulA.horizontalAdd<3>(drhs);
                drhs.add(deltaRhsLinOnly);
                drhs.store<1>(reinterpret_cast<hkFloat32*>(&deltaRhs) + i);
            }

            mxJacobian->packManifoldAngular(0, i, angular0, angular1);
            hkMxHalf8<1>::reducePrecision(angular0);
            hkMxHalf8<1>::reducePrecision(angular1);

            angular0.mul(angular0);
            angular1.mul(angular1);
            hkMxSingle<1> iia; iia.setVector(invInertiaA);
            hkMxSingle<1> iib; iib.setVector(invInertiaB);
            angular0.mul(iia);
            angular1.mul(iib);
            angular0.add(angular1);
            sumInvInertia.setAdd(invInertiaA, invInertiaB);
            sumi.setVector(sumInvInertia);
            angular0.setW(sumi);

            hkVector4f vInvMass;
            angular0.horizontalAdd<4>(vInvMass);
            vInvMass.store<1>(reinterpret_cast<hkFloat32*>(&jacInvMass) + i);
        }
    }

    hkVector4fComparison numPointsFilter;
    numPointsFilter.set(static_cast<hkVector4ComparisonMask::Mask>(0xf >> (4 - numPoints)));
    hkVector4fComparison ignorePoint;
    ignorePoint.setNot(numPointsFilter);
    ignorePoint.setOr(ignorePoint, jacInvMass.equalZero());

    hkVector4f effMass;
    effMass.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(reinterpret_cast<const hkVector4f&>(solverInfo.m_damping), jacInvMass);
    effMass.zeroIfTrue(ignorePoint);

    effMass.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_effectiveMass[0]);
    effMass.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_effectiveMass[0]);
    effMass.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_effectiveMass[0]);
    effMass.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_effectiveMass[0]);

    hkVector4f distances;
    distances.load<4>(manifold->m_distances);
    if (MODE == 2 || MODE == 3)
    {
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        distances.sub(distanceOffset);
    }
    else if (MODE == 0)
    {
        float* distanceOffsets = manifoldCache->getDistanceOffsets();
        float* prevFrameRhss = manifoldCache->getPrevFrameRhss();
        hkVector4f distanceOffset;
        distanceOffset.load<4>(distanceOffsets);
        hkVector4f prevFrameRhs;
        prevFrameRhs.load<4>(prevFrameRhss);
        const hkVector4f distIn = distances;
        hknpCalculateCorrectedDistances(deltaRhs, distIn, distanceOffset, prevFrameRhs, &solverInfo, manifold->m_isNewSurface != 1);
        distanceOffset.store<4>(distanceOffsets);
        prevFrameRhs.store<4>(prevFrameRhss);
        distances = prevFrameRhs;
    }

    hkVector4f rhs;
    rhs.setMul(-solverInfo.m_rhsFactor, distances);

    if (MODE == 2 || MODE == 3)
    {
        const hknpSolverSumVelocity* solverSumVelA;
        const hknpSolverSumVelocity* solverSumVelB;
        if (!header->m_isLinkFlipped)
        {
            solverSumVelA = &solverSumVelAStream[motionA.m_solverId.value()];
            solverSumVelB = &solverSumVelBStream[motionB.m_solverId.value()];
        }
        else
        {
            solverSumVelA = &solverSumVelBStream[motionA.m_solverId.value()];
            solverSumVelB = &solverSumVelAStream[motionB.m_solverId.value()];
        }

        hkVector4f solverSumVelALin;
        solverSumVelA->getLinearVelocity(solverSumVelALin);
        hkVector4f solverSumVelAAng;
        solverSumVelA->getAngularVelocity(solverSumVelAAng);
        hkVector4f solverSumVelBAng;
        solverSumVelB->getAngularVelocity(solverSumVelBAng);

        hkMxVector<4> angular0Mx;
        hkMxVector<4> angular1Mx;
        mxJacobian->unpackManifoldAngular(0, &angular0Mx, &angular1Mx);

        hknpContactSolverSetup_setRhsSubLastVelocity<4, 1>(
            normalInWorld, angular0Mx, angular1Mx,
            solverSumVelALin, *solverSumVelB->linearVelocity(),
            solverSumVelAAng, solverSumVelBAng,
            rhs, rhs);
    }

    rhs.getComponent<0>().store<1>(&mxJacobian->m_contactPointData[0].m_rhs[0]);
    rhs.getComponent<1>().store<1>(&mxJacobian->m_contactPointData[1].m_rhs[0]);
    rhs.getComponent<2>().store<1>(&mxJacobian->m_contactPointData[2].m_rhs[0]);
    rhs.getComponent<3>().store<1>(&mxJacobian->m_contactPointData[3].m_rhs[0]);

    if (MODE != 3)
    {
        if (manifold->m_manifoldType == 0)
        {
            if (!delayFriction)
            {
                hkVector4f contactAvgPosition = buildConfig->m_contactAvgPosition;
                hkVector4f normal = manifold->m_normal;
                hkSimdFloat32 numPointsSr;
                numPointsSr.setFromInt32(buildConfig->m_numPoints);
                numPointsSr = numPointsSr - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                hkSimdFloat32 invNum;
                invNum.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(numPointsSr);
                hkVector4f variance;
                variance.setMul(buildConfig->m_M2, invNum);
                hkSimdFloat32 contactRadiusSquared = variance.horizontalAdd<3>();
                contactRadius = contactRadiusSquared.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

                hkSimdFloat32 previousNormalImpulse;
                if (MODE == 0)
                {
                    previousNormalImpulse.load<1>(&buildConfig->m_previousImpulses);
                }
                else
                {
                    previousNormalImpulse.setZero();
                }

                hkSimdFloat32 sqrLength = buildConfig->m_contactAvgNormal.lengthSquared<3>();
                hkVector4fComparison isConflictingNormal = sqrLength.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                hkVector4f contactAvgNormal;
                contactAvgNormal.setMul(buildConfig->m_contactAvgNormal, sqrLength.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
                contactAvgNormal.setSelect(isConflictingNormal, normal, contactAvgNormal);

                buildConfig->_resetAvgPoint();

                hknpContactSolverSetup_buildFrictionJacobian<MODE>(
                    solverInfo, cdCacheForFrictionAndRestitutionOnly, manifold, manifoldCacheBuffer,
                    *buildConfig, mxJacobian, mxJacobianOnPpu, 0,
                    motionA, motionB, contactAvgPosition, contactAvgNormal, contactRadius, previousNormalImpulse);
            }
        }
        else
        {
            header->m_manifoldType = manifold->m_manifoldType;
            mxJacobian->m_maxImpulsePerStep[0] = 0.0f;
            header->m_fractionOfClippedImpulseToApply = 0xff;
            mxJacobian->m_executeLastIterationOnly |= 1;
        }
    }

    if (MODE == 0 || MODE == 1)
    {
        const hknpCollisionFlags combinedBodyFlags = tl->m_modifierManager->getCombinedBodyFlagsSafe(cdBodyA, cdBodyB);
        header->m_enabledModifiers = combinedBodyFlags;
        if (manifold->m_collisionCache && tl->m_modifierManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, combinedBodyFlags))
        {
            hkMonitorStream& mStream = hkMonitorStream::getInstance();
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StFirePostJacSetup";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
            const hknpModifierManager::ModifierEntries& modifiersPerFunction = tl->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
            for (int uniqueIterator = 0; uniqueIterator < modifiersPerFunction.m_numModifiers; ++uniqueIterator)
            {
                if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & combinedBodyFlags.get())
                {
                    hknpModifier* modifier = modifiersPerFunction.m_entries[uniqueIterator].m_modifier;
                    modifier->postContactJacobianSetup(*tl, solverInfo, cdBodyA, cdBodyB, manifoldCache, manifold, mxJacobian, 0);
                }
            }
            if (mStream.memoryAvailable())
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                h->m_commandAndMonitor = "StBuildJac";
                h->setTime();
                mStream.setEnd(reinterpret_cast<char*>(h + 1));
            }
        }
    }
}

template <int MODE>
void hknpMxContactSolverSetup::buildContactJacobianForSingleManifold(
    const hknpSimulationThreadContext* tl,
    const hknpSolverInfo& solverInfo,
    const hknpManifoldCollisionCache* collisionCache,
    const hknpManifold* manifold,
    BuildConfig* __restrict buildConfig,
    const hknpCdBody& cdBodyA,
    const hknpSolverSumVelocity* solverSumVelAStream,
    const hknpCdBody& cdBodyB,
    const hknpSolverSumVelocity* solverSumVelBStream,
    hknpMxContactJacobianBase<1>* __restrict mxJacobian,
    hknpMxContactJacobianBase<1>* __restrict mxJacobianOnPpu,
    int indexOfManifoldInJacobian)
{
    _buildContactJacobianForSingleManifold<MODE>(
        tl, solverInfo, collisionCache, manifold, buildConfig,
        cdBodyA, solverSumVelAStream, cdBodyB, solverSumVelBStream,
        mxJacobian, mxJacobianOnPpu, indexOfManifoldInJacobian);
}

template void hknpMxContactSolverSetup::buildContactJacobianForSingleManifold<3>(const hknpSimulationThreadContext*, const hknpSolverInfo&, const hknpManifoldCollisionCache*, const hknpManifold*, BuildConfig* __restrict, const hknpCdBody&, const hknpSolverSumVelocity*, const hknpCdBody&, const hknpSolverSumVelocity*, hknpMxContactJacobianBase<1>* __restrict, hknpMxContactJacobianBase<1>* __restrict, int);
}   // namespace f4m_1419262a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
