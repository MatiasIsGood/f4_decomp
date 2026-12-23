// src/f4staging/f4blk_1417a0000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417a3d50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1417a3d50 {
#define g_vectorfConstants DAT_143828450
// the game's Havok was built without hkVector4f's copy constructor (kit opt-in); it gives the quaternion real-part broadcast its register form
#define HK_DISABLE_MATH_CONSTRUCTORS
// the 23-bit normalize loads hkMath::hkSse_floatHalf / hkSse_floatThree; bind them by address as the submitted havok files do
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

// layout read off the listing: the solver info keeps a vector at +0x40 and the step's delta time at +0x124
struct hkpSolverInfo {
    char m_pad0[0x40];
    hkVector4f m_integrateVelocityFactor;  // +0x40
    char m_pad50[0x124 - 0x50];
    hkFloat32 m_deltaTime;                 // +0x124
};
namespace {
// layout read off the listing: velocities at +0x00/+0x10, the ones scaled by the factor at +0x30/+0x40
class hknpVelocityAccumulator {
public:
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_pad20;
    hkVector4f m_linearVelDelta;
    hkVector4f m_angularVelDelta;
};
} // namespace

namespace hknpAtomSolverFunctions {
// src: PC_PDB_2019 0x1417a3d50
template <class Accumulator, class SolverInfo>
void getFuturePositions(const SolverInfo &info, const Accumulator *accA, const hkVector4f &comA,
                        const hkQuaternionf &rotA, const Accumulator *accB, const hkVector4f &comB,
                        const hkQuaternionf &rotB, hkQTransform *__restrict outA, hkQTransform *__restrict outB) {
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkVector4f factor;
    factor.setSub(info.m_integrateVelocityFactor, one);
    hkSimdFloat32 dt;
    dt.load<1>(&info.m_deltaTime);

    hkVector4f linA, linB;
    linA.setAddMul(accA->m_linearVel, accA->m_linearVelDelta, factor);
    linB.setAddMul(accB->m_linearVel, accB->m_linearVelDelta, factor);
    outA->m_translation.setAddMul(comA, linA, dt);
    outB->m_translation.setAddMul(comB, linB, dt);

    const hkSimdFloat32 halfDt = dt * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f angA, angB;
    angA.setAddMul(accA->m_angularVel, accA->m_angularVelDelta, factor);
    angA.mul(halfDt);
    angB.setAddMul(accB->m_angularVel, accB->m_angularVelDelta, factor);
    angB.mul(halfDt);
    angA.setXYZ_W(angA, one);
    angB.setXYZ_W(angB, one);

    hkQuaternionf qA, qB;
    qA.setInverseMul(rotA, reinterpret_cast<const hkQuaternionf &>(angA));
    qB.setInverseMul(rotB, reinterpret_cast<const hkQuaternionf &>(angB));
    qA.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    qB.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    outA->m_rotation = qA;
    outB->m_rotation = qB;
}
template void getFuturePositions<hknpVelocityAccumulator, hkpSolverInfo>(
    const hkpSolverInfo &, const hknpVelocityAccumulator *, const hkVector4f &, const hkQuaternionf &,
    const hknpVelocityAccumulator *, const hkVector4f &, const hkQuaternionf &, hkQTransform *__restrict,
    hkQTransform *__restrict);
} // namespace hknpAtomSolverFunctions
}   // namespace f4m_1417a3d50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
