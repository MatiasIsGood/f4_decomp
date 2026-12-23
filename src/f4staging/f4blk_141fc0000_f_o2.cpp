// src/f4staging/f4blk_141fc0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141fcf200
namespace f4m_141fcf200 {
// src: PC_PDB_2019 0x141fcf200
void doBlendAddMul4(hkQsTransformf* base, const hkQsTransformf* sample, hkVector4fParameter sampleWeights)
{
    hkQsTransformf base0 = base[0];
    hkQsTransformf base1 = base[1];
    hkQsTransformf base2 = base[2];
    hkQsTransformf base3 = base[3];
    const hkQsTransformf sample0 = sample[0];
    const hkQsTransformf sample1 = sample[1];
    const hkQsTransformf sample2 = sample[2];
    const hkQsTransformf sample3 = sample[3];

    base0.blendAddMul(sample0, sampleWeights.getComponent<0>());
    base1.blendAddMul(sample1, sampleWeights.getComponent<1>());
    base2.blendAddMul(sample2, sampleWeights.getComponent<2>());
    base3.blendAddMul(sample3, sampleWeights.getComponent<3>());

    base[0] = base0;
    base[1] = base1;
    base[2] = base2;
    base[3] = base3;
}
}   // namespace f4m_141fcf200

// @f4 0x141fcf530
namespace f4m_141fcf530 {
// src: PC_PDB_2019 0x141fcf530
void doBlendSetMul4(hkQsTransformf* base, const hkQsTransformf* sample, hkVector4fParameter sampleWeights)
{
    hkQsTransformf result[4];
    const hkQsTransformf sample0 = sample[0];
    const hkQsTransformf sample1 = sample[1];
    const hkQsTransformf sample2 = sample[2];
    const hkQsTransformf sample3 = sample[3];

    const hkSimdFloat32 weight0 = sampleWeights.getComponent<0>();
    result[0].m_translation.setMul(sample0.m_translation, weight0);
    result[0].m_scale.setMul(sample0.m_scale, weight0);
    result[0].m_rotation.m_vec.setMul(sample0.m_rotation.m_vec, weight0);

    const hkSimdFloat32 weight1 = sampleWeights.getComponent<1>();
    result[1].m_translation.setMul(sample1.m_translation, weight1);
    result[1].m_scale.setMul(sample1.m_scale, weight1);
    result[1].m_rotation.m_vec.setMul(sample1.m_rotation.m_vec, weight1);

    const hkSimdFloat32 weight2 = sampleWeights.getComponent<2>();
    result[2].m_translation.setMul(sample2.m_translation, weight2);
    result[2].m_scale.setMul(sample2.m_scale, weight2);
    result[2].m_rotation.m_vec.setMul(sample2.m_rotation.m_vec, weight2);

    const hkSimdFloat32 weight3 = sampleWeights.getComponent<3>();
    result[3].m_translation.setMul(sample3.m_translation, weight3);
    result[3].m_scale.setMul(sample3.m_scale, weight3);
    result[3].m_rotation.m_vec.setMul(sample3.m_rotation.m_vec, weight3);

    base[0] = result[0];
    base[1] = result[1];
    base[2] = result[2];
    base[3] = result[3];
}
}   // namespace f4m_141fcf530

// @f4 0x141fcf660
namespace f4m_141fcf660 {
// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/SampleAndBlend/hkaBlend.inl (doBlendAdditive4),
//      hkaBlend.h (BlendHint) and Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
//      (applyAdditiveTransform)

struct hkaAnimationBinding
{
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2
	};
};

template <hkaAnimationBinding::BlendHint B>
static __forceinline void applyAdditiveTransform( const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut )
{
	switch ( B )
	{
	case hkaAnimationBinding::ADDITIVE:
		resultOut.setMul( poseTransform, additiveTransform );
		break;
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		resultOut.setMul( additiveTransform, poseTransform );
		break;
	}
}

void __cdecl doBlendAdditive4( hkQsTransformf* base, const hkQsTransformf* sample, const hkVector4f& sampleWeights, hkaAnimationBinding::BlendHint blendHint )
{
	hkQsTransformf b0, b1, b2, b3;
	b0 = base[0];
	b1 = base[1];
	b2 = base[2];
	b3 = base[3];

	hkQsTransformf s0, s1, s2, s3;
	s0 = sample[0];
	s1 = sample[1];
	s2 = sample[2];
	s3 = sample[3];

	hkQsTransformf a0, a1, a2, a3;
	if ( blendHint == hkaAnimationBinding::ADDITIVE_DEPRECATED )
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b3, s3, a3 );
	}
	else
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b3, s3, a3 );
	}

	b0.setInterpolate4( b0, a0, sampleWeights.getComponent<0>() );
	b1.setInterpolate4( b1, a1, sampleWeights.getComponent<1>() );
	b2.setInterpolate4( b2, a2, sampleWeights.getComponent<2>() );
	b3.setInterpolate4( b3, a3, sampleWeights.getComponent<3>() );

	base[0] = b0;
	base[1] = b1;
	base[2] = b2;
	base[3] = b3;
}
}   // namespace f4m_141fcf660
