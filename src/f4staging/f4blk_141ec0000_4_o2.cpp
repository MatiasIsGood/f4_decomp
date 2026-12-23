// src/f4staging/f4blk_141ec0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ec4010
namespace f4m_141ec4010 {
float FUN_141fbff00();
float FUN_141fbff20();
float FUN_141fbfee0();
float FUN_141fbff30();

class hkaSignedQuaternion
{
public:
    static float getApproximateAccuracySignedQuaternion24();
    static float getApproximateAccuracySignedQuaternion40();
};

class hkaSplineCompressedAnimation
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
        static float approximateQuantizationAccuracy(RotationQuantization type);
    };
};

// src: PC_PDB_2019 0x141ec4010
float hkaSplineCompressedAnimation::TrackCompressionParams::approximateQuantizationAccuracy(RotationQuantization type)
{
    switch (type)
    {
    case STRAIGHT16: return FUN_141fbfee0();
    case THREECOMP24: return hkaSignedQuaternion::getApproximateAccuracySignedQuaternion24();
    case POLAR32: return FUN_141fbff00();
    case THREECOMP40: return hkaSignedQuaternion::getApproximateAccuracySignedQuaternion40();
    case THREECOMP48: return FUN_141fbff20();
    case UNCOMPRESSED: return FUN_141fbff30();
    }
    return 0.0f;
}
}   // namespace f4m_141ec4010

// @f4 0x141ec4070
namespace f4m_141ec4070 {
extern const float DAT_142c865c4;  // the value for kind 0
extern const float DAT_142e0a4e8;  // the value for kind 1

// Returns the constant for kind 0 or 1, and 0 for every other kind.
float FUN_141ec4070(int kind)
{
    switch (kind) {
    case 0:
        return DAT_142c865c4;
    case 1:
        return DAT_142e0a4e8;
    }
    return 0.0f;
}
}   // namespace f4m_141ec4070

// @f4 0x141ec40a0
namespace f4m_141ec40a0 {
// One validation record; the callee inspects its scalar fields.
struct ValidationRecord {
    char bytes[0x1c];
};

struct ValidationArray {
    ValidationRecord* records;
    int count;
};

// The callee writes its result through the second argument and returns that pointer.
bool* FUN_141ec3d90(ValidationRecord* record, bool* result);

bool* FUN_141ec40a0(ValidationArray* array, bool* out)
{
    for (int i = 0; i < array->count; ++i) {
        bool valid;
        if (!*FUN_141ec3d90(&array->records[i], &valid)) {
            *out = false;
            return out;
        }
    }
    *out = true;
    return out;
}
}   // namespace f4m_141ec40a0

// @f4 0x141ec4120
namespace f4m_141ec4120 {
class hkQsTransformf;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void sampleTracks(float time, int numTransformTracks, hkQsTransformf* transformTracksOut, int numFloatTracks, float* floatTracksOut) const;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    char pad08[0x10];
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    using hkaAnimation::sampleTracks;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
};

// src: PC_PDB_2019 0x141ec4120
void hkaSplineCompressedAnimation::sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numberOfTransformTracks, transformTracksOut, m_numberOfFloatTracks, floatTracksOut);
}
}   // namespace f4m_141ec4120

// @f4 0x141ec4150
namespace f4m_141ec4150 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUlong;
typedef float hkReal;
typedef __m128 hkQuadFloat32;

// g_vectorfConstants[HK_QUADREAL_1]: (1, 1, 1, 1)
extern const hkQuadFloat32 DAT_143828480;
// 2^23 in each lane: floats at or above it have no fraction
extern const hkQuadFloat32 DAT_142e9d3b0;

// The per-thread stream of timer commands.
class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        void setTime() { m_time0 = (hkUint32)__rdtsc(); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    void* getEnd() { return m_end; }
    void setEnd(void* end) { m_end = static_cast<char*>(end); }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    // the thread-local slot of the stream
    static unsigned long DAT_145b02f18;
};

