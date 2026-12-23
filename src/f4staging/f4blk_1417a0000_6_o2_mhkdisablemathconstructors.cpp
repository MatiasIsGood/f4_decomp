// src/f4staging/f4blk_1417a0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a64e0
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a64e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hkpSolverElemTemp {
    hkReal m_impulseApplied;
};

namespace {
class hknpVelocityAccumulator {
  public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
};
} // namespace

namespace hknpAtomSolverFunctions {

static __forceinline void _computeCrossMul(hkVector4f arm, hkMatrix3f columns, hkMatrix3f &out) {
    hkVector4f armYZX, armZXY;
    armYZX.setPermutation<hkVectorPermutation::YZXW>(arm);
    armZXY.setPermutation<hkVectorPermutation::ZXYW>(arm);

    const hkVector4f &axis0 = columns.getColumn<0>();
    const hkVector4f &axis1 = columns.getColumn<1>();
    const hkVector4f &axis2 = columns.getColumn<2>();

    hkVector4f y0, y1, y2, z0, z1, z2;
    y0.setPermutation<hkVectorPermutation::YZXW>(axis0);
    y1.setPermutation<hkVectorPermutation::YZXW>(axis1);
    y2.setPermutation<hkVectorPermutation::YZXW>(axis2);
    z0.setPermutation<hkVectorPermutation::ZXYW>(axis0);
    z1.setPermutation<hkVectorPermutation::ZXYW>(axis1);
    z2.setPermutation<hkVectorPermutation::ZXYW>(axis2);
    z0.mul(armYZX);
    z1.mul(armYZX);
    z2.mul(armYZX);

    out.getColumn<0>().setSubMul(z0, armZXY, y0);
    out.getColumn<1>().setSubMul(z1, armZXY, y1);
    out.getColumn<2>().setSubMul(z2, armZXY, y2);
}

static __forceinline void angularEntry(const hkVector4f &a, const hkVector4f &aOther,
                                       const hkVector4f &b, const hkVector4f &bOther,
                                       hkVector4f invIA, hkVector4f invIB,
                                       hkVector4f &entry) {
    hkVector4f left, right;
    left.setMul(a, aOther);
    right.setMul(b, bOther);
    left.mul(invIA);
    right.mul(invIB);
    entry.setAdd(left, right);
}

static __forceinline void computeAngularInverseMass(hkVector4f invIA, hkVector4f invIB,
                                                    const hkMatrix3f &UA, const hkMatrix3f &UB, hkMatrix3f &K) {
    const hkVector4f &a0 = UA.getColumn<0>(), &a1 = UA.getColumn<1>(), &a2 = UA.getColumn<2>();
    const hkVector4f &b0 = UB.getColumn<0>(), &b1 = UB.getColumn<1>(), &b2 = UB.getColumn<2>();
    hkVector4f xx, xy, xz, yy, yz, zz;
    angularEntry(a0, a0, b0, b0, invIA, invIB, xx);
    angularEntry(a0, a1, b0, b1, invIA, invIB, xy);
    angularEntry(a0, a2, b0, b2, invIA, invIB, xz);
    angularEntry(a1, a1, b1, b1, invIA, invIB, yy);
    angularEntry(a2, a1, b2, b1, invIA, invIB, yz);
    angularEntry(a2, a2, b2, b2, invIA, invIB, zz);
    hkVector4f first, last;

    // The transposes put three matrix entries in parallel lanes for the sums.
    hkVector4Util::transpose(xx, xy, xz);
    hkVector4Util::transpose(yy, yz, zz);
    first.m_quad = _mm_add_ps(xx.m_quad, xy.m_quad);
    last.m_quad = _mm_add_ps(yy.m_quad, yz.m_quad);
    first.m_quad = _mm_add_ps(xz.m_quad, first.m_quad);
    last.m_quad = _mm_add_ps(zz.m_quad, last.m_quad);
    hkVector4f middle;
    middle.m_quad = _mm_unpacklo_ps(last.m_quad, last.m_quad);
    middle.setComponent<0>(first.getComponent<1>());
    hkVector4f third = last;
    third.setComponent<0>(first.getComponent<2>());
    K.setCols(first, middle, third);
}

// Both accumulator arguments use the same concrete specialization of computeInverseVirtualMass3D.
// @f4-second-body 0x1417a3370
void FUN_1417a3370(
    const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
    const hkQuaternionf &rotA, const hkQuaternionf &rotB,
    const hkVector4f &localArmDirA, const hkVector4f &localArmDirB,
    const hknpVelocityAccumulator *__restrict mA, const hknpVelocityAccumulator *__restrict mB,
    hkMatrix3f &outK, hkMatrix3f &UA, hkMatrix3f &UB) {
    hkVector4f dA, dB;
    dA = localArmDirA;
    dB = localArmDirB;

    hkVector4f invIA, invIB;
    invIA = mA->m_invMasses;
    invIB = mB->m_invMasses;
    hkSimdFloat32 invMassAB = invIA.getComponent<3>() + invIB.getComponent<3>();
    hkSimdFloat32 armLenA = dA.getComponent<3>();
    hkSimdFloat32 armLenB = dB.getComponent<3>();
    invIA.mul(armLenA * fA);
    invIB.mul(armLenB * fB);

    hkMatrix3f tmpA, tmpB;
    _computeCrossMul(dA, axes, tmpA);
    _computeCrossMul(dB, axes, tmpB);

    hkQuaternionf invRotA, invRotB;
    invRotA.setInverse(rotA);
    invRotB.setInverse(rotB);
    UA.setMul(invRotA, tmpA);
    UB.setMul(invRotB, tmpB);

    hkMatrix3f K;
    computeAngularInverseMass(invIA, invIB, UA, UB, K);
    K.addDiagonal(invMassAB);
    outK = K;
}

template <class AccumulatorPtr>
void solveLinear3D(const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
                   const hkVector4f &armDirA, const hkVector4f &armDirB, const hkVector4f &bias,
                   const hkSimdFloat32 &maxLinearImpulse, const hkSimdFloat32 &maxAngularImpulse,
                   const hkQuaternionf &rotA, const hkQuaternionf &rotB, AccumulatorPtr &regA,
                   AccumulatorPtr &regB, hkpSolverElemTemp *__restrict temps,
                   const hkSimdFloat32 &impulseMultiplier);
typedef hknpVelocityAccumulator *__restrict AccumulatorPtr;
static __forceinline void applyLinearImpulse(hknpVelocityAccumulator *__restrict a,
                                             hknpVelocityAccumulator *__restrict b, const hkVector4f &world,
                                             const hkVector4f &angA, const hkVector4f &angB) {
    hkVector4f torqueA;
    torqueA.setMul(angA, a->m_invMasses);
    hkVector4f torqueB;
    torqueB.setMul(angB, b->m_invMasses);
    a->m_angularVel.add(torqueA);
    b->m_angularVel.sub(torqueB);
    const hkSimdFloat32 invMassA = a->m_invMasses.getComponent<3>();
    const hkSimdFloat32 invMassB = b->m_invMasses.getComponent<3>();
    hkVector4f dvA;
    dvA.setMul(invMassA, world);
    hkVector4f dvB;
    dvB.setMul(invMassB, world);
    a->m_linearVel.add(dvA);
    b->m_linearVel.sub(dvB);
}
// src: PC_PDB_2019 0x1417a64e0
template <>
void solveLinear3D<AccumulatorPtr>(const hkMatrix3f &axes, const hkSimdFloat32 &fA, const hkSimdFloat32 &fB,
                                   const hkVector4f &armDirA, const hkVector4f &armDirB,
                                   const hkVector4f &bias, const hkSimdFloat32 &maxLinearImpulse,
                                   const hkSimdFloat32 &maxAngularImpulse, const hkQuaternionf &rotA,
                                   const hkQuaternionf &rotB, AccumulatorPtr &regA, AccumulatorPtr &regB,
                                   hkpSolverElemTemp *__restrict temps,
                                   const hkSimdFloat32 &impulseMultiplier) {
    hkMatrix3f K, UA, UB;
    FUN_1417a3370(axes, fA, fB, rotA, rotB, armDirA, armDirB, regA, regB, K, UA, UB);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(K.getColumn<0>().getComponent<0>());
    scale.setMax(scale, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    scale.setMin(scale, hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>());
    K.mul(scale);
    hkVector4f vFullLambda;
    K.solveSymmetric(bias, vFullLambda);
    vFullLambda.mul(scale);
    vFullLambda.mul(impulseMultiplier);
    hkVector4f vLinLambda, vAngLambda;
    vLinLambda.setClampedToMaxLength(vFullLambda, maxLinearImpulse);
    vAngLambda.setClampedToMaxLength(vFullLambda, maxAngularImpulse);
    hkVector4f vLinImpulse, vLocalAngImpulseA, vLocalAngImpulseB;
    vLinImpulse._setRotatedDir(axes, vLinLambda);
    vLocalAngImpulseA._setRotatedDir(UA, vAngLambda);
    vLocalAngImpulseB._setRotatedDir(UB, vAngLambda);
    vLocalAngImpulseA.mul(fA);
    vLocalAngImpulseB.mul(fB);
    hkVector4f impApplied;
    impApplied.load<3>(&temps->m_impulseApplied);
    impApplied.add(vFullLambda);
    applyLinearImpulse(regA, regB, vLinImpulse, vLocalAngImpulseA, vLocalAngImpulseB);
    impApplied.store<3>(&temps->m_impulseApplied);
}
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a64e0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
