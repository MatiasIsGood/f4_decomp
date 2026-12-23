// src/f4staging/f4blk_141880000_5_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418853d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1418853d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void transformLocalBoneToModelBone(int, const short *, const hkQsTransformf *, hkQsTransformf &);
};

// src: PC_PDB_2019 0x1418853d0
void hkaSkeletonUtils::transformLocalBoneToModelBone(int boneIndex, const short *parentIndices,
        const hkQsTransformf *poseLocal, hkQsTransformf &boneModelOut) {
    boneModelOut = poseLocal[boneIndex];
    int parent = parentIndices[boneIndex];
    while (parent >= 0) {
        boneModelOut.setMul(poseLocal[parent], boneModelOut);
        parent = parentIndices[parent];
    }
}
}   // namespace f4m_1418853d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885580
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885580 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void transformModelPoseToWorldPose(int, const hkQsTransformf &, const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885580
void hkaSkeletonUtils::transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf &worldFromModel,
        const hkQsTransformf *__restrict poseModel, hkQsTransformf *__restrict poseWorldOut) {
    for (int i = 0; i < numTransforms; ++i)
        poseWorldOut[i].setMul(worldFromModel, poseModel[i]);
}
}   // namespace f4m_141885580
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885710
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885710 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void transformWorldPoseToModelPose(int, const hkQsTransformf &, const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885710
void hkaSkeletonUtils::transformWorldPoseToModelPose(int numTransforms, const hkQsTransformf &worldFromModel,
        const hkQsTransformf *__restrict poseWorld, hkQsTransformf *__restrict poseModelOut) {
    for (int i = 0; i < numTransforms; ++i)
        poseModelOut[i].setMulInverseMul(worldFromModel, poseWorld[i]);
}
}   // namespace f4m_141885710
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885920
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885920 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void transformLocalPoseToWorldPose(int, const short *, const hkQsTransformf &, const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885920
void hkaSkeletonUtils::transformLocalPoseToWorldPose(int numTransforms, const short *parentIndices,
        const hkQsTransformf &worldFromModel, const hkQsTransformf *__restrict poseLocal,
        hkQsTransformf *__restrict poseWorldOut) {
    for (int i = 0; i < numTransforms; ++i) {
        const int parent = parentIndices[i];
        const hkQsTransformf &worldFromParent = parent != -1 ? poseWorldOut[parent] : worldFromModel;
        poseWorldOut[i].setMul(worldFromParent, poseLocal[i]);
    }
}
}   // namespace f4m_141885920
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885aa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885aa0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void transformWorldPoseToLocalPose(int, const short *, const hkQsTransformf &,
                                               const hkQsTransformf *__restrict, hkQsTransformf *__restrict);
};

// src: PC_PDB_2019 0x141885aa0
void hkaSkeletonUtils::transformWorldPoseToLocalPose(int numTransforms, const short *parentIndices,
        const hkQsTransformf &worldFromModel, const hkQsTransformf *__restrict poseWorld,
        hkQsTransformf *__restrict poseLocalOut) {
    for (int i = 0; i < numTransforms; ++i) {
        const int parent = parentIndices[i];
        const hkQsTransformf &worldFromParent = parent != -1 ? poseWorld[parent] : worldFromModel;
        poseLocalOut[i].setMulInverseMul(worldFromParent, poseWorld[i]);
    }
}
}   // namespace f4m_141885aa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885e10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885e10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void blendPoses(unsigned int numBones, const hkQsTransformf *__restrict poseA, const hkQsTransformf *poseB,
                           float weight, hkQsTransformf *poseOut);
};

// src: PC_PDB_2019 0x141885e10
void hkaSkeletonUtils::blendPoses(unsigned int numBones, const hkQsTransformf *__restrict poseA, const hkQsTransformf *poseB,
                                  float weight, hkQsTransformf *poseOut) {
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
}   // namespace f4m_141885e10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885f30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141885f30 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


class hkaSkeletonUtils {
public:
    static void blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                  const hkQsTransformf *__restrict poseB, const float *__restrict weights,
                                  hkQsTransformf *__restrict poseOut);
};

// src: PC_PDB_2019 0x141885f30
void hkaSkeletonUtils::blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, const float *__restrict weights,
                                         hkQsTransformf *__restrict poseOut) {
    for (unsigned int i = 0; i < numBones; ++i) {
        hkSimdFloat32 w;
        w.load<1>(&weights[i]);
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
}   // namespace f4m_141885f30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
