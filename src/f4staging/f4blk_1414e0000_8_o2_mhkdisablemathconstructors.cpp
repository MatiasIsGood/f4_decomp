// src/f4staging/f4blk_1414e0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e8170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414e8170 {
// src: rebuilt from the listing, PDB line map and PDB layouts (hknpheightfieldshapeutils.inl is not in the SDK tree); the inlined ray/AABB test follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-32 and :59-75
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdRayCastResult
{
	enum Enum { NO_HIT = 0, BACK_FACE_HIT = 1 << 0, FRONT_FACE_HIT = 1 << 1, INSIDE_HIT = 1 << 2 };   // src: Havok 2014 SDK Geometry/Internal/Types/hkcdRay.h:111
	unsigned int m_value;   // 0x0
	hkcdRayCastResult(Enum e) { m_value = e; }
	explicit hkcdRayCastResult(int v) { m_value = (unsigned int)v; }   // src: hkcdRay.h:131-132
};
struct hkcdRay
{
	hkVector4f m_origin;   // 0x0
	hkVector4f m_direction;   // 0x10
	hkVector4f m_invDirection;   // 0x20
};
struct hkcdRayQueryFlags
{
	enum Enum {};
};

namespace hkcdRayCastTriangle {
	hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut);   // callee 0x1417b85c0
}

namespace hknpHeightFieldShapeUtils {
void rayTriangleQuadCheckHelper(const hkcdRay& ray, hkAabb& aabb, const hkVector4f& heights, const hkVector4fComparison& flipSelect, const hkVector4f& floatToIntScale, hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, const hkSimdFloat32& earlyOutFraction, hkSimdFloat32* earlyOutHitFractionOut0, hkSimdFloat32* earlyOutHitFractionOut1, hkVector4f* normalOut0, hkcdRayCastResult* hit0, hkVector4f* normalOut1, hkcdRayCastResult* hit1)
{
	*hit0 = hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
	*hit1 = hkcdRayCastResult(hkcdRayCastResult::NO_HIT);

	aabb.m_min.setComponent<1>(heights.horizontalMin<4>());
	aabb.m_max.setComponent<1>(heights.horizontalMax<4>());

	hkSimdFloat32 fraction = earlyOutFraction;
	{
		// hkcdIntersectRayAabb(ray, aabb, &fraction)
		hkAabb relAabb;
		relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
		relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
		hkVector4f dNearTemp; dNearTemp.setMul(relAabb.m_min, ray.m_invDirection);
		hkVector4f dFarTemp;  dFarTemp.setMul(relAabb.m_max, ray.m_invDirection);
		hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
		hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);
		hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
		hkSimdFloat32 farMin = dFar.horizontalMin<3>();
		nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		farMin.setMin(farMin, fraction);
		if (!nearMax.isLessEqual(farMin))
		{
			return;
		}
	}

	hkVector4f c0 = aabb.m_min;
	c0.setComponent<1>(heights.getComponent<0>());
	hkVector4f c1 = aabb.m_min;
	c1.setComponent<1>(heights.getComponent<1>());
	c1.setComponent<0>(aabb.m_max.getComponent<0>());
	hkVector4f c2 = aabb.m_max;
	c2.setComponent<1>(heights.getComponent<3>());
	hkVector4f c3 = aabb.m_min;
	c3.setComponent<1>(heights.getComponent<2>());
	c3.setComponent<2>(aabb.m_max.getComponent<2>());

	hkVector4f cFlip;
	cFlip.setSelect(flipSelect, c2, c1);
	*earlyOutHitFractionOut0 = ray.m_direction.getComponent<3>();
	*earlyOutHitFractionOut1 = ray.m_direction.getComponent<3>();
	*hit0 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c0, c3, cFlip, flags, *earlyOutHitFractionOut0, *normalOut0);
	cFlip.setSelect(flipSelect, c0, c3);
	*hit1 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c2, c1, cFlip, flags, *earlyOutHitFractionOut1, *normalOut1);
}
}
}   // namespace f4m_1414e8170
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e83e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414e83e0 {
// src: rebuilt from the listing and PDB facts (hknpheightfieldshapeutils.inl is not in the SDK tree); the quad-triangle branch logic follows Havok 2013 SDK Physics2012/Collide/Shape/HeightField/SampledHeightField/hkpSampledHeightFieldShape.inl:166-99
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hknpHeightFieldShapeUtils {
hkVector4f evalQuadTriangles(const hkVector4f& fracPos, const hkVector4f& samp, const hkVector4fComparison& flipMask)
{
	hkVector4f permSamp;
	permSamp.setPermutation<hkVectorPermutation::ZWXY>(samp);

	hkVector4f flippedSamples;
	flippedSamples.setSelect(flipMask, samp, permSamp);

	hkVector4f oneMinusFrac;
	oneMinusFrac.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fracPos);

	const hkSimdFloat32 u = fracPos.getComponent<0>();

	hkVector4f flippedFrac;
	flippedFrac.setSelect(flipMask, fracPos, oneMinusFrac);

	hkVector4fComparison cmp;
	cmp = u.greater(flippedFrac.getComponent<2>());

	hkVector4f c1;
	c1.set(flippedSamples.getComponent<1>() - flippedSamples.getComponent<0>(),
		flippedSamples.getComponent<3>() - flippedSamples.getComponent<1>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkVector4f c2;
	c2.set(flippedSamples.getComponent<3>() - flippedSamples.getComponent<2>(),
		flippedSamples.getComponent<2>() - flippedSamples.getComponent<0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>());

	hkVector4f Ds;
	Ds.setSelect(cmp, c1, c2);

	const hkSimdFloat32 v = flippedFrac.getComponent<2>();
	hkSimdFloat32 dhdx = Ds.getComponent<0>();
	hkSimdFloat32 dhdz = Ds.getComponent<1>();
	hkSimdFloat32 height = flippedSamples.getComponent<0>() + u * dhdx + v * dhdz;
	dhdz.setSelect(flipMask, dhdz, -dhdz);

	Ds.set(dhdx, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), dhdz, height);
	return Ds;
}
}
}   // namespace f4m_1414e83e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
