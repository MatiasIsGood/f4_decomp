// src/f4staging/f4blk_141880000_f_o2_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142dccdc0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dccdc0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14188f920
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14188f920 {
// dualGJK_init  // src: PC_PDB_2019 0x14188f920
// Written after the Havok 2014.1.0 SDK (hkcdInternal: DistancePointConvex).
// Starts the dual GJK iteration of a point against a convex set of planes: the furthest plane becomes the first active
// plane (one active plane), the other two active slots take the zero-max constant, and the point, with a w of one,
// is the starting point returned in x1Out.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F DAT_142dccdc0   // this unit's float comparison mask table, as the shared header asks
#define HKMASKALIGN_SPECIAL_MEMBERS   // the table is 16-byte aligned, as the SDK declares it

// the constant the SDK's source holds as g_zeroMax (a hkVector4f of this unit)
extern "C" { extern const hkVector4f DAT_142dccec0; }

// src: PC_PDB_2019 0x1418902e0 (function name)
// @f4-second-body 0x1418902e0
// The furthest-plane search the game inlines here, written as its own function
__forceinline void findFurthestPlaneAndDistance(const hkVector4f& x0, const hkVector4f* __restrict planes, int numPlanes, hkVector4f& maxPlane, hkSimdReal& maxDist)
{
    hkVector4f x;
    x.setXYZ_W(x0, hkSimdReal::getConstant<HK_QUADREAL_1>());

    maxPlane.setZero();
    maxPlane.setW(hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>());

    const hkVector4f* plane = planes;
    for (int i = (numPlanes >> 2) - 1; i >= 0; i--)
    {
        hkVector4f dots;
        hkVector4UtilImpl<float>::dot4_1vs4(x, plane[0], plane[1], plane[2], plane[3], dots);

        const int ixMax = dots.getIndexOfMaxComponent<4>();
        const hkSimdReal maxSignDist = dots.getComponent(ixMax);
        const hkSimdReal mpW = maxPlane.getW();
        const hkVector4fComparison cmp = maxSignDist.greater(mpW);

        hkVector4f normalDist;
        normalDist.setXYZ_W(plane[ixMax], maxSignDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane += 4;
    }

    for (int i = (numPlanes & 3) - 1; i >= 0; i--)
    {
        const hkSimdReal signDist = plane->dot<4>(x);
        const hkSimdReal mpW = maxPlane.getW();
        const hkVector4fComparison cmp = signDist.greater(mpW);

        hkVector4f normalDist;
        normalDist.setXYZ_W(*plane, signDist);
        maxPlane.setSelect(cmp, normalDist, maxPlane);
        plane++;
    }

    maxDist = maxPlane.getW();
    const hkSimdReal d = maxPlane.dot<3>(x);
    maxPlane.setW(maxDist - d);
}

void dualGJK_init(const hkVector4f& x, const hkVector4f* __restrict planes, int numPlanes, hkVector4f* __restrict activePlanesOut, int& numActiveOut, hkVector4f& lambdasOut, hkVector4f& x1Out)
{
    numActiveOut = 1;

    hkSimdReal maxDist;
    findFurthestPlaneAndDistance(x, planes, numPlanes, activePlanesOut[0], maxDist);
    activePlanesOut[1] = DAT_142dccec0;
    activePlanesOut[2] = DAT_142dccec0;
    x1Out.setXYZ_W(x, hkSimdReal::getConstant<HK_QUADREAL_1>());
}
}   // namespace f4m_14188f920
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14188fb10
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14188fb10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142dccdc0

extern hkVector4f DAT_142dccec0; // g_zeroMax, the file-static zero-max plane
extern hkSimdFloat32 DAT_145b07130; // g_eps_addPlane, the file-static add-plane epsilon

// src: Havok 2014.1.0 SDK, hkMatrix3f.h
__forceinline void projectPointOntoThreePlanes(hkVector4fParameter x, hkVector4fParameter plane1, hkVector4fParameter plane2, hkVector4fParameter plane3, hkVector4f& lambdas, hkVector4f* __restrict intersectingPointOut)
{
	hkMatrix3f m;
	m.setCols(plane1, plane2, plane3);
	hkMatrix3f mInv;
	mInv.setInverse(m);
	hkVector4f rhs;
	rhs.set(plane1.getW(), plane2.getW(), plane3.getW(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	rhs.setNeg<4>(rhs);
	hkVector4f intersectingPoint;
	mInv.multiplyVector(rhs, intersectingPoint);
	hkVector4f diff;
	diff.setSub(x, intersectingPoint);
	mInv.multiplyVector(diff, lambdas);
	*intersectingPointOut = intersectingPoint;
}

// src: Havok 2013.2.0 SDK, hkcdDistancePointConvex.cpp
__forceinline void projectPointOntoTwoPlanes(hkVector4fParameter x, hkVector4fParameter plane1, hkVector4fParameter plane2, hkVector4f& lambdas, hkVector4f* __restrict intersectingPointOut)
{
	hkVector4f plane3;
	plane3.setCross(plane1, plane2);
	hkVector4f r0;
	r0.setCross(plane2, plane3);
	hkVector4f r1;
	r1.setCross(plane3, plane1);
	const hkSimdFloat32 determinant = plane3.lengthSquared<3>();
	hkSimdFloat32 dinv;
	dinv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(determinant);
	hkMatrix3f mInvT;
	mInvT.getColumn<0>().setMul(dinv, r0);
	mInvT.getColumn<1>().setMul(dinv, r1);
	mInvT.getColumn<2>().setMul(dinv, plane3);
	hkMatrix3f mInv;
	mInv._setTranspose(mInvT);
	hkVector4f rhs;
	rhs.set(-plane1.getW(), -plane2.getW(), plane3.dot<3>(x), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkVector4f result;
	mInvT.multiplyVector(rhs, result);
	hkVector4f diff;
	diff.setSub(x, result);
	mInv.multiplyVector(diff, lambdas);
	*intersectingPointOut = result;
}

// src: Havok 2013.2.0 SDK, hkcdDistancePointConvex.cpp
__forceinline void findFurthestPlaneAndDistance(hkVector4fParameter x0, const hkVector4f* __restrict planes, int numPlanes, hkVector4f& maxPlane, hkSimdFloat32& maxDist)
{
	hkVector4f x;
	x.setXYZ_W(x0, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	maxPlane.setZero();
	maxPlane.setW(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
	const hkVector4f* __restrict plane = planes;
	for (int i = (numPlanes >> 2) - 1; i >= 0; --i)
	{
		hkVector4f dots;
		hkVector4UtilImpl<hkFloat32>::dot4_1vs4(x, plane[0], plane[1], plane[2], plane[3], dots);
		int ixMax = dots.getIndexOfMaxComponent<4>();
		const hkSimdFloat32 maxSignDist = dots.getComponent(ixMax);
		const hkSimdFloat32 mpW = maxPlane.getW();
		const hkVector4fComparison cmp = maxSignDist.greater(mpW);
		hkVector4f normalDist;
		normalDist.setXYZ_W(plane[ixMax], maxSignDist);
		maxPlane.setSelect(cmp, normalDist, maxPlane);
		plane += 4;
	}
	for (int i = (numPlanes & 0x3) - 1; i >= 0; --i)
	{
		const hkSimdFloat32 signDist = plane->dot<4>(x);
		const hkSimdFloat32 mpW = maxPlane.getW();
		const hkVector4fComparison cmp = signDist.greater(mpW);
		hkVector4f normalDist;
		normalDist.setXYZ_W(*plane, signDist);
		maxPlane.setSelect(cmp, normalDist, maxPlane);
		plane++;
	}
	maxDist = maxPlane.getW();
	hkSimdFloat32 d = maxPlane.dot<3>(x);
	maxPlane.setW(maxDist - d);
}

// src: PC_PDB_2019 0x14188fb10
bool dualGJK_iteration(const hkVector4f& x0, const hkVector4f* __restrict planes, int numPlanes, hkVector4f* __restrict activePlanesInOut, int& numActiveInOut, hkVector4f& lambdasOut, hkVector4f& xpOut)
{
	hkVector4f dots;
	hkVector4UtilImpl<hkFloat32>::dot4_1vs4(x0, activePlanesInOut[0], activePlanesInOut[1], activePlanesInOut[2], DAT_142dccec0, dots);
	switch (numActiveInOut)
	{
	case 1:
		xpOut.setSubMul(x0, activePlanesInOut[0], dots.getComponent<0>());
		lambdasOut.setSelect<hkVector4ComparisonMask::MASK_YZ>(hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>(), hkVector4f::getConstant<HK_QUADREAL_0>());
		break;
	case 2:
		projectPointOntoTwoPlanes(x0, activePlanesInOut[0], activePlanesInOut[1], lambdasOut, &xpOut);
		lambdasOut.setComponent<2>(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
		break;
	case 3:
		projectPointOntoThreePlanes(x0, activePlanesInOut[0], activePlanesInOut[1], activePlanesInOut[2], lambdasOut, &xpOut);
		break;
	default:
		break;
	}
	hkVector4f dists;
	dists.setSelect(lambdasOut.lessZero(), dots, hkVector4f::getConstant<HK_QUADREAL_MAX>());
	hkVector4f negDists;
	negDists.setNeg<4>(dists);
	int ixMin = negDists.getIndexOfMaxComponent<3>();
	hkVector4fComparison removeOne = dists.getComponent(ixMin).less(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
	activePlanesInOut[ixMin].setSelect(removeOne, activePlanesInOut[numActiveInOut - 1], activePlanesInOut[ixMin]);
	hkVector4f lambdasOutOnRemove;
	lambdasOutOnRemove = lambdasOut;
	lambdasOutOnRemove.setComponent(ixMin, lambdasOut.getComponent(numActiveInOut - 1));
	lambdasOutOnRemove.setComponent(numActiveInOut - 1, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
	activePlanesInOut[numActiveInOut - 1].setSelect(removeOne, DAT_142dccec0, activePlanesInOut[numActiveInOut - 1]);
	lambdasOut.setSelect(removeOne, lambdasOutOnRemove, lambdasOut);
	numActiveInOut -= (removeOne.getMask() & 1);
	hkSimdFloat32 maxDist;
	hkVector4f maxPlane;
	findFurthestPlaneAndDistance(xpOut, planes, numPlanes, maxPlane, maxDist);
	hkVector4fComparison addOne = maxDist.greater(DAT_145b07130);
	hkVector4f negLambdas;
	negLambdas.setNeg<4>(lambdasOut);
	hkVector4f negRevLambdas;
	negRevLambdas.setPermutation<hkVectorPermutation::ZYXW>(negLambdas);
	int ix = 2 - negRevLambdas.getIndexOfMaxComponent<3>();
	activePlanesInOut[ix].setSelect(addOne, maxPlane, activePlanesInOut[ix]);
	numActiveInOut = numActiveInOut + ((addOne.getMask() & 1) & (numActiveInOut < 3));
	return !addOne.anyIsSet() && !removeOne.anyIsSet();
}
}   // namespace f4m_14188fb10
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
