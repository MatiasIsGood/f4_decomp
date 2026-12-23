// src/f4staging/f4blk_141870000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141874120
namespace f4m_141874120 {
namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0
    };
}

class hkQsTransformf
{
public:
    long long m_translation;
    long long m_rotation;
    long long m_scale;
};

class hkaSkeletonMapper
{
public:
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           hkaAnimationBinding::BlendHint blendHint) const;
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           const short* a, const short* b,
                           hkaAnimationBinding::BlendHint blendHint,
                           const float* c, float* d) const;
};

// src: PC_PDB_2019 0x141874120
void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                                          hkQsTransformf* poseBLocalSpaceInOut,
                                          hkaAnimationBinding::BlendHint blendHint) const
{
    mapPoseLocalSpace(poseALocalSpace, poseBLocalSpaceInOut,
                      (const short*)0, (const short*)0, blendHint,
                      (const float*)0, (float*)0);
}
}   // namespace f4m_141874120

// @f4 0x141874270
namespace f4m_141874270 {
class hkQsTransformf {
public:
    uint8_t pad[48];
};

struct hkContainerHeapAllocator {};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
};

class hkaAnimationBinding {
public:
    enum BlendHint {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };
};

class hkReferencedObject {
public:
    uint8_t pad[16];
};

class hkaSkeletonMapperData {
public:
    uint8_t pad[176];
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
    void mapPoseLocalSpace(
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut) const;

    hkaSkeletonMapperData m_mapping;

private:
    static void mapPoseLocalSpaceInternal(
        const hkaSkeletonMapperData& mapping,
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const short* partitionIndicesA,
        const short* partitionIndicesB,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndices,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut);
};

// src: PC_PDB_2019 0x141874270
void hkaSkeletonMapper::mapPoseLocalSpace(
    const hkQsTransformf* poseALocalSpaceOriginal,
    hkQsTransformf* poseBLocalSpaceInOut,
    const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
    hkaAnimationBinding::BlendHint blendHint,
    bool mapToFullPose,
    const float* weightsA,
    float* weightsBOut) const {
    mapPoseLocalSpaceInternal(
        m_mapping,
        poseALocalSpaceOriginal,
        poseBLocalSpaceInOut,
        nullptr,
        nullptr,
        partitionIndicesA,
        blendHint,
        mapToFullPose,
        weightsA,
        weightsBOut);
}
}   // namespace f4m_141874270

// @f4 0x1418742f0
namespace f4m_1418742f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0xb4];
    int mb4; // +0xb4
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

void FUN_1418733e0(Object*, void*, void*, void*, int);
void FUN_141874120(Object*, void*, void*, int);
Object3* FUN_1418bc8f0(void*);
Object2* FUN_1418bc910(void*, void*, void*, int);
Object5* FUN_1418bd750(void*);
Object4* FUN_1418bd780(void*);

void FUN_1418742f0(Object* apArg1, void* apArg2, void* apArg3, int apArg4)
{
    if (apArg1->mb4 == 0)
    {
        Object2* result = (Object2*)(FUN_1418bc910(apArg2, apArg2, apArg3, apArg4));
        void* value2 = result->m0;
        Object3* result2 = (Object3*)FUN_1418bc8f0(apArg3);
        void* value4 = result2->m0;
        Object4* result3 = (Object4*)FUN_1418bd780(apArg3);
        FUN_1418733e0(apArg1, value2, value4, result3->m0, apArg4);
    }
    else
    {
        if (apArg1->mb4 == 1)
        {
            Object3* result5 = (Object3*)FUN_1418bc8f0(apArg2);
            void* value8 = result5->m0;
            Object5* result6 = (Object5*)FUN_1418bd750(apArg3);
            FUN_141874120(apArg1, value8, result6->m0, 0);
        }
    }
}
}   // namespace f4m_1418742f0

// @f4 0x1418743a0
namespace f4m_1418743a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x33];
    int mb4; // +0xb4
};

void FUN_141876e40(int, void*, void*, void*);

void FUN_1418743a0(Object* apArg1, void* apArg2, void* apArg3)
{
    FUN_141876e40(apArg1->mb4, apArg3, &apArg1->m80, apArg2);
}
}   // namespace f4m_1418743a0

// @f4 0x1418747c0
namespace f4m_1418747c0 {
void FUN_1418749d0();

void FUN_1418747c0(void)
{
    FUN_1418749d0();
    return;
}
}   // namespace f4m_1418747c0

