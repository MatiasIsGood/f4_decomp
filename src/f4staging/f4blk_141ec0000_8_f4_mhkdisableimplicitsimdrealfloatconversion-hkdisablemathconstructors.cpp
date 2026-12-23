// src/f4staging/f4blk_141ec0000_8_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec8790
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141ec8790 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS

class hkaAnimatedReferenceFrame;

struct hkaAnnotationTrack
{
    hkStringPtr m_trackName;
    hkArray<char> m_annotations;
};

extern "C" hkError* DAT_145b03130;
extern "C" hkVector4f* __cdecl FUN_141ec9ac0(hkVector4f*, const hkArray<hkVector4f>&);

class hkaCompression
{
public:
    static void __cdecl approximateNURBSCurve(
        int numSamples,
        const hkReal* sampleTimes,
        const hkVector4f* samplePoints,
        int degree,
        hkReal tolerance,
        int* numKnotsOut,
        hkReal* knotsOut,
        int* numControlPointsOut,
        hkVector4f* controlPointsOut);
};

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType
    {
        HK_UNKNOWN_ANIMATION = 0,
        HK_INTERLEAVED_ANIMATION = 1,
        HK_MIRRORED_ANIMATION = 2,
        HK_SPLINE_COMPRESSED_ANIMATION = 3,
        HK_QUANTIZED_COMPRESSED_ANIMATION = 4,
        HK_PREDICTIVE_COMPRESSED_ANIMATION = 5,
        HK_REFERENCE_POSE_ANIMATION = 6
    };

    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual int getApproxMemoryFootprint() const = 0;        // +0x40
    virtual int getNumOriginalFrames() const = 0;            // +0x48
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual int getMaxSizeOfCombinedDataChunks() const = 0;  // +0x60

    hkEnum<AnimationType, hkInt32> m_type;               // 0x10
    hkReal m_duration;                                   // 0x14
    int m_numberOfTransformTracks;                       // 0x18
    int m_numberOfFloatTracks;                           // 0x1c
    const hkaAnimatedReferenceFrame* m_extractedMotion;  // 0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;      // 0x28
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    hkArray<hkQsTransformf> m_transforms;  // 0x38
    hkArray<hkReal> m_floats;              // 0x48
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    struct TrackCompressionParams
    {
        enum RotationQuantization
        {
            POLAR32 = 0,
            THREECOMP40 = 1,
            THREECOMP48 = 2,
            THREECOMP24 = 3,
            STRAIGHT16 = 4,
            UNCOMPRESSED = 5
        };
        enum ScalarQuantization
        {
            BITS8 = 0,
            BITS16 = 1
        };

        hkReal m_rotationTolerance;
        hkReal m_translationTolerance;
        hkReal m_scaleTolerance;
        hkReal m_floatingTolerance;
        hkUint16 m_rotationDegree;
        hkUint16 m_translationDegree;
        hkUint16 m_scaleDegree;
        hkUint16 m_floatingDegree;
        hkEnum<RotationQuantization, hkUint8> m_rotationQuantizationType;
        hkEnum<ScalarQuantization, hkUint8> m_translationQuantizationType;
        hkEnum<ScalarQuantization, hkUint8> m_scaleQuantizationType;
        hkEnum<ScalarQuantization, hkUint8> m_floatQuantizationType;
    };

    struct PerTrackCompressionParams
    {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<int> m_trackIndexToPaletteIndex;
        hkArray<int> m_floatTrackIndexToPaletteIndex;
    };

    struct AnimationCompressionParams
    {
        hkUint16 m_maxFramesPerBlock;
        hkBool m_enableSampleSingleTracks;
    };

    int m_numFrames;                           // 0x38
    int m_numBlocks;                           // 0x3c
    int m_maxFramesPerBlock;                   // 0x40
    int m_maskAndQuantizationSize;             // 0x44
    hkReal m_blockDuration;                    // 0x48
    hkReal m_blockInverseDuration;             // 0x4c
    hkReal m_frameDuration;                    // 0x50
    hkArray<hkUint32> m_blockOffsets;          // 0x58
    hkArray<hkUint32> m_floatBlockOffsets;     // 0x68
    hkArray<hkUint32> m_transformOffsets;      // 0x78
    hkArray<hkUint32> m_floatOffsets;          // 0x88
    hkArray<hkUint8> m_data;                   // 0x98
    int m_endian;                              // 0xa8

