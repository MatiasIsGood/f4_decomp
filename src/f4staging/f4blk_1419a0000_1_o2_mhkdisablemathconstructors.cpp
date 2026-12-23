// src/f4staging/f4blk_1419a0000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a1dc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419a1dc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    char inertiaAndVelocity[0x60];
};

class hknpInternalMotionUtil {
public:
    static void _integrateMotionTransform(const hkVector4f& linVel, const hkVector4f& angVelLocal,
        const hkSimdFloat32& deltaTime, hkVector4f* massCenterOut, hknpMotion* motionsInOut);
};

// src: PC_PDB_2019 0x1419a1dc0
void hknpInternalMotionUtil::_integrateMotionTransform(const hkVector4f& linVel,
    const hkVector4f& angVelLocal, const hkSimdFloat32& deltaTime, hkVector4f* massCenterOut,
    hknpMotion* motionsInOut)
{
    hkMxVector<1> linVelMx;
    linVelMx.load<4>(linVel.m_quad.m128_f32);
    hkMxVector<1> angVelMx;
    angVelMx.load<4>(angVelLocal.m_quad.m128_f32);
    hkMxRealf<1> halfDeltaTime(deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    angVelMx.mul(halfDeltaTime);
    hkMxQuaternion<1> dq, start, orientation;
    dq.setVector<0>(angVelMx.getVector<0>());
    hkMxRealf<1> one;
    one.setConstant<HK_QUADREAL_1>();
    dq.setW(one);
    start.gather<sizeof(hknpMotion)>(&motionsInOut->m_orientation);
    orientation.setMulQ(start, dq);
    orientation.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
    *massCenterOut = motionsInOut->m_centerOfMassAndMassFactor;
    massCenterOut->addMul(deltaTime, linVelMx.getVector<0>());
    orientation.scatter<sizeof(hknpMotion)>(&motionsInOut->m_orientation);
    motionsInOut->m_centerOfMassAndMassFactor = *massCenterOut;
}
}   // namespace f4m_1419a1dc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
