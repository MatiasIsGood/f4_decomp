// src/f4staging/f4blk_1414d0000_2_f1_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414d2120
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414d2120 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkUint8 m_pad20[0x40 - 0x20];
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkUint8 m_pad60[0x80 - 0x60];

	const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
};

class hknpMotionUtil
{
public:
	static void _predictMotionTransform(const hkSimdFloat32& deltaTime, const hknpMotion& motion,
		hkVector4f* __restrict motionComOut, hkQuaternionf* __restrict motionOrientationOut);
};

// src: PC_PDB_2019 0x1414d2120
void hknpMotionUtil::_predictMotionTransform(const hkSimdFloat32& deltaTime, const hknpMotion& motion,
	hkVector4f* __restrict motionComOut, hkQuaternionf* __restrict motionOrientationOut)
{
	const hkVector4f linVel = motion.m_linearVelocity;
	hkVector4f com;
	com.setMul(deltaTime, linVel);
	com.add(motion.getCenterOfMassInWorld());
	*motionComOut = com;

	const hkSimdFloat32 halfDeltaTime = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
	hkQuaternionf deltaQ;
	deltaQ.m_vec.setMul(halfDeltaTime, motion.m_angularVelocity);
	deltaQ.m_vec.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());

	motionOrientationOut->setMul(motion.m_orientation, deltaQ);
	motionOrientationOut->normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
}
}   // namespace f4m_1414d2120
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414d2260
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414d2260 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkUint8 m_pad20[0x40 - 0x20];
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;

	const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }
};

class hknpMotionUtil
{
public:
	static void _reconstructMotionTransform(const hkSimdFloat32& deltaTime, const hknpMotion& motion,
		hkVector4f* __restrict motionComOut, hkQuaternionf* __restrict motionOrientationOut);
};

// src: PC_PDB_2019 0x1414d2260
void hknpMotionUtil::_reconstructMotionTransform(const hkSimdFloat32& deltaTime, const hknpMotion& motion,
	hkVector4f* __restrict motionComOut, hkQuaternionf* __restrict motionOrientationOut)
{
	const hkVector4f linVel = motion.m_previousStepLinearVelocity;
	hkVector4f com;
	com.setMul(deltaTime, linVel);
	com.add(motion.getCenterOfMassInWorld());
	*motionComOut = com;

	const hkSimdFloat32 halfDeltaTime = deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
	hkQuaternionf deltaQ;
	deltaQ.m_vec.setMul(halfDeltaTime, motion.m_previousStepAngularVelocity);
	deltaQ.m_vec.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());

	motionOrientationOut->setMul(motion.m_orientation, deltaQ);
	motionOrientationOut->normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
}
}   // namespace f4m_1414d2260
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
