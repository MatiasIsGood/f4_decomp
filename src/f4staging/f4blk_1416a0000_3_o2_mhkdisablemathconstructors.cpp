// src/f4staging/f4blk_1416a0000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a3450
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416a3450 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
namespace hkcdTriangleUtil
{
	void calcUnitNormal(hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal);
	hkBool32 checkForFlatConvexQuad(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkVector4Parameter d, hkReal tolerance);
}

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.inl
inline void hkcdTriangleUtil::calcUnitNormal(hkVector4Parameter vA, hkVector4Parameter vB, hkVector4Parameter vC, hkVector4& normal)
{
	hkVector4 vAB;	vAB.setSub(vB, vA);
	hkVector4 vAC;	vAC.setSub(vC, vA);
	hkVector4 vN;	vN.setCross(vAB, vAC);

	vN.normalize<3>();
	normal = vN;
}

// src: Havok 2013.2 source, Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:395
// src: PC_PDB_2019 0x1416a3450
hkBool32 hkcdTriangleUtil::checkForFlatConvexQuad(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c, hkVector4Parameter d, hkReal tolerance)
{
	hkVector4 normal; hkcdTriangleUtil::calcUnitNormal(a, b, c, normal);

	hkVector4 p30; p30.setSub(a, d);
	hkSimdReal outOfPlane; outOfPlane.setAbs(p30.dot<3>(normal));
	hkSimdReal eps; eps.setFromFloat(tolerance);

	if (outOfPlane > eps)
	{
		return false;
	}

	// check for convex
	hkVector4 p01; p01.setSub(b, a);
	hkVector4 p12; p12.setSub(c, b);
	hkVector4 en01; en01.setCross(normal, p01);
	hkVector4 en12; en12.setCross(normal, p12);
	en01.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
	en12.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();

	hkVector4 p32; p32.setSub(c, d);
	hkSimdReal d013 = en01.dot<3>(p30);
	hkSimdReal d123 = en12.dot<3>(p32);
	hkSimdReal md; md.setMax(d013, d123);
	return md.isLess(eps);
}
}   // namespace f4m_1416a3450
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
