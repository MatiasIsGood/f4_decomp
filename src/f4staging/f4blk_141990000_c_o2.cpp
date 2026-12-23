// src/f4staging/f4blk_141990000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14199cfc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14199cfc0 {
// src: f4decomp_symbols.json 0x14199cfc0 (hknpInternalMotionUtil::_integrateMotionTransform<4>)

extern "C" __declspec(align(16)) const int32_t DAT_142e869e0[16 * 4];
#define HK_MASKTOCMP_F DAT_142e869e0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpMotion_14199cfc0
{
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
};

struct hknpInternalMotionUtil
{
    template <int N>
    static void _integrateMotionTransform(
        hkMxVector<N>& linearVelocities,
        hkMxVector<N>& angularVelocities,
        const hkSimdFloat32& deltaTime,
        hkMxVector<N>& positionsOut,
        hknpMotion_14199cfc0* __restrict* motions);
};

template <int N>
void hknpInternalMotionUtil::_integrateMotionTransform(
    hkMxVector<N>& linearVelocities,
    hkMxVector<N>& angularVelocities,
    const hkSimdFloat32& deltaTime,
    hkMxVector<N>& positionsOut,
    hknpMotion_14199cfc0* __restrict* motions)
{
    hkSimdFloat32 halfDt = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkMxSingle<N> halfDtSingle;
    halfDtSingle.setSimdReal(halfDt);

    hkMxQuaternion<N> deltaQ;
    deltaQ.setMul(angularVelocities, halfDtSingle);

    hkMxSingle<N> one;
    one.setConstant<HK_QUADREAL_1>();
    deltaQ.setW(one);

    const hkUint32 oriOffset = offsetof(hknpMotion_14199cfc0, m_orientation);
    const hkUint32 comOffset = offsetof(hknpMotion_14199cfc0, m_centerOfMass);

    hkMxQuaternion<N> orientations;
    orientations.gatherWithOffset<oriOffset>((const void**)motions);

    orientations.setMulQ(orientations, deltaQ);
    orientations.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();

    positionsOut.gatherWithOffset<comOffset>((const void**)motions);

    hkMxSingle<N> dtSingle;
    dtSingle.setSimdReal(deltaTime);
    positionsOut.addMul(linearVelocities, dtSingle);

    orientations.scatterWithOffset<oriOffset>((void**)motions);
    positionsOut.scatterWithOffset<comOffset>((void**)motions);
}

template void hknpInternalMotionUtil::_integrateMotionTransform<4>(
    hkMxVector<4>& linearVelocities,
    hkMxVector<4>& angularVelocities,
    const hkSimdFloat32& deltaTime,
    hkMxVector<4>& positionsOut,
    hknpMotion_14199cfc0* __restrict* motions);
}   // namespace f4m_14199cfc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
