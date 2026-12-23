// src/f4staging/f4blk_1416c0000_3_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpCollisionTypes.h"

// @f4 0x1416c3040
#pragma push_macro("HK_ASSERT")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkPackedUnitVector_m_offset")
namespace f4m_1416c3040 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define hkPackedUnitVector_m_offset DAT_142dc4250

// The game was built without assertions: they leave no code.
#define HK_ASSERT(id, a) do { } while (0)

// src: PC_PDB_2019 (hknpMotion::isStatic): solver velocity 0 belongs to the fixed world. A free function here, because the shared class does not declare it.
__forceinline bool isStatic(const hknpMotion* motion) { return motion->m_solverId == hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant>(0); }

// src: PC_PDB_2019 (hknpStreamContactJacobian): the header in front of the contact Jacobians of one manifold
struct hknpStreamContactJacobian
{
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType;
    hkUint8 m_modTypes, m_manifoldType, m_clipImpulseFraction, m_padding0;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned int m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpContactJacobian;
// src: PC_PDB_2019 (hknpModifier::postContactJacobianSetup): the function after manifoldDestroyedCallback in the table of hknpModifier
// Q14: the shared hknpModifier ends at manifoldDestroyedCallback; this class of our own only adds the next table slot, and its name is not the game's.
class hknpModifierContactJacobianSlot : public hknpModifier
{
public:
    // src: PC_PDB_2019 hknpModifier::FunctionType: the index of postContactJacobianSetup in hknpModifierManager::m_modifiersPerFunction
    enum FunctionType { FUNCTION_POST_CONTACT_JACOBIAN_SETUP = 2 };
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo,
        const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB, const hknpManifoldCollisionCache* cache,
        const hknpManifold* manifold, hknpContactJacobian* jacobian, int manifoldIndex);
};

namespace hknpStreamContactSolverTypes
{
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::BuildConfig): what stays the same for all manifolds of a pair of bodies
    struct BuildConfig
    {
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
    struct BuildState;
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::ConstraintState): the inverse inertias, and where the values are that a manifold keeps from step to step
    struct ConstraintState
    {
        hkVector4f m_invInertiaA, m_invInertiaB;
        hkVector4f* m_integratedFrictionRhs;
        float *m_distanceOffsets, *m_prevFrameRhss, *m_appliedImpulses;
    };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModHdr): in front of the data for modifiers; m_modTypes says which parts follow
    struct JacModHdr { unsigned m_bodyFlags; hkUint8 m_modTypes, m_padding[11]; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModSurfaceVel): there when m_modTypes & 2
    struct JacModSurfaceVel { hkVector4f m_deltaRhs; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModInertiaFactor): there when m_modTypes & 1
    struct JacModInertiaFactor { hkHalf m_inertiaFactorA[4], m_inertiaFactorB[4]; };
    // src: PC_PDB_2019 (hknpStreamContactSolverTypes::JacModMfoldData): there when m_modTypes & 0x1c
    struct JacModMfoldData { unsigned m_shapeKeyA, m_shapeKeyB; hkUint8 m_padding[8]; };
}

// src: PC_PDB_2019 (hkp2AngJacobian): the angular parts of both bodies; the w components hold the effective mass and the right hand side
class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setAngularRhs(const hkSimdFloat32& rhs) { m_angular[1].setComponent<3>(rhs); }
};
// src: PC_PDB_2019 (hkp1Lin2AngJacobian): one direction and the angular parts of both bodies; the w components hold the right hand side, the
// effective mass and a user value
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0, m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setComponent<3>(mass); }
    __forceinline void setRHS(const hkSimdFloat32& rhs) { m_linear0.setComponent<3>(rhs); }
    __forceinline void setUserValue(const hkSimdFloat32& x) { m_angular[1].setComponent<3>(x); }
    __forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};
