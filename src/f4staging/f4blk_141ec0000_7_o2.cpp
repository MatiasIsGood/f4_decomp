// src/f4staging/f4blk_141ec0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ec7080
namespace f4m_141ec7080 {
typedef unsigned char hkUint8;

// src: Havok SDK (hkVector4f: one SSE quad)
class hkVector4f
{
public:
    __m128 m_vec;
};

// src: PC_PDB_2019 (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: PC_PDB_2019 (hkaSignedQuaternion)
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion16(const hkUint8* data, hkQuaternionf* out);
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec7080
template <int N>
void hkaSplineCompressedAnimation::readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    const int size = 2;

    // 16-bit quaternions are 2-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 1) & ~(size_t)1);

    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut + (span - p + i) * size, &P[i]);

    dataInOut += size * (n + 1);
}

template void hkaSplineCompressedAnimation::readPackedQuaternions<4>(const hkUint8*&, int, int, int, hkQuaternionf*) const;
}   // namespace f4m_141ec7080

// @f4 0x141ec7120
namespace f4m_141ec7120 {
// src: PC_PDB_2019 0x141ec7120
class hkQuaternionf { public: float m_vec[4]; };

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int TYPE> void readPackedQuaternions(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
};

template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<5>(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const
{
    const int size = 16;
    dataInOut = (const unsigned char*)(((unsigned __int64)dataInOut + 3) & ~(unsigned __int64)3);
    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut + (span - p + i) * size, &P[i]);
    dataInOut += size * (n + 1);
}
}   // namespace f4m_141ec7120

// @f4 0x141ec7260
namespace f4m_141ec7260 {
typedef float hkReal;
typedef unsigned char hkUint8;

// src: Havok SDK (hkVector4f: one SSE quad)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }
    hkReal getComponent0() const { return _mm_cvtss_f32(m_quad); }

    __m128 m_quad;
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced to what sampleFloat needs)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const;

private:
    template <int N>
    void readNURBSCurve(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, hkReal frameDuration, hkReal u,
                        hkUint8 mask, const hkVector4f& I, hkVector4f& valOut) const;

    char m_animationData[0x50];
    hkReal m_frameDuration;   // 50
};

// src: PC_PDB_2019 0x141ec7260
template <int N>
void hkaSplineCompressedAnimation::sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const
{
    if (mask == 0)
    {
        out = 0.0f;
    }
    else
    {
        hkVector4f I;
        I.setZero();
        hkVector4f value;
        value.setZero();
        readNURBSCurve<N>(dataInOut, quantizedTime, m_frameDuration, time, mask, I, value);
        out = value.getComponent0();
    }

    // float tracks are 4-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 3) & ~(size_t)3);
}

template void hkaSplineCompressedAnimation::sampleFloat<1>(hkReal, hkUint8, hkUint8, const hkUint8*&, hkReal&) const;
}   // namespace f4m_141ec7260

// @f4 0x141ec7380
namespace f4m_141ec7380 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7380
template <>
void hkaSplineCompressedAnimation::sampleRotation<1>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec7380

// @f4 0x141ec73d0
namespace f4m_141ec73d0 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec73d0
template <>
void hkaSplineCompressedAnimation::sampleRotation<2>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<2>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec73d0

// @f4 0x141ec7420
namespace f4m_141ec7420 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7420
template <>
void hkaSplineCompressedAnimation::sampleRotation<3>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<3>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec7420

// @f4 0x141ec7470
namespace f4m_141ec7470 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7470
template <>
void hkaSplineCompressedAnimation::sampleRotation<4>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<4>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec7470

// @f4 0x141ec74c0
namespace f4m_141ec74c0 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec74c0
template <>
void hkaSplineCompressedAnimation::sampleRotation<5>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<5>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace f4m_141ec74c0

// @f4 0x141ec7560
namespace f4m_141ec7560 {
// src: PC_PDB_2019 0x141ec7560
// Samples a compressed scale track using readNURBSCurve<1> or defaults to (1,1,1,1), then aligns dataInOut to 4 bytes.

class hkVector4f
{
public:
    __m128 m_quad;
};

extern const hkVector4f DAT_143828480;

class hkaSplineCompressedAnimation
{
public:
    uint8_t pad00[0x50];
    float m_frameDuration;

private:
    template <int N>
    void readNURBSCurve(
        const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime,
        float frameDuration,
        float time,
        unsigned char mask,
        const hkVector4f& defaultVal,
        hkVector4f& out) const;

    template <int N>
    void sampleScale(
        float time,
        unsigned char quantizedTime,
        unsigned char mask,
        const unsigned char* __restrict& dataInOut,
        hkVector4f& out) const;
};

template <>
void hkaSplineCompressedAnimation::sampleScale<1>(
    float time,
    unsigned char quantizedTime,
    unsigned char mask,
    const unsigned char* __restrict& dataInOut,
    hkVector4f& out) const
{
    if (mask == 0)
    {
        out.m_quad = DAT_143828480.m_quad;
    }
    else
    {
        readNURBSCurve<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, DAT_143828480, out);
    }
    dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
}   // namespace f4m_141ec7560

