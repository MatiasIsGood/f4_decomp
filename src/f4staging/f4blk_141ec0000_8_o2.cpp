// src/f4staging/f4blk_141ec0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec8050
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec8050 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSplineCompressedAnimation {
    static void write16(hkUint16 v, hkArray<hkUint8, hkContainerHeapAllocator>& out);
    static void write8(hkUint8 v, hkArray<hkUint8, hkContainerHeapAllocator>& out);

public:
    char pad[0x14];
    float m_duration;
    char pad2[0x38 - 0x18];
    int m_numFrames;
    char pad3[0x98 - 0x3c];
    hkArray<hkUint8> m_data;

    void FUN_141ec8050(int a, int b, const hkArray<float>& knots);
};

void hkaSplineCompressedAnimation::FUN_141ec8050(int a, int b, const hkArray<float>& knots) {
    int n = a + b + 1;
    write16((hkUint16)a, m_data);
    write8((hkUint8)b, m_data);
    hkSimdFloat32 dur;
    dur.load<1>(&m_duration);
    hkSimdFloat32 invDur;
    invDur.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(dur);
    hkSimdFloat32 numFrames;
    numFrames.setFromInt32(m_numFrames - 1);
    hkSimdFloat32 scale;
    scale.setMul(numFrames, invDur);
    for (int i = 0; i <= n; ++i) {
        hkSimdFloat32 k;
        k.load<1>(&knots[i]);
        k.mul(scale);
        k.add(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        int idx = _mm_cvtsi128_si32(_mm_cvttps_epi32(k.m_real));
        m_data.pushBack((hkUint8)idx);
    }
}
}   // namespace f4m_141ec8050
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec8160
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ec8160 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  hkArray<unsigned> m_blockOffsets, m_floatBlockOffsets, m_transformOffsets,
      m_floatOffsets;
  hkArray<unsigned char> m_data;
  int m_endian;
  struct TrackCompressionParams {
    enum RotationQuantization {
      POLAR32,
      THREECOMP40,
      THREECOMP48,
      THREECOMP24,
      STRAIGHT16,
      UNCOMPRESSED
    };
  };

private:
  void writeRotation(unsigned char mask,
                     TrackCompressionParams::RotationQuantization type,
                     const hkVector4f &mean, int n,
                     const hkArray<hkVector4f> &P);
};
extern void FUN_141ec7fe0(int type, void *data);
extern void FUN_141ec7f10(int n, void *data);
extern void FUN_141ec9860(int type, const hkQuaternionf *in,
                          unsigned char *out);

// src: PC_PDB_2019 0x141ec8160
void hkaSplineCompressedAnimation::writeRotation(
    unsigned char mask, TrackCompressionParams::RotationQuantization type,
    const hkVector4f &mean, int n, const hkArray<hkVector4f> &P) {
  if (mask & 0xf0) {
    FUN_141ec7fe0(type, &m_data);
    int size;
    switch (type) {
    case TrackCompressionParams::POLAR32:
      size = 4;
      break;
    case TrackCompressionParams::THREECOMP40:
      size = 5;
      break;
    case TrackCompressionParams::THREECOMP48:
      size = 6;
      break;
    case TrackCompressionParams::THREECOMP24:
      size = 3;
      break;
    case TrackCompressionParams::STRAIGHT16:
      size = 2;
      break;
    case TrackCompressionParams::UNCOMPRESSED:
      size = 16;
      break;
    default:
      size = 0;
      break;
    }
    for (int i = 0; i <= n; ++i) {
      hkQuaternionf normalized;
      normalized.m_vec = P[i];
      normalized.normalize();
      FUN_141ec7f10(size, &m_data);
      FUN_141ec9860(type, &normalized,
                    m_data.begin() + (m_data.getSize() - size));
    }
  } else if (mask & 0xf) {
    FUN_141ec7fe0(type, &m_data);
    int size;
    switch (type) {
    case TrackCompressionParams::POLAR32:
      size = 4;
      break;
    case TrackCompressionParams::THREECOMP40:
      size = 5;
      break;
    case TrackCompressionParams::THREECOMP48:
      size = 6;
      break;
    case TrackCompressionParams::THREECOMP24:
      size = 3;
      break;
    case TrackCompressionParams::STRAIGHT16:
      size = 2;
      break;
    case TrackCompressionParams::UNCOMPRESSED:
      size = 16;
      break;
    default:
      size = 0;
      break;
    }
    hkQuaternionf normalized;
    normalized.m_vec = mean;
    normalized.normalize();
    FUN_141ec7f10(size, &m_data);
    FUN_141ec9860(type, &normalized,
                  m_data.begin() + (m_data.getSize() - size));
  }
}
}   // namespace f4m_141ec8160
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec83b0
namespace f4m_141ec83b0 {
// Base animation class: only its size (56 bytes) is known here.
class hkaAnimation : public hkReferencedObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    struct TrackCompressionParams
    {
        // Enumerator names are guesses (not in symbols); 0 selects the 8-bit packing.
        enum ScalarQuantization
        {
            kQuantize8,
            kQuantize16
        };
    };

private:
    void writePoints(unsigned char mask, TrackCompressionParams::ScalarQuantization type, const hkVector4f& mean,
                     const hkVector4f& minp, const hkVector4f& maxp, int n, hkArray<hkVector4f, hkContainerHeapAllocator>& P);

    static void write8(unsigned char value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void write16(unsigned short value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void writeReal(float value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void writeAlign(int alignment, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static unsigned char pack8(float minValue, float maxValue, float value);
    static unsigned short pack16(float minValue, float maxValue, float value);

public:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
    hkArray<unsigned int, hkContainerHeapAllocator> m_blockOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatBlockOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_transformOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatOffsets;
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    int m_endian;
};

// src: PC_PDB_2019 0x141ec83b0
void hkaSplineCompressedAnimation::writePoints(unsigned char mask, TrackCompressionParams::ScalarQuantization type,
                                               const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp,
                                               int n, hkArray<hkVector4f, hkContainerHeapAllocator>& P)
{
    writeAlign(4, m_data);

    // Ranged components store their bounds; static components store only their mean.
    for (int i = 0; i < 3; i++)
    {
        if (mask & (1 << (i + 4)))
        {
            writeReal(minp(i), m_data);
            writeReal(maxp(i), m_data);
        }
        else if (mask & (1 << i))
        {
            writeReal(mean(i), m_data);
        }
    }

    if (mask & 0xf0)
    {
        for (int point = 0; point <= n; point++)
        {
            for (int i = 0; i < 3; i++)
            {
                if (mask & (1 << (i + 4)))
                {
                    if (type == TrackCompressionParams::kQuantize8)
                    {
                        write8(pack8(minp(i), maxp(i), P[point](i)), m_data);
                    }
                    else
                    {
                        write16(pack16(minp(i), maxp(i), P[point](i)), m_data);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_141ec83b0