// src: PC_PDB_2019 (hknpCsContactJacWriter): writes contact Jacobians into the block stream
// Q14: INFERRED: m_blockStreamWriter stands for the 40 bytes of the block stream writer, which this function never touches.
class hknpCsContactJacWriter
{
public:
    // src: PC_PDB_2019 (hknpCsContactJacWriter::SolveStateInfo): how much solve state the written Jacobians will need
    // Q14: INFERRED: only the WriterNumJacs == 1 part of buildContact uses it; the names of the two fields are not known.
    struct SolveStateInfo
    {
        int totalBytes, maxNumPoints;
        __forceinline void add(int numBytes, int numPoints)
        {
            totalBytes += numBytes;
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    };
    void* m_blockStreamWriter[5];
    SolveStateInfo m_solveStateInfo;
};

namespace StreamContactSolver
{
using namespace hknpStreamContactSolverTypes;

// src: PC_PDB_2019 (StreamContactSolver::JacAngular): the Jacobian of one contact point; its direction is the normal in the header
struct JacAngular
{
    hkVector4f m_angular[2];
    __forceinline void setEffMass(const hkSimdFloat32& mass) { m_angular[0].setW(mass); }
    __forceinline void setRhs(const hkSimdFloat32& rhs) { m_angular[1].setW(rhs); }
};
// src: PC_PDB_2019 (StreamContactSolver::Jac3dFriction): two directions of friction and the friction of turning about the normal
struct Jac3dFriction
{
    hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
    hkp2AngJacobian m_jacAng;
    float m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};
// src: PC_PDB_2019 (StreamContactSolver::SolveStateHdr): the solve state of one manifold, 4 bytes and then one impulse per contact point
// Q14: INFERRED: only its size is used here, and only when WriterNumJacs is 1; the names of the two fields are not known.
struct SolveStateHdr { float frictionFraction, firstNormalImpulse; };
__forceinline int sizeOfSolveState(int numPoints) { return sizeof(SolveStateHdr) + (numPoints - 1) * sizeof(float); }

// src: PC_PDB_2019 (StreamContactSolver::WriterHelperBasic): reserving and advancing at a plain pointer
// Q14: INFERRED: the parameters of its functions are not known.
struct WriterHelperBasic
{
    template<class T> static __forceinline T* reserve(void* current) { return reinterpret_cast<T*>(current); }
    template<class T> static __forceinline T* reserveBatch(void* current) { return reinterpret_cast<T*>(current); }
    static __forceinline void advance(void*& current, int size) { current = hkAddByteOffset(current, size); }
    template<class T> static __forceinline void advanceBatch(void*& current, int n) { current = hkAddByteOffset(current, n * sizeof(T)); }
};

// src: PC_PDB_2019 (StreamContactSolver::WriterHelper): where the Jacobians of one manifold are written. WriterHelper<3> writes into a plain buffer.
// Q14: INFERRED: this function only reads m_current (0x8) and m_reserved (0x10); the names of the fields are not known. The first field is the
// stream writer in the game's WriterHelper<1>, which only the WriterNumJacs == 1 part of buildContact uses. WriterHelper<1> needs a text of its own:
// its reserve does not count in m_reserved.
template <int NumJacs>
struct WriterHelper
{
    hknpCsContactJacWriter* m_writer;
    void* m_current;
    void* m_reserved;

    template<class T> __forceinline T* reserve(int size)
    {
        m_reserved = hkAddByteOffset(m_reserved, size);
        return WriterHelperBasic::reserve<T>(m_current);
    }
    template<class T> __forceinline void advance(int size) { WriterHelperBasic::advance(m_current, size); }
    template<class T> __forceinline T* reserveBatch(int n)
    {
        m_reserved = hkAddByteOffset(m_reserved, n * sizeof(T));
        return WriterHelperBasic::reserveBatch<T>(m_current);
    }
    template<class T> __forceinline void advanceBatch(int n) { WriterHelperBasic::advanceBatch<T>(m_current, n); }
    template<class T> __forceinline T* reserve() { return reserve<T>(sizeof(T)); }
    template<class T> __forceinline void advance() { advance<T>(sizeof(T)); }
};

// src: PC_PDB_2019 (el0, el1, el2): one component of a vector
template <int I>
__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

template <int StaticB, class Jac>
__forceinline void buildPairEffMass(const hkVector4f& invInertiaA, const hkVector4f& invInertiaB, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>(); angA0.mul(invInertiaA);
    hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>(); angA1.mul(invInertiaA);
    hkVector4f sum0, sum1, sm;
    if (!StaticB)
    {
        hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>(); angB0.mul(invInertiaB);
        hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>(); angB1.mul(invInertiaB);
        sum0.setAdd(angA0, angB0);
        sum1.setAdd(angA1, angB1);
        sm.setAdd(invInertiaA, invInertiaB);
    }
    else
    {
        // Q14: INFERRED: runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c5c40) has it.
        sum0 = angA0;
        sum1 = angA1;
        sm = invInertiaA;
    }
    sum0.setW(sm);
    sum1.setW(sm);
    hkSimdFloat32 effm0, effm1;
    effm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum0.horizontalAdd<4>());
    effm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum1.horizontalAdd<4>());
    ja0->setEffMass(effm0);
    ja1->setEffMass(effm1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_fromAxes(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkSimdFloat32& effmFactor, const hkVector4f& angAxisA0, const hkVector4f& angAxisB0, const hkVector4f& angAxisA1, const hkVector4f& angAxisB1,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
    ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
    // Q14: INFERRED: the two else parts run when StaticB is 1 (body B is fixed to the world); they never run in this instantiation. The game's StaticB = 1 copy (0x1416c60f0) has them.
    if (!StaticB) ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0); else ja0->m_angular[1].setZero();
    if (!StaticB) ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1); else ja1->m_angular[1].setZero();

