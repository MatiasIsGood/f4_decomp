// src/f4staging/f4blk_141ec0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141ec9600
namespace f4m_141ec9600 {
class hkaSplineCompressedAnimation
{
private:
    static void deinterleaveTransform(const hkQsTransformf* xform, int numTracks, int numFrames,
        int offset, int track, hkArray<hkVector4f, hkContainerHeapAllocator>& tOut,
        hkArray<hkVector4f, hkContainerHeapAllocator>& qOut,
        hkArray<hkVector4f, hkContainerHeapAllocator>& sOut);
};

// src: PC_PDB_2019 0x141ec9600
void hkaSplineCompressedAnimation::deinterleaveTransform(
    const hkQsTransformf* xform, int numTracks, int numFrames, int offset, int track,
    hkArray<hkVector4f, hkContainerHeapAllocator>& tOut,
    hkArray<hkVector4f, hkContainerHeapAllocator>& qOut,
    hkArray<hkVector4f, hkContainerHeapAllocator>& sOut)
{
    for (int frame = 0; frame < numFrames; ++frame)
    {
        int index = numTracks * offset + track + frame * numTracks;
        tOut[frame] = xform[index].m_translation;
        tOut[frame].zeroComponent<3>();
        qOut[frame] = xform[index].m_rotation.m_vec;
        sOut[frame] = xform[index].m_scale;
        sOut[frame].zeroComponent<3>();
    }
}
}   // namespace f4m_141ec9600

// @f4 0x141ec96d0
namespace f4m_141ec96d0 {
// Copies one track's channel out of interleaved frame data into the x lane of each output vector,
// clearing the other lanes.
void FUN_141ec96d0(const float* data, int numTracks, int numFrames, int offset, int track,
                   hkArray<hkVector4f, hkContainerHeapAllocator>& out)
{
    for (int frame = 0; frame < numFrames; frame++)
    {
        hkSimdFloat32 value;
        value.load<1>(&data[(offset + frame) * numTracks + track]);
        out[frame].setZero();
        out[frame].setComponent<0>(value);
    }
}
}   // namespace f4m_141ec96d0

// @f4 0x141ec9740
namespace f4m_141ec9740 {
// The spline-compressed animation type; the shared headers do not carry it yet.
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        enum ScalarQuantization
        {
            SCALAR_QUANTIZATION_8 = 0
        };

        enum RotationQuantization
        {
            ROTATION_QUANTIZATION_32 = 0
        };
    };

private:
    static unsigned char packQuantizationTypes(TrackCompressionParams::ScalarQuantization translation,
                                               TrackCompressionParams::RotationQuantization rotation,
                                               TrackCompressionParams::ScalarQuantization scale);
};

// src: PC_PDB_2019 0x141ec9740
unsigned char hkaSplineCompressedAnimation::packQuantizationTypes(
    hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization translation,
    hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization rotation,
    hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization scale)
{
    return static_cast<unsigned char>((((scale << 4) | rotation) << 2) | translation);
}
}   // namespace f4m_141ec9740

// @f4 0x141ec9760
namespace f4m_141ec9760 {
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        enum ScalarQuantization
        {
            BITS8 = 0,
            BITS16 = 1
        };
    };

    static unsigned char packMaskAndQuantizationType(unsigned char mask, TrackCompressionParams::ScalarQuantization floatQuatization);
};

// Packs a track mask and its float quantization type into one byte:
// the quantization type is shifted up one bit and OR-ed with the mask.
// src: PC_PDB_2019 0x141ec9760
unsigned char hkaSplineCompressedAnimation::packMaskAndQuantizationType(unsigned char mask, TrackCompressionParams::ScalarQuantization floatQuatization)
{
    return (unsigned char)(mask | ((unsigned char)floatQuatization << 1));
}
}   // namespace f4m_141ec9760

// @f4 0x141ec9770
namespace f4m_141ec9770 {
class hkaSplineCompressedAnimation
{
    static hkUint8 pack8(float minp, float maxp, float val);
};

// src: PC_PDB_2019 0x141ec9770
hkUint8 hkaSplineCompressedAnimation::pack8(float minp, float maxp, float val)
{
    const hkSimdFloat32 low = hkSimdFloat32::fromFloat(minp);
    const hkSimdFloat32 high = hkSimdFloat32::fromFloat(maxp);
    const hkSimdFloat32 value = hkSimdFloat32::fromFloat(val);
    const hkSimdFloat32 normalized = (value - low) / (high - low);
    const hkSimdFloat32 scaled = normalized * hkSimdFloat32::getConstant<HK_QUADREAL_255>();
    int result;
    scaled.storeSaturateInt32(&result);
    return static_cast<hkUint8>(result);
}
}   // namespace f4m_141ec9770

