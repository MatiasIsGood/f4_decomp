// src/f4staging/f4blk_1416b0000_f_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x1416bf3a0
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkPackedUnitVector_m_offset")
namespace f4m_1416bf3a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define hkPackedUnitVector_m_offset DAT_142dc4250

struct hknpManifoldCollisionCache;
struct hkcdManifold4 {
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    hkReal m_distances[4];
    hkVector4f m_positions[4];
    __forceinline hkSimdFloat32 getDistance(int i) const {
        hkSimdFloat32 d;
        d.load<1>(&m_distances[i]);
        return d;
    }
};
struct hknpManifoldBase : hkcdManifold4 {};
template <int PadSize> struct hknpPaddedManifold : hknpManifoldBase {
    hkVector4f m_gskPosition;
    hkUint8 m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const class hknpMaterial* m_materialB;
    hkUint32 m_shapeKeyA, m_shapeKeyB;
    hknpManifoldCollisionCache *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset;
    hkVector4f m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;
};
struct hknpManifold : hknpPaddedManifold<0> {};
struct hknpBodyId : hkHandle<unsigned int, 2147483647, struct hknpBodyIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};
class hknpBody {
public:
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkUint8 reserved50[16];
    hknpBodyId m_id;
    hkUint8 reserved64[44];
};
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647, struct hknpSolverIdDiscriminant> m_solverId;
    hkUint8 reserved30[16];
    hkVector4f m_linearVelocity, m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
    __forceinline bool isStatic() const { return m_solverId.value() == 0; }
};
struct hknpCdBodyBase {
    const hknpBody* m_body;
    const class hknpBodyQuality* m_quality;
    const hknpMotion* m_motion;
    const hknpShape* m_rootShape;
    const hknpMaterial* m_material;
    unsigned int m_shapeKey;
};
struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    hkUint32 m_solverVelIdA, m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpCdBody;
struct hknpCollisionCacheDestructReason { enum Enum {}; };
class hknpModifier {
public:
    struct ManifoldCreatedCallbackInput;
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2, FUNCTION_MAX = 10 };
    virtual ~hknpModifier();
    virtual int getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, ManifoldCreatedCallbackInput*);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBody&, const hknpCdBody&, hknpManifold*);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext&, const hknpModifierSharedData&, const hknpCdBodyBase&, const hknpCdBodyBase&, hknpManifoldCollisionCache*, hknpCollisionCacheDestructReason::Enum);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext&, const hknpSolverInfo&, const hknpCdBodyBase&, const hknpCdBodyBase&, const hknpManifoldCollisionCache*, const hknpManifold*, hknpStreamContactJacobian*, int);
};
class hknpModifierManager {
public:
    struct ModifierEntry {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };
    struct ModifierEntries {
        int m_allEnablingFlags, m_numModifiers;
        ModifierEntry m_entries[8];
    };
    ModifierEntries m_modifiersPerFunction[hknpModifier::FUNCTION_MAX];
    hkUint8 reserved550[0xc8];
};
class hknpSimulationThreadContext {
public:
    hkUint8 reserved00[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkUint8 reserved38[0x3a8];
};
class hkBlockStreamBase {
public:
    class Writer {
    public:
        hkBlockStreamBase* m_blockStream;
        class Block* m_currentBlock;
        int m_currentByteLocation, m_currentBlockNumElems;
        hkUint8 reserved18[16];
        __forceinline void advance(int size) { m_currentByteLocation += size; ++m_currentBlockNumElems; }
    };
};
template <typename T> class hkBlockStream {
public:
    class Writer : public hkBlockStreamBase::Writer {};
};
class hknpCsContactJacWriter : public hkBlockStream<hkUint8>::Writer {
public:
    struct SolveStateInfo {
        int totalBytes, maxNumPoints;
        __forceinline void add(int sizeBytes, int numPoints) {
            totalBytes += sizeBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    } m_solveStateInfo;
};

namespace hknpStreamContactSolverTypes {
struct BuildConfig {
    hkVector4f m_comA, m_comB;
    hkRotationf m_orientA, m_orientB;
    hkSimdFloat32 m_linearRecoveryVel, m_exponentialRecoveryVel;
    hkHalf m_maxImpulse;
    unsigned char m_clipImpulseFraction;
    hkHalf m_friction, m_staticFrictionExtra, m_frictionRhsMultiplier;
    hknpCollisionFlags m_bodyFlags;
    unsigned short m_qualityFlags;
    const hknpModifierManager* m_modManager;
    const hknpSimulationThreadContext* m_tc;
};
struct BuildState {
    struct MergeFriction {
        bool m_enable;
        int m_numSamples;
        float m_sumImpulses;
        hkVector4f m_applNormal, m_applPoint, m_M2;
    } m_mergeFrict;
};
struct ConstraintState {
    hkVector4f m_invInertiaA, m_invInertiaB;
    hkVector4f* m_integratedFrictionRhs;
    hkReal *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
};
struct JacModHdr { unsigned int m_bodyFlags; hkUint8 m_modTypes, m_pad1[11]; };
struct JacModSurfaceVel { hkVector4f m_deltaRhs; };
struct JacModInertiaFactor { hkHalf m_invInertiaFactorA[4], m_invInertiaFactorB[4]; };
struct JacModMfoldData { unsigned int m_shapeKeyA, m_shapeKeyB, m_pad[2]; };
}

class hkp1Lin2AngJacobian {
public:
    hkVector4f m_linear0, m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
    __forceinline void setRHS(hkSimdFloat32Parameter rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setComponent<3>(v); }
};
class hkp2AngJacobian {
public:
    hkVector4f m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setAngularRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setComponent<3>(rhs); }
};

namespace StreamContactSolver {
using namespace hknpStreamContactSolverTypes;
enum JacHeaderType {
    JH_SHIFT_DYNAMIC_STATIC = 0,
    JH_SHIFT_NOT_CONTIG = 1,
    JH_SHIFT_PAIR = 2,
    JH_SHIFT_PURE = 3,
    JH_SHIFT_NOT_BRANCHING = 4,
    JH_DYNAMIC_STATIC = 1,
    JH_NOT_CONTIG = 2,
    JH_PAIR = 4,
    JH_PURE = 8,
    JH_NOT_BRANCHING = 16
};
enum JacHeaderFlags {
    JH_NO_FLAGS = 0,
    JH_IS_LINK_FLIPPED = 1,
    JH_CONVERGE = 2,
    JH_ENABLE_STICKY = 4,
    JH_SURFACE_VELOCITY_DIRTY = 8
};
enum ModifierType { MODIFIER_MASSCHANGER = 1, MODIFIER_SURFACEVEL = 2, MODIFIER_MFOLD_DATA = 0x1c };

struct WriterHelperContig {
    template <typename T>
    __forceinline static T* reserve(void* address, int /*sizeBytes*/) {
        return static_cast<T*>(address);
    }
    template <typename T>
    __forceinline static void advance(void*& address, int sizeBytes) {
        address = hkAddByteOffset(address, sizeBytes);
    }
    template <typename T>
    __forceinline static T* reserveBatch(void* address, int /*num*/) {
        return static_cast<T*>(address);
    }
    template <typename T>
    __forceinline static void advanceBatch(void*& address, int num) {
        address = hkAddByteOffset(address, num * (int)sizeof(T));
    }
    __forceinline static void end(hknpCsContactJacWriter* writer, int fullSize) {
        writer->advance(fullSize);
    }
};

template <int Type> struct WriterHelper;
template <> struct WriterHelper<1> {
    hknpCsContactJacWriter* m_writer;
    void* m_address;
    int m_fullSize;
    template <typename T>
    __forceinline T* reserve(int sizeBytes = sizeof(T)) {
        return WriterHelperContig::reserve<T>(m_address, sizeBytes);
    }
    template <typename T>
    __forceinline void advance(int sizeBytes = sizeof(T)) {
        WriterHelperContig::advance<T>(m_address, sizeBytes);
    }
    template <typename T>
    __forceinline T* reserveBatch(int num) {
        return WriterHelperContig::reserveBatch<T>(m_address, num);
    }
    template <typename T>
    __forceinline void advanceBatch(int num) {
        WriterHelperContig::advanceBatch<T>(m_address, num);
    }
    __forceinline bool isContig() const { return true; }
    __forceinline void end() { WriterHelperContig::end(m_writer, m_fullSize); }
};

struct JacAngular {
    hkVector4f m_angular[2];
    __forceinline void setEffMass(hkSimdFloat32Parameter mass) { m_angular[0].setW(mass); }
    __forceinline void setRhs(hkSimdFloat32Parameter rhs) { m_angular[1].setW(rhs); }
};
struct Jac3dFriction {
    hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
    hkp2AngJacobian m_jacAng;
    hkReal m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};

template <int I> __forceinline hkSimdFloat32 el(hkVector4fParameter v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(hkVector4fParameter v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(hkVector4fParameter v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(hkVector4fParameter v) { return el<2>(v); }
__forceinline hkSimdFloat32 el3(hkVector4fParameter v) { return el<3>(v); }
__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache) {
    return (cache != 0) && clipImpulseMax.isMax();
}

__forceinline hkSimdFloat32 reciprocal(hkSimdFloat32Parameter value) {
    hkSimdFloat32 result;
    result.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(value);
    return result;
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(
    hkVector4fParameter invInertiaA, hkVector4fParameter axisAL,
    hkVector4fParameter invInertiaB, hkVector4fParameter axisBL,
    hkSimdFloat32Parameter effmFactor, hkSimdFloat32* effm)
{
    hkVector4f invEffm;
    invEffm.setMul(axisAL, axisAL);
    invEffm.zeroComponent<3>();
    invEffm.mul(invInertiaA);
    if (!StaticB) {
        hkVector4f invEffmB;
        invEffmB.setMul(axisBL, axisBL);
        invEffmB.zeroComponent<3>();
        invEffmB.mul(invInertiaB);
        invEffm.add(invEffmB);
        if (!AngularOnly) {
            hkVector4f sumMass;
            sumMass.setAdd(invInertiaA, invInertiaB);
            invEffm.setW(sumMass);
        }
    } else {
        if (!AngularOnly) {
            invEffm.setW(invInertiaA);
        }
    }
    if (AngularOnly) {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm.horizontalAdd<3>());
    } else {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm.horizontalAdd<4>());
    }
}

template <int StaticB>
__forceinline void calcLinearJac(
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter position, hkVector4fParameter direction,
    hkSimdFloat32Parameter effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB,
    hkSimdFloat32& jacEffm)
{
    hkVector4f armA, crossA, axisAL;
    armA.setSub(position, comA);
    crossA.setCross(armA, direction);
    axisAL._setRotatedInverseDir(orientA, crossA);
    *jacAngA = axisAL;
    if (!StaticB) {
        hkVector4f armB, crossB, axisBL;
        armB.setSub(position, comB);
        crossB.setCross(direction, armB);
        axisBL._setRotatedInverseDir(orientB, crossB);
        *jacAngB = axisBL;
        calcEffMass<0, 0>(invInertiaA, axisAL, invInertiaB, axisBL, effmFactor, &jacEffm);
    } else {
        jacAngB->setZero();
        hkVector4f dummy;
        calcEffMass<1, 0>(invInertiaA, axisAL, invInertiaB, dummy, effmFactor, &jacEffm);
    }
}

template <int StaticB, typename JacType>
__forceinline void buildPairEffMass(
    hkVector4fParameter invInertiaA, hkVector4fParameter invInertiaB,
    hkSimdFloat32Parameter effmFactor,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    hkVector4f invEffm0A, invEffm1A;
    invEffm0A.setMul(ja0->m_angular[0], ja0->m_angular[0]);
    invEffm1A.setMul(ja1->m_angular[0], ja1->m_angular[0]);
    invEffm0A.zeroComponent<3>();
    invEffm1A.zeroComponent<3>();
    invEffm0A.mul(invInertiaA);
    invEffm1A.mul(invInertiaA);
    if (!StaticB) {
        hkVector4f invEffm0B, invEffm1B;
        invEffm0B.setMul(ja0->m_angular[1], ja0->m_angular[1]);
        invEffm1B.setMul(ja1->m_angular[1], ja1->m_angular[1]);
        invEffm0B.zeroComponent<3>();
        invEffm1B.zeroComponent<3>();
        invEffm0B.mul(invInertiaB);
        invEffm1B.mul(invInertiaB);
        invEffm0A.add(invEffm0B);
        invEffm1A.add(invEffm1B);
        hkVector4f sumMass;
        sumMass.setAdd(invInertiaA, invInertiaB);
        invEffm0A.setW(sumMass);
        invEffm1A.setW(sumMass);
    } else {
        invEffm0A.setW(invInertiaA);
        invEffm1A.setW(invInertiaA);
    }
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm0A.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, invEffm1A.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, typename JacType>
__forceinline void buildPairLinearJac_fromAxes(
    const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkSimdFloat32Parameter effmFactor,
    hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
    hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    if (!StaticB) {
        ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
        ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
    } else {
        ja0->m_angular[1].setZero();
        ja1->m_angular[1].setZero();
    }
    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, typename JacType>
__forceinline void buildPairLinearJac_sameDir(
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter position0, hkVector4fParameter position1,
    hkVector4fParameter direction, hkSimdFloat32Parameter effmFactor,
    JacType* __restrict ja0, JacType* __restrict ja1)
{
    hkVector4f armA0, armA1, axisA0, axisA1;
    armA0.setSub(position0, comA);
    armA1.setSub(position1, comA);
    axisA0.setCross(armA0, direction);
    axisA1.setCross(armA1, direction);
    hkVector4f axisB0, axisB1;
    if (!StaticB) {
        hkVector4f armB0, armB1;
        armB0.setSub(position0, comB);
        armB1.setSub(position1, comB);
        axisB0.setCross(direction, armB0);
        axisB1.setCross(direction, armB1);
    }
    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, axisA0, axisB0, axisA1, axisB1, ja0, ja1);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(
    hkVector4fParameter linVelA, hkVector4fParameter angVelA,
    hkVector4fParameter linVelB, hkVector4fParameter angVelB,
    hkVector4fParameter jacLinA, hkVector4fParameter jacAngA, hkVector4fParameter jacAngB)
{
    hkVector4f ang;
    ang.setMul(angVelA, jacAngA);
    if (!StaticB) {
        hkVector4f angB;
        angB.setMul(angVelB, jacAngB);
        ang.add(angB);
        hkVector4f lin;
        lin.setSub(linVelA, linVelB);
        return lin.dot<3>(jacLinA) + ang.horizontalAdd<3>();
    } else {
        return linVelA.dot<3>(jacLinA) + ang.horizontalAdd<3>();
    }
}

template <typename JacType>
__forceinline void calcLinearRhs(
    const hknpSolverInfo& si, hkUint8 reset,
    hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel,
    hkSimdFloat32Parameter dist, hkSimdFloat32Parameter prevVel, hkSimdFloat32Parameter prevRhs,
    const JacType* ja,
    hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
{
    (void)ja;
    hkSimdFloat32 maxRecov = si.m_unitScale * si.m_deltaTime * linRecovVel;
    hkSimdFloat32 predictedRhs;
    if (!reset) {
        predictedRhs = prevVel * si.m_deltaTime + prevRhs;
    } else {
        predictedRhs = prevRhs;
    }
    hkSimdFloat32 distOffset = *distOffsetInOut;
    hkSimdFloat32 negEps = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (distOffset >= negEps && dist > predictedRhs - maxRecov) {
        *rhsOut = dist;
        return;
    }
    hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 recov;
    if (!reset) {
        recov.setMin(distOffset * expRecovVel, maxRecov);
    } else {
        hkSimdFloat32 tmp;
        tmp.setMin(dist * expRecovVel, maxRecov);
        recov.setMax(zero, tmp);
    }
    hkSimdFloat32 gap = dist - distOffset;
    hkSimdFloat32 minPrevRhs;
    minPrevRhs.setMin(predictedRhs, zero);
    hkSimdFloat32 excess;
    excess.setSub(minPrevRhs, gap);
    hkSimdFloat32 limit = recov * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + maxRecov;
    hkSimdFloat32 correction;
    correction.setSelect(excess.greater(limit), excess, zero);
    hkSimdFloat32 newOffset = distOffset + recov;
    newOffset.sub(correction);
    newOffset.setMax(newOffset, dist - recov);
    newOffset.setMin(newOffset, negEps);
    *distOffsetInOut = newOffset;
    hkSimdFloat32 newRhs;
    newRhs.setSub(gap, recov);
    newRhs.add(correction);
    *rhsOut = newRhs;
}

template <int StaticB, typename JacType>
__forceinline void buildLinearRhs(
    const hknpSolverInfo& si,
    hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
    hkVector4fParameter prevLinVelB, hkVector4fParameter prevAngVelB,
    const hknpManifold& manifold, hkUint8 reset,
    hkSimdFloat32Parameter linRecovVel, hkSimdFloat32Parameter expRecovVel,
    int pi, JacType* __restrict ja,
    float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    hkSimdFloat32 distOffset, prevRhs;
    distOffset.load<1>(&distanceOffsets[pi]);
    prevRhs.load<1>(&prevFrameRhss[pi]);
    hkSimdFloat32 dist = manifold.getDistance(pi);
    hkSimdFloat32 prevVel = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB, manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, dist, prevVel, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}


template <int Merge>
__forceinline bool calcFrictCenter(const hknpManifold* manifold, hkVector4f& applNormal, hkVector4f& applPoint) {
    applNormal = manifold->m_normal;
    applPoint.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i) applPoint.add(manifold->m_positions[i]);
    applPoint.mul(hkSimdFloat32::fromInt32(manifold->m_numPoints).reciprocal());
    return true;
}

template <int StaticB>
__forceinline void calcAngularJac(
    const hkRotationf& orientA, hkVector4fParameter invInertiaA,
    const hkRotationf& orientB, hkVector4fParameter invInertiaB,
    hkVector4fParameter direction, hkSimdFloat32Parameter effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f axisAL, axisBL;
    axisAL._setRotatedInverseDir(orientA, direction);
    *jacAngA = axisAL;
    if (!StaticB) {
        hkVector4f negDir; negDir.setNeg<4>(direction);
        axisBL._setRotatedInverseDir(orientB, negDir);
        *jacAngB = axisBL;
    } else {
        jacAngB->setZero();
    }
    calcEffMass<StaticB, 1>(invInertiaA, axisAL, invInertiaB, axisBL, effmFactor, &jacEffm);
}


template <int StaticB>
__forceinline void calcEffMassBlock2D(
    hkVector4fParameter invInertiaA, const hkp1Lin2AngJacobian& jacA,
    hkVector4fParameter invInertiaB, const hkp1Lin2AngJacobian& jacB,
    hkSimdFloat32Parameter effmFactor,
    hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
{
    (void)invInertiaB;
    struct Internal {
        static __forceinline hkSimdFloat32 calcNonDiag(hkVector4fParameter invInA, const hkp1Lin2AngJacobian& jA, const hkp1Lin2AngJacobian& jB) {
            hkVector4f invMassA; invMassA.setBroadcast<3>(invInA);
            hkVector4f lin; lin.setMul(jA.m_linear0, jB.m_linear0);
            hkVector4f linTerm; linTerm.setMul(invMassA, lin);
            hkVector4f a = jA.m_angular[0], b = jB.m_angular[0]; hkVector4f ang; ang.setMul(b, a);
            ang.mul(invInA);
            linTerm.add(ang);
            return linTerm.horizontalAdd<3>();
        }
    };
    hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, jacA, jacB);
    hkSimdFloat32 diagA = effmFactor * jacA.getEffMassSr().reciprocal();
    hkSimdFloat32 diagB = effmFactor * jacB.getEffMassSr().reciprocal();
    hkSimdFloat32 det = diagA * diagB - nonDiag * nonDiag;
    hkSimdFloat32 invDet; invDet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);
    invA = invDet * diagB;
    invC = invDet * diagA;
    invD = -nonDiag * invDet;
}


template <int StaticB>
__forceinline void calcFrictionRhs(
    const hknpSolverInfo& solverInfo,
    hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter prevLinVelA, hkVector4fParameter prevAngVelA,
    hkVector4fParameter frictPoint, hkVector4fParameter frictNormal,
    hkVector4fParameter frictTan1, hkVector4fParameter frictTan2,
    hkSimdFloat32Parameter frictRhsMultiplier,
    hkVector4f& ioRhsVec, hkVector4f& rhs)
{
    hkVector4f armA; armA.setSub(frictPoint, comA);
    hkVector4f angVelAW; angVelAW._setRotatedDir(orientA, prevAngVelA);
    hkVector4f velA; velA.setCross(angVelAW, armA); velA.add(prevLinVelA);
    hkSimdFloat32 angRhs = el3(ioRhsVec);
    ioRhsVec.addMul(velA, solverInfo.m_deltaTime);
    ioRhsVec.mul(frictRhsMultiplier);
    hkVector4f linRhs; linRhs.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
    hkSimdFloat32 angVelN = angVelAW.dot<3>(frictNormal);
    angRhs = (angRhs + angVelN * solverInfo.m_deltaTime) * frictRhsMultiplier;
    rhs.set(frictTan1.dot<3>(linRhs), frictTan2.dot<3>(linRhs), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    rhs.mul(solverInfo.m_frictionRhsFactor);
    ioRhsVec.setXYZ_W(linRhs, angRhs);
}

__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
                               hkVector4fParameter invInertia, const hknpMotion& motion, float sumImpulses,
                               hkVector4f& integrated, Jac3dFriction& jf) {
    hkVector4f normal, center;
    calcFrictCenter<0>(manifold, normal, center);
    hkVector4f delta; delta.setSub(center, manifold->m_positions[0]);
    hkSimdFloat32 r2 = delta.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    hkSimdFloat32 radius = r2.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
    float friction = bcfg.m_friction.getReal();
    friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
    jf.m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
    jf.m_iterativeFriction = friction;
    radius.store<1>(&jf.m_contactRadius);
    hkp1Lin2AngJacobian& dir0 = jf.m_jacDir0;
    hkp1Lin2AngJacobian& dir1 = jf.m_jacDir1;
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(normal, dir0.m_linear0, dir1.m_linear0);

    hkSimdFloat32 multiplier; multiplier.setFromHalf(bcfg.m_frictionRhsMultiplier);
    hkVector4f rhs;
    calcFrictionRhs<1>(si, bcfg.m_comA, bcfg.m_orientA, motion.m_previousStepLinearVelocity, motion.m_previousStepAngularVelocity,
                       center, normal, dir0.m_linear0, dir1.m_linear0, multiplier, integrated, rhs);

    hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
    hkVector4f arm; arm.setSub(center, bcfg.m_comA);
    arm.addMul(normal, minDist);
    hkVector4f axis0, axis1, dummy;
    axis0.setCross(arm, dir0.m_linear0);
    axis1.setCross(arm, dir1.m_linear0);
    buildPairLinearJac_fromAxes<1>(bcfg.m_orientA, invInertia, bcfg.m_orientB, invInertia, si.m_damping, axis0, dummy, axis1, dummy, &dir0, &dir1);
    dir0.setRHS(el0(rhs));
    dir1.setRHS(el1(rhs));

    hkSimdFloat32 invA, invC, invD;
    calcEffMassBlock2D<1>(invInertia, dir0, invInertia, dir1, si.m_damping, invA, invC, invD);
    dir0.setUserValue(invA);
    dir1.setUserValue(invC);
    invD.store<1>(&jf.m_invJac01);

    hkSimdFloat32 invRad; invRad.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(radius);
    hkSimdFloat32 angularDamping = si.m_damping * invRad;
    hkSimdFloat32 angularMass;
    calcAngularJac<1>(bcfg.m_orientA, invInertia, bcfg.m_orientB, invInertia, normal, angularDamping,
                      &jf.m_jacAng.m_angular[0], &jf.m_jacAng.m_angular[1], angularMass);
    jf.m_jacAng.setEffMass(angularMass);
    jf.m_jacAng.setAngularRhs(el2(rhs));
}

__forceinline void buildModifierData(const hknpManifold* manifold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* hdr) {
    hdr->m_bodyFlags = bodyFlags;
    hdr->m_modTypes = modTypes;
    if (modTypes & MODIFIER_SURFACEVEL) {
        int offset = hdr->m_modTypes ? sizeof(JacModHdr) : 0;
        reinterpret_cast<JacModSurfaceVel*>(hkAddByteOffset(hdr, offset))->m_deltaRhs.setZero();
    }
    if (modTypes & MODIFIER_MASSCHANGER) {
        int offset = (hdr->m_modTypes ? sizeof(JacModHdr) : 0) + ((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0);
        JacModInertiaFactor* factor = reinterpret_cast<JacModInertiaFactor*>(hkAddByteOffset(hdr, offset));
        manifold->m_invInertiaAndMassFactorA.store<4>(factor->m_invInertiaFactorA);
        manifold->m_invInertiaAndMassFactorB.store<4>(factor->m_invInertiaFactorB);
    }
    if (modTypes & MODIFIER_MFOLD_DATA) {
        int offset = (hdr->m_modTypes ? sizeof(JacModHdr) : 0) + ((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(JacModSurfaceVel) : 0) + ((hdr->m_modTypes & MODIFIER_MASSCHANGER) ? sizeof(JacModInertiaFactor) : 0);
        JacModMfoldData* data = reinterpret_cast<JacModMfoldData*>(hkAddByteOffset(hdr, offset));
        data->m_shapeKeyA = manifold->m_shapeKeyA;
        data->m_shapeKeyB = manifold->m_shapeKeyB;
    }
}

template <int StaticB, int Sticky, int Contig>
hknpStreamContactJacobian* buildContact(bool, const hknpSolverInfo&, const hknpManifold*, const BuildConfig&, BuildState&, ConstraintState&, const hknpCdBodyBase&, const hknpCdBodyBase&, hkUint8, hkUint8, hkUint8, float, WriterHelper<Contig>&);
// src: PC_PDB_2019 0x1416bf3a0
template <> hknpStreamContactJacobian* buildContact<1,1,1>(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
        const BuildConfig& bcfg, BuildState&, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
        hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<1>& writer) {
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    writer.m_writer->m_solveStateInfo.add(4 + manifold->m_numPoints * 4, manifold->m_numPoints);
    hknpStreamContactJacobian* __restrict jh = writer.reserve<hknpStreamContactJacobian>();
    int type = runtimePathStaticB ? JH_DYNAMIC_STATIC : 0;
    type |= decidePathPure(bcfg.m_maxImpulse, manifold->m_collisionCache) ? JH_PURE : 0;
    if (!writer.isContig()) type |= JH_NOT_CONTIG;
    jh->m_type = (hkUint8)type;
    jh->m_flags = (isLinkFlipped ? JH_IS_LINK_FLIPPED : 0) | (manifold->m_useIncreasedIterations ? JH_CONVERGE : 0) | JH_ENABLE_STICKY;
    jh->m_numPoints = (hkUint8)manifold->m_numPoints;
    jh->m_frictionType = frictionType;
    jh->m_manifoldCache = manifold->m_collisionCacheInMainMemory;
    const hknpMotion* motionA = bodyA.m_motion;
    const hknpMotion* motionB = bodyB.m_motion;
    jh->m_solverVelIdA = motionA->m_solverId.value();
    jh->m_solverVelIdB = motionB->m_solverId.value();
    jh->m_bodyA = bodyA.m_body->m_id;
    jh->m_bodyB = bodyB.m_body->m_id;
    const hknpMotion* motion = motionB->isStatic() ? motionA : motionB;
    const hkVector4f firstPoint = manifold->m_positions[0];
    hkVector4f planeNormal;
    planeNormal = manifold->m_normal;
    hkVector4f arm; arm.setSub(firstPoint, motion->m_centerOfMassAndMassFactor);
    jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
    if (manifold->m_numPoints >= 3) {
        hkVector4f v0, v1;
        v1.setSub(manifold->m_positions[2], firstPoint);
        v0.setSub(manifold->m_positions[1], firstPoint);
        planeNormal.setCross(v0, v1);
        planeNormal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    }
    jh->m_contactPlaneNormal.pack(planeNormal);
    jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
    jh->m_clipMaxImpulse = bcfg.m_maxImpulse;
    jh->m_modTypes = modTypes;
    jh->m_manifoldType = manifold->m_manifoldType;
    writer.advance<hknpStreamContactJacobian>();

    int bi = 0, numPoints = manifold->m_numPoints;
    do {
        switch (numPoints) {
        case 0: break;
        case 1: {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            calcLinearJac<1>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA,
                             bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                             manifold->m_positions[bi], manifold->m_normal, si.m_damping,
                             &ja0->m_angular[0], &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default: {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2);
            JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<1>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA,
                                          bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                                          manifold->m_positions[bi], manifold->m_positions[bi + 1],
                                          manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            buildLinearRhs<1>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                              bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                              *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel,
                              bi + 1, ja1, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2);
            break;
        }
        }
        bi += 2;
        numPoints -= 2;
    } while (numPoints > 0);

    if (frictionType) {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction(si, manifold, bcfg, cs.m_invInertiaA, *bodyA.m_motion, sumImpulses, *cs.m_integratedFrictionRhs, *jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes) { JacModHdr* __restrict jm = writer.reserve<JacModHdr>(); buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm); }

    const hknpSimulationThreadContext* tc = bcfg.m_tc;
    int flags = bcfg.m_bodyFlags.get();
    const hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    if (bcfg.m_modManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP].m_allEnablingFlags & flags) {
        const hknpModifierManager::ModifierEntries& entries = tc->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int i = 0;
        do {
            if (entries.m_entries[i].m_enablingFlags.get() & flags)
                entries.m_entries[i].m_modifier->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, jh, 0);
        } while (++i < entries.m_numModifiers);
        if (jh->m_clipMaxImpulse <= 1.8446726e19f) jh->m_type &= ~JH_PURE;
    }
    writer.end();
    return jh;
}
}
}   // namespace f4m_1416bf3a0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkPackedUnitVector_m_offset")