    buildPairEffMass<StaticB>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
}

template <int StaticB, class Jac>
__forceinline void buildPairLinearJac_sameDir(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position0, const hkVector4f& position1, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA0; armA0.setSub(position0, comA);
    hkVector4f armA1; armA1.setSub(position1, comA);
    hkVector4f armB0; if (!StaticB) armB0.setSub(position0, comB);
    hkVector4f armB1; if (!StaticB) armB1.setSub(position1, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
    hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction, armB0);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction, armB1);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int Projected, class Jac>
__forceinline void buildPairLinearJac_samePos(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& projDirA, const hkSimdFloat32& projDistA, const hkVector4f& position, const hkVector4f& direction0, const hkVector4f& direction1,
    const hkSimdFloat32& effmFactor, Jac* __restrict ja0, Jac* __restrict ja1)
{
    hkVector4f armA; armA.setSub(position, comA);
    if (Projected) armA.addMul(projDirA, projDistA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
    hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
    hkVector4f angAxisB0; if (!StaticB) angAxisB0.setCross(direction0, armB);
    hkVector4f angAxisB1; if (!StaticB) angAxisB1.setCross(direction1, armB);

    buildPairLinearJac_fromAxes<StaticB>(orientA, invInertiaA, orientB, invInertiaB, effmFactor, angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
}

template <int StaticB, int AngularOnly>
__forceinline void calcEffMass(const hkVector4f& invInertiaA, const hkVector4f& axisAL, const hkVector4f& invInertiaB, const hkVector4f& axisBL,
    const hkSimdFloat32& effmFactor, hkSimdFloat32* effm)
{
    hkVector4f angA; angA.setMul(axisAL, axisAL); angA.zeroComponent<3>();
    hkVector4f angB; if (!StaticB) { angB.setMul(axisBL, axisBL); angB.zeroComponent<3>(); }

    angA.mul(invInertiaA);
    if (!StaticB) angB.mul(invInertiaB);
    if (!StaticB) angA.add(angB);

    if (AngularOnly)
    {
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<3>());
    }
    else
    {
        // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of calcLinearJac (0x1416c8370) has it.
        hkVector4f sm; if (!StaticB) sm.setAdd(invInertiaA, invInertiaB); else sm = invInertiaA;
        angA.setW(sm);
        effm->setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, angA.horizontalAdd<4>());
    }
}

template <int StaticB>
__forceinline void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
    const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f armA; armA.setSub(position, comA);
    hkVector4f armB; if (!StaticB) armB.setSub(position, comB);

    hkVector4f angAxisA; angAxisA.setCross(armA, direction);
    hkVector4f angAxisB; if (!StaticB) angAxisB.setCross(direction, armB);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, angAxisA);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, angAxisB);

    *jacAngA = angAxisAL;
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c8370) has it.
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 0>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline void calcAngularJac(const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkRotationf& orientB, const hkVector4f& invInertiaB,
    const hkVector4f& direction, const hkSimdFloat32& effmFactor,
    hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
{
    hkVector4f negDir; if (!StaticB) negDir.setNeg<4>(direction);

    hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(orientA, direction);
    hkVector4f angAxisBL; if (!StaticB) angAxisBL._setRotatedInverseDir(orientB, negDir);

    *jacAngA = angAxisAL;
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of buildJac3dFriction (0x1416c47a0) has it.
    if (!StaticB) *jacAngB = angAxisBL; else jacAngB->setZero();

    calcEffMass<StaticB, 1>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effmFactor, &jacEffm);
}

template <int StaticB>
__forceinline hkSimdFloat32 diffPointVelsForJac(const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB,
    const hkVector4f& jacLinA, const hkVector4f& jacAngA, const hkVector4f& jacAngB)
{
    hkVector4f mulA; mulA.setMul(jacAngA, angVelA);
    hkVector4f mulB; if (!StaticB) mulB.setMul(jacAngB, angVelB);
    if (!StaticB) mulA.add(mulB);
    hkSimdFloat32 dv = mulA.horizontalAdd<3>();
    // Q14: INFERRED: the else part runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy of buildLinearRhs (0x1416c5870) has it.
    hkVector4f linDiff; if (!StaticB) linDiff.setSub(linVelA, linVelB); else linDiff = linVelA;
    return dv + linDiff.dot<3>(jacLinA);
}

