// src/f4staging/f4blk_142010000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201b060
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14201b060 {
// Note: __forceinline on qlerp is the Havok SDK's own HK_FORCE_INLINE: hkaIndividualBlenderUtils.inl:61 (declaration) and :212 (definition), Havok 2014.1.0 r1; HK_FORCE_INLINE is __forceinline on MSVC (Common/Base/Types/hkBaseDefs.h:464).
// src: PC_PDB_2019 0x14201b060
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Playback/Utilities/hkaIndividualBlender.inl:177
// hkaBlender::blend for hkQsTransforms. x64 has 16 SIMD registers, so hkaBlender.h picks the individual (not batch) blender.
// qlerp is from hkaIndividualBlenderUtils.inl:212. Types from the shared hkPlanarPrelude.h.
#define HK_DISABLE_MATH_CONSTRUCTORS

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

    void blend(hkQsTransform* __restrict dst, const hkQsTransform* __restrict srcL, const hkQsTransform* __restrict srcR,
               const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);
}

namespace hkaIndividualBlenderUtilities
{
    // Linearly interpolates two quaternions, keeping polarity into account
    __forceinline void qlerp(hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR)
    {
        const hkSimdReal dot = srcL.m_vec.dot<4>(srcR.m_vec);
        const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
        hkSimdReal beta; beta.setFlipSign(hkSimdReal::getConstant<HK_QUADREAL_1>() - alpha, dot.lessZero());
        hkQuaternion tmp;
        tmp.m_vec.setMul(alpha, srcR.m_vec);
        tmp.m_vec.addMul(beta, srcL.m_vec);
        dst = tmp;
    }
}

// Interpolates n hkQsTransform pairs with a single alpha
void hkaBlender::blend(hkQsTransform* __restrict dst, const hkQsTransform* __restrict srcL, const hkQsTransform* __restrict srcR,
                       const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode)
{
    hkQsTransform const* __restrict srcLPtr = srcL;
    hkQsTransform const* __restrict srcRPtr = srcR;
    hkQsTransform* __restrict dstPtr = dst;

    if (rotationMode == SLERP)
    {
        // SLERP
        switch (blendMode)
        {
        case NORMAL:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, srcRPtr->m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, srcRPtr->m_scale, alpha);
            }
            break;

        case ADDITIVE:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                hkQsTransform comp;
                comp.setMul(srcL[i], srcR[i]);
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, comp.m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
            }
            break;

        case SUBTRACTIVE:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                hkQsTransform comp;
                comp.setMulMulInverse(srcL[i], srcR[i]);
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, comp.m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
            }
            break;
        }
    }
    else
    {
        // LERP
        switch (blendMode)
        {
        case NORMAL:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, srcRPtr->m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, srcRPtr->m_scale, alpha);
                }
            }
            break;

        case ADDITIVE:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    hkQsTransform comp;
                    comp.setMul(*srcLPtr, *srcRPtr);

                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
                }
            }
            break;

        case SUBTRACTIVE:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    hkQsTransform comp;
                    comp.setMulMulInverse(*srcLPtr, *srcRPtr);

                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
                }
            }
            break;
        }
    }
}
}   // namespace f4m_14201b060
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