namespace hkMath {
template <class T>
inline T max2(T x, T y)
{
    return x > y ? x : y;
}

template <class T>
inline T min2(T x, T y)
{
    return x < y ? x : y;
}

inline hkQuadFloat32 quadReciprocal(const hkQuadFloat32& r)
{
    const hkQuadFloat32 rb = _mm_rcp_ps(r);
    // one Newton-Raphson refinement
    const hkQuadFloat32 rbr = _mm_mul_ps(r, rb);
    const hkQuadFloat32 d = _mm_sub_ps(_mm_set1_ps(2.0f), rbr);
    return _mm_mul_ps(rb, d);
}

inline hkQuadFloat32 quadFloor(const hkQuadFloat32& v)
{
    const hkQuadFloat32 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    const hkQuadFloat32 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(v, DAT_142e9d3b0), DAT_142e9d3b0), DAT_142e9d3b0), DAT_142e9d3b0);
    const hkQuadFloat32 largeMaskE = _mm_cmpgt_ps(b, DAT_142e9d3b0);
    const hkQuadFloat32 g = _mm_cmplt_ps(v, d);
    const hkQuadFloat32 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
    const hkQuadFloat32 t = _mm_add_ps(d, h);
    return _mm_or_ps(_mm_and_ps(largeMaskE, v), _mm_andnot_ps(largeMaskE, t));
}
}

class hkVector4fComparison {
public:
    hkQuadFloat32 m_mask;
};

class hkSimdFloat32 {
public:
    hkSimdFloat32() {}
    hkSimdFloat32(const hkQuadFloat32& q) : m_real(q) {}

    static hkSimdFloat32 fromFloat(const hkReal& x)
    {
        hkSimdFloat32 r;
        r.setFromFloat(x);
        return r;
    }
    static hkSimdFloat32 fromInt32(const int& x)
    {
        hkSimdFloat32 r;
        r.setFromInt32(x);
        return r;
    }
    void setFromFloat(const hkReal& x)
    {
        hkQuadFloat32 s = _mm_load_ss(&x);
        m_real = _mm_shuffle_ps(s, s, 0);
    }
    void setFromInt32(const int& x)
    {
        hkQuadFloat32 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
        m_real = _mm_shuffle_ps(s, s, 0);
    }
    // a / b with a refined reciprocal estimate
    hkSimdFloat32 operator/(const hkSimdFloat32& o) const { return _mm_mul_ps(m_real, hkMath::quadReciprocal(o.m_real)); }
    void setZero() { m_real = _mm_setzero_ps(); }
    void mul(const hkSimdFloat32& o) { m_real = _mm_mul_ps(m_real, o.m_real); }

    hkSimdFloat32 operator-(const hkSimdFloat32& o) const { return _mm_sub_ps(m_real, o.m_real); }

    void setFloor(const hkSimdFloat32& a) { m_real = hkMath::quadFloor(a.m_real); }
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_max_ps(a.m_real, b.m_real); }

    hkVector4fComparison greaterZero() const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmplt_ps(_mm_setzero_ps(), m_real);
        return c;
    }
    hkVector4fComparison greater(const hkSimdFloat32& o) const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmpgt_ps(m_real, o.m_real);
        return c;
    }
    // Clamps a between minVal and maxVal; a NaN becomes maxVal.
    void setClamped(const hkSimdFloat32& a, const hkSimdFloat32& minVal, const hkSimdFloat32& maxVal)
    {
        const hkVector4fComparison maxValGtA = maxVal.greater(a);
        hkSimdFloat32 clamped;
        clamped.setSelect(maxValGtA, a, maxVal);
        setMax(minVal, clamped);
    }
    void zeroIfFalse(const hkVector4fComparison& c) { m_real = _mm_and_ps(m_real, c.m_mask); }
    void setSelect(const hkVector4fComparison& c, const hkSimdFloat32& t, const hkSimdFloat32& f)
    {
        m_real = _mm_or_ps(_mm_and_ps(c.m_mask, t.m_real), _mm_andnot_ps(c.m_mask, f.m_real));
    }

    void storeSaturateInt32(int* out) const { *out = _mm_cvtsi128_si32(_mm_cvttps_epi32(m_real)); }
    hkReal getReal() const { return _mm_cvtss_f32(m_real); }

    hkQuadFloat32 m_real;
};

class hkVector4f {
public:
    hkQuadFloat32 m_quad;
};

class hkQuaternionf {
public:
    hkVector4f m_vec;
};