// @f4 0x141ec97e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ec97e0 {
// hkaSplineCompressedAnimation::pack16  // src: PC_PDB_2019 0x141ec97e0
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h).
// Quantizes val within [minp, maxp] to 16 bits.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h (the member
// this file defines); a private stand-in until include/ has the class
class hkaSplineCompressedAnimation
{
	private:
		static hkUint16 pack16( hkReal minp, hkReal maxp, hkReal val );
};

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaSplineCompressedAnimationCtor.obj): the .cpp is not shipped; the body
// follows its debug build (statement order, calls and variable names)
hkUint16 hkaSplineCompressedAnimation::pack16( hkReal minp, hkReal maxp, hkReal val )
{
	hkSimdReal mi = hkSimdReal::fromFloat( minp );
	hkSimdReal ma = hkSimdReal::fromFloat( maxp );
	hkSimdReal v = hkSimdReal::fromFloat( val );

	hkSimdReal d = ( v - mi ) / ( ma - mi ) * hkSimdReal::fromFloat( 65535.0f );
	hkUint16 i; d.storeSaturateUint16( &i );

	return i;
}
}   // namespace f4m_141ec97e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec9860
namespace f4m_141ec9860 {
void FUN_141fbeda0(void* a, void* b);
void FUN_141fbf210(void* a, void* b);
void FUN_141fbf380(void* a, void* b);
void FUN_141fbec60(void* a, void* b);
void FUN_141fbebe0(void* a, void* b);
void FUN_141fbf4d0(void* a, void* b);

void FUN_141ec9860(int kind, void* a, void* b)
{
    switch (kind)
    {
    case 0: FUN_141fbeda0(a, b); break;
    case 1: FUN_141fbf210(a, b); break;
    case 2: FUN_141fbf380(a, b); break;
    case 3: FUN_141fbec60(a, b); break;
    case 4: FUN_141fbebe0(a, b); break;
    case 5: FUN_141fbf4d0(a, b); break;
    }
}
}   // namespace f4m_141ec9860

// @f4 0x141ec98f0
namespace f4m_141ec98f0 {
void FUN_141fbfdd0(void* arg);
void FUN_141fbfe00(void* arg);
void FUN_141fbfe10(void* arg);
void FUN_141fbfdb0(void* arg);
void FUN_141fbfdc0(void* arg);
void FUN_141fbfe50(void* arg);

void FUN_141ec98f0(int index, void* arg)
{
    switch (index)
    {
    case 0: FUN_141fbfdd0(arg); break;
    case 1: FUN_141fbfe00(arg); break;
    case 2: FUN_141fbfe10(arg); break;
    case 3: FUN_141fbfdb0(arg); break;
    case 4: FUN_141fbfdc0(arg); break;
    case 5: FUN_141fbfe50(arg); break;
    }
}
}   // namespace f4m_141ec98f0

// @f4 0x141ec9960
namespace f4m_141ec9960 {
// src: PC_PDB_2019 0x141ec9960
class hkVector4f
{
public:
    __m128 m_quad;
};

__forceinline __m128 quadFabs_141ec9960(__m128 v)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
}

class hkaSplineCompressedAnimation
{
private:
    static unsigned char isStatic(const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp, float tol, const hkVector4f& I);
};

unsigned char hkaSplineCompressedAnimation::isStatic(const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp, float tol, const hkVector4f& I)
{
    __m128 t = _mm_set1_ps(tol);
    __m128 dI = quadFabs_141ec9960(_mm_sub_ps(mean.m_quad, I.m_quad));
    __m128 dMin = quadFabs_141ec9960(_mm_sub_ps(mean.m_quad, minp.m_quad));
    __m128 dMax = quadFabs_141ec9960(_mm_sub_ps(mean.m_quad, maxp.m_quad));
    int staticMask = _mm_movemask_ps(_mm_and_ps(_mm_cmple_ps(dMin, t), _mm_cmple_ps(dMax, t)));
    int nonIdentityMask = _mm_movemask_ps(_mm_cmplt_ps(t, dI));
    unsigned char mask = 0;
    for (int i = 0; i < 4; i++)
    {
        if (staticMask & (1 << i))
        {
            if (nonIdentityMask & (1 << i))
                mask |= (unsigned char)(1 << i);
        }
        else
        {
            mask |= (unsigned char)(1 << (i + 4));
        }
    }
    return mask;
}
}   // namespace f4m_141ec9960

// @f4 0x141ec9a80
namespace f4m_141ec9a80 {
class hkVector4f {
public:
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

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
    static hkVector4f getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P);
};

// src: PC_PDB_2019 0x141ec9a80
hkVector4f hkaSplineCompressedAnimation::getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P) {
    hkVector4f r = P[0];
    for (int i = 1; i < P.getSize(); i++) {
        r.setMin(r, P[i]);
    }
    return r;
}
}   // namespace f4m_141ec9a80

