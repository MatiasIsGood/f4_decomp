// src/f4staging/f4blk_1417a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417a73b0
namespace f4m_1417a73b0 {
struct __declspec(align(16)) Vec4_1417a73b0
{
    float x;
    float y;
    float z;
    float w;
};

struct __declspec(align(16)) Future_1417a73b0
{
    Vec4_1417a73b0 v0;
    Vec4_1417a73b0 v1;
};

struct Node_1417a73b0
{
    Vec4_1417a73b0 unk00;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    Vec4_1417a73b0 unk30;
    Vec4_1417a73b0 unk40;
    Vec4_1417a73b0 unk50;
    Vec4_1417a73b0 unk60;
};

void FUN_1417a3d50(void* context, void* argument, Vec4_1417a73b0* first, Vec4_1417a73b0* second, void* fifth, Vec4_1417a73b0* sixth, Vec4_1417a73b0* seventh, Future_1417a73b0* out1, Future_1417a73b0* out2);
void FUN_1417a6a60(Vec4_1417a73b0* first, Vec4_1417a73b0* second, void** third, void** fourth, Vec4_1417a73b0* fifth, Vec4_1417a73b0* sixth, void* seventh, void* eighth, void* ninth, Vec4_1417a73b0* tenth);

// Solve the stable angular 3D constraint atom.
// src: PC_PDB_2019 0x1417a73b0
void FUN_1417a73b0(void* context, void* argument2, Node_1417a73b0* node, void* argument4, void* argument5, void* argument6)
{
    Future_1417a73b0 out1;
    Future_1417a73b0 out2;
    FUN_1417a3d50(context, argument4, &node->unk30, &node->unk50, argument5, &node->unk40, &node->unk60, &out1, &out2);

    Vec4_1417a73b0 saved1 = out1.v0;
    Vec4_1417a73b0 saved2 = out2.v0;

    Vec4_1417a73b0 packed;
    __m128 source = _mm_load_ps(&node->unk30.x);
    __m128 wide = _mm_shuffle_ps(source, source, 0xff);
    __m128 other = _mm_load_ps(&node->unk00.x);
    _mm_store_ps(&packed.x, wide);
    __m128 mixed = _mm_shuffle_ps(other, other, 0xaa);
    __m128 yBroadcast = _mm_shuffle_ps(other, other, 0x55);
    _mm_store_ps(&out2.v0.x, mixed);
    _mm_store_ps(&out1.v0.x, yBroadcast);

    FUN_1417a6a60(&out1.v0, &out2.v0, &node->unk10, &node->unk20, &saved1, &saved2, argument4, argument5, argument6, &packed);
}
}   // namespace f4m_1417a73b0

// @f4 0x1417a74c0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417a74c0 {
#define g_vectorfConstants DAT_143828450

struct hkpSolverInfo;
struct hknpAtomSolverStep;
struct hkpSolverElemTemp;
class hknpVelocityAccumulator;
class hknpStableBallSocketSchema {
public:
  hkVector4f m_data0, m_armVecA, m_armVecB, m_data1;
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};
extern void FUN_1417a3d50(const hkpSolverInfo &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &, hkQTransform *__restrict,
                          hkQTransform *__restrict);
extern void FUN_1417a64e0(const hkMatrix3f &, const hkSimdFloat32 &,
                          const hkSimdFloat32 &, const hkVector4f &,
                          const hkVector4f &, const hkVector4f &,
                          const hkSimdFloat32 &, const hkSimdFloat32 &,
                          const hkQuaternionf &, const hkQuaternionf &,
                          hknpVelocityAccumulator *__restrict &,
                          hknpVelocityAccumulator *__restrict &,
                          hkpSolverElemTemp *__restrict, const hkSimdFloat32 &);