class hkQsTransformf {
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

template <class T>
class hkArray {
public:
    T* begin() const { return m_data; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaCompression {
    static const hkUint8* computePackedNurbsOffsets(const hkUint8* base, const hkUint32* p, hkUint32 i, hkUint32 d);
};

// The base of animations: sampled at a time to local-space track values.
class hkaAnimation {
public:
    virtual ~hkaAnimation();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(hkReal time, const short* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const;
    virtual void sampleIndividualFloatTracks(hkReal time, const short* tracks, hkUint32 numTracks, hkReal* out) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;

    // Converts a time to the frame before it and the fraction towards the next frame.
    __forceinline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
    {
        const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;
        const hkSimdFloat32 timeS = hkSimdFloat32::fromFloat(time);
        const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
        const hkSimdFloat32 fraction = timeS / duration;
        const hkSimdFloat32 maxFrame = hkSimdFloat32::fromInt32(maxFrameIndex);
        hkSimdFloat32 frameFloat = fraction;
        frameFloat.mul(maxFrame);
        // an animation without duration stays on frame 0
        frameFloat.zeroIfFalse(duration.greaterZero());
        hkSimdFloat32 frame;
        frame.setFloor(frameFloat);
        frame.storeSaturateInt32((int*)&frameOut);
        if (frameOut > maxFrameIndex - 1) {
            frameOut = maxFrameIndex - 1;
            deltaOut = 1.0f;
            return;
        }
        hkSimdFloat32 zero;
        zero.setZero();
        hkSimdFloat32 delta;
        delta.setClamped(frameFloat - frame, zero, hkSimdFloat32(DAT_143828480));
        deltaOut = delta.getReal();
    }

    int m_memSizeAndRefCount;
    int m_pad;
    int m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    void* m_extractedMotion;
    hkArray<void*> m_annotationTracks;
};

// An animation stored as blocks of quantized spline curves.
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;

private:
    template <int N>
    void sampleTranslation(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkVector4f& out) const;
    template <int N>
    void sampleRotation(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkQuaternionf& out) const;
    template <int N>
    void sampleScale(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkVector4f& out) const;
    template <int N>
    void sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkReal& out) const;

    // Finds the block holding a frame, the time inside it and that time in quantized steps.
    void getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const
    {
        blockOut = frame / (m_maxFramesPerBlock - 1);
        blockOut = hkMath::max2(blockOut, 0);
        blockOut = hkMath::min2(blockOut, m_numBlocks - 1);
        const hkUint32 firstFrameOfBlock = blockOut * (m_maxFramesPerBlock - 1);
        const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
        blockTimeOut = realFrame * m_frameDuration;
        quantizedTimeOut = hkUint8((blockTimeOut * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
    }

public:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    hkReal m_blockDuration;
    hkReal m_blockInverseDuration;
    hkReal m_frameDuration;
    hkArray<hkUint32> m_blockOffsets;
    hkArray<hkUint32> m_floatBlockOffsets;
    hkArray<hkUint32> m_transformOffsets;
    hkArray<hkUint32> m_floatOffsets;
    hkArray<hkUint8> m_data;
    int m_endian;
};

// src: PC_PDB_2019 0x141ec4150
// Samples the first transform and float tracks at a time: finds the block of the frame, then
// decodes each track's translation, rotation and scale as its mask byte describes.
void hkaSplineCompressedAnimation::samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "TtSampleSpline";
        h->setTime();
        stream.setEnd(h + 1);
    }

    hkUint32 frame;
    hkReal delta;
    getFrameAndDelta(time, frame, delta);

    int block;
    hkReal blockTime;
    hkUint8 quantizedTime;
    getBlockAndTime(frame, delta, block, blockTime, quantizedTime);

    const hkUint8* blockData = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, m_maskAndQuantizationSize);
    const hkUint8* transformData = blockData;
    const hkUint8* mask = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, 0x80000000);

    if (blockData && mask) {
        for (hkUint32 i = 0; i < maxNumTransformTracks; ++i) {
            const hkUint32 quantization = *mask++;
            const int rotationType = (quantization >> 2) & 0xf;
            const int scaleType = quantization >> 6;
            const int translationType = quantization & 3;

            switch (translationType) {
            case 0:
                sampleTranslation<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_translation);
                mask++;
                break;
            case 1:
                sampleTranslation<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_translation);
                mask++;
                break;
            }

