// src/f4staging/f4blk_142010000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201b9a0
namespace f4m_14201b9a0 {
// src: Havok 2014.1.0 r1 hkaBlender.h:14-22, hkaIndividualBlenderUtils.inl:114-210, hkaIndividualBlender.inl:272-316; PDB 1.10.155 0x14201b9a0

namespace hkaIndividualBlenderUtilities
{
	// src: Havok 2014.1.0 r1 hkaIndividualBlenderUtils.inl:114-164 (HK_FORCE_INLINE)
	static __forceinline void computeBlendFactorAndWeights1(
		hkReal& alphaOut, hkReal& weightOut,
		const hkReal alpha,
		const hkReal weightL, const hkReal weightR )
	{
		const hkSimdFloat32 alphaS = hkSimdFloat32::fromFloat(alpha);
		const hkSimdFloat32 weightLS = hkSimdFloat32::fromFloat(weightL);
		const hkSimdFloat32 weightRS = hkSimdFloat32::fromFloat(weightR);

		const hkVector4fComparison wR_gt0 = weightRS.greaterZero();

		hkSimdFloat32 alphaOutS1, weightOutS1;
		{
			const hkVector4fComparison L_gt_R = weightLS.greater(weightRS);
			hkSimdFloat32 alphaTmp;
			alphaTmp.setSelect(
				L_gt_R,
				alphaS * ( weightRS / weightLS ),
				hkSimdFloat32::getConstant<HK_QUADREAL_1>() - ( hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alphaS ) * ( weightLS / weightRS ) );
			hkSimdFloat32 weightTmp = ( hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alphaTmp ) * weightLS + alphaTmp * weightRS;

			alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
		}

		hkSimdFloat32 alphaOutS2, weightOutS2;
		{
			weightOutS2.setSelect(wR_gt0, weightRS, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			alphaOutS2.setSelect(wR_gt0, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), alphaS);
		}

		hkSimdFloat32 alphaOutS, weightOutS;
		{
			const hkVector4fComparison wL_gt0 = weightLS.greaterZero();
			alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
			weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
		}

		alphaOutS.store<1>(&alphaOut);
		weightOutS.store<1>(&weightOut);
	}

	// src: Havok 2014.1.0 r1 hkaIndividualBlenderUtils.inl:201-210 (HK_FORCE_INLINE)
	static __forceinline void computeBlendFactorAndWeightsAdditive1(
		hkReal& alphaOut, hkReal& weightOut,
		hkReal alpha, hkReal weightL, hkReal weightR )
	{
		alphaOut = alpha * weightR;
		weightOut = weightL;
	}
}

namespace hkaBlender
{
	// src: Havok 2014.1.0 r1 hkaBlender.h:17-22
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	// src: Havok 2014.1.0 r1 hkaIndividualBlender.inl:272-316; PDB 1.10.155 hkaBlender::blend
	void blend(
		hkReal* __restrict dst,
		hkReal* __restrict weightsOut,
		const hkReal* __restrict srcL,
		const hkReal* __restrict weightsL,
		const hkReal* __restrict srcR,
		const hkReal* __restrict weightsR,
		const hkSimdFloat32& alphaIn,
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
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti; dsti.setInterpolate(srcLi, srcRi, a);
				dsti.store<1>(&dst[ i ]);
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti = srcLi + srcRi * a;
				dsti.store<1>(&dst[ i ]);
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti = srcLi - srcRi * a;
				dsti.store<1>(&dst[ i ]);
			}
			break;
		}
	}
}
}   // namespace f4m_14201b9a0
