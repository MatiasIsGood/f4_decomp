// src/f4staging/f4blk_1417a0000_6_o2_mhkmaskalign-hkdisablemathconstructors-hkmasktocmpfdat142dc6020.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dc6020
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a6a60
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1417a6a60 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142dc6020

struct hkpSolverElemTemp {
    hkFloat32 m_impulseApplied;
};

namespace {
class hknpVelocityAccumulator {
  public:
    hkVector4f m_linearVel, m_angularVel, m_invMasses;

    __forceinline void applyLocalAngularImpulse(const hkVector4f &impulse) {
        m_angularVel.addMul(m_invMasses, impulse);
    }
};

} // namespace

namespace hknpAtomSolverFunctions {
extern __declspec(align(16)) const hkUint32 DAT_142dba810[4];
extern __declspec(align(16)) const hkUint32 DAT_142dba820[4];

// Expand the quaternion with the two shared column sign masks.
static __forceinline void rotationFromQuaternion(const hkQuaternionf &q, hkRotationf &rotation) {
    const hkQuadFloat32 v = q.m_vec.m_quad;
    const hkQuadFloat32 twice = _mm_add_ps(v, v);
    hkQuadFloat32 products = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 0, 0, 1)),
                                        _mm_shuffle_ps(twice, twice, _MM_SHUFFLE(2, 2, 1, 1)));
    hkQuadFloat32 spin = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 3, 3, 2)),
                                    _mm_shuffle_ps(twice, twice, _MM_SHUFFLE(0, 1, 2, 2)));
    const hkQuadFloat32 xx = _mm_mul_ss(v, twice);
    const hkQuadFloat32 zz = _mm_sub_ss(_mm_sub_ss(g_vectorfConstants[HK_QUADREAL_1000], xx), products);
    products = _mm_xor_ps(products, *reinterpret_cast<const hkQuadFloat32 *>(DAT_142dba810));
    spin = _mm_add_ss(_mm_xor_ps(spin, *reinterpret_cast<const hkQuadFloat32 *>(DAT_142dba820)),
                      g_vectorfConstants[HK_QUADREAL_1000]);
    const hkQuadFloat32 x = _mm_sub_ps(spin, products);
    const hkQuadFloat32 cross =
        _mm_sub_ps(_mm_xor_ps(spin, *reinterpret_cast<const hkQuadFloat32 *>(DAT_142dba810)),
                   _mm_move_ss(products, xx));
    const hkQuadFloat32 y = _mm_shuffle_ps(cross, cross, _MM_SHUFFLE(2, 3, 0, 1));
    rotation.getColumn<0>().m_quad = x;
    rotation.getColumn<1>().m_quad = y;
    rotation.getColumn<2>().m_quad = _mm_shuffle_ps(_mm_movehl_ps(x, y), zz, _MM_SHUFFLE(2, 0, 3, 1));
}

static __forceinline void _computeTransposeMul(const hkMatrix3f &rotation, const hkMatrix3f &axes,
                                               hkMatrix3f &out) {
    const hkVector4f &x = rotation.getColumn<0>();
    const hkVector4f &y = rotation.getColumn<1>();
    const hkVector4f &z = rotation.getColumn<2>();
    hkVector4f u, v, w;
    hkVector4Util::dot3_3vs3(x, axes.getColumn<0>(), y, axes.getColumn<0>(), z, axes.getColumn<0>(), u);
    hkVector4Util::dot3_3vs3(x, axes.getColumn<1>(), y, axes.getColumn<1>(), z, axes.getColumn<1>(), v);
    hkVector4Util::dot3_3vs3(x, axes.getColumn<2>(), y, axes.getColumn<2>(), z, axes.getColumn<2>(), w);
    out.setCols(u, v, w);
}

static __forceinline void angularEntry(const hkVector4f &a, const hkVector4f &aOther,
                                       const hkVector4f &b, const hkVector4f &bOther,
                                       const hkVector4f &invIA, const hkVector4f &invIB,
                                       hkVector4f &entry) {
    hkVector4f left, right;
    left.setMul(a, aOther);
    right.setMul(b, bOther);
    right.mul(invIB);
    left.mul(invIA);
    entry.setAdd(right, left);
}

static __forceinline void computeAngularInverseMass(const hkVector4f &invIA, const hkVector4f &invIB,
                                                    const hkMatrix3f &UA, const hkMatrix3f &UB,
                                                    hkMatrix3f &K) {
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
    last.setAdd(yy, yz);
    first.m_quad = _mm_add_ps(xz.m_quad, first.m_quad);
    last.m_quad = _mm_add_ps(zz.m_quad, last.m_quad);
    hkVector4f middle;
    middle.m_quad = _mm_unpacklo_ps(last.m_quad, last.m_quad);
    middle.setComponent<0>(first.getComponent<1>());
    hkVector4f third = last;
    third.setComponent<0>(first.getComponent<2>());
    K.setCols(first, middle, third);
}

