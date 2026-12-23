// src/f4staging/f4blk_141fa0000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa1930
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fa1930 {
// src: PC_PDB_2019 0x141fa1930
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut, hkReal* floatTracksOut2) const = 0;
    virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkReal* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    inline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const;
    hkEnum<hkaAnimation::AnimationType,int> m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut, hkReal* floatTracksOut2) const;
    virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const;
    virtual void sampleIndividualFloatTracks(float time, short const* tracks, unsigned int numTracks, float* floatTracksOut) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_transforms;
    hkArray<float,hkContainerHeapAllocator> m_floats;
};

// src: Havok 2014 hkaAnimation.inl:22
inline void hkaAnimation::getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
{
    const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;
    const hkSimdReal t = hkSimdReal::fromFloat(time);
    hkSimdReal frameFloat;
    hkSimdReal d; d.load<1>(&m_duration);
    hkSimdReal q = t / d;
    frameFloat.setFromInt32((hkInt32)maxFrameIndex);
    frameFloat.mul(q);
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

void hkaInterleavedUncompressedAnimation::sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* floatTracksOut) const
{
    const hkaInterleavedUncompressedAnimation* self = this;
    hkUint32 frameIndex;
    hkReal deltaR = time;
    {
        const hkUint32 maxFrameIndex = self->getNumOriginalFrames() - 1;
        const hkSimdReal t = hkSimdReal::fromFloat(deltaR);
        hkSimdReal d; d.load<1>(&self->m_duration);
        hkSimdReal q = t / d;
        hkSimdReal frameFloat;
        frameFloat.setFromInt32((hkInt32)maxFrameIndex);
        frameFloat.mul(q);
        frameFloat.zeroIfFalse(d.greaterZero());
        hkSimdReal floorFrame;
        floorFrame.setFloor(frameFloat);
        floorFrame.storeSaturateInt32((hkInt32*)&frameIndex);
        if (frameIndex > maxFrameIndex - 1)
        {
            frameIndex = maxFrameIndex - 1;
            time = hkReal(1);
        }
        else
        {
            hkSimdReal clampedDelta;
            clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
            time = clampedDelta.getReal();
        }
    }
    const hkSimdReal delta = hkSimdReal::fromFloat(time);
    for (hkUint32 i = 0; i < numTracks; i++)
    {
        hkInt16 track = tracks[i];
        if (track >= 0 && track < self->m_numberOfFloatTracks)
        {
            const float* f = self->m_floats.begin() + frameIndex * self->m_numberOfFloatTracks;
            hkSimdReal a; a.load<1>(&f[track]);
            hkSimdReal b; b.load<1>(&f[track + self->m_numberOfFloatTracks]);
            hkSimdReal r = b - a; r.mul(delta); r.add(a);
            r.store<1>(&floatTracksOut[i]);
        }
    }
}
}   // namespace f4m_141fa1930
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fa1ad0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141fa1ad0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    const hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    hkArray<hkQsTransformf> m_transforms;
    void transformTrack(int track, const hkQsTransformf& transform);
};

// src: PC_PDB_2019 0x141fa1ad0
void hkaInterleavedUncompressedAnimation::transformTrack(int track, const hkQsTransformf& transform)
{
    const int numFrames = m_transforms.getSize() / m_numberOfTransformTracks;
    for (int frame = 0; frame < numFrames; ++frame) {
        const int stride = m_numberOfTransformTracks;
        hkQsTransformf* samples = m_transforms.begin();
        const int writeIndex = frame * stride + track;
        const hkLong readIndex = static_cast<hkLong>(frame) * stride + track;
        const hkQsTransformf original = samples[readIndex];
        samples[writeIndex].setMul(transform, original);
    }
}
}   // namespace f4m_141fa1ad0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
