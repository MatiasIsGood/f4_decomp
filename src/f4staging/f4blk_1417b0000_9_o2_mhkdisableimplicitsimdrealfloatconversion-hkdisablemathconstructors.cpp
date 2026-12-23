// src/f4staging/f4blk_1417b0000_9_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x1417b9200
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417b9200 {
// hkcdRayCastTriangle::sphereCastTriangle  // src: PC_PDB_2019 0x1417b9200
// Written after the Havok 2014.1.0 SDK: the declaration is in Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h;
// the file that holds the body is not shipped, so the body follows the SDK's own compiled hkcdInternal.lib (statement
// order, calls and variable names of its debug build); the point-to-triangle projection it calls is the SDK's own
// Geometry/Internal/Algorithms/Distance/hkcdDistancePointTriangle.inl.
// Casts a sphere along a ray against one triangle by repeated projection: starting at the ray's origin, it projects the
// current point onto the triangle, takes the plane through the projection with the direction from it to the point, moves
// along the ray to where that plane is the sphere's radius away, and repeats until the distance stops shrinking. When the
// resulting fraction is within the ray's and the point ends up within a small tolerance of the sphere, it returns the
// fraction and the plane.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistancePointTriangle.h line 52 and .inl (declared
// forced-inline there)
static __forceinline hkBool32 hkcdPointTriangleProject(hkVector4fParameter x,
	hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
	hkVector4f* projectionOut, hkVector4f* triangleNormalOut = 0)
{
	hkVector4f loBounds;	loBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
	hkVector4f hiBounds;	hiBounds.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

	hkVector4f ab;	ab.setSub(b, a);
	hkVector4f bc;	bc.setSub(c, b);
	hkVector4f ca;	ca.setSub(a, c);

	hkVector4f ax;	ax.setSub(x, a);
	hkVector4f bx;	bx.setSub(x, b);
	hkVector4f cx;	cx.setSub(x, c);

	hkVector4f n;	n.setCross(ab, bc);

	hkVector4f cab;	cab.setCross(ab, ax);
	hkVector4f cbc;	cbc.setCross(bc, bx);
	hkVector4f cca;	cca.setCross(ca, cx);

	hkVector4f signs;	hkVector4Util::dot3_3vs3(n, cab, n, cbc, n, cca, signs);

	hkBool32 isInside;
	if (signs.greater(loBounds).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		hkSimdFloat32 sol;	sol.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(n.dot<3>(ax), n.lengthSquared<3>());
		projectionOut->setSubMul(x, n, sol);
		isInside = true;
	}
	else
	{
		isInside = false;
		hkVector4f dens;	hkVector4Util::dot3_3vs3(ab, ab, bc, bc, ca, ca, dens);
		hkVector4f nums;	hkVector4Util::dot3_3vs3(ab, ax, bc, bx, ca, cx, nums);

		hkVector4f sols;	sols.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nums, dens);
		sols.setClamped(sols, loBounds, hiBounds);

		hkVector4f prj0, prj1, prj2;
		prj0.setSubMul(ax, ab, sols.getComponent<0>());
		prj1.setSubMul(bx, bc, sols.getComponent<1>());
		prj2.setSubMul(cx, ca, sols.getComponent<2>());

		hkVector4f minProj = prj0;
		{
			hkVector4fComparison minProj_lt_prj1 = minProj.lengthSquared<3>().less(prj1.lengthSquared<3>());
			minProj.setSelect(minProj_lt_prj1, minProj, prj1);
		}
		{
			hkVector4fComparison minProj_lt_prj2 = minProj.lengthSquared<3>().less(prj2.lengthSquared<3>());
			minProj.setSelect(minProj_lt_prj2, minProj, prj2);
		}

		projectionOut->setSub(x, minProj);
	}

	if (triangleNormalOut)
	{
		*triangleNormalOut = n;
	}

	return isInside;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/RayCast/hkcdRayCastTriangle.h
namespace hkcdRayCastTriangle
{
	hkBool32 sphereCastTriangle(
		const hkcdRay& ray, hkSimdFloat32Parameter radius,
		hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
		hkSimdFloat32* fractionOut, hkVector4f* planeOut);
}

hkBool32 hkcdRayCastTriangle::sphereCastTriangle(
	const hkcdRay& ray, hkSimdFloat32Parameter radius,
	hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
	hkSimdFloat32* fractionOut, hkVector4f* planeOut)
{
	hkVector4f plane;	plane.setZero();
	hkVector4f current = ray.m_origin;
	hkSimdFloat32 distance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	hkSimdFloat32 fraction;	fraction.setZero();
	hkSimdFloat32 invDen;	invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(plane.dot<3>(ray.m_direction));

	while (true)
	{
		hkVector4f prj;
		hkcdPointTriangleProject(current, vA, vB, vC, &prj);
		plane.setSub(current, prj);
		plane.normalize<3>();
		plane.setComponent<3>(-plane.dot<3>(prj));

		hkSimdFloat32 num = plane.dot4xyz1(current) - radius;

		hkSimdFloat32 dFraction;
		dFraction.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -num * invDen);
		fraction.add(dFraction);
		current.addMul(ray.m_direction, dFraction);

		hkSimdFloat32 conv = distance - num;
		distance.setMin(distance, num);
		if (conv.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
		{
			break;
		}
	}

	hkSimdFloat32 eps;	eps.setFromFloat(1e-4f);
	if (fraction.isLessEqual(ray.m_direction.getComponent<3>()) && distance.isLess(eps))
	{
		*fractionOut = fraction;
		*planeOut = plane;
		return 1;
	}
	return 0;
}
}   // namespace f4m_1417b9200
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