// ja is a parameter of the game's function that its body does not use.
template <class Jac>
__forceinline void calcLinearRhs(const hknpSolverInfo& si, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel,
    const hkSimdFloat32& dist, const hkSimdFloat32& prevVel, const hkSimdFloat32& prevRhs, const Jac* ja,
    hkSimdFloat32* __restrict distOffsetInOut, hkSimdFloat32* __restrict rhsOut)
{
    const hkSimdFloat32 linRecoveryDist = si.m_deltaTime * si.m_unitScale * linRecovVel;
    hkSimdFloat32 distOffset = *distOffsetInOut;
    hkSimdFloat32 estimRhs;
    if (!reset)
    {
        estimRhs = prevVel * si.m_deltaTime + prevRhs;
    }
    else
    {
        estimRhs = prevRhs;
    }

    if (distOffset >= -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() && dist > estimRhs - linRecoveryDist)
    {
        *rhsOut = dist;
        return;
    }
    else
    {
        hkSimdFloat32 recoveryDist;
        if (!reset)
        {
            recoveryDist.setMin(distOffset * expRecovVel, linRecoveryDist);
        }
        else
        {
            recoveryDist.setMin(dist * expRecovVel, linRecoveryDist);
            recoveryDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), recoveryDist);
        }

        hkSimdFloat32 rhs = dist - distOffset;

        hkSimdFloat32 negEstimRhs; negEstimRhs.setMin(estimRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkSimdFloat32 secondOrderError; secondOrderError.setSub(negEstimRhs, rhs);

        distOffset = distOffset + recoveryDist;
        rhs.sub(recoveryDist);

        secondOrderError.setSelect(secondOrderError.greater(linRecoveryDist + recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>()), secondOrderError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

        distOffset.sub(secondOrderError);
        rhs.add(secondOrderError);

        distOffset.setMax(distOffset, dist - recoveryDist);
        distOffset.setMin(distOffset, -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());

        *distOffsetInOut = distOffset;
        *rhsOut = rhs;
    }
}

// Q14: this text is exact only where the function is inlined into buildContact: the game's copies of its own (0x1416c5a40, and 0x1416c5870 for
// StaticB = 1) read the distance after the relative velocity.
template <int StaticB, class Jac>
__forceinline void buildLinearRhs(const hknpSolverInfo& si, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    const hknpManifold& manifold, hkUint8 reset, const hkSimdFloat32& linRecovVel, const hkSimdFloat32& expRecovVel, int pi,
    Jac* ja, float* __restrict distanceOffsets, float* __restrict prevFrameRhss)
{
    hkSimdFloat32 distOffset; distOffset.load<1>(&distanceOffsets[pi]);
    hkSimdFloat32 prevRhs; prevRhs.load<1>(&prevFrameRhss[pi]);
    hkSimdFloat32 dist; dist.load<1>(&manifold.m_distances[pi]);

    const hkSimdFloat32 dpv0 = diffPointVelsForJac<StaticB>(prevLinVelA, prevAngVelA, prevLinVelB, prevAngVelB, manifold.m_normal, ja->m_angular[0], ja->m_angular[1]);
    hkSimdFloat32 rhs;
    calcLinearRhs(si, reset, linRecovVel, expRecovVel, dist, dpv0, prevRhs, ja, &distOffset, &rhs);
    distOffset.store<1>(&distanceOffsets[pi]);
    rhs.store<1>(&prevFrameRhss[pi]);
    ja->setRhs(-si.m_rhsFactor * rhs);
}

