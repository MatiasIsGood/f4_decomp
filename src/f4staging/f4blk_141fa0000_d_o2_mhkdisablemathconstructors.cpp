// src/f4staging/f4blk_141fa0000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fad040
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fad040 {
// src: rebuilt from the listing and PDB layouts; QuantizedAnimationHeader copied from Havok 2014 hkaQuantizedAnimation.h:244; hkAllocateStack/hkDeallocateStack are the prelude's (SDK hkMemoryRouter.h:310,323)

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
    struct DataChunk;
    enum AnimationType {};   // enumerators are not in the PDB facts
    struct DataChunk
    {
        const unsigned char* m_data;   // 0x0
        unsigned int m_size;   // 0x8
    };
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
    static void samplePartialWithDataChunks(unsigned int frameIndex, float frameDelta, unsigned int maxNumTransformTracks, unsigned int maxNumFloatTracks, hkQsTransformf const * referenceTransforms, float const * referenceFloats, hkaAnimation::DataChunk const * dataChunks, int numDataChunks, hkQsTransformf * transformTracksOut, float * floatTracksOut);   // the target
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
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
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

extern const float DAT_142c4b194;
void hkaQuantizedAnimation::samplePartialWithDataChunks(unsigned int frameIndex, float frameDelta, unsigned int maxNumTransformTracks, unsigned int maxNumFloatTracks, const hkQsTransformf* referenceTransforms, const float* referenceFloats, const hkaAnimation::DataChunk* dataChunks, int numDataChunks, hkQsTransformf* transformTracksOut, float* floatTracksOut)
{
    const unsigned char* headerData = dataChunks[1].m_data;
    const unsigned char* frame0Data = dataChunks[2].m_data;
    const unsigned char* frame1Data = dataChunks[3].m_data;
    const QuantizedAnimationHeader* header = reinterpret_cast<const QuantizedAnimationHeader*>(headerData);
    const unsigned int numBones = header->m_numBones;
    const unsigned int numFloats = header->m_numFloats;
    const int nb = (numBones + 3) & ~3;
    const int nf = (numFloats + 3) & ~3;

    hkQsTransformf* bones = hkAllocateStack<hkQsTransformf>(nb);
    hkQsTransformf* bonesScratch0 = hkAllocateStack<hkQsTransformf>(nb);
    hkQsTransformf* bonesScratch1 = hkAllocateStack<hkQsTransformf>(nb);
    float* boneWeights = hkAllocateStack<float>(nb);
    float* floats = hkAllocateStack<float>(nf);
    float* floatsScratch0 = hkAllocateStack<float>(nf);
    float* floatsScratch1 = hkAllocateStack<float>(nf);
    float* floatWeights = hkAllocateStack<float>(nf);

    sampleFullPose(headerData, frame0Data, frame1Data, numBones, numFloats, bones, floats, boneWeights, floatWeights, referenceTransforms, referenceFloats, bonesScratch0, bonesScratch1, floatsScratch0, floatsScratch1, frameDelta, true, DAT_142c4b194);

    unsigned int i = 0;
    unsigned int j = 0;
    for (; i < numBones && j < maxNumTransformTracks; i++)
    {
        if (!(0.0f >= boneWeights[i]))
        {
            *transformTracksOut++ = bones[i];
            j++;
        }
    }
    i = 0; j = 0;
    for (; i < numFloats && j < maxNumFloatTracks; i++)
    {
        if (!(0.0f >= floatWeights[i]))
        {
            *floatTracksOut++ = floats[i];
            j++;
        }
    }

    hkDeallocateStack<float>(floatWeights, nf);
    hkDeallocateStack<float>(floatsScratch1, nf);
    hkDeallocateStack<float>(floatsScratch0, nf);
    hkDeallocateStack<float>(floats, nf);
    hkDeallocateStack<float>(boneWeights, nb);
    hkDeallocateStack<hkQsTransformf>(bonesScratch1, nb);
    hkDeallocateStack<hkQsTransformf>(bonesScratch0, nb);
    hkDeallocateStack<hkQsTransformf>(bones, nb);
}
}   // namespace f4m_141fad040
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
