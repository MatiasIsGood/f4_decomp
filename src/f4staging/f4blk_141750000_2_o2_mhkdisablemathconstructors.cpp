// src/f4staging/f4blk_141750000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141752db0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141752db0 {
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, so the prelude's declarations are named by placeholder.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define HK_DISABLE_MATH_CONSTRUCTORS

// hknpMotionUtil.cpp's file-scope constants for this unit: piTo512 (512/pi), nearlyOne (0.999), max255 (255).
extern const hkVector4f DAT_142dc4220;	// hknpMotionUtil_piTo512
extern const hkVector4f DAT_142dc4230;	// hknpMotionUtil_nearlyOne
extern const hkVector4f DAT_142dc4240;	// hknpMotionUtil_max255

struct hknpSolverInfo;

class hknpBody
{
public:
	hkUint8 m_pad00[0x7c];
	hkHalf m_radiusOfComPositionChange;
};

namespace hknpInternalMotionUtilFunctions
{
	template <int M>
	void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo, const hkMxVector<M>& deltaAngle, const hknpBody** bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut);

	// src: PC_PDB_2019 0x141752db0
	// The radius is a packed hkVector4 (radius, 0, 0, 0); it multiplies angVel as a hkSimdReal operand.
	template <>
	void calcMxAngDeltaU8<1>(const hknpSolverInfo& solverInfo, const hkMxVector<1>& deltaAngle, const hknpBody** bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut)
	{
		hkVector4f radius; radius.load<1>(&bodies[0]->m_radiusOfComPositionChange);
		hkMxReal<1> angVelSqrd; angVelSqrd.setDot<3>(deltaAngle, deltaAngle);
		hkVector4f angVelSqrdMx; angVelSqrdMx.setZero(); angVelSqrd.storePacked(angVelSqrdMx);
		angVelSqrdMx.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f angVelInv; angVelInv.setSqrtInverse(angVelSqrdMx);
		hkVector4f angVel; angVel.setMul(angVelInv, angVelSqrdMx);

		deltaDistOut->setMul(angVel, hkSimdFloat32::convert(radius.m_quad));

		angVel.mul(DAT_142dc4220);
		angVel.add(DAT_142dc4230);
		angVel.setMin(angVel, DAT_142dc4240);
		angDeltaU8Out->setConvertF32toU32(angVel);
	}
}
}   // namespace f4m_141752db0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