private:
    static void __cdecl writeZeros(int n, hkArray<hkUint8>& data);
    static void __cdecl writeAlign(int align, hkArray<hkUint8>& data);
    static void __cdecl Linspace(int n, hkArray<hkReal>& out, hkReal a, hkReal b);
    static void __cdecl deinterleaveTransform(const hkQsTransformf* transforms, int numTracks, int numFrames, int firstFrame, int track, hkArray<hkVector4f>& tOut, hkArray<hkVector4f>& rOut, hkArray<hkVector4f>& sOut);
    static void __cdecl deinterleaveFloat(const hkReal* floats, int numTracks, int numFrames, int firstFrame, int track, hkArray<hkVector4f>& fOut);
    static hkVector4f __cdecl getMean(const hkArray<hkVector4f>& P);
    static hkVector4f __cdecl getMax(const hkArray<hkVector4f>& P);

    static hkUint8 __cdecl isStatic(const hkVector4f& mean, const hkVector4f& maxp, const hkVector4f& minp, hkReal tol, const hkVector4f& I);
    // Same-TU pure bit-packing helper does not access memory
    __declspec(noalias) static hkUint8 __cdecl packQuantizationTypes(TrackCompressionParams::ScalarQuantization t, TrackCompressionParams::RotationQuantization r, TrackCompressionParams::ScalarQuantization s);
    static hkUint8 __cdecl packMaskAndQuantizationType(hkUint8 mask, TrackCompressionParams::ScalarQuantization f);

    void writeKnots(int n, int p, const hkArray<hkReal>& knots);
    void writeRotation(hkUint8 mask, TrackCompressionParams::RotationQuantization q, const hkVector4f& mean, int n, const hkArray<hkVector4f>& P);
    void writePoints(hkUint8 mask, TrackCompressionParams::ScalarQuantization q, const hkVector4f& mean, const hkVector4f& maxp, const hkVector4f& minp, int n, hkArray<hkVector4f>& P);

    void initialize(
        const hkaInterleavedUncompressedAnimation& raw,
        const PerTrackCompressionParams& trackParams,
        const AnimationCompressionParams& animationParams);
};