template <int StaticB>
__forceinline void calcFrictionRhs(const hknpSolverInfo& si, const hkVector4f& comA, const hkRotationf& orientA,
    const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& comB, const hkRotationf& orientB,
    const hkVector4f& linVelB, const hkVector4f& angVelB, const hkVector4f& point, const hkVector4f& normal,
    const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& rhsMul, hkVector4f& integratedRhs,
    hkVector4f& rhsOut)
{
    hkVector4f armA;
    armA.setSub(point, comA);
    hkVector4f armB;
    if (!StaticB)
    {
        armB.setSub(point, comB);
    }
    hkVector4f angVelWsA;
    angVelWsA._setRotatedDir(orientA, angVelA);
    hkVector4f angVelWsB;
    if (!StaticB)
    {
        angVelWsB._setRotatedDir(orientB, angVelB);
    }
    hkVector4f velA;
    velA.setCross(angVelWsA, armA);
    hkVector4f vel;
    if (StaticB)
    {
        // Q14: INFERRED: runs when StaticB is 1 (body B is fixed to the world); never runs in this instantiation. The game's StaticB = 1 copy (0x1416c8020) has it.
        vel.setAdd(linVelA, velA);
    }
    else
    {
        hkVector4f velB;
        velB.setCross(angVelWsB, armB);
        hkVector4f linVel;
        linVel.setSub(linVelA, linVelB);
        vel.setAdd(linVel, velA);
        vel.sub(velB);
        angVelWsA.sub(angVelWsB);
    }

    hkSimdFloat32 angRhs = integratedRhs.getComponent<3>();
    integratedRhs.addMul(vel, si.m_deltaTime);
    integratedRhs.mul(rhsMul);

    hkVector4f linRhs;
    linRhs.setSubMul(integratedRhs, normal, normal.dot<3>(integratedRhs));
    const hkSimdFloat32 angVel = normal.dot<3>(angVelWsA);
    angRhs.addMul(angVel, si.m_deltaTime);
    angRhs.mul(rhsMul);

    rhsOut.set(linRhs.dot<3>(dir0), linRhs.dot<3>(dir1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    rhsOut.mul(si.m_frictionRhsFactor);
    integratedRhs.setXYZ_W(linRhs, angRhs);
}

template <int StaticB>
__forceinline void calcEffMassBlock2D(const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jacA, const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jacB,
    const hkSimdFloat32& effmFactor, hkSimdFloat32& invA, hkSimdFloat32& invC, hkSimdFloat32& invD)
{
    struct Internal
    {
        static __forceinline hkSimdFloat32 calcNonDiag(const hkVector4f& _invInertiaA, const hkVector4f& _invInertiaB, const hkp1Lin2AngJacobian& _jacA, const hkp1Lin2AngJacobian& _jacB)
        {
            hkVector4f lin; lin.setMul(_jacA.m_linear0, _jacB.m_linear0);

            hkVector4f ang0; ang0.setMul(_jacA.m_angular[0], _jacB.m_angular[0]);
            hkVector4f ang1; if (!StaticB) ang1.setMul(_jacA.m_angular[1], _jacB.m_angular[1]);

            hkVector4f lin0; lin0.setBroadcast<3>(_invInertiaA);
            hkVector4f lin1; if (!StaticB) lin1.setBroadcast<3>(_invInertiaB);
            lin0.setMul(lin0, lin);
            if (!StaticB) lin1.setMul(lin1, lin);

            ang0.mul(_invInertiaA);
            if (!StaticB) ang1.mul(_invInertiaB);

            if (!StaticB) lin0.add(lin1);
            if (!StaticB) ang0.add(ang1);

            lin0.add(ang0);

            return lin0.horizontalAdd<3>();
        }
    };

    const hkSimdFloat32 nonDiag = Internal::calcNonDiag(invInertiaA, invInertiaB, jacA, jacB);
    const hkSimdFloat32 a = effmFactor * jacA.getEffMassSr().reciprocal();
    const hkSimdFloat32 b = effmFactor * jacB.getEffMassSr().reciprocal();

    const hkSimdFloat32 det = a * b - nonDiag * nonDiag;
    hkSimdFloat32 idet; idet.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(effmFactor, det);

    invA = b * idet;
    invC = a * idet;
    invD = -nonDiag * idet;
}

__forceinline void calcFrictCenter(const hknpManifold* manifold, hkVector4f& normal, hkVector4f& center)
{
    normal = manifold->m_normal;
    center.setZero();
    for (int i = 0; i < manifold->m_numPoints; ++i)
    {
        const hkVector4f pos = manifold->m_positions[i];   // Q14: a copy of the position; adding it directly would say the same.
        center.add(pos);
    }
    hkSimdFloat32 invCount;
    invCount.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(hkSimdFloat32::fromInt32(manifold->m_numPoints));
    center.mul(invCount);
}

__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& applPoint)
{
    hkVector4f vec; vec.setSub(applPoint, manifold->m_positions[0]);
    const hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
}

template <int StaticB>
__forceinline void buildJac3dFriction(const hknpSolverInfo& si, const hknpManifold* manifold, const BuildConfig& bcfg,
    const hkVector4f& invInertiaA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
    const hkVector4f& invInertiaB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
    float sumImpulses, hkVector4f* integratedFrictionRhs, Jac3dFriction* jfOut)
{
    enum { Block2D = 1 };   // the two directions of friction are solved together as a 2 x 2 block
    hkVector4f frictApplyNormal;
    hkVector4f frictApplyPoint;
    hkSimdFloat32 frictContactRadius;
    calcFrictCenter(manifold, frictApplyNormal, frictApplyPoint);
    frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);

    {
        const float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
        float friction = bcfg.m_friction.getReal();
        friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
        jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
        jfOut->m_iterativeFriction = friction;
    }
    frictContactRadius.store<1>(&jfOut->m_contactRadius);

    hkVector4f& frictTan1 = jfOut->m_jacDir0.m_linear0;
    hkVector4f& frictTan2 = jfOut->m_jacDir1.m_linear0;
    hkVector4UtilImpl<float>::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, frictTan1, frictTan2);
    if (!Block2D)
    {
        // Q14: INFERRED: runs when the two friction directions are solved one by one instead of as a 2 x 2 block: the block's values are cleared.
        // Never runs in this instantiation, because Block2D is 1; this text is not read from the game.
        jfOut->m_jacDir0.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_jacDir1.setUserValue(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        jfOut->m_invJac01 = 0.0f;
    }

    hkVector4f frictRhs;
    hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
    calcFrictionRhs<StaticB>(si, bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA, bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
        frictApplyPoint, frictApplyNormal, frictTan1, frictTan2, frictRhsMul, *integratedFrictionRhs, frictRhs);

    hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
    buildPairLinearJac_samePos<StaticB, 1>(bcfg.m_comA, bcfg.m_orientA, invInertiaA, bcfg.m_comB, bcfg.m_orientB, invInertiaB,
        frictApplyNormal, minDist, frictApplyPoint, frictTan1, frictTan2, si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
    jfOut->m_jacDir0.setRHS(el0(frictRhs));
    jfOut->m_jacDir1.setRHS(el1(frictRhs));
    {
        hkSimdFloat32 invA, invC, invD;
        calcEffMassBlock2D<StaticB>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invA, invC, invD);
        jfOut->m_jacDir0.setUserValue(invA);
        jfOut->m_jacDir1.setUserValue(invC);
        invD.store<1>(&jfOut->m_invJac01);
    }

    hkSimdFloat32 invRadius; invRadius.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(frictContactRadius);
    const hkSimdFloat32 effMassFactor = si.m_damping * invRadius;
    hkSimdFloat32 jacEffm;
    calcAngularJac<StaticB>(bcfg.m_orientA, invInertiaA, bcfg.m_orientB, invInertiaB, frictApplyNormal, effMassFactor, &jfOut->m_jacAng.m_angular[0], &jfOut->m_jacAng.m_angular[1], jacEffm);
    jfOut->m_jacAng.setEffMass(jacEffm);
    jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
}

