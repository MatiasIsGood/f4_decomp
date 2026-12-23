// src/f4staging/f4blk_141ec0000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec4740
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec4740 {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141ec4740); hkl_getFrameAndDelta ported from Havok 2014.1 hkaAnimation.inl:22-49 (HK_FORCE_INLINE at :22, free helper), hkl_getBlockAndTime from hkaSplineCompressedAnimation.inl:193-209 (HK_FORCE_INLINE at :193, free helper); PDB-named virtual declarations (hkaAnimation slots 4-9) added to the layout class for the getNumOriginalFrames call: HELD
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaCompression;
class hkaSplineCompressedAnimation;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    virtual void sampleIndividualTransformTracks(float time, short const * tracks, unsigned int numTracks, hkQsTransformf * transformTracksOut) const;   // the target
private:
    template<int V0> void sampleTranslation(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkVector4f &) const;   // callee 0x141ec7620 (member template declaration)
    template<int V0> void sampleRotation(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkQuaternionf &) const;   // callee 0x141ec7510 (member template declaration)
    template<int V0> void sampleScale(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkVector4f &) const;   // callee 0x141ec7560 (member template declaration)
public:
    int m_numFrames;   // 0x38
    int m_numBlocks;   // 0x3c
    int m_maxFramesPerBlock;   // 0x40
    int m_maskAndQuantizationSize;   // 0x44
    float m_blockDuration;   // 0x48
    float m_blockInverseDuration;   // 0x4c
    float m_frameDuration;   // 0x50
    hkArray<unsigned int,hkContainerHeapAllocator> m_blockOffsets;   // 0x58
    hkArray<unsigned int,hkContainerHeapAllocator> m_floatBlockOffsets;   // 0x68
    hkArray<unsigned int,hkContainerHeapAllocator> m_transformOffsets;   // 0x78
    hkArray<unsigned int,hkContainerHeapAllocator> m_floatOffsets;   // 0x88
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x98
    int m_endian;   // 0xa8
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
class hkaCompression
{
public:
    static unsigned char const * computePackedNurbsOffsets(unsigned char const * base, unsigned int const * m_blockOffsets, unsigned int block, unsigned int maskAndQuantizationSize);   // callee 0x141fbeb60
};


// ported from Havok 2014.1 hkaAnimation.inl:22-49 (hkaAnimation::getFrameAndDelta, HK_FORCE_INLINE at :22), as a free helper
static __forceinline void hkl_getFrameAndDelta(const hkaAnimation* anim, hkReal time, hkUint32& frameOut, hkReal& deltaOut)
{
    const hkUint32 maxFrameIndex = anim->getNumOriginalFrames() - 1;
    const hkSimdReal t = hkSimdReal::fromFloat(time);
    hkSimdReal frameFloat;
    hkSimdReal d; d.load<1>(&anim->m_duration);
    frameFloat.setFromInt32((hkInt32)maxFrameIndex);
    frameFloat.mul(t / d);
    frameFloat.zeroIfFalse(d.greaterZero());
    hkSimdReal floorFrame;
    floorFrame.setFloor(frameFloat);
    floorFrame.storeSaturateInt32((hkInt32*)&frameOut);
    if (frameOut > maxFrameIndex - 1)
    {
        frameOut = maxFrameIndex - 1;
        deltaOut = hkReal(1);
        return;
    }
    hkSimdReal clampedDelta;
    clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
    deltaOut = clampedDelta.getReal();
}

// ported from Havok 2014.1 hkaSplineCompressedAnimation.inl:193-209 (getBlockAndTime, HK_FORCE_INLINE at :193), as a free helper
static __forceinline void hkl_getBlockAndTime(const hkaSplineCompressedAnimation* anim, hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut)
{
    blockOut = frame / (anim->m_maxFramesPerBlock - 1);
    blockOut = hkMath::max2(blockOut, 0);
    blockOut = hkMath::min2(blockOut, anim->m_numBlocks - 1);
    const hkUint32 firstFrameOfBlock = blockOut * (anim->m_maxFramesPerBlock - 1);
    const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
    blockTimeOut = realFrame * anim->m_frameDuration;
    quantizedTimeOut = static_cast<hkUint8>((blockTimeOut * anim->m_blockInverseDuration) * (anim->m_maxFramesPerBlock - 1));
}

void hkaSplineCompressedAnimation::sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformTracksOut) const
{
    hkUint32 frame;
    hkReal delta;
    hkl_getFrameAndDelta(this, time, frame, delta);
    int block;
    hkReal blockTime;
    hkUint8 quantizedTime;
    hkl_getBlockAndTime(this, frame, delta, block, blockTime, quantizedTime);

    for (hkUint32 i = 0; i < numTracks; i++)
    {
        const short track = tracks[i];
        if (track < 0 || track >= m_numberOfTransformTracks)
        {
            transformTracksOut[i].setZero();
            continue;
        }
        const hkUint8* data = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, m_transformOffsets[block * m_numberOfTransformTracks + track]);
        const hkUint8* masks = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, track * 4);
        const hkUint8 packed = masks[0];
        int translationQ = (packed >> 0) & 0x03;
        int rotationQ = (packed >> 2) & 0x0F;
        int scaleQ = (packed >> 6) & 0x03;
        switch (translationQ)
        {
        case 0:
            sampleTranslation<0>(blockTime, quantizedTime, masks[1], data, transformTracksOut[i].m_translation);
            break;
        case 1:
            sampleTranslation<1>(blockTime, quantizedTime, masks[1], data, transformTracksOut[i].m_translation);
            break;
        }
        switch (rotationQ)
        {
        case 0:
            sampleRotation<0>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 1:
            sampleRotation<1>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 2:
            sampleRotation<2>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 3:
            sampleRotation<3>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 4:
            sampleRotation<4>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 5:
            sampleRotation<5>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        }
        switch (scaleQ)
        {
        case 0:
            sampleScale<0>(blockTime, quantizedTime, masks[3], data, transformTracksOut[i].m_scale);
            break;
        case 1:
            sampleScale<1>(blockTime, quantizedTime, masks[3], data, transformTracksOut[i].m_scale);
            break;
        }
    }
}
}   // namespace f4m_141ec4740
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