// @f4 0x141ec7620
namespace f4m_141ec7620 {
// src: PC_PDB_2019 0x141ec7620 (declaration types; members are read and written at byte offsets)

void FUN_141ec5e60(uint8_t*, uint8_t*, uint8_t, float, float, uint8_t, uint8_t*, uint8_t*);

void FUN_141ec7620(uint8_t* self, float a1, uint8_t a2, uint8_t a3, uint8_t* a4, uint8_t* a5)
{
    __m128 l18;
    float t0;
    if ((a3 == (uint8_t)0x0)) {
        *(__m128*)((uint8_t*)(uint8_t*)a5) = _mm_setzero_ps();
    } else {
        t0 = *(float*)(self + 0x50);
        l18 = _mm_setzero_ps();
        FUN_141ec5e60(self, (uint8_t*)a4, a2, t0, a1, a3, (uint8_t*)(uint8_t*)&l18, (uint8_t*)a5);
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a4) = ((*(uint64_t*)((uint8_t*)(uint8_t*)a4) + (uint64_t)3) & 0xfffffffffffffffcull);
}
}   // namespace f4m_141ec7620

// @f4 0x141ec78e0
namespace f4m_141ec78e0 {
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// src: PC_PDB_2019 0x141ec78e0
class hkaAnimation : public hkReferencedObject
{
public:
    virtual ~hkaAnimation();
    virtual void sampleTracks(float time, hkQsTransformf* transforms, float* floats) const = 0;
    virtual void samplePartialTracks(float time, unsigned int transformCount, hkQsTransformf* transforms,
                                     unsigned int floatCount, float* floats) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int trackCount,
                                                 hkQsTransformf* transforms) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int trackCount,
                                             float* floats) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;

    void getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const;

protected:
    enum AnimationType : int;

    hkEnum<AnimationType, int> m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

// src: PC_PDB_2019 0x141ec78e0
void hkaAnimation::getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const
{
    const int lastFrame = getNumOriginalFrames() - 1;

    const hkSimdFloat32 sampleTime = hkSimdFloat32::fromFloat(time);
    const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
    hkSimdFloat32 frame;
    frame.setFromInt32(lastFrame);
    frame.mul(sampleTime / duration);
    frame.zeroIfFalse(duration.greaterZero());

    hkSimdFloat32 wholeFrame = frame;
    wholeFrame.setFloor(wholeFrame);
    wholeFrame.storeSaturateInt32(reinterpret_cast<int*>(&frameOut));

    const unsigned int lastInterval = lastFrame - 1;
    if (frameOut > lastInterval) {
        frameOut = lastInterval;
        deltaOut = 1.0f;
    } else {
        hkSimdFloat32 delta;
        delta.setClampedZeroOne(frame - wholeFrame);
        deltaOut = delta.getReal();
    }
}
}   // namespace f4m_141ec78e0

// @f4 0x141ec7b80
namespace f4m_141ec7b80 {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


Object* FUN_141ec7b80(Object* apArg1)
{
    apArg1->mc = 0x3a83126f;
    apArg1->m8 = 0x3a83126f;
    apArg1->m4 = 0x3a83126f;
    apArg1->m0 = 0x3a83126f;
    apArg1->m14 = 0x30003;
    apArg1->m10 = 0x30003;
    apArg1->m18 = 0x1010101;
    return apArg1;
}
}   // namespace f4m_141ec7b80

// @f4 0x141ec7bc0
namespace f4m_141ec7bc0 {
// src: PC_PDB_2019 0x141ec7bc0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

namespace hkaSplineCompressedAnimation {
class AnimationCompressionParams
{
public:
    AnimationCompressionParams();

    unsigned short m_maxFramesPerBlock;   // 00
    hkBool m_enableSampleSingleTracks;   // 02 hkBool
};
}


hkaSplineCompressedAnimation::AnimationCompressionParams::AnimationCompressionParams()
    : m_maxFramesPerBlock((unsigned short)0x100), m_enableSampleSingleTracks()
{
}
}   // namespace f4m_141ec7bc0

// @f4 0x141ec7be0
namespace f4m_141ec7be0 {
extern "C" void* DAT_142e46528;
extern "C" void FUN_141a61680(void* self, const void* other);
extern "C" void FUN_141ec7b80(void* self);
extern "C" void FUN_141ec7bc0(void* self);
extern "C" void FUN_141ec8550(void* self, const void* anim, const void* trackParams, const void* animParams);

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }

    hkArray(int)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct TrackCompressionParams {
    uint8_t data[0x20];

    TrackCompressionParams()
    {
        FUN_141ec7b80(this);
    }
};

struct AnimationCompressionParams {
    uint8_t data[0x8];

    AnimationCompressionParams()
    {
        FUN_141ec7bc0(this);
    }
};

struct hkaAnimation {
    void* vftable;
    uint8_t pad8[0x50];

    hkaAnimation(const void* other)
    {
        FUN_141a61680(this, other);
    }
};