// @f4 0x141ec9ac0
namespace f4m_141ec9ac0 {
class hkVector4f {
public:
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

template <class T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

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
    static hkVector4f FUN_141ec9ac0(const hkArray<hkVector4f, hkContainerHeapAllocator>& P);
};

// getMax in the 2019 symbols; that name is currently bound to 0x141ec9a80, so the placeholder is kept until it is rebound.
hkVector4f hkaSplineCompressedAnimation::FUN_141ec9ac0(const hkArray<hkVector4f, hkContainerHeapAllocator>& P) {
    hkVector4f r = P[0];
    for (int i = 1; i < P.getSize(); i++) {
        r.setMax(r, P[i]);
    }
    return r;
}
}   // namespace f4m_141ec9ac0

// @f4 0x141ec9b00
namespace f4m_141ec9b00 {
void FUN_141ec9cf0(uint8_t, uint32_t, uint8_t * *);
void FUN_141ec9d50(uint8_t, uint32_t, uint8_t * *);

void FUN_141ec9b00(uint8_t *self)
{
    if (*(int *)(self + 0xa8) != 0) {
        for (int i = 0; i < *(int *)(self + 0x3c); i++) {
            uint8_t *p = (*(uint32_t **)(self + 0x58))[i] + *(uint8_t **)(self + 0x98);
            uint8_t *out = p + *(int *)(self + 0x44);
            for (int j = 0; j < *(int *)(self + 0x18); j++) {
                uint8_t b = *p++;
                FUN_141ec9cf0(*p++, b & 3, &out);
                FUN_141ec9d50(*p++, b >> 2 & 0xf, &out);
                FUN_141ec9cf0(*p++, b >> 6, &out);
            }
            for (int j = 0; j < *(int *)(self + 0x1c); j++) {
                uint8_t b = *p++;
                FUN_141ec9cf0(b & 0xf9, b >> 1 & 3, &out);
            }
        }
        *(uint32_t *)(self + 0xa8) = 0;
    }
}
}   // namespace f4m_141ec9b00

// @f4 0x141ec9c40
namespace f4m_141ec9c40 {
namespace hkAlgorithm { template <class T> inline void swap(T& a, T& b) { T t = a; a = b; b = t; } }
class hkaSplineCompressedAnimation {
    static void reverseEndian(int bytes, unsigned char*& dataInOut);
};

// src: PC_PDB_2019 0x141ec9c40
void hkaSplineCompressedAnimation::reverseEndian(int bytes, unsigned char*& dataInOut) {
    if (bytes == 1) {
    } else if (bytes == 2) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[1]);
    } else if (bytes == 4) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[3]);
        hkAlgorithm::swap(dataInOut[1], dataInOut[2]);
    } else if (bytes == 8) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[7]);
        hkAlgorithm::swap(dataInOut[1], dataInOut[6]);
        hkAlgorithm::swap(dataInOut[2], dataInOut[5]);
        hkAlgorithm::swap(dataInOut[3], dataInOut[4]);
    }
    dataInOut += bytes;
}
}   // namespace f4m_141ec9c40

// @f4 0x141ec9cf0
namespace f4m_141ec9cf0 {
int FUN_141ec9db0(uint8_t flag, void* arg);
void FUN_141ec9e00(uint8_t flag, int value, int count, void* out);

void FUN_141ec9cf0(uint8_t flag, int count, uint64_t* out)
{
    if (!flag)
        return;

    int value = FUN_141ec9db0(flag, out);
    FUN_141ec9e00(flag, value, count, out);

    *out = (*out + 3) & ~(uint64_t)3;
}
}   // namespace f4m_141ec9cf0

// @f4 0x141ec9d50
namespace f4m_141ec9d50 {
int FUN_141ec9db0(uint8_t flag, void* arg);
void FUN_141ec9f00(uint8_t flag, int value, int count, void* out);

void FUN_141ec9d50(uint8_t flag, int count, uint64_t* out)
{
    if (!flag)
        return;

    int value = FUN_141ec9db0(flag, out);
    FUN_141ec9f00(flag, value, count, out);

    *out = (*out + 3) & ~(uint64_t)3;
}
}   // namespace f4m_141ec9d50

// @f4 0x141ec9db0
namespace f4m_141ec9db0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
    unsigned char m3; // +0x3
};

void FUN_141ec9c40(int, void*);