static __forceinline void composeFrame(const hkQuaternionf &body, const hkQuaternionf &local,
                                       hkQuaternionf &result) {
    const hkVector4f world = body.getImag();
    const hkVector4f frame = local.getImag();
    hkSimdFloat32 bodyW;
    bodyW.m_real = _mm_shuffle_ps(body.m_vec.m_quad, body.m_vec.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    hkSimdFloat32 localW;
    localW.m_real = _mm_shuffle_ps(local.m_vec.m_quad, local.m_vec.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    hkVector4f axis;
    axis.setCross(world, frame);
    axis.addMul(frame, bodyW);
    axis.addMul(world, localW);
    hkVector4f products;
    products.m_quad = _mm_mul_ps(frame.m_quad, world.m_quad);
    const hkSimdFloat32 projection = products.horizontalAdd<3>();
    hkSimdFloat32 scalar;
    scalar.setMul(bodyW, localW);
    scalar.sub(projection);
    result.m_vec.setXYZ_W(axis, scalar);
}

template <class Accumulator>
void solveQuatAngular3D(const hkSimdFloat32 &erp, const hkSimdFloat32 &maxImpulse,
                        const hkQuaternionf &lA, const hkQuaternionf &lB, const hkQuaternionf &qA,
                        const hkQuaternionf &qB, Accumulator *__restrict regA,
                        Accumulator *__restrict regB, hkpSolverElemTemp *__restrict temps,
                        const hkSimdFloat32 &impulsesMultiplier);

// src: PC_PDB_2019 0x1417a6a60
template <>
void solveQuatAngular3D<hknpVelocityAccumulator>(
    const hkSimdFloat32 &erp, const hkSimdFloat32 &maxImpulse, const hkQuaternionf &lA,
    const hkQuaternionf &lB, const hkQuaternionf &qA, const hkQuaternionf &qB,
    hknpVelocityAccumulator *__restrict regA, hknpVelocityAccumulator *__restrict regB,
    hkpSolverElemTemp *__restrict temps, const hkSimdFloat32 &impulsesMultiplier) {
    hkQuaternionf pA, pB, pAB;
    composeFrame(qA, lA, pA);
    composeFrame(qB, lB, pB);
    pAB.setInverseMul(pA, pB);
    hkVector4f vBias;
    vBias.setMul(-erp, pAB.getImag());

    hkMatrix4f P;
    hkQuaternionUtil::_computePreMultiplyOperator(pAB, P);
    hkMatrix3f axes, transposed, UAT, UBT;
    axes.setCols(P.getColumn<0>(), P.getColumn<1>(), P.getColumn<2>());
    {
        hkQuaternionf inv;
        inv.setInverse(lB);
        hkRotationf rotation;
        rotationFromQuaternion(inv, rotation);
        _computeTransposeMul(rotation, axes, UBT);
    }
    UBT._mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    transposed._setTranspose(axes);
    {
        hkQuaternionf inv;
        inv.setInverse(lA);
        hkRotationf rotation;
        rotationFromQuaternion(inv, rotation);
        _computeTransposeMul(rotation, transposed, UAT);
    }
    UAT._mul(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    hkMatrix3f K;
    computeAngularInverseMass(regA->m_invMasses, regB->m_invMasses, UAT, UBT, K);
    hkSimdFloat32 scale;
    scale.setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(K.getElement<0, 0>());
    scale.setMax(scale, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    scale.setMin(scale, hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>());
    K.mul(scale);

    hkVector4f vLambda;
    K.solveSymmetric(vBias, vLambda);
    vLambda.mul(scale);
    vLambda.mul(impulsesMultiplier);
    vLambda.setClampedToMaxLength(vLambda, maxImpulse);
    hkVector4f vLocalAngImpulseA, vLocalAngImpulseB;
    vLocalAngImpulseA._setRotatedDir(UAT, vLambda);
    vLocalAngImpulseB._setRotatedDir(UBT, vLambda);
    hkVector4f impApplied;
    impApplied.load<3>(&temps->m_impulseApplied);
    impApplied.add(vLambda);
    regA->applyLocalAngularImpulse(vLocalAngImpulseA);
    regB->applyLocalAngularImpulse(vLocalAngImpulseB);
    impApplied.store<3>(&temps->m_impulseApplied);
}

} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a6a60
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