            switch (rotationType) {
            case 0:
                sampleRotation<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 1:
                sampleRotation<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 2:
                sampleRotation<2>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 3:
                sampleRotation<3>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 4:
                sampleRotation<4>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 5:
                sampleRotation<5>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            }

            switch (scaleType) {
            case 0:
                sampleScale<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_scale);
                mask++;
                break;
            case 1:
                sampleScale<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_scale);
                mask++;
                break;
            }
        }

        const hkUlong blockOffset = m_blockOffsets[block];
        const hkUint8* __restrict& floatData = transformData;
        floatData = m_data.begin() + m_floatBlockOffsets[block] + blockOffset;
        const hkUint8* floatMask = m_data.begin() + 4 * m_numberOfTransformTracks + blockOffset;

        for (hkUint32 i = 0; i < maxNumFloatTracks; ++i) {
            const hkUint8 quantization = *floatMask++;
            const int floatType = (quantization >> 1) & 3;
            const hkUint8 floatBits = quantization & 0xf9;

            switch (floatType) {
            case 0:
                sampleFloat<0>(blockTime, quantizedTime, floatBits, floatData, floatTracksOut[i]);
                break;
            case 1:
                sampleFloat<1>(blockTime, quantizedTime, floatBits, floatData, floatTracksOut[i]);
                break;
            }
        }
    }

    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "Et";
        h->setTime();
        stream.setEnd(h + 1);
    }
}
}   // namespace f4m_141ec4150

// @f4 0x141ec4c20
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141ec4c20 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

extern const __m128 DAT_142e9d3b0;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
  virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned,
                                   float *) const;
  virtual void sampleIndividualTransformTracks(float, const short *, unsigned,
                                               hkQsTransformf *) const = 0;
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned,
                                           float *) const = 0;
  virtual int getSizeInBytes() const = 0;
  virtual int getNumOriginalFrames() const = 0;
  void getFrameAndDelta(float time, unsigned &frame, float &delta) const;
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned &frame,
                                                  float &delta) const {
  unsigned maxFrameIndex = getNumOriginalFrames() - 1;
  hkSimdFloat32 sampleTime, duration, frameFloat;
  sampleTime.setFromFloat(time);
  duration.load<1>(&m_duration);
  frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
  frameFloat.mul(sampleTime / duration);
  frameFloat.zeroIfFalse(duration.greaterZero());
  hkSimdFloat32 floorFrame;
  const __m128 &input = frameFloat.m_real;
  const __m128 &wholeLimit = DAT_142e9d3b0;
  __m128 magnitude = _mm_castsi128_ps(
      _mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
  __m128 nearest = _mm_sub_ps(
      _mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit),
                 wholeLimit),
      wholeLimit);
  __m128 correction =
      _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
  __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
  floorFrame.m_real =
      _mm_or_ps(_mm_and_ps(input, integral),
                _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
  int wholeFrame;
  floorFrame.storeSaturateInt32(&wholeFrame);
  frame = static_cast<unsigned>(wholeFrame);
  if (frame > maxFrameIndex - 1) {
    frame = maxFrameIndex - 1;
    delta = 1.0f;
  } else {
    hkSimdFloat32 value = frameFloat - floorFrame;
    value.setClampedZeroOne(value);
    delta = value.getReal();
  }
}

class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  hkArray<unsigned> m_blockOffsets, m_floatBlockOffsets, m_transformOffsets,
      m_floatOffsets;
  hkArray<unsigned char> m_data;
  int m_endian;
  void sampleIndividualFloatTracks(float, const short *, unsigned,
                                   float *) const;
};
extern unsigned char const *FUN_141fbeb60(unsigned char const *base,
                                          unsigned int const *m_blockOffsets,
                                          unsigned int block,
                                          unsigned int maskAndQuantizationSize);
extern void FUN_141ec7260(hkaSplineCompressedAnimation const *self, float time,
                          unsigned char quantizedTime, unsigned char mask,
                          unsigned char const *__restrict &dataInOut,
                          float &out);
extern void FUN_141ec72f0(hkaSplineCompressedAnimation const *self, float time,
                          unsigned char quantizedTime, unsigned char mask,
                          unsigned char const *__restrict &dataInOut,
                          float &out);