// The offsets of the parts behind a JacModHdr: surface velocity, inertia factors, manifold data; a part that is not there takes no room.
__forceinline int sizeoOfUpToSurfaceVel(const JacModHdr* jmh) { return jmh->m_modTypes ? sizeof(JacModHdr) : 0; }
__forceinline int sizeoOfUpToInertiaFactor(const JacModHdr* jmh) { return sizeoOfUpToSurfaceVel(jmh) + ((jmh->m_modTypes & 2) ? sizeof(JacModSurfaceVel) : 0); }
__forceinline int sizeoOfUpToMfoldData(const JacModHdr* jmh) { return sizeoOfUpToInertiaFactor(jmh) + ((jmh->m_modTypes & 1) ? sizeof(JacModInertiaFactor) : 0); }
__forceinline int sizeoOfJacModData(hkUint8 modTypes)
{
    if (modTypes)
    {
        return sizeof(JacModHdr) + ((modTypes & 2) ? sizeof(JacModSurfaceVel) : 0) + ((modTypes & 1) ? sizeof(JacModInertiaFactor) : 0)
            + ((modTypes & 0x1c) ? sizeof(JacModMfoldData) : 0);
    }
    return 0;
}

// Q14: INFERRED: this helper and getJacModInertiaFactor are ours; how the original writes these offsets is not known.
template <class To, class From>
__forceinline To* byteOffset(From* base, int offset) { return reinterpret_cast<To*>(hkAddByteOffset(const_cast<typename hkTrait::RemoveConst<From>::type*>(base), offset)); }
__forceinline JacModInertiaFactor* getJacModInertiaFactor(const JacModHdr* jmh) { return byteOffset<JacModInertiaFactor>(jmh, sizeoOfUpToInertiaFactor(jmh)); }
}

// src: PC_PDB_2019 (hknpStreamContactJacobianUtil::getJacModSurfaceVel 0x1416b2a50, getJacModMfoldData 0x1416b2aa0)
class hknpStreamContactJacobianUtil
{
public:
    static __forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModSurfaceVel>(jmh, StreamContactSolver::sizeoOfUpToSurfaceVel(jmh));
    }
    static __forceinline hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr* jmh)
    {
        return StreamContactSolver::byteOffset<hknpStreamContactSolverTypes::JacModMfoldData>(jmh, StreamContactSolver::sizeoOfUpToMfoldData(jmh));
    }
};