struct hkaSplineCompressedAnimation : hkaAnimation {
    hkArray m_58;
    hkArray m_68;
    hkArray m_78;
    hkArray m_88;
    hkArray m_98;

    hkaSplineCompressedAnimation(const void* anim);
};

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const void* anim)
    : hkaAnimation(anim)
    , m_58((vftable = &DAT_142e46528, 0))
    , m_68()
    , m_78()
    , m_88()
    , m_98()
{
    TrackCompressionParams trackParams;
    AnimationCompressionParams animParams;
    FUN_141ec8550(this, anim, &trackParams, &animParams);
}
}   // namespace f4m_141ec7be0

// @f4 0x141ec7ca0
namespace f4m_141ec7ca0 {
extern "C" unsigned char DAT_142e46528[];

struct hkArray {
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void init() {
        data = 0;
        size = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct hkaAnimation {
    void* vptr;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
};

struct hkaInterleavedUncompressedAnimation;

struct hkaSplineCompressedAnimation : public hkaAnimation {
    struct TrackCompressionParams;
    struct AnimationCompressionParams;

    hkArray a1;
    hkArray a2;
    hkArray a3;
    hkArray a4;
    hkArray a5;

    hkaSplineCompressedAnimation* ctor(const hkaInterleavedUncompressedAnimation& a, const TrackCompressionParams& b, const AnimationCompressionParams& c);
};

extern "C" void FUN_141a61680(hkaAnimation* self, const hkaAnimation& other);
extern "C" void FUN_141ec8550(hkaSplineCompressedAnimation* self, const hkaInterleavedUncompressedAnimation& a, const hkaSplineCompressedAnimation::TrackCompressionParams& b, const hkaSplineCompressedAnimation::AnimationCompressionParams& c);

struct hkaInterleavedUncompressedAnimation : public hkaAnimation {};

hkaSplineCompressedAnimation* hkaSplineCompressedAnimation::ctor(const hkaInterleavedUncompressedAnimation& a, const TrackCompressionParams& b, const AnimationCompressionParams& c)
{
    FUN_141a61680(this, a);
    vptr = DAT_142e46528;
    a1.init();
    a2.init();
    a3.init();
    a4.init();
    a5.init();
    FUN_141ec8550(this, a, b, c);
    return this;
}
}   // namespace f4m_141ec7ca0

// @f4 0x141ec7e40
namespace f4m_141ec7e40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7200(void*, Object*, int);

Object2* FUN_141ec7e40(unsigned char apArg1, Object* apArg2)
{
    if (apArg2->m8 == (apArg2->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg2, 1);
    }
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + (__int64)apArg2->m8);
    sub->m0 = apArg1;
    ++apArg2->m8;
    return sub;
}
}   // namespace f4m_141ec7e40

// @f4 0x141ec7e90
namespace f4m_141ec7e90 {
struct Object_141ec7e90 {
    uint16_t* data;   
    uint32_t size;    
};

void FUN_141ec7f10(int count);

void FUN_141ec7e90(uint16_t value, Object_141ec7e90* buffer)
{
    FUN_141ec7f10(2);
    int index = buffer->size - 2;
    *(uint16_t*)((char*)buffer->data + index) = value;
}
}   // namespace f4m_141ec7e90

// @f4 0x141ec7ed0
namespace f4m_141ec7ed0 {
typedef float hkReal;
typedef unsigned char hkUint8;

template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkaSplineCompressedAnimation {
private:
    static void writeZeros(int n, hkArray<hkUint8, hkContainerHeapAllocator>& data);
    static void writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data);
};

// src: PC_PDB_2019 0x141ec7ed0
void hkaSplineCompressedAnimation::writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data) {
    writeZeros(sizeof(hkReal), data);
    *reinterpret_cast<hkReal*>(&data[static_cast<int>(data.getSize() - sizeof(hkReal))]) = f;
}
}   // namespace f4m_141ec7ed0

// @f4 0x141ec7f10
namespace f4m_141ec7f10 {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	private:
		static void writeZeros( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f10
void hkaSplineCompressedAnimation::writeZeros( int n, hkArray< hkUint8 >& dataInOut )
{
	for ( int i = 0; i < n; i++ )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace f4m_141ec7f10

// @f4 0x141ec7f70
namespace f4m_141ec7f70 {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	public:
		static void writeAlign( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f70
void hkaSplineCompressedAnimation::writeAlign( int align, hkArray< hkUint8 >& dataInOut )
{
	while ( dataInOut.getSize() & ( align - 1 ) )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace f4m_141ec7f70

// @f4 0x141ec7fe0
namespace f4m_141ec7fe0 {
// Havok 2014.1 hkaSplineCompressedAnimation.h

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
		};

	private:
		static void writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& );
};

// byte alignment mask per rotation quantization type (local table of writeAlignQuaternion)
extern "C" const int DAT_142e9d640[];

// src: PC_PDB_2019 0x141ec7fe0
void hkaSplineCompressedAnimation::writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& dataInOut )
{
	while ( dataInOut.getSize() & DAT_142e9d640[type] )
	{
		dataInOut.pushBack( 0 );
	}
}
}   // namespace f4m_141ec7fe0