// src: PC_PDB_2019 0x141ec4c20
void hkaSplineCompressedAnimation::sampleIndividualFloatTracks(
    float time, const short *tracks, unsigned numTracks,
    float *floatTracksOut) const {
  unsigned frame;
  float delta;
  getFrameAndDelta(time, frame, delta);
  int block = frame / (m_maxFramesPerBlock - 1);
  block = hkMath::max2(block, 0);
  block = hkMath::min2(block, m_numBlocks - 1);
  float blockTime = (float(frame - block * (m_maxFramesPerBlock - 1)) + delta) *
                    m_frameDuration;
  unsigned char quantizedTime = static_cast<unsigned char>(
      (blockTime * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
  for (unsigned i = 0; i < numTracks; ++i) {
    short track = tracks[i];
    if (track < 0 || track >= m_numberOfFloatTracks) {
      floatTracksOut[i] = 0;
      continue;
    }
    const unsigned char *data =
        FUN_141fbeb60(m_data.begin(), m_blockOffsets.begin(), block,
                      m_floatOffsets[block * m_numberOfFloatTracks + track]);
    const unsigned char packed =
        *FUN_141fbeb60(m_data.begin(), m_blockOffsets.begin(), block,
                       4 * m_numberOfTransformTracks + track);
    unsigned char mask = packed & 0xf9;
    int quantization = (packed >> 1) & 3;
    switch (quantization) {
    case 0:
      FUN_141ec72f0(this, blockTime, quantizedTime, mask, data,
                    floatTracksOut[i]);
      break;
    case 1:
      FUN_141ec7260(this, blockTime, quantizedTime, mask, data,
                    floatTracksOut[i]);
      break;
    }
  }
}
}   // namespace f4m_141ec4c20
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ec4eb0
namespace f4m_141ec4eb0 {
// src: PC_PDB_2019 0x141ec4eb0
class hkaSplineCompressedAnimation {
public:
    virtual int getNumOriginalFrames() const;
};

int hkaSplineCompressedAnimation::getNumOriginalFrames() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_141ec4eb0

// @f4 0x141ec4ec0
namespace f4m_141ec4ec0 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int FUN_141ec4ec0()
{
    return 3;
}
}   // namespace f4m_141ec4ec0

// @f4 0x141ec4ed0
#pragma push_macro("HK_NEXT_MULTIPLE_OF")
namespace f4m_141ec4ed0 {
// Havok 2014.1 hkBaseDefs.h
#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE)  ( ((VALUE) + ((ALIGNMENT)-1)) & (~((ALIGNMENT)+(VALUE)*0-1)) )

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
public:
	enum AnimationType {};

	struct DataChunk
	{
		inline void setRaw(const hkUint8* data, hkUint32 size)
		{
			m_data = data;
			m_size = size;
		}

		template <class T>
		inline void setObject(const T* x)
		{
			setRaw((const hkUint8*)x, sizeof(T));
		}

		const hkUint8* m_data;
		hkUint32 m_size;
	};

	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;

protected:
	hkEnum<hkaAnimation::AnimationType, hkInt32> m_type;

public:
	hkReal m_duration;
	int m_numberOfTransformTracks;
	int m_numberOfFloatTracks;

protected:
	hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;

public:
	hkArray<hkaAnnotationTrack> m_annotationTracks;
};

// Havok 2014.1 hkaSplineCompressedAnimation.h
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;

private:
	__forceinline void getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const;

	int m_numFrames;
	int m_numBlocks;
	int m_maxFramesPerBlock;
	int m_maskAndQuantizationSize;
	hkReal m_blockDuration;
	hkReal m_blockInverseDuration;
	hkReal m_frameDuration;
	hkArray<hkUint32> m_blockOffsets;
	hkArray<hkUint32> m_floatBlockOffsets;
	hkArray<hkUint32> m_transformOffsets;
	hkArray<hkUint32> m_floatOffsets;
	hkArray<hkUint8> m_data;
	int m_endian;
};