namespace StreamContactSolver
{
__forceinline void buildModifierData(const hknpManifold* mfold, hkUint8 modTypes, unsigned int bodyFlags, JacModHdr* __restrict jmh)
{
    jmh->m_bodyFlags = bodyFlags;
    jmh->m_modTypes = modTypes;

    if (modTypes & 2)
    {
        JacModSurfaceVel* __restrict surfaceVel = hknpStreamContactJacobianUtil::getJacModSurfaceVel(jmh);
        surfaceVel->m_deltaRhs.setZero();
    }
    if (modTypes & 1)
    {
        JacModInertiaFactor* __restrict inertiaFactor = getJacModInertiaFactor(jmh);
        mfold->m_invInertiaAndMassFactorA.store<4>(inertiaFactor->m_inertiaFactorA);
        mfold->m_invInertiaAndMassFactorB.store<4>(inertiaFactor->m_inertiaFactorB);
    }
    if (modTypes & 0x1c)
    {
        JacModMfoldData* __restrict mfoldData = hknpStreamContactJacobianUtil::getJacModMfoldData(jmh);
        mfoldData->m_shapeKeyA = mfold->m_shapeKeyA;
        mfoldData->m_shapeKeyB = mfold->m_shapeKeyB;
    }
}

__forceinline void firePostBuildModifiers(const hknpSimulationThreadContext* tc, const hknpModifierManager* modMan,
    const hknpSolverInfo& si, const hknpManifold* manifold, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hknpStreamContactJacobian* jh, hknpManifoldCollisionCache* cache, unsigned int bodyFlags)
{
    if (modMan->isFunctionRegistered(hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP, hknpCollisionFlags(bodyFlags)))
    {
        const hknpModifierManager::ModifierEntries& modifiersPerFunction = tc->m_modifierManager->m_modifiersPerFunction[hknpModifierContactJacobianSlot::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int uniqueIterator = 0;
        do {
            if (modifiersPerFunction.m_entries[uniqueIterator].m_enablingFlags.get() & bodyFlags)
            {
                static_cast<hknpModifierContactJacobianSlot*>(modifiersPerFunction.m_entries[uniqueIterator].m_modifier)->postContactJacobianSetup(*tc, si, bodyA, bodyB, cache, manifold, reinterpret_cast<hknpContactJacobian*>(jh), 0);
            }
        } while (++uniqueIterator < modifiersPerFunction.m_numModifiers);
        // A modifier may have limited the impulse: then the Jacobian is no longer of the pure type (8, see decidePathPure).
        if (jh->m_clipMaxImpulse <= 1.8446726e+019f)
            jh->m_type &= ~8;
    }
}

// Pure: the manifold has a collision cache and no limit on its impulse.
__forceinline bool decidePathPure(const hkHalf& clipImpulseMax, const hknpManifoldCollisionCache* cache)
{
    return cache && clipImpulseMax.isMax();
}

template <int UsePairs, int StaticB, int WriterNumJacs>
hknpStreamContactJacobian* buildContact(bool, const hknpSolverInfo&, const hknpManifold*, const BuildConfig&, BuildState&,
    ConstraintState&, const hknpCdBodyBase&, const hknpCdBodyBase&, hkUint8, hkUint8, hkUint8, float, WriterHelper<WriterNumJacs>&);

// bs is a parameter of the game's function that this instantiation does not read.
// src: PC_PDB_2019 0x1416c3040
template <>
hknpStreamContactJacobian* buildContact<1, 0, 3>(bool runtimePathStaticB, const hknpSolverInfo& si, const hknpManifold* manifold,
    const BuildConfig& bcfg, BuildState& bs, ConstraintState& cs, const hknpCdBodyBase& bodyA, const hknpCdBodyBase& bodyB,
    hkUint8 isLinkFlipped, hkUint8 modTypes, hkUint8 frictionType, float sumImpulses, WriterHelper<3>& writer)
{
    enum { UsePairs = 1, StaticB = 0, WriterNumJacs = 3 };   // the template arguments by name
    const hkUint8 treatAsNew = manifold->m_isNewSurface;
    if (WriterNumJacs == 1)
    {
        // Q14: INFERRED: runs when WriterNumJacs is 1 (writing into the block stream): the stream also adds up the solve state it will need.
        // Never runs in this instantiation. The game's <1, 0, 1> copy (0x1416c1930) has it.
        writer.m_writer->m_solveStateInfo.add(sizeOfSolveState(manifold->m_numPoints), manifold->m_numPoints);
    }
    hknpStreamContactJacobian* __restrict jh = writer.reserve<hknpStreamContactJacobian>();
    // Type bits: 1 is a body B that is fixed to the world, 8 is the pure path.
    // Q14: cache, iterationFlag, linkFlag, numPoints8, cacheInMainMemory and clipMaxImpulse only hold a value until it is used; using it directly
    // would say the same.
    const hknpManifoldCollisionCache* cache = manifold->m_collisionCache;
    int type = runtimePathStaticB ? 1 : 0;
    type |= decidePathPure(bcfg.m_maxImpulse, cache) ? 8 : 0;
    // Q14: INFERRED: a check of every contact point that leaves no code. What the original checks here is not known; this condition holds for every
    // valid manifold.
    for (int pi = 0; pi < manifold->m_numPoints; pi++) { HK_ASSERT(0x6, hkMath::isFinite(manifold->m_distances[pi])); }
    jh->m_type = static_cast<hkUint8>(type);
    const int iterationFlag = manifold->m_useIncreasedIterations ? 2 : 0;
    const int linkFlag = isLinkFlipped ? 1 : 0;
    jh->m_flags = static_cast<hkUint8>(iterationFlag | linkFlag | 4);
    const hkUint8 numPoints8 = static_cast<hkUint8>(manifold->m_numPoints);
    jh->m_numPoints = numPoints8;
    jh->m_frictionType = frictionType;
    hknpManifoldCollisionCache* cacheInMainMemory = manifold->m_collisionCacheInMainMemory;
    jh->m_manifoldCache = cacheInMainMemory;
    jh->m_solverVelIdA = bodyA.m_motion->m_solverId.value();
    jh->m_solverVelIdB = bodyB.m_motion->m_solverId.value();
    jh->m_bodyA = bodyA.m_body->m_id;
    jh->m_bodyB = bodyB.m_body->m_id;

    hkVector4f planeNormal = manifold->m_normal;
    const hknpMotion* motion = isStatic(bodyB.m_motion) ? bodyA.m_motion : bodyB.m_motion;
    hkVector4f arm; arm.setSub(manifold->m_positions[0], motion->m_centerOfMassAndMassFactor);
    jh->m_normal.setXYZ_W(planeNormal, arm.dot<3>(planeNormal));
    if (manifold->m_numPoints >= 3)
    {
        hkVector4f v0, v1;
        v0.setSub(manifold->m_positions[1], manifold->m_positions[0]);
        v1.setSub(manifold->m_positions[2], manifold->m_positions[0]);
        planeNormal.setCross(v0, v1);
        planeNormal.normalize<3>();
    }
    jh->m_contactPlaneNormal.pack(planeNormal);
    jh->m_clipImpulseFraction = bcfg.m_clipImpulseFraction;
    const float clipMaxImpulse = bcfg.m_maxImpulse;
    jh->m_clipMaxImpulse = clipMaxImpulse;
    jh->m_modTypes = modTypes;
    jh->m_manifoldType = manifold->m_manifoldType;
    writer.advance<hknpStreamContactJacobian>();

    int numPoints = manifold->m_numPoints;
    int bi = 0;
    do {
        enum { step = 2 };   // UsePairs: the contact points are built two at a time, a single one at the end alone
        switch (numPoints)
        {
        case 0:
            break;
        case 1:
        {
            JacAngular* __restrict ja0 = writer.reserve<JacAngular>();
            hkSimdFloat32 jacEffm;
            const hkVector4f& position = manifold->m_positions[bi];   // Q14: a name for the point; passing it directly would say the same.
            calcLinearJac<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                position, manifold->m_normal, si.m_damping, &ja0->m_angular[0], &ja0->m_angular[1], jacEffm);
            ja0->setEffMass(jacEffm);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advance<JacAngular>();
            break;
        }
        default:
        {
            JacAngular* __restrict ja0 = writer.reserveBatch<JacAngular>(2); JacAngular* __restrict ja1 = ja0 + 1;
            buildPairLinearJac_sameDir<StaticB>(bcfg.m_comA, bcfg.m_orientA, cs.m_invInertiaA, bcfg.m_comB, bcfg.m_orientB, cs.m_invInertiaB,
                manifold->m_positions[bi], manifold->m_positions[bi + 1], manifold->m_normal, si.m_damping, ja0, ja1);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi, ja0, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            buildLinearRhs<StaticB>(si, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
                bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
                *manifold, treatAsNew, bcfg.m_linearRecoveryVel, bcfg.m_exponentialRecoveryVel, bi + 1, ja1, cs.m_distanceOffsets, cs.m_prevFrameRhss);
            writer.advanceBatch<JacAngular>(2);
            break;
        }
        }
        numPoints -= step;
        bi += step;
    } while (numPoints > 0);

    if (frictionType)
    {
        Jac3dFriction* __restrict jf = writer.reserve<Jac3dFriction>();
        buildJac3dFriction<StaticB>(si, manifold, bcfg, cs.m_invInertiaA, bodyA.m_motion->m_previousStepLinearVelocity, bodyA.m_motion->m_previousStepAngularVelocity,
            cs.m_invInertiaB, bodyB.m_motion->m_previousStepLinearVelocity, bodyB.m_motion->m_previousStepAngularVelocity,
            sumImpulses, cs.m_integratedFrictionRhs, jf);
        writer.advance<Jac3dFriction>();
    }
    if (modTypes)
    {
        JacModHdr* __restrict jm = writer.reserve<JacModHdr>(sizeoOfJacModData(modTypes));
        buildModifierData(manifold, modTypes, bcfg.m_bodyFlags.get(), jm);
    }
    firePostBuildModifiers(bcfg.m_tc, bcfg.m_modManager, si, manifold, bodyA, bodyB, jh, manifold->m_collisionCache, bcfg.m_bodyFlags.get());
    return jh;
}
}
}   // namespace f4m_1416c3040
#pragma pop_macro("HK_ASSERT")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkPackedUnitVector_m_offset")
