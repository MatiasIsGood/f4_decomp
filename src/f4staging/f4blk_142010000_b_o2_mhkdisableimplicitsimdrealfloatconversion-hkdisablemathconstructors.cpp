// src/f4staging/f4blk_142010000_b_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201bd90
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14201bd90 {
// src: Havok 2014.1.0 r1 SDK:
//   Source/Animation/Animation/Playback/Utilities/hkaBlender.h (lines 17-22, 72)
//   Source/Animation/Animation/Playback/Utilities/hkaIndividualBlenderUtils.inl (lines 114-164, 201-210)
//   Source/Animation/Animation/Playback/Utilities/hkaIndividualBlender.inl (lines 319-354)
//   Source/Common/Base/Math/Header/hkMathHeaderConstantDefinitions.h (lines 15-16)

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	void __cdecl blend( hkVector4* __restrict dstOut, hkReal* __restrict weightsOut, const hkVector4* __restrict srcL, const hkReal* __restrict weightL, const hkVector4* __restrict srcR, const hkReal* __restrict weightR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode );
}

namespace hkaIndividualBlenderUtilities
{
	// HK_FORCE_INLINE in hkaIndividualBlenderUtils.inl:114
	__forceinline void __cdecl computeBlendFactorAndWeights1(
		hkReal& alphaOut, hkReal& weightOut,
		const hkReal alpha,
		const hkReal weightL, const hkReal weightR )
	{
		const hkSimdReal alphaS = hkSimdReal::fromFloat(alpha);
		const hkSimdReal weightLS = hkSimdReal::fromFloat(weightL);
		const hkSimdReal weightRS = hkSimdReal::fromFloat(weightR);

		const hkVector4Comparison wR_gt0 = weightRS.greaterZero();

		hkSimdReal alphaOutS1, weightOutS1;
		{
			const hkVector4Comparison L_gt_R = weightLS.greater(weightRS);
			hkSimdReal alphaTmp;
			alphaTmp.setSelect(
				L_gt_R,
				alphaS * ( weightRS / weightLS ),
				hkSimdReal::getConstant<HK_QUADREAL_1>() - ( hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaS ) * ( weightLS / weightRS ) );
			hkSimdReal weightTmp = ( hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaTmp ) * weightLS + alphaTmp * weightRS;

			alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdReal::getConstant<HK_QUADREAL_0>());
			weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
		}

		hkSimdReal alphaOutS2, weightOutS2;
		{
			weightOutS2.setSelect(wR_gt0, weightRS, hkSimdReal::getConstant<HK_QUADREAL_0>());
			alphaOutS2.setSelect(wR_gt0, hkSimdReal::getConstant<HK_QUADREAL_1>(), alphaS);
		}

		hkSimdReal alphaOutS, weightOutS;
		{
			const hkVector4Comparison wL_gt0 = weightLS.greaterZero();
			alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
			weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
		}

		alphaOutS.store<1>(&alphaOut);
		weightOutS.store<1>(&weightOut);
	}

	// HK_FORCE_INLINE in hkaIndividualBlenderUtils.inl:201
	__forceinline void __cdecl computeBlendFactorAndWeightsAdditive1(
		hkReal& alphaOut, hkReal& weightOut,
		hkReal alpha, hkReal weightL, hkReal weightR )
	{
		alphaOut = alpha * weightR;
		weightOut = weightL;
	}
}

void hkaBlender::blend(
	hkVector4* __restrict dst,
	hkReal* weightsOut,
	const hkVector4* __restrict srcL,
	const hkReal* weightsL,
	const hkVector4* __restrict srcR,
	const hkReal* weightsR,
	const hkSimdReal& alphaIn,
	int n,
	BLEND_MODE blendMode )
{
	hkReal alpha;

	switch ( blendMode )
	{
	case NORMAL:
		for ( int i = 0; i < n; i++ )
		{
			hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
			hkSimdReal a; a.setFromFloat(alpha);
			dst[ i ].setInterpolate( srcL[ i ], srcR[ i ], a );
		}
		break;

	case ADDITIVE:
		for ( int i = 0; i < n; i++ )
		{
			hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
			hkSimdReal a; a.setFromFloat(alpha);
			dst[ i ].setAddMul( srcL[ i ], srcR[ i ], a );
		}
		break;

	case SUBTRACTIVE:
		for ( int i = 0; i < n; i++ )
		{
			hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
			hkSimdReal a; a.setFromFloat(alpha);
			dst[ i ].setSubMul( srcL[ i ], srcR[ i ], a );
		}
		break;
	}
}
}   // namespace f4m_14201bd90
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
