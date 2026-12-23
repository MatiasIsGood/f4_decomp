// src/f4staging/f4blk_142010000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201ab60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSimdReal_1")
namespace f4m_14201ab60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// hkMathHeaderConstantDefinitions.h (Havok 2014.1)
#define hkSimdReal_1 (hkSimdReal::getConstant<HK_QUADREAL_1>())

// hkaBlender.h (Havok 2014.1 Animation)
namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	enum ROTATION_MODE
	{
		LERP = 0,
		SLERP = 1
	};

	void blend( hkQuaternion* __restrict dst, const hkQuaternion* __restrict srcL, const hkQuaternion* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode );
}

// hkaIndividualBlenderUtils.inl (Havok 2014.1 Animation)
namespace hkaIndividualBlenderUtilities
{
	__forceinline void qlerp( hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR )
	{
		const hkSimdReal dot = srcL.m_vec.dot<4>( srcR.m_vec );
		const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
		hkSimdReal beta; beta.setFlipSign(hkSimdReal_1 - alpha, dot.lessZero());
		hkQuaternion tmp;
		tmp.m_vec.setMul( alpha, srcR.m_vec );
		tmp.m_vec.addMul( beta, srcL.m_vec );
		dst = tmp;
	}
}

// hkaIndividualBlender.inl (Havok 2014.1 Animation)
// src: PC_PDB_2019 0x14201ab60
void hkaBlender::blend( hkQuaternion* __restrict dst, const hkQuaternion* __restrict srcL, const hkQuaternion* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode )
{
	if ( rotationMode == SLERP )
	{
		// SLERP
		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				dst[ i ].setSlerp( srcL[ i ], srcR[ i ], alpha );
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMul( srcL[ i ], srcR[ i ] );
				dst[ i ].setSlerp( srcL[ i ], comp, alpha );
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMulInverse( srcL[ i ], srcR[ i ] );
				dst[ i ].setSlerp( srcL[ i ], comp, alpha );
			}
			break;
		}
	}
	else
	{
		// LERP
		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], srcR[ i ], alpha.getReal() );
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMul( srcL[ i ], srcR[ i ] );
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], comp, alpha.getReal() );
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMulInverse( srcL[ i ], srcR[ i ] );
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], comp, alpha.getReal() );
			}
			break;
		}
	}
}
}   // namespace f4m_14201ab60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSimdReal_1")