int FUN_141ec9db0(unsigned char apArg1, Object* apArg2)
{
    if ((apArg1 & 0xf0) != 0)
    {
        FUN_141ec9c40(2, apArg2);
        int value = ((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m0;
        apArg2->m0 = (Object2*)((uint8_t*)(&((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m3) + ((__int64)(((((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m2) + 2) + (((Object2*)((uint8_t*)apArg2->m0 - 0x2))->m0))));
        return value;
    }
    return -1;
}
}   // namespace f4m_141ec9db0

// @f4 0x141ec9e00
namespace f4m_141ec9e00 {
// src: PC_PDB_2019 0x141ec9e00
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        // src: Reasoned names for the one-byte and two-byte quantization formats.
        enum ScalarQuantization
        {
            BITS8,
            BITS16
        };
    };

private:
    // src: PC_PDB_2019 0x141ec9c40
    static void reverseEndian(int size, unsigned char*& dataInOut);
    static void handleEndianScalarControlPoints(
        unsigned char mask, int n, TrackCompressionParams::ScalarQuantization type, unsigned char*& dataInOut);
};

// src: PC_PDB_2019 0x141ec9e00
void hkaSplineCompressedAnimation::handleEndianScalarControlPoints(
    unsigned char mask, int n, TrackCompressionParams::ScalarQuantization type, unsigned char*& dataInOut)
{
    if (mask == 0)
        return;

    dataInOut = reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~uintptr_t(3));

    int splineChannelCount = 0;
    for (int channel = 0; channel < 3; ++channel)
    {
        if (mask & (1 << (channel + 4)))
        {
            reverseEndian(4, dataInOut);
            reverseEndian(4, dataInOut);
            ++splineChannelCount;
        }
        else if (mask & (1 << channel))
        {
            reverseEndian(4, dataInOut);
        }
    }

    if (splineChannelCount != 0)
    {
        const int controlPointSize = type == TrackCompressionParams::BITS8 ? 1 : 2;
        for (int point = 0; point <= n; ++point)
        {
            for (int channel = 0; channel < splineChannelCount; ++channel)
                reverseEndian(controlPointSize, dataInOut);
        }
    }
}
}   // namespace f4m_141ec9e00

// @f4 0x141ec9f00
namespace f4m_141ec9f00 {
enum RotationQuantization_141ec9f00 {
    RQ_POLAR_BITS8_141ec9f00,
    RQ_POLAR_BITS16_141ec9f00,
    RQ_SINGLE_FLOAT_141ec9f00,
    RQ_DOUBLE_FLOAT_141ec9f00,
    RQ_QUATERNION8_141ec9f00,
    RQ_QUATERNION16_141ec9f00
};

static inline void KeepCase_141ec9f00(int) {}

void FUN_141ec98f0(RotationQuantization_141ec9f00 quantization, uint8_t* data);

void FUN_141ec9f00(uint8_t flags, int count, RotationQuantization_141ec9f00 quantization, uint8_t*& data)
{
    if (flags == 0)
        return;

    switch (quantization) {
    case RQ_QUATERNION8_141ec9f00:
    case RQ_SINGLE_FLOAT_141ec9f00:
        (&data)[0] = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(data) + 1) & ~static_cast<uintptr_t>(1));
        break;
    case RQ_POLAR_BITS8_141ec9f00:
    case RQ_QUATERNION16_141ec9f00:
        (&data)[0] = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(data) + 3) & ~static_cast<uintptr_t>(3));
        break;
    case RQ_POLAR_BITS16_141ec9f00:
        KeepCase_141ec9f00(1);
        break;
    case RQ_DOUBLE_FLOAT_141ec9f00:
        KeepCase_141ec9f00(3);
        break;
    default:
        KeepCase_141ec9f00(-1);
        break;
    }

    if ((flags & 0xf0) != 0) {
        if (count >= 0) {
            for (int index = 0; index <= count; ++index) {
                FUN_141ec98f0(quantization, data);
                int advance;
                switch (quantization) {
                case RQ_POLAR_BITS8_141ec9f00: advance = 4; break;
                case RQ_POLAR_BITS16_141ec9f00: advance = 5; break;
                case RQ_SINGLE_FLOAT_141ec9f00: advance = 6; break;
                case RQ_DOUBLE_FLOAT_141ec9f00: advance = 3; break;
                case RQ_QUATERNION8_141ec9f00: advance = 2; break;
                case RQ_QUATERNION16_141ec9f00: advance = 16; break;
                default: advance = 0; break;
                }
                data += advance;
            }
        }
    } else {
        FUN_141ec98f0(quantization, data);
        int advance;
        switch (quantization) {
        case RQ_POLAR_BITS8_141ec9f00: advance = 4; break;
        case RQ_POLAR_BITS16_141ec9f00: advance = 5; break;
        case RQ_SINGLE_FLOAT_141ec9f00: advance = 6; break;
        case RQ_DOUBLE_FLOAT_141ec9f00: advance = 3; break;
        case RQ_QUATERNION8_141ec9f00: advance = 2; break;
        case RQ_QUATERNION16_141ec9f00: advance = 16; break;
        default: advance = 0; break;
        }
        data += advance;
    }
}
}   // namespace f4m_141ec9f00
