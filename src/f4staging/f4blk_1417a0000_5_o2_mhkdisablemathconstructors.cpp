// src/f4staging/f4blk_1417a0000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a5d40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a5d40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpSolverElemTemp {
    float m_impulseApplied;
};

namespace {
class hknpVelocityAccumulator {
public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invInertia;
};
}

static __forceinline void multiplySymmetric(const hkVector4f& diag, const hkVector4f& offDiag,
                                            const hkVector4f& v, hkVector4f& result)
{
    result.setMul(diag, v);
    hkVector4f next, previous;
    next.setPermutation<hkVectorPermutation::YZXW>(v);
    previous.setMul(offDiag, v);
    previous.setPermutation<hkVectorPermutation::ZXYW>(previous);
    result.addMul(offDiag, next);
    result.add(previous);
}

class hkpDeformableLinSchema {
public:
    hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
    hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
    hkVector4f m_pivotA, m_pivotB;
    hkVector4f m_offsetA, m_offsetB;

    __forceinline hkSimdFloat32 getArmLengthA() const { return m_pivotA.getComponent<3>(); }
    __forceinline hkSimdFloat32 getArmLengthB() const { return m_pivotB.getComponent<3>(); }
    __forceinline hkSimdFloat32 getErp() const { return m_ultimateStrengthOffDiag.getComponent<3>(); }

    __forceinline void computeMaxImpulse(const hkVector4f& error, hkVector4f& limit) const
    {
        hkSimdFloat32 length2 = error.lengthSquared<3>();
        hkSimdFloat32 invLength = length2.sqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>();
        hkVector4f direction;
        direction.setMul(error, invLength);
        direction.setSelect(length2.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()),
                            direction, hkVector4f::getConstant<HK_QUADREAL_1000>());
        hkSymmetricMatrix3f yieldStrength, ultimateStrength;
        hkSimdFloat32 length = length2 * invLength;
        hkVector4f yield, ultimate;
        hkSimdFloat32 extension = length - m_offsetA.getComponent<3>();
        yieldStrength.m_diag = m_yieldStrengthDiag;
        ultimateStrength.m_diag = m_ultimateStrengthDiag;
        ultimateStrength.m_offDiag = m_ultimateStrengthOffDiag;
        yieldStrength.m_offDiag = m_yieldStrengthOffDiag;
        multiplySymmetric(yieldStrength.m_diag, yieldStrength.m_offDiag, direction, yield);
        yield.setAbs(yield);
        multiplySymmetric(ultimateStrength.m_diag, ultimateStrength.m_offDiag, direction, ultimate);
        ultimate.setAbs(ultimate);
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        hkSimdFloat32 ratio;
        ratio.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(length, m_offsetB.getComponent<3>());
        ratio.sub(m_ultimateStrengthDiag.getComponent<3>());
        ratio.setMax(ratio, zero);
        ratio.zeroIfFalse(extension.greaterZero());
        limit.setInterpolate(yield, ultimate, ratio);
    }
};

static __forceinline void solveBounded(const hkSymmetricMatrix3f& K, const hkVector4f& error,
                                       const hkVector4f& limit, hkVector4f& impulse)
{
    hkVector4f diagAbs, offAbs;
    diagAbs.setAbs(K.m_diag);
    offAbs.setAbs(K.m_offDiag);
    diagAbs.setMax(diagAbs, offAbs);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(diagAbs.horizontalMax<3>());
    hkSymmetricMatrix3f scaled;
    scaled.m_offDiag.setMul(K.m_offDiag, scale);
    scaled.m_diag.setMul(K.m_diag, scale);

    // The independent off-diagonal elements are xy, yz and zx.
    hkVector4f detProducts, diagPrev, offNext, offPrev;
    detProducts.setPermutation<hkVectorPermutation::YZXW>(scaled.m_diag);
    diagPrev.setPermutation<hkVectorPermutation::ZXYW>(scaled.m_diag);
    offNext.setPermutation<hkVectorPermutation::YZXW>(scaled.m_offDiag);
    offPrev.setPermutation<hkVectorPermutation::ZXYW>(scaled.m_offDiag);
    hkVector4f diagPair, offPair, offSquare;
    diagPair.setMul(detProducts, diagPrev);
    offSquare.setMul(offNext, offNext);
    offPair.setMul(offPrev, offNext);
    // The cyclic diagonal is dead once diagPair holds its product. Accumulate the determinant here.
    detProducts.setMul(offPair, scaled.m_offDiag);
    detProducts.add(detProducts);
    detProducts.addMul(diagPair, scaled.m_diag);
    hkVector4f invDiag, invOff;
    hkSymmetricMatrix3f inverse;
    invDiag.setSub(diagPair, offSquare);
    invOff.setSubMul(offPair, diagPrev, scaled.m_offDiag);
    hkSimdFloat32 determinant = detProducts.getComponent<0>() - offSquare.dot<3>(scaled.m_diag);
    hkSimdFloat32 magnitude, invDet;
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    magnitude.setAbs(determinant);
    invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(magnitude.greater(epsilon));
    invDet.mul(scale);

    inverse.m_diag.setMul(invDiag, invDet);
    inverse.m_offDiag.setMul(invOff, invDet);
    hkVector4f current;
    multiplySymmetric(inverse.m_diag, inverse.m_offDiag, error, current);

    hkVector4f inverseDiagonal, lower;
    inverseDiagonal.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(K.m_diag);
    lower.setNeg<3>(limit);
    for (int iter = 3; iter >= 0; --iter) {
        hkVector4f adjacent, next;
        adjacent.setMul(K.m_offDiag, current);
        adjacent.setPermutation<hkVectorPermutation::ZXYW>(adjacent);
        next.setPermutation<hkVectorPermutation::YZXW>(current);
        adjacent.addMul(next, K.m_offDiag);
        current.setSub(error, adjacent);
        current.mul(inverseDiagonal);
        current.setMin(current, limit);
        current.setMax(current, lower);
    }
    impulse = current;
}

