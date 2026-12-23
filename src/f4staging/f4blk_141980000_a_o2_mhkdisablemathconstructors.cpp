// src/f4staging/f4blk_141980000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14198a6a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14198a6a0 {
// hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform  // src: PC_PDB_2019 0x14198a6a0
// Written after the Havok 2014.1.0 SDK headers (Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h and
// .inl, Animation/Animation/Animation/hkaAnimationBinding.h).
// The additive transform of an original transform against a base transform, for the default blend hint (ADDITIVE).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimationBinding.h (its blend hints); a private stand-in
// until include/ has the class
class hkaAnimationBinding
{
public:
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2,
	};
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h (the members this file
// uses); a private stand-in until include/ has the class
class hkaAdditiveAnimationUtility
{
public:
	template<hkaAnimationBinding::BlendHint>
	static void __cdecl computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
	static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
template <hkaAnimationBinding::BlendHint HINT>
void __forceinline __cdecl hkaAdditiveAnimationUtility::computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	switch (HINT)
	{
	case hkaAnimationBinding::ADDITIVE:
		{
			resultOut.setMulInverseMul( baseTransform, origTransform );
			break;
		}
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		{
			resultOut.setMulMulInverse( origTransform, baseTransform );
			break;
		}
	}
}

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaAdditiveAnimationUtility.obj): the .cpp is not shipped; its debug
// build calls the ADDITIVE instance
void __cdecl hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	computeAdditiveTransform<hkaAnimationBinding::ADDITIVE>( origTransform, baseTransform, resultOut );
}
}   // namespace f4m_14198a6a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198a850
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14198a850 {
// hkaAdditiveAnimationUtility::applyAdditiveTransform  // src: PC_PDB_2019 0x14198a850
// Written after the Havok 2014.1.0 SDK headers (Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h and .inl).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimationBinding.h (the blend hints only); a private
// stand-in until include/ has the class
class hkaAnimationBinding
{
public:
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2,
    };
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h (the members this file
// uses); a private stand-in until include/ has the class
class hkaAdditiveAnimationUtility
{
public:
    template <hkaAnimationBinding::BlendHint Hint>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkaAnimationBinding::BlendHint blendHint, hkQsTransformf& resultOut);
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
// Applies an additive transform to a pose transform as the blend hint asks (only the two additive hints are supported).
template <hkaAnimationBinding::BlendHint Hint>
__forceinline void hkaAdditiveAnimationUtility::applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    switch (Hint)
    {
    case hkaAnimationBinding::ADDITIVE:
        {
            resultOut.setMul(poseTransform, additiveTransform);
            break;
        }
    case hkaAnimationBinding::ADDITIVE_DEPRECATED:
        {
            resultOut.setMul(additiveTransform, poseTransform);
            break;
        }
    }
}

// Applies the additive transform for a blend hint known only at run time; other hints are not supported.
void hkaAdditiveAnimationUtility::applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkaAnimationBinding::BlendHint blendHint, hkQsTransformf& resultOut)
{
    switch (blendHint)
    {
    case hkaAnimationBinding::ADDITIVE:
        {
            applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>(poseTransform, additiveTransform, resultOut);
            break;
        }
    case hkaAnimationBinding::ADDITIVE_DEPRECATED:
        {
            applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>(poseTransform, additiveTransform, resultOut);
            break;
        }
    }
}
}   // namespace f4m_14198a850
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198aa10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14198aa10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAdditiveAnimationUtility {
public:
    template <int T>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
};

// src: PC_PDB_2019 0x14198aa10
template <>
void hkaAdditiveAnimationUtility::applyAdditiveTransform<1>(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(additiveTransform.m_rotation, poseTransform.m_translation);
    resultOut.m_translation.setAdd(additiveTransform.m_translation, extraTrans);
    resultOut.m_rotation.setMul(additiveTransform.m_rotation, poseTransform.m_rotation);
    resultOut.m_scale.setMul(additiveTransform.m_scale, poseTransform.m_scale);
}
}   // namespace f4m_14198aa10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198ab10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14198ab10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAdditiveAnimationUtility {
public:
    template <int T>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
};

// src: PC_PDB_2019 0x14198ab10
template <>
void hkaAdditiveAnimationUtility::applyAdditiveTransform<2>(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(poseTransform.m_rotation, additiveTransform.m_translation);
    resultOut.m_translation.setAdd(poseTransform.m_translation, extraTrans);
    resultOut.m_rotation.setMul(poseTransform.m_rotation, additiveTransform.m_rotation);
    resultOut.m_scale.setMul(poseTransform.m_scale, additiveTransform.m_scale);
}
}   // namespace f4m_14198ab10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198ac10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14198ac10 {
// hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform_14198ac10  // src: PC_PDB_2019 0x14198ac10
// Written after the Havok 2014.1.0 SDK headers (Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h and
// .inl, Animation/Animation/Animation/hkaAnimationBinding.h).
// The additive transform of an original transform against a base transform, for the default blend hint (ADDITIVE).
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimationBinding.h (its blend hints); a private stand-in
// until include/ has the class
class hkaAnimationBinding
{
public:
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2,
	};
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h (the members this file
// uses); a private stand-in until include/ has the class
class hkaAdditiveAnimationUtility
{
public:
	template<hkaAnimationBinding::BlendHint>
	static void __cdecl computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
	static void __cdecl computeDefaultAdditiveTransform_14198ac10( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
template <hkaAnimationBinding::BlendHint HINT>
void __forceinline __cdecl hkaAdditiveAnimationUtility::computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	switch (HINT)
	{
	case hkaAnimationBinding::ADDITIVE:
		{
			resultOut.setMulInverseMul( baseTransform, origTransform );
			break;
		}
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		{
			resultOut.setMulMulInverse( origTransform, baseTransform );
			break;
		}
	}
}

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaAdditiveAnimationUtility.obj): the .cpp is not shipped; its debug
// build calls the ADDITIVE instance
void __cdecl hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform_14198ac10( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	computeAdditiveTransform<hkaAnimationBinding::ADDITIVE>( origTransform, baseTransform, resultOut );
}
}   // namespace f4m_14198ac10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
