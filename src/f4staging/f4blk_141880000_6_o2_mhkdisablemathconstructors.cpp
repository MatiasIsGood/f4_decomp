// src/f4staging/f4blk_141880000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141886090
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141886090 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                  const hkQsTransformf *__restrict poseB, float weight,
                                  hkQsTransformf *__restrict poseOut);
};

// src: PC_PDB_2019 0x141886090
void hkaSkeletonUtils::blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, float weight,
                                         hkQsTransformf *__restrict poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        poseOut[i].m_translation.setInterpolate(poseA[i].m_translation, poseB[i].m_translation, w);
        hkVector4f rotB;
        rotB.setFlipSign(poseB[i].m_rotation.m_vec, poseA[i].m_rotation.m_vec.dot<4>(poseB[i].m_rotation.m_vec));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[i].m_rotation.m_vec, rotB, w);
        poseOut[i].m_scale.setInterpolate(poseA[i].m_scale, poseB[i].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[i].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
}   // namespace f4m_141886090
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418861f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1418861f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void blendPartialPoses(unsigned int numBones, short *bones, const hkQsTransformf *__restrict poseA,
                                  const hkQsTransformf *__restrict poseB, float weight, hkQsTransformf *__restrict poseOut);
};

// src: PC_PDB_2019 0x1418861f0
void hkaSkeletonUtils::blendPartialPoses(unsigned int numBones, short *bones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, float weight,
                                         hkQsTransformf *__restrict poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        const hkInt16 b = bones[i];
        poseOut[b].m_translation.setInterpolate(poseA[b].m_translation, poseB[b].m_translation, w);
        hkVector4f const bRot = poseB[b].m_rotation.m_vec;
        hkVector4f rotB;
        rotB.setFlipSign(bRot, poseA[b].m_rotation.m_vec.dot<4>(bRot));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[b].m_rotation.m_vec, rotB, w);
        poseOut[b].m_scale.setInterpolate(poseA[b].m_scale, poseB[b].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[b].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
}   // namespace f4m_1418861f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