// @f4 0x1418747d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418747d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

class hkaAnimationBinding {
public:
    enum BlendHint { NORMAL = 0, ADDITIVE_DEPRECATED = 1, ADDITIVE = 2 };
};

class hkaSkeletonMapper {
public:
    static void combineSparsePoseWithFullPose(const hkQsTransformf* combinedPose, const hkQsTransformf* referencePose,
                                              const hkInt16* boneToTrackIndices, int startBoneIndex, int numBones,
                                              hkaAnimationBinding::BlendHint additiveHint, hkQsTransformf* poseOut);
    static void additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                             const hkQsTransformf* referencePose,
                                                             const hkInt16* boneToTrackIndices, int startBoneIndex,
                                                             int numBones, hkaAnimationBinding::BlendHint additiveHint,
                                                             hkQsTransformf* additivePoseOut);
};

// src: PC_PDB_2019 0x1418747d0
void hkaSkeletonMapper::additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                                     const hkQsTransformf* referencePose,
                                                                     const hkInt16* boneToTrackIndices,
                                                                     int startBoneIndex, int numBones,
                                                                     hkaAnimationBinding::BlendHint additiveHint,
                                                                     hkQsTransformf* additivePoseOut) {
    hkQsTransformf* inverseReference = hkAllocateStack<hkQsTransformf>(numBones);
    for (int i = 0; i < numBones; i++) {
        const hkQsTransformf& reference = referencePose[startBoneIndex + i];
        hkQsTransformf& inverse = inverseReference[i];
        hkVector4f& translation = inverse.m_translation;
        translation.setRotatedInverseDir(reference.m_rotation, reference.m_translation);
        translation.setNeg<4>(translation);
        inverse.m_rotation.setInverse(reference.m_rotation);
        inverse.m_scale.setReciprocal(reference.m_scale);
        inverse.m_scale.zeroComponent<3>();
    }
    combineSparsePoseWithFullPose(combinedPose, inverseReference, boneToTrackIndices, 0, numBones, additiveHint,
                                  additivePoseOut);
    hkDeallocateStack(inverseReference, numBones);
}
}   // namespace f4m_1418747d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418749d0
namespace f4m_1418749d0 {
// src: PC_PDB_2019 0x1418749d0
// The animation classes below are minimal stand-ins for the types this unit
// needs; only the members and signatures used here are declared.

namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0,
        BLEND_HINT_ADDITIVE = 1,
        BLEND_HINT_ADDITIVE_SEQUENTIAL = 2
    };
}

class hkaAdditiveAnimationUtility
{
public:
    static void applyAdditiveTransform(hkQsTransformf const& reference,
                                       hkQsTransformf const& delta,
                                       hkaAnimationBinding::BlendHint hint,
                                       hkQsTransformf& result);
};

class hkaSkeletonMapper
{
public:
    static void combineSparsePoseWithFullPose(
        hkQsTransformf const* sparsePose,
        hkQsTransformf const* fullPose,
        short const* sparsePoseBoneToTrackIndices,
        int startBoneIndex,
        int numBones,
        hkaAnimationBinding::BlendHint additiveHint,
        hkQsTransformf* sparseMulFull_sparseOut);
};

void hkaSkeletonMapper::combineSparsePoseWithFullPose(
    hkQsTransformf const* sparsePose,
    hkQsTransformf const* fullPose,
    short const* sparsePoseBoneToTrackIndices,
    int startBoneIndex,
    int numBones,
    hkaAnimationBinding::BlendHint additiveHint,
    hkQsTransformf* sparseMulFull_sparseOut)
{
    if (!sparsePoseBoneToTrackIndices)
    {
        for (int i = 0; i < numBones; ++i)
        {
            hkaAdditiveAnimationUtility::applyAdditiveTransform(
                fullPose[startBoneIndex + i], sparsePose[i], additiveHint,
                sparseMulFull_sparseOut[i]);
        }
    }
    else
    {
        hkQsTransformf trackTransform;
        for (int i = 0; i < numBones; ++i)
        {
            const short index = sparsePoseBoneToTrackIndices[i];
            if (index >= 0)
            {
                trackTransform = sparsePose[index];
                hkaAdditiveAnimationUtility::applyAdditiveTransform(
                    fullPose[i], trackTransform, additiveHint,
                    sparseMulFull_sparseOut[index]);
            }
        }
    }
}
}   // namespace f4m_1418749d0