// Havok 2014.1 hkaSplineCompressedAnimation.inl
__forceinline void hkaSplineCompressedAnimation::getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const
{
	blockOut = frame / (m_maxFramesPerBlock - 1);
	blockOut = hkMath::max2(blockOut, 0);
	blockOut = hkMath::min2(blockOut, m_numBlocks - 1);
	const hkUint32 firstFrameOfBlock = blockOut * (m_maxFramesPerBlock - 1);
	const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
	blockTimeOut = realFrame * m_frameDuration;
	quantizedTimeOut = static_cast<hkUint8>((blockTimeOut * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
}

// src: PC_PDB_2019 0x141ec4ed0
void hkaSplineCompressedAnimation::getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const
{
	dataChunks[0].setObject(this);

	int block;
	hkReal blockTime;
	hkUint8 quantizedTime;
	getBlockAndTime(frame, delta, block, blockTime, quantizedTime);

	const hkUint32 end = (block == m_numBlocks - 1) ? m_data.getSize() : m_blockOffsets[block + 1];
	hkUint32 size = end - m_blockOffsets[block];
	size = HK_NEXT_MULTIPLE_OF(16, size);
	dataChunks[1].setRaw(m_data.begin() + m_blockOffsets[block], size);

	dataChunks[2].setObject(&m_floatBlockOffsets[block]);
}
}   // namespace f4m_141ec4ed0
#pragma pop_macro("HK_NEXT_MULTIPLE_OF")

// @f4 0x141ec4f60
namespace f4m_141ec4f60 {
// src: PC_PDB_2019 0x141ec4f60
// Largest combined data chunk: walk the per-block offsets backwards from the end of
// the data block, keep the widest span, then round up to 16 and add the chunk header.

template <typename T, typename ALLOC = void>
struct hkArray
{
	T* m_data;              // 0x00
	int m_size;             // 0x08
	int m_capacityAndFlags; // 0x0c

	T& operator[](int i) { return m_data[i]; }
	const T& operator[](int i) const { return m_data[i]; }
};

class hkaSplineCompressedAnimation
{
public:
	virtual int getMaxSizeOfCombinedDataChunks() const;

	char m_pad0[0x30];                                  // 0x008
	int m_numFrames;                                    // 0x038
	int m_numBlocks;                                    // 0x03c
	int m_maxFramesPerBlock;                            // 0x040
	int m_maskAndQuantizationSize;                      // 0x044
	float m_blockDuration;                              // 0x048
	float m_blockInverseDuration;                       // 0x04c
	float m_frameDuration;                              // 0x050
	char m_pad1[4];                                     // 0x054
	hkArray<unsigned int> m_blockOffsets;               // 0x058
	hkArray<unsigned int> m_floatBlockOffsets;          // 0x068
	hkArray<unsigned int> m_transformOffsets;           // 0x078
	hkArray<unsigned int> m_floatOffsets;               // 0x088
	hkArray<unsigned char> m_data;                      // 0x098
	int m_endian;                                       // 0x0a8
};

int hkaSplineCompressedAnimation::getMaxSizeOfCombinedDataChunks() const
{
	int iMaxSize = 0;
	int iEndOffset = m_data.m_size;
	for (int i = m_blockOffsets.m_size - 1; i >= 0; --i)
	{
		iEndOffset -= (int)m_blockOffsets[i];
		iMaxSize = iMaxSize > iEndOffset ? iMaxSize : iEndOffset;
		iEndOffset = (int)m_blockOffsets[i];
	}
	return (int)(((unsigned __int64)(iMaxSize + 0xf) & ~(unsigned __int64)0xf) + 0xc0);
}
}   // namespace f4m_141ec4f60

// @f4 0x141ec4fb0
namespace f4m_141ec4fb0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hkaAnimation : public hkReferencedObject {
public:
  struct DataChunk {
    const unsigned char *m_data;
    unsigned m_size;
  };
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<class hkaAnnotationTrack> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  static void samplePartialWithDataChunks(unsigned, float, unsigned,
                                          hkQsTransformf *, unsigned, float *,
                                          const DataChunk *, int);

private:
  template <int Quantization>
  void sampleTranslation(float, unsigned char, unsigned char,
                         const unsigned char *__restrict &, hkVector4f &) const;
  template <int Quantization>
  void sampleRotation(float, unsigned char, unsigned char,
                      const unsigned char *__restrict &, hkQuaternionf &) const;
  template <int Quantization>
  void sampleScale(float, unsigned char, unsigned char,
                   const unsigned char *__restrict &, hkVector4f &) const;
  template <int Quantization>
  void sampleFloat(float, unsigned char, unsigned char,
                   const unsigned char *__restrict &, float &) const;
  __forceinline void sampleTransforms(float time, unsigned char quantizedTime,
                                      unsigned maxNumTransformTracks,
                                      hkQsTransformf *transformTracksOut,
                                      const unsigned char *masks) const {
    const unsigned char *__restrict data = masks + m_maskAndQuantizationSize;
    for (unsigned track = 0; track < maxNumTransformTracks;
         ++track, masks += 4) {
      unsigned char packed = masks[0];
      int rotation = (packed >> 2) & 15;
      int scale = packed >> 6;
      int translation = packed & 3;
      switch (translation) {
      case 0:
        sampleTranslation<0>(time, quantizedTime, masks[1], data,
                             transformTracksOut[track].m_translation);
        break;
      case 1:
        sampleTranslation<1>(time, quantizedTime, masks[1], data,
                             transformTracksOut[track].m_translation);
        break;
      }
      switch (rotation) {
      case 0:
        sampleRotation<0>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 1:
        sampleRotation<1>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 2:
        sampleRotation<2>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 3:
        sampleRotation<3>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 4:
        sampleRotation<4>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 5:
        sampleRotation<5>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      }
      switch (scale) {
      case 0:
        sampleScale<0>(time, quantizedTime, masks[3], data,
                       transformTracksOut[track].m_scale);
        break;
      case 1:
        sampleScale<1>(time, quantizedTime, masks[3], data,
                       transformTracksOut[track].m_scale);
        break;
      }
    }
  }
  __forceinline void
  sampleFloats(float time, unsigned char quantizedTime,
               unsigned maxNumFloatTracks, float *floatTracksOut,
               const unsigned char *masks,
               const unsigned char *__restrict floatData) const {
    for (unsigned track = 0; track < maxNumFloatTracks; ++track) {
      unsigned char flags = *masks++;
      unsigned quantization = (flags >> 1) & 3;
      unsigned char mask = flags & 0xf9;
      switch (quantization) {
      case 0:
        sampleFloat<0>(time, quantizedTime, mask, floatData,
                       floatTracksOut[track]);
        break;
      case 1:
        sampleFloat<1>(time, quantizedTime, mask, floatData,
                       floatTracksOut[track]);
        break;
      }
    }
  }
};

// src: PC_PDB_2019 0x141ec4fb0
void hkaSplineCompressedAnimation::samplePartialWithDataChunks(
    unsigned frameIndex, float frameDelta, unsigned maxNumTransformTracks,
    hkQsTransformf *transformTracksOut, unsigned maxNumFloatTracks,
    float *floatTracksOut, const DataChunk *dataChunks, int numDataChunks) {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer("TtSampleSplineChunk");
  const hkaSplineCompressedAnimation *anim =
      reinterpret_cast<const hkaSplineCompressedAnimation *>(
          dataChunks[0].m_data);
  const unsigned char *masks = dataChunks[1].m_data;
  int block = static_cast<int>(frameIndex / (anim->m_maxFramesPerBlock - 1));
  block = hkMath::max2(block, 0);
  block = hkMath::min2(block, anim->m_numBlocks - 1);
  float time = (static_cast<float>(frameIndex -
                                   block * (anim->m_maxFramesPerBlock - 1)) +
                frameDelta) *
               anim->m_frameDuration;
  unsigned char quantizedTime = static_cast<unsigned char>(
      time * anim->m_blockInverseDuration * (anim->m_maxFramesPerBlock - 1));
  anim->sampleTransforms(time, quantizedTime, maxNumTransformTracks,
                         transformTracksOut, masks);
  const unsigned char *__restrict floatData =
      dataChunks[1].m_data +
      *reinterpret_cast<const unsigned *>(dataChunks[2].m_data);
  masks = dataChunks[1].m_data + anim->m_numberOfTransformTracks * 4;
  anim->sampleFloats(time, quantizedTime, maxNumFloatTracks, floatTracksOut,
                     masks, floatData);
  stream.timer(DAT_142c630d0);
}
}   // namespace f4m_141ec4fb0
