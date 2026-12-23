// src/f4staging/f4blk_141910000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141913110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141913110 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// @f4-second-body 0x1419134d0
inline void computeMinMax(const hk4xVector2f& vertsA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeA, const hk4xVector2f& edgeB,
	const hk4xVector2f& edgeBNormalized, hkVector4f& mins, hkVector4f& maxs, hkVector4f& distA)
{
	hk4xVector2f delta; delta.setSub(vertsB, vertsA);
	hkVector4f num; hk4xVector2f::dotPerpendicular(delta, edgeA, num);
	hk4xVector2f::dotPerpendicular(delta, edgeBNormalized, distA);
	hkVector4f den; hk4xVector2f::dotPerpendicular(edgeA, edgeB, den);
	hkVector4fComparison denIsZero = den.equalZero();
	hkVector4f invDen; invDen.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(den);
	invDen.setSelect(denIsZero, hkVector4f::getConstant<HK_QUADREAL_HIGH>(), invDen);
	hkVector4f fraction; fraction.setMul(invDen, num);
	hkVector4fComparison negative = den.lessZero();
	mins = fraction;
	mins.zeroIfTrue(negative);
	maxs.setSelect(negative, fraction, hkVector4f::getConstant<HK_QUADREAL_1>());
}

// src: PC_PDB_2019 0x141913110
void computeMinMax4(const hk4xVector2f& verticesA, const hk4xVector2f& vertsB, const hk4xVector2f& edgeDirectionsA4,
	const hk4xVector2f& edgeDirectionsB4, hkVector4f& minFractions, hkVector4f& maxFractions, hkVector4f& minDistA)
{
	hkVector4f edgeBLen2; hk4xVector2f::dot(edgeDirectionsB4, edgeDirectionsB4, edgeBLen2);
	hkVector4f invEdgeBLen; invEdgeBLen.setSqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(edgeBLen2);
	hk4xVector2f edgeDirectionsB4Normalized; edgeDirectionsB4Normalized.setMul(edgeDirectionsB4, invEdgeBLen);

	hk4xVector2f vertsAPerm = verticesA;
	hk4xVector2f edgesAPerm = edgeDirectionsA4;
	computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, minFractions, maxFractions, minDistA);
	minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);

	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
	{
		vertsAPerm.setPermutation<hkVectorPermutation::YZWX>(vertsAPerm);
		edgesAPerm.setPermutation<hkVectorPermutation::YZWX>(edgesAPerm);
		hkVector4f mins, maxs, distA;
		computeMinMax(vertsAPerm, vertsB, edgesAPerm, edgeDirectionsB4, edgeDirectionsB4Normalized, mins, maxs, distA);
		minFractions.setMax(minFractions, mins);
		maxFractions.setMin(maxFractions, maxs);
		minDistA.setMax(minDistA, distA);
		minDistA.setPermutation<hkVectorPermutation::YZWX>(minDistA);
	}
}
}   // namespace f4m_141913110
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