namespace hknpAtomSolverFunctions {
extern void computeInverseVirtualMass3D(const hkQuaternionf& rotA, const hkQuaternionf& rotB,
    const hkVector4f& vWorldArmA, const hkVector4f& vWorldArmB, const hkVector4f& invInertiaA,
    const hkVector4f& invInertiaB, hkSymmetricMatrix3f& outK, hkMatrix3f& UA, hkMatrix3f& UB);

template <class Accumulator>
void solveDeformableLinConstraint(const hkQTransform&, const hkQTransform&, const hkpDeformableLinSchema&,
    Accumulator* __restrict, Accumulator* __restrict, hkpSolverElemTemp* __restrict);

// src: PC_PDB_2019 0x1417a5d40
template <>
void solveDeformableLinConstraint<hknpVelocityAccumulator>(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB,
    const hkpDeformableLinSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
    hkpSolverElemTemp* __restrict temps)
{
    hkQuaternionf qB = coreToWorldB.m_rotation;
    hkQuaternionf qA = coreToWorldA.m_rotation;
    hkQuaternionf rotA, rotB;
    rotA = qA;
    rotB = qB;
    hkVector4f vWorldArmA, vWorldArmB, armA, armB;
    vWorldArmA._setRotatedDir(qA, schema.m_pivotA);
    armA = vWorldArmA;
    vWorldArmB._setRotatedDir(qB, schema.m_pivotB);
    armB = vWorldArmB;
    hkSymmetricMatrix3f K;
    hkMatrix3f UA, UB;
    computeInverseVirtualMass3D(rotA, rotB, armA, armB, mA->m_invInertia, mB->m_invInertia, K, UA, UB);

    hkVector4f vLinError, vMaxLinImpulse;
    vLinError.setSub(vWorldArmB, vWorldArmA);
    vLinError.add(coreToWorldB.m_translation);
    vLinError.sub(coreToWorldA.m_translation);
    schema.computeMaxImpulse(vLinError, vMaxLinImpulse);
    hkVector4f vPivotOffsetA, vPivotOffsetB;
    vPivotOffsetA._setRotatedDir(qA, schema.m_offsetA);
    vPivotOffsetB._setRotatedDir(qB, schema.m_offsetB);
    vLinError.sub(vPivotOffsetA);
    vLinError.sub(vPivotOffsetB);
    vLinError.mul(schema.getErp());

    hkVector4f vAngImpulseA, vAngImpulseB;
    solveBounded(K, vLinError, vMaxLinImpulse, vLinError);
    const hkSimdFloat32 y = vLinError.getComponent<1>();
    const hkSimdFloat32 x = vLinError.getComponent<0>();
    const hkSimdFloat32 z = vLinError.getComponent<2>();
    vAngImpulseA.setMul(x, UA.getColumn<0>());
    vAngImpulseA.addMul(y, UA.getColumn<1>());
    vAngImpulseA.addMul(z, UA.getColumn<2>());
    vAngImpulseB.setMul(x, UB.getColumn<0>());
    vAngImpulseB.addMul(y, UB.getColumn<1>());
    vAngImpulseB.addMul(z, UB.getColumn<2>());
    vAngImpulseA.mul(schema.getArmLengthA());
    vAngImpulseB.mul(schema.getArmLengthB());
    hkVector4f impApplied;
    impApplied.load<3, HK_IO_BYTE_ALIGNED>(&temps->m_impulseApplied);
    impApplied.add(vLinError);
    hkVector4f deltaA;
    deltaA.setMul(mA->m_invInertia, vAngImpulseA);
    hkVector4f deltaB;
    deltaB.setMul(mB->m_invInertia, vAngImpulseB);
    impApplied.store<3, HK_IO_BYTE_ALIGNED>(&temps->m_impulseApplied);
    mA->m_angularVel.add(deltaA);
    mB->m_angularVel.sub(deltaB);
    mA->m_linearVel.addMul(vLinError, mA->m_invInertia.getComponent<3>());
    mB->m_linearVel.subMul(vLinError, mB->m_invInertia.getComponent<3>());
}

}
}   // namespace f4m_1417a5d40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
