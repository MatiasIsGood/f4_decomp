// src/f4staging/f4blk_141fa0000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fac710
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fac710 {
// src: rebuilt from the listing and PDB layouts; getFrameAndDelta from Havok 2014 hkaQuantizedAnimation.inl:33-65 (HK_FORCE_INLINE at :33)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkLocalFrame;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaBone;
class hkaQuantizedAnimation;
class hkaSkeleton;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    static void sampleFullPose(unsigned char const * headerData, int numBones, int numFloats, hkQsTransformf * bonesOut, float * floatsOut, float * boneWeightsOut, float * floatWeightsOut, hkQsTransformf const * referencePose, float const * referenceFloats, hkQsTransformf * bonesScratch0, hkQsTransformf * bonesScratch1, float * floatsScratch0, float * floatsScratch1, float time, bool useSlerp, float frameSteppingTolerance);   // the target
    static void sampleFullPose(unsigned char const * headerData, unsigned char const * frameData0, unsigned char const * frameData1, int numBones, int numFloats, hkQsTransformf * bonesOut, float * floatsOut, float * boneWeightsOut, float * floatWeightsOut, hkQsTransformf const * referencePose, float const * referenceFloats, hkQsTransformf * bonesScratch0, hkQsTransformf * bonesScratch1, float * floatsScratch0, float * floatsScratch1, float delta, bool useSlerp, float frameSteppingTolerance);   // callee 0x141fac8b0
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton* m_skeleton;   // 0x50
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    // havok/source/animation/animation/animation/hkaannotationtrack.h:32  (size 0x10)
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};


// Havok 2014 hkaQuantizedAnimation.h:244 (QuantizedAnimationHeader), copied at file scope
struct QuantizedAnimationHeader
{
    unsigned short m_headerSize;
    unsigned short m_numBones;
    unsigned short m_numFloats;
    unsigned short m_numFrames;
    float m_duration;
    unsigned short m_numStaticTranslations;
    unsigned short m_numStaticRotations;
    unsigned short m_numStaticScales;
    unsigned short m_numStaticFloats;
    unsigned short m_numDynamicTranslations;
    unsigned short m_numDynamicRotations;
    unsigned short m_numDynamicScales;
    unsigned short m_numDynamicFloats;
    unsigned short m_frameSize;
    unsigned short m_staticElementsOffset;
    unsigned short m_dynamicElementsOffset;
    unsigned short m_staticValuesOffset;
    unsigned short m_dynamicRangeMinimumsOffset;
    unsigned short m_dynamicRangeSpansOffset;
};

// Havok 2014 hkaQuantizedAnimation.inl:36 (HK_FORCE_INLINE getFrameAndDelta)
__forceinline static void getFrameAndDelta(const unsigned char* data, float time, unsigned int& frameOut, float& deltaOut)
{
    const QuantizedAnimationHeader* header = reinterpret_cast<const QuantizedAnimationHeader*>(data);
    const unsigned int maxFrameIndex = header->m_numFrames - 1;
    const hkSimdFloat32 t = hkSimdFloat32::fromFloat(time);
    hkSimdFloat32 frameFloat; frameFloat.setReciprocal(hkSimdFloat32::fromFloat(header->m_duration));
    frameFloat.mul(t * hkSimdFloat32::fromInt32(maxFrameIndex));
    unsigned int frame; frameFloat.storeSaturateInt32((int*)&frame);
    bool lastFrame = frame > maxFrameIndex - 1;
    if (lastFrame)
    {
        deltaOut = 1.0f;
        frameOut = maxFrameIndex - 1;
    }
    else
    {
        frameOut = frame;
        const hkSimdFloat32 frameDelta = frameFloat - hkSimdFloat32::fromInt32(frame);
        hkSimdFloat32 clampedDelta; clampedDelta.setClampedZeroOne(frameDelta);
        deltaOut = clampedDelta.getReal();
    }
}

void hkaQuantizedAnimation::sampleFullPose(const unsigned char* headerData, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* referencePose, const float* referenceFloats, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1, float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp, float frameSteppingTolerance)
{
    unsigned int frame;
    float delta;
    getFrameAndDelta(headerData, time, frame, delta);
    const QuantizedAnimationHeader* header = reinterpret_cast<const QuantizedAnimationHeader*>(headerData);
    const int frame0Off = header->m_headerSize + frame * header->m_frameSize;
    const int frame1Off = header->m_headerSize + (frame + 1) * header->m_frameSize;
    sampleFullPose(headerData, headerData + frame0Off, headerData + frame1Off, numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, referencePose, referenceFloats, bonesScratch0, bonesScratch1, floatsScratch0, floatsScratch1, delta, useSlerp, frameSteppingTolerance);
}
}   // namespace f4m_141fac710
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