// src: PC_PDB_2019 0x141ec8790
void hkaSplineCompressedAnimation::initialize(
    const hkaInterleavedUncompressedAnimation& raw,
    const PerTrackCompressionParams& trackParams,
    const AnimationCompressionParams& animationParams)
{
    m_type = HK_SPLINE_COMPRESSED_ANIMATION;
    m_endian = 0;
    m_maxFramesPerBlock = animationParams.m_maxFramesPerBlock;
    hkBool enableSampleSingleTracks = animationParams.m_enableSampleSingleTracks;

    m_numFrames = raw.getNumOriginalFrames();
    int numBlocks = (m_numFrames + m_maxFramesPerBlock - 3) / (m_maxFramesPerBlock - 1);
    hkReal frameDur = m_duration / static_cast<hkReal>(m_numFrames - 1);
    m_blockDuration = static_cast<hkReal>(m_maxFramesPerBlock - 1) * frameDur;
    m_frameDuration = frameDur;
    m_blockInverseDuration = 1.0f / m_blockDuration;
    m_numBlocks = (numBlocks < 1) ? 1 : numBlocks;
    m_maskAndQuantizationSize = (m_numberOfTransformTracks * 4 + m_numberOfFloatTracks + 3) & ~3;

    int firstFrame = 0;
    for (int block = 0; block < m_numBlocks; ++block)
    {
        m_blockOffsets.pushBack(m_data.getSize());

        int numFrames = hkMath::min2(m_maxFramesPerBlock, m_numFrames - firstFrame);
        hkReal duration = (m_duration / static_cast<hkReal>(m_numFrames - 1)) * static_cast<hkReal>(numFrames - 1);

        int maskOffset = m_data.getSize();
        writeZeros(m_maskAndQuantizationSize, m_data);

        for (int trackType = 0; trackType < 2; ++trackType)
        {
            int numTracks = (trackType == 0) ? m_numberOfTransformTracks : m_numberOfFloatTracks;
            int numSubTracks = (trackType == 0) ? 3 : 1;

            if (trackType == 1)
            {
                m_floatBlockOffsets.pushBack(m_data.getSize() - m_blockOffsets[block]);
            }

            for (int track = 0; track < numTracks; ++track)
            {
                if (enableSampleSingleTracks)
                {
                    if (trackType == 0)
                    {
                        m_transformOffsets.pushBack(m_data.getSize() - m_blockOffsets[block]);
                    }
                    else
                    {
                        m_floatOffsets.pushBack(m_data.getSize() - m_blockOffsets[block]);
                    }
                }

                int paletteIdx = (trackType == 0)
                    ? trackParams.m_trackIndexToPaletteIndex[track]
                    : trackParams.m_floatTrackIndexToPaletteIndex[track];
                const TrackCompressionParams& params = trackParams.m_parameterPalette[paletteIdx];

                hkArray<hkVector4f> samplePoints[3];
                hkArray<hkReal> sampleTimes[3];
                for (int i = 0; i < numSubTracks; ++i)
                {
                    samplePoints[i].setSize(numFrames);
                    sampleTimes[i].setSize(numFrames);
                    Linspace(numFrames - 1, sampleTimes[i], 0.0f, duration);
                }

                hkReal tolerance[3];
                int degree[3];
                if (trackType == 0)
                {
                    tolerance[0] = params.m_translationTolerance;
                    tolerance[1] = params.m_rotationTolerance;
                    tolerance[2] = params.m_scaleTolerance;
                    degree[0] = params.m_translationDegree;
                    degree[1] = params.m_rotationDegree;
                    degree[2] = params.m_scaleDegree;
                    deinterleaveTransform(raw.m_transforms.begin(), m_numberOfTransformTracks, numFrames, firstFrame, track, samplePoints[0], samplePoints[1], samplePoints[2]);
                }
                else
                {
                    tolerance[0] = params.m_floatingTolerance;
                    degree[0] = params.m_floatingDegree;
                    deinterleaveFloat(raw.m_floats.begin(), m_numberOfFloatTracks, numFrames, firstFrame, track, samplePoints[0]);
                }

                for (int subTrack = 0; subTrack < numSubTracks; ++subTrack)
                {
                    hkVector4f mean = getMean(samplePoints[subTrack]);
                    hkVector4f maxp = getMax(samplePoints[subTrack]);
                    hkVector4f minp;
                    FUN_141ec9ac0(&minp, samplePoints[subTrack]);

                    if (subTrack == 1)
                    {
                        mean.normalize<4>();
                    }

                    hkVector4f I[3];
                    I[0].setZero();
                    I[1] = hkVector4f::getConstant<HK_QUADREAL_0001>();
                    I[2] = hkVector4f::getConstant<HK_QUADREAL_1>();
                    I[2].zeroComponent<3>();

                    hkUint8 mask = isStatic(mean, maxp, minp, tolerance[subTrack], I[subTrack]);

                    if (trackType == 1 && mask == 0)
                    {
                        mask = 1;
                    }

                    if (trackType == 0)
                    {
                        if (subTrack == 0)
                        {
                            hkUint8 q = packQuantizationTypes(params.m_translationQuantizationType, params.m_rotationQuantizationType, params.m_scaleQuantizationType);
                            m_data[maskOffset++] = q;
                        }
                        m_data[maskOffset++] = mask;
                    }
                    else
                    {
                        hkUint8 packed = packMaskAndQuantizationType(mask, params.m_floatQuantizationType);
                        m_data[maskOffset++] = packed;
                    }

                    hkArray<hkVector4f> controlPoints(numFrames * 3);
                    hkArray<hkReal> knots(numFrames + (numFrames + 1) * 2);

                    if (mask & 0xf0)
                    {
                        int numKnots;
                        int numControlPoints;
                        hkaCompression::approximateNURBSCurve(numFrames, sampleTimes[subTrack].begin(), samplePoints[subTrack].begin(), degree[subTrack], tolerance[subTrack], &numKnots, knots.begin(), &numControlPoints, controlPoints.begin());
                        knots.setSize(numKnots);
                        controlPoints.setSize(numControlPoints);

                        if (controlPoints.getSize() > numFrames)
                        {
                            degree[subTrack] = 1;
                            hkaCompression::approximateNURBSCurve(numFrames, sampleTimes[subTrack].begin(), samplePoints[subTrack].begin(), 1, tolerance[subTrack], &numKnots, knots.begin(), &numControlPoints, controlPoints.begin());
                            knots.setSize(numKnots);
                            controlPoints.setSize(numControlPoints);
                        }

                        writeKnots(controlPoints.getSize() - 1, knots.getSize() - controlPoints.getSize() - 1, knots);
                    }

                    int n = controlPoints.getSize();
                    if (subTrack == 1)
                    {
                        writeRotation(mask, params.m_rotationQuantizationType, mean, n - 1, controlPoints);
                    }
                    else
                    {
                        if (mask & 0xf0)
                        {
                            maxp = getMax(controlPoints);
                            hkVector4f tmpMin;
                            minp.m_quad = FUN_141ec9ac0(&tmpMin, controlPoints)->m_quad;
                        }
                        TrackCompressionParams::ScalarQuantization sq;
                        if (trackType == 0)
                        {
                            sq = (subTrack == 0) ? params.m_translationQuantizationType : params.m_scaleQuantizationType;
                        }
                        else
                        {
                            sq = params.m_floatQuantizationType;
                        }
                        writePoints(mask, sq, mean, maxp, minp, n - 1, controlPoints);
                    }

                    writeAlign(4, m_data);
                }
            }
        }

        firstFrame += numFrames - 1;
        writeAlign(16, m_data);
    }

    DAT_145b03130->sectionBegin(0x36118e94, "Compression");
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, 512);
        ostr << "Number of blocks: " << m_numBlocks;
        hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x17d);
    }
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, 512);
        int maxBlock = getMaxSizeOfCombinedDataChunks();
        ostr << "Size of largest block (PlayStation(R)3 SPU): " << maxBlock << " bytes.";
        hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x17e);
    }
    {
        int origSize = raw.getApproxMemoryFootprint();
        int compSize = getApproxMemoryFootprint();
        {
            char reportBuf[512];
            hkErrStream ostr(reportBuf, 512);
            ostr << "Original Size: " << origSize << " bytes. Compressed Size: " << compSize << " bytes.";
            hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x184);
        }
        {
            char reportBuf[512];
            hkErrStream ostr(reportBuf, 512);
            ostr << "Compression Ratio: " << (static_cast<hkReal>(origSize) / static_cast<hkReal>(compSize)) << ":1.";
            hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x185);
        }
    }
    DAT_145b03130->sectionEnd();
}
}   // namespace f4m_141ec8790
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
