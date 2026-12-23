// src/f4staging/f4blk_141ec0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ec8550
namespace f4m_141ec8550 {
class hkaAnimation : public hkReferencedObject {
public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation {};
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    struct TrackCompressionParams {
        float m_rotationTolerance, m_translationTolerance, m_scaleTolerance, m_floatingTolerance;
        unsigned short m_rotationDegree, m_translationDegree, m_scaleDegree, m_floatingDegree;
        enum RotationQuantization { POLAR32 };
        enum ScalarQuantization { BITS8 };
        hkEnum<RotationQuantization, unsigned char> m_rotationQuantizationType;
        hkEnum<ScalarQuantization, unsigned char> m_translationQuantizationType, m_scaleQuantizationType, m_floatQuantizationType;
    };
    struct PerTrackCompressionParams {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<int> m_trackIndexToPaletteIndex;
        hkArray<int> m_floatTrackIndexToPaletteIndex;
    };
    struct AnimationCompressionParams;
private:
    void initialize(const hkaInterleavedUncompressedAnimation&, const TrackCompressionParams&, const AnimationCompressionParams&);
    void initialize(const hkaInterleavedUncompressedAnimation&, const PerTrackCompressionParams&, const AnimationCompressionParams&);
};

// src: PC_PDB_2019 0x141ec8550
void hkaSplineCompressedAnimation::initialize(const hkaInterleavedUncompressedAnimation& raw, const TrackCompressionParams& trackParams, const AnimationCompressionParams& animationParams) {
    PerTrackCompressionParams ptcp;
    ptcp.m_parameterPalette.pushBack(trackParams);
    ptcp.m_trackIndexToPaletteIndex.setSize(raw.m_numberOfTransformTracks);
    ptcp.m_floatTrackIndexToPaletteIndex.setSize(raw.m_numberOfFloatTracks);
    for (int i = 0; i < raw.m_numberOfTransformTracks; ++i)
        ptcp.m_trackIndexToPaletteIndex[i] = 0;
    for (int i = 0; i < raw.m_numberOfFloatTracks; ++i)
        ptcp.m_floatTrackIndexToPaletteIndex[i] = 0;
    initialize(raw, ptcp, animationParams);
}
}   // namespace f4m_141ec8550
