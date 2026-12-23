// src/f4staging/f4blk_1418a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418ad610
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418ad610 {
#define g_vectorfConstants DAT_143828450

class hkaAnnotationTrack;
class hkaAnimatedReferenceFrame : public hkReferencedObject {};
class hkaAnimation : public hkReferencedObject {
public:
    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf*, unsigned, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    struct DataChunk { const unsigned char *m_data; unsigned m_size; };
    virtual int getNumDataChunks(unsigned frame, float delta) const;
    virtual void getDataChunks(unsigned frame, float delta, DataChunk *chunks, int count) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    virtual void getExtractedMotionReferenceFrame(float, hkQsTransformf &) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaAnimationBinding : public hkReferencedObject {
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short> m_transformTrackToBoneIndices;
};

class hkaDefaultAnimationControl {
public:
    const hkaAnimationBinding *getAnimationBinding() const { return m_binding; }
    char m_controlData[0x38];
    const hkaAnimationBinding *m_binding;
};
class hkaSkeletonMapper {
public:
    void mapExtractedMotion(const hkQsTransformf &, hkQsTransformf &) const;
};
class hkaMirroredSkeleton {
public:
    void mirrorExtractedMotion(hkQsTransformf &) const;
};
class hkaDefaultAnimationControlMapperData : public hkReferencedObject {
public:
    const hkaSkeletonMapper *m_mapper;
};
class hkbClipGenerator {
    char m_generatorData[0xa4];
    float m_cropStartAmountLocalTime, m_cropEndAmountLocalTime;
    float m_startTime, m_playbackSpeed, m_enforcedDuration, m_userControlledTimeFraction;
    short m_animationBindingIndex;
    signed char m_mode, m_flags;
    char m_animDatas[16];
    hkaDefaultAnimationControl *m_animationControl;
    void *m_originalTriggers;
    hkaDefaultAnimationControlMapperData *m_mapperData;
    char m_playbackState[0x150-0xe8];
    hkBool m_atEnd;
    void computeMotion(const hkaMirroredSkeleton *, float, float, float, int, hkQsTransformf &) const;
};

// src: PC_PDB_2019 0x1418ad610
void hkbClipGenerator::computeMotion(const hkaMirroredSkeleton *mirroredSkeleton, float characterScale,
        float beginAnimLocalTime, float endAnimLocalTime, int loops, hkQsTransformf &motion) const {
    const hkaAnimationBinding *binding = m_animationControl->m_binding;
    const hkaAnimation *animation = m_animationControl->getAnimationBinding()
        ? m_animationControl->getAnimationBinding()->m_animation
        : hkRefPtr<hkaAnimation>();
    if (animation && !(m_flags & 32) && animation->m_extractedMotion && (!m_atEnd || (m_flags & 1))) {
        binding->m_animation->getExtractedMotionDeltaReferenceFrame(beginAnimLocalTime, endAnimLocalTime,
                m_mode == 3 ? 0 : loops, motion, m_cropStartAmountLocalTime, m_cropEndAmountLocalTime);
        motion.m_translation.mul(hkSimdFloat32::fromFloat(characterScale));
        if (m_mapperData) {
            hkQsTransformf preRetargetedMotion = motion;
            m_mapperData->m_mapper->mapExtractedMotion(preRetargetedMotion, motion);
        }
        if (m_flags & 4) mirroredSkeleton->mirrorExtractedMotion(motion);
    } else {
        motion.setIdentity();
    }
}
}   // namespace f4m_1418ad610
#pragma pop_macro("g_vectorfConstants")
