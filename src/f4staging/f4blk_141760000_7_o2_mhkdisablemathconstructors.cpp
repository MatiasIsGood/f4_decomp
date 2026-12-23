// src/f4staging/f4blk_141760000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141767e90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141767e90 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkInertiaTensorComputer;
class hkInertiaTensorComputer
{
public:
    static void convertInertiaTensorToPrincipleAxis(hkMatrix3f & inertia, hkRotationf & principleAxisOut);   // the target
};

typedef hkInertiaTensorComputer hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
void hkInertiaTensorComputer::convertInertiaTensorToPrincipleAxis(hkMatrix3f& inertia, hkRotationf& principleAxisOut)
{
	hkVector4f eigenVal;
	inertia.diagonalizeSymmetricApproximation(principleAxisOut, eigenVal, 10);
	eigenVal.setMax(eigenVal, hkVector4f::getConstant<HK_QUADREAL_EPS>());
	hkVector4f c0; c0.setMul(hkVector4f::getConstant<HK_QUADREAL_1000>(), eigenVal);
	hkVector4f c1; c1.setMul(hkVector4f::getConstant<HK_QUADREAL_0100>(), eigenVal);
	hkVector4f c2; c2.setMul(hkVector4f::getConstant<HK_QUADREAL_0010>(), eigenVal);
	inertia.setCols(c0, c1, c2);
	principleAxisOut.getColumn<0>().normalize<3>();
	principleAxisOut.getColumn<1>().setCross(principleAxisOut.getColumn<2>(), principleAxisOut.getColumn<0>());
	principleAxisOut.getColumn<1>().normalize<3>();
	principleAxisOut.getColumn<2>().setCross(principleAxisOut.getColumn<0>(), principleAxisOut.getColumn<1>());
	principleAxisOut.getColumn<2>().normalize<3>();
}
}   // namespace f4m_141767e90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