namespace hknpAtomSolverFunctions {
// src: PC_PDB_2019 0x1417a74c0
template <class Accumulator, class SolverInfo, class SolverStep>
void solveStableBallSocket(const SolverInfo &solverInfo, const SolverStep &temp,
                           const hknpStableBallSocketSchema &schema,
                           Accumulator &regA, Accumulator &regB,
                           hkpSolverElemTemp *__restrict temps) {
  hkQTransform coreToWorldA, coreToWorldB;
  FUN_1417a3d50(solverInfo, regA, schema.m_comAinWorld, schema.m_coreQworldA,
                regB, schema.m_comBinWorld, schema.m_coreQworldB, &coreToWorldA,
                &coreToWorldB);
  hkVector4f vArmA, vArmB;
  vArmA._setRotatedDir(coreToWorldA.getRotation(), schema.m_armVecA);
  vArmB._setRotatedDir(coreToWorldB.getRotation(), schema.m_armVecB);
  hkSimdFloat32 armLenA = schema.m_armVecA.getComponent<3>(),
                armLenB = schema.m_armVecB.getComponent<3>();
  hkVector4f vComAB, dA, dB, vError;
  vComAB.setSub(coreToWorldB.getTranslation(), coreToWorldA.getTranslation());
  dA.setMul(vArmA, armLenA);
  dB.setMul(vArmB, armLenB);
  vError.setSub(dB, dA);
  vError.add(vComAB);
  vError.mul(schema.m_data1.getComponent<0>());
  hkMatrix3f axes;
  axes.setIdentity();
  const hkSimdFloat32 fA = schema.m_data1.getComponent<2>(),
                      fB = schema.m_data1.getComponent<3>();
  vArmA.setXYZ_W(vArmA, armLenA);
  vArmB.setXYZ_W(vArmB, armLenB);
  const hkSimdFloat32 impulseMultiplier =
      schema.m_comAinWorld.getComponent<3>();
  FUN_1417a64e0(
      axes, fA, fB, vArmA, vArmB, vError, schema.m_data0.getComponent<2>(),
      schema.m_data1.getComponent<1>(), coreToWorldA.getRotation(),
      coreToWorldB.getRotation(), regA, regB, temps, impulseMultiplier);
}
template void solveStableBallSocket<hknpVelocityAccumulator *__restrict,
                                    hkpSolverInfo, hknpAtomSolverStep>(
    const hkpSolverInfo &, const hknpAtomSolverStep &,
    const hknpStableBallSocketSchema &, hknpVelocityAccumulator *__restrict &,
    hknpVelocityAccumulator *__restrict &, hkpSolverElemTemp *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a74c0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417a7770
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417a7770 {
#define g_vectorfConstants DAT_143828450

struct hkpSolverInfo;
struct hknpAtomSolverStep;
struct hkpSolverElemTemp {
  hkFloat32 m_impulseApplied;
};
class hknpVelocityAccumulator {
public:
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
};
class hknpStableStiffSpringSchema {
public:
  hkVector4f m_limits, m_armVecA, m_armVecB;
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};
extern void FUN_1417a3d50(const hkpSolverInfo &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &,
                          const hknpVelocityAccumulator *, const hkVector4f &,
                          const hkQuaternionf &, hkQTransform *__restrict,
                          hkQTransform *__restrict);

static inline hkVector4f rotateArm(const hkQuaternionf &rotation,
                                   const hkVector4f &localArm) {
  hkVector4f result;
  result._setRotatedDir(rotation, localArm);
  result.mul(localArm.getComponent<3>());
  return result;
}

static inline hkVector4f localAngular(hkQuaternionf rotation,
                                      const hkVector4f &impulse) {
  hkVector4f delta;
  delta._setRotatedInverseDir(rotation, impulse);
  return delta;
}
namespace hknpAtomSolverFunctions {
// src: SYMBOL_MAP 0x1417a7770
template <class Accumulator, class SolverInfo, class SolverStep, class Schema>
void solveStableStiffSpring(const SolverInfo &solverInfo, const SolverStep &,
                            const Schema &schema, Accumulator *__restrict regA,
                            Accumulator *__restrict regB,
                            hkpSolverElemTemp *__restrict temps) {
  hkQTransform futureA, futureB;
  FUN_1417a3d50(solverInfo, regA, schema.m_comAinWorld, schema.m_coreQworldA,
                regB, schema.m_comBinWorld, schema.m_coreQworldB, &futureA,
                &futureB);
  hkVector4f armA = rotateArm(futureA.getRotation(), schema.m_armVecA);
  hkVector4f armB = rotateArm(futureB.getRotation(), schema.m_armVecB);
  const hkVector4f &weightsA = regA->m_invMasses;
  hkVector4f pivotA, pivotB, delta, direction;
  pivotA.setAdd(futureA.getTranslation(), armA);
  pivotB.setAdd(futureB.getTranslation(), armB);
  delta.setSub(pivotA, pivotB);
  hkSimdFloat32 length = direction.setNormalizedEnsureUnitLength<3>(delta);
  const hkVector4f &limits = schema.m_limits;
  hkSimdFloat32 high = limits.getComponent<2>();
  hkSimdFloat32 low = limits.getComponent<1>();
  hkSimdFloat32 upper, bounded;
  hkVector4fComparison below = length.less(low);
  upper.setSelect(high.less(length), high, length);
  bounded.setSelect(below, low, upper);
  hkSimdFloat32 error = bounded - length;
  if (error.isNotEqualZero()) {
    hkVector4f torqueA, torqueB;
    const hkVector4f &weightsB = regB->m_invMasses;
    torqueA.setCross(armA, direction);
    torqueB.setCross(armB, direction);
    hkVector4f linearMass, angularA, angularB;
    linearMass.setAdd(weightsA, weightsB);
    linearMass.setMax(linearMass,
                      hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    angularA.setMul(torqueA, torqueA);
    angularA.mul(weightsA);
    angularB.setMul(torqueB, torqueB);
    angularB.mul(weightsB);
    hkVector4f combined;
    combined.setAdd(angularA, angularB);
    combined.setW(linearMass);
    hkSimdFloat32 effectiveMass;
    effectiveMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(
        combined.horizontalAdd<4>());
    hkSimdFloat32 impulse =
        (schema.m_limits.template getComponent<3>() * error) * effectiveMass;
    impulse.mul(schema.m_comAinWorld.template getComponent<3>());
    torqueA.mul(impulse);
    torqueB.mul(impulse);
    direction.mul(impulse);
    hkVector4f localDeltaA = localAngular(futureA.getRotation(), torqueA);
    hkVector4f localDeltaB = localAngular(futureB.getRotation(), torqueB);
    hkVector4f weightedA;
    weightedA.setMul(weightsA, localDeltaA);
    regA->m_angularVel.add(weightedA);
    hkVector4f weightedB;
    weightedB.setMul(weightsB, localDeltaB);
    regB->m_angularVel.sub(weightedB);
    regA->m_linearVel.addMul(direction,
                             regA->m_invMasses.template getComponent<3>());
    regB->m_linearVel.subMul(direction,
                             regB->m_invMasses.template getComponent<3>());
    hkSimdFloat32 accumulated;
    accumulated.load<1>(&temps->m_impulseApplied);
    accumulated.add(impulse);
    accumulated.store<1>(&temps->m_impulseApplied);
  }
}
template void
solveStableStiffSpring<hknpVelocityAccumulator, hkpSolverInfo,
                       hknpAtomSolverStep, hknpStableStiffSpringSchema>(
    const hkpSolverInfo &, const hknpAtomSolverStep &,
    const hknpStableStiffSpringSchema &, hknpVelocityAccumulator *__restrict,
    hknpVelocityAccumulator *__restrict, hkpSolverElemTemp *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a7770
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417a7eb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a7eb0 {
// hkSymmetricMatrixUtilImpl<float>::_computeInverse  // src: PC_PDB_2019 0x1417a7eb0
// Written after the Havok 2014.1.0 SDK headers (Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h and
// hkSymmetricMatrix3Util.inl).
// Sets inverseOut to the inverse of the symmetric matrix origT, computed on a copy scaled by its largest element; a
// determinant below epsilon gives a zero matrix.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.h (the member this file defines and
// the one it calls); a private stand-in until include/ has the class
template <typename FT>
class hkSymmetricMatrixUtilImpl
{
public:
    /// Sets inverseOut = Inverse(t).
    static __forceinline void _computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut);

    /// Returns the element with maximum absolute value in the matrix
    static __forceinline const typename hkRealTypes<FT>::Scalar _getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t);
};

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline const typename hkRealTypes<FT>::Scalar hkSymmetricMatrixUtilImpl<FT>::_getMaxAbsElement(const typename hkRealTypes<FT>::SymmetricMatrix3& t)
{
    typename hkRealTypes<FT>::Vector d; d.setAbs(t.m_diag);
    typename hkRealTypes<FT>::Vector od; od.setAbs(t.m_offDiag);
    d.setMax(d, od);
    return d.template horizontalMax<3>();
}

// src: Havok 2014.1.0 SDK, Common/Base/Math/SymmetricMatrix/hkSymmetricMatrix3Util.inl
template <typename FT>
__forceinline void hkSymmetricMatrixUtilImpl<FT>::_computeInverse(const typename hkRealTypes<FT>::SymmetricMatrix3& origT, typename hkRealTypes<FT>::SymmetricMatrix3& inverseOut)
{
    // We need to scale the elements to reduce precision errors!
    const typename hkRealTypes<FT>::Scalar pivot = _getMaxAbsElement(origT);
    typename hkRealTypes<FT>::Scalar invPivot; invPivot.template setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(pivot);

    typename hkRealTypes<FT>::Vector d_xyz; d_xyz.setMul(invPivot, origT.m_diag);                                   // [m00, m11, m22]
    typename hkRealTypes<FT>::Vector od_xyz; od_xyz.setMul(invPivot, origT.m_offDiag);                              // [m01, m12, m20]
    typename hkRealTypes<FT>::Vector d_yzx; d_yzx.template setPermutation<hkVectorPermutation::YZXW>(d_xyz);       // [m11, m22, m00]
    typename hkRealTypes<FT>::Vector d_zxy; d_zxy.template setPermutation<hkVectorPermutation::ZXYW>(d_xyz);       // [m22, m00, m11]
    typename hkRealTypes<FT>::Vector diag; diag.setMul(d_yzx, d_zxy);                                               // [m11 * m22, m22 * m00, m00 * m11]
    typename hkRealTypes<FT>::Vector det; det.setMul(d_xyz, diag);                                                  // [m00 * m11 * m22, *]

    typename hkRealTypes<FT>::Vector od_yzx; od_yzx.template setPermutation<hkVectorPermutation::YZXW>(od_xyz);    // [m12, m20, m01]
    typename hkRealTypes<FT>::Vector od_zxy; od_zxy.template setPermutation<hkVectorPermutation::ZXYW>(od_xyz);    // [m20, m01, m12]
    typename hkRealTypes<FT>::Vector od_yzx_Sq; od_yzx_Sq.setMul(od_yzx, od_yzx);                                   // [m12 * m12, m20 * m20, m01 * m01]
    diag.sub(od_yzx_Sq);                                                                                            // [m11 * m22 - m12 * m12, m22 * m00 - m20 * m20, m00 * m11 - m01 * m01]

    typename hkRealTypes<FT>::Vector offDiag; offDiag.setMul(od_yzx, od_zxy);                                       // [m12 * m20, m20 * m01, m01 * m12]
    typename hkRealTypes<FT>::Vector offDiagProd; offDiagProd.setMul(od_xyz, offDiag);                              // [m01 * m12 * m20, *]
    offDiagProd.add(offDiagProd);                                                                                   // 2x [m01 * m12 * m20, *]
    det.add(offDiagProd);                                                                                           // [m00 * m11 * m22 + 2 * m01 * m12 * m20, *]
    offDiag.subMul(d_zxy, od_xyz);                                                                                  // [m12 * m20 - m22 * m01, m20 * m01 - m00 * m12, m01 * m12 - m11 * m20]

    // Compute and invert determinant
    const typename hkRealTypes<FT>::Scalar determinant = det.template getComponent<0>() - d_xyz.template dot<3>(od_yzx_Sq);
    // m00 * m11 * m22 + 2 * m01 * m12 * m20 - m00 * m12 * m12 - m11 * m20 * m20 - m22 * m01 * m01
    typename hkRealTypes<FT>::Scalar absDet; absDet.setAbs(determinant);
    typename hkRealTypes<FT>::Scalar invDet; invDet.setReciprocal(determinant);
    invDet.zeroIfFalse(absDet.greater(hkRealTypes<FT>::Scalar::template getConstant<HK_QUADREAL_EPS>()));
    invDet.mul(invPivot);

    // Store inverse tensor
    inverseOut.m_diag.setMul(diag, invDet);
    inverseOut.m_offDiag.setMul(offDiag, invDet);
}

template class hkSymmetricMatrixUtilImpl<float>;
}   // namespace f4m_1417a7eb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
