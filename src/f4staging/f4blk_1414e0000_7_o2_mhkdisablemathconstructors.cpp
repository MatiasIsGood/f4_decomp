// src/f4staging/f4blk_1414e0000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e7880
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414e7880 {
// src: rebuilt from the listing, PDB line map and PDB layouts (hknpheightfieldshapeutils.inl is not in the SDK tree); aabb.getCenter follows Havok 2014 SDK Common/Base/Types/Geometry/Aabb/hkAabb.inl:125-129; the inlined bundle ray/AABB test follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:124-170
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdRay
{
	hkVector4f m_origin;   // 0x0
	hkVector4f m_direction;   // 0x10
	hkVector4f m_invDirection;   // 0x20
};

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement
{
	hkAabb m_aabb;   // 0x0
	int m_level;   // 0x20
	int m_x;   // 0x24
	int m_z;   // 0x28
	float m_minSquaredDist;   // 0x2c
};

void descendQuadTreeWithRay(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb, const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int nextlevel, const hkcdRay& ray, int rotOffset, const hkSimdFloat32& earlyOutHitFraction, const hkVector4fComparison& mask0, const hkVector4fComparison& mask1, const hkVector4fComparison& mask2, const hkVector4fComparison& mask3)
{
	(*stackSize)--;

	hkVector4f center;
	aabb.getCenter(center);

	hkAabb aabb0;
	aabb0.m_min.setSelect(mask0, center, aabb.m_min);
	aabb0.m_max.setSelect(mask0, aabb.m_max, center);
	aabb0.m_min.setComponent<1>(minY.getComponent<0>());
	aabb0.m_max.setComponent<1>(maxY.getComponent<0>());

	hkAabb aabb1;
	aabb1.m_min.setSelect(mask1, center, aabb.m_min);
	aabb1.m_max.setSelect(mask1, aabb.m_max, center);
	aabb1.m_min.setComponent<1>(minY.getComponent<1>());
	aabb1.m_max.setComponent<1>(maxY.getComponent<1>());

	hkAabb aabb2;
	aabb2.m_min.setSelect(mask2, center, aabb.m_min);
	aabb2.m_max.setSelect(mask2, aabb.m_max, center);
	aabb2.m_min.setComponent<1>(minY.getComponent<2>());
	aabb2.m_max.setComponent<1>(maxY.getComponent<2>());

	hkAabb aabb3;
	aabb3.m_min.setSelect(mask3, center, aabb.m_min);
	aabb3.m_max.setSelect(mask3, aabb.m_max, center);
	aabb3.m_min.setComponent<1>(minY.getComponent<3>());
	aabb3.m_max.setComponent<1>(maxY.getComponent<3>());

	int hits;
	{
		// hkcdIntersectRayBundleAabb(ray, aabb0, aabb1, aabb2, aabb3, earlyOutHitFraction)
		hkVector4f dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
		hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3;

		dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
		dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
		dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
		dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
		dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
		dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
		dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
		dFarTemp3.setSub(aabb3.m_max, ray.m_origin);

		dNearTemp0.mul(ray.m_invDirection);
		dFarTemp0.mul(ray.m_invDirection);
		dNearTemp1.mul(ray.m_invDirection);
		dFarTemp1.mul(ray.m_invDirection);
		dNearTemp2.mul(ray.m_invDirection);
		dFarTemp2.mul(ray.m_invDirection);
		dNearTemp3.mul(ray.m_invDirection);
		dFarTemp3.mul(ray.m_invDirection);

		hkVector4f dNear0; dNear0.setMin(dNearTemp0, dFarTemp0);
		hkVector4f dFar0;  dFar0.setMax(dNearTemp0, dFarTemp0);
		hkVector4f dNear1; dNear1.setMin(dNearTemp1, dFarTemp1);
		hkVector4f dFar1;  dFar1.setMax(dNearTemp1, dFarTemp1);
		hkVector4f dNear2; dNear2.setMin(dNearTemp2, dFarTemp2);
		hkVector4f dFar2;  dFar2.setMax(dNearTemp2, dFarTemp2);
		hkVector4f dNear3; dNear3.setMin(dNearTemp3, dFarTemp3);
		hkVector4f dFar3;  dFar3.setMax(dNearTemp3, dFarTemp3);

		_MM_TRANSPOSE4_PS(dNear0.m_quad, dNear1.m_quad, dNear2.m_quad, dNear3.m_quad);
		_MM_TRANSPOSE4_PS(dFar0.m_quad, dFar1.m_quad, dFar2.m_quad, dFar3.m_quad);

		hkVector4f fraction; fraction.setAll(earlyOutHitFraction);

		dNear0.setMax(dNear0, dNear1);
		dNear2.setMax(dNear2, hkVector4f::getZero());

		dFar0.setMin(dFar0, dFar1);
		dFar2.setMin(dFar2, fraction);

		dNear0.setMax(dNear0, dNear2);
		dFar0.setMin(dFar0, dFar2);

		hkVector4fComparison nearLtFar = dNear0.lessEqual(dFar0);
		hits = nearLtFar.getMask();
	}

	if (hits & 4)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset - 1) >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset - 2) >> 1) & 1);
		newElement.m_aabb = aabb2;
	}
	if (hits & 2)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset - 2) >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset + 1) >> 1) & 1);
		newElement.m_aabb = aabb1;
	}
	else if (hits & 8)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + ((rotOffset >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset - 1) >> 1) & 1);
		newElement.m_aabb = aabb3;
	}
	if (hits & 1)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset + 1) >> 1) & 1);
		newElement.m_z = z * 2 + ((rotOffset >> 1) & 1);
		newElement.m_aabb = aabb0;
	}
}
}
}   // namespace f4m_1414e7880
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
