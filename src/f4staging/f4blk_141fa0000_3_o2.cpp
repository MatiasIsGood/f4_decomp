// src/f4staging/f4blk_141fa0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <new>

// @f4 0x141fa3170
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141fa3170 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

extern const __m128 DAT_142ea9f60;

class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
  virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned, float *) const;
  virtual void sampleIndividualTransformTracks(float, const short *, unsigned,
                                               hkQsTransformf *) const = 0;
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned, float *) const = 0;
  virtual int getSizeInBytes() const = 0;
  virtual int getNumOriginalFrames() const = 0;
  void getFrameAndDelta(float time, unsigned &frame, float &delta) const;
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned &frame, float &delta) const {
  unsigned maxFrameIndex = getNumOriginalFrames() - 1;
  hkSimdFloat32 sampleTime, duration, frameFloat;
  sampleTime.setFromFloat(time);
  duration.load<1>(&m_duration);
  frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
  frameFloat.mul(sampleTime / duration);
  frameFloat.zeroIfFalse(duration.greaterZero());
  hkSimdFloat32 floorFrame;
  const __m128 &input = frameFloat.m_real;
  const __m128 &wholeLimit = DAT_142ea9f60;
  __m128 magnitude =
      _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
  __m128 nearest = _mm_sub_ps(
      _mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
  __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
  __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
  floorFrame.m_real = _mm_or_ps(_mm_and_ps(input, integral),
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

class hkaLosslessCompressedAnimation : public hkaAnimation {
public:
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned, float *) const;
  hkArray<float> m_dynamicTranslations, m_staticTranslations;
  hkArray<hkUint64> m_translationTypeAndOffsets;
  hkArray<hkQuaternionf> m_dynamicRotations, m_staticRotations;
  hkArray<hkUint16> m_rotationTypeAndOffsets;
  hkArray<float> m_dynamicScales, m_staticScales;
  hkArray<hkUint64> m_scaleTypeAndOffsets;
  hkArray<float> m_floats;
  int m_numFrames;
};
// src: PC_PDB_2019 0x141fa3170
void hkaLosslessCompressedAnimation::sampleIndividualFloatTracks(float time, const short *tracks,
                                                                 unsigned numTracks,
                                                                 float *floatTracksOut) const {
  unsigned frame;
  float delta;
  getFrameAndDelta(time, frame, delta);
  const float weight = 1.0f - delta;
  for (unsigned i = 0; i < numTracks; ++i) {
    short track = tracks[i];
    if (track >= 0 && track < m_numberOfFloatTracks) {
      const float *samples = m_floats.begin() + frame * m_numberOfFloatTracks;
      const float *next = samples + m_numberOfFloatTracks;
      floatTracksOut[i] = weight * samples[track] + delta * next[track];
    }
  }
}
}   // namespace f4m_141fa3170
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa3480
namespace f4m_141fa3480 {
// src: PC_PDB_2019 0x141fa3480 (declaration types; members are read and written at byte offsets)

int32_t FUN_141fa3480(uint8_t* self)
{
    return (int32_t)(((uint64_t)*(uint32_t*)(self + 0x90) + (((uint64_t)((((*(uint32_t*)(self + 0xd0) + *(uint32_t*)(self + 0xb0)) + *(uint32_t*)(self + 0xa0)) + *(uint32_t*)(self + 0x50)) + *(uint32_t*)(self + 0x40)) + (((uint64_t)(*(uint32_t*)(self + 0xc0) + *(uint32_t*)(self + 0x60)) + (((uint64_t)(*(uint32_t*)(self + 0x80) + *(uint32_t*)(self + 0x70)) + (uint64_t)0xe) * (uint64_t)2)) * (uint64_t)2)) * (uint64_t)2)) + ((uint64_t)*(uint32_t*)(self + 0x90) + (((uint64_t)((((*(uint32_t*)(self + 0xd0) + *(uint32_t*)(self + 0xb0)) + *(uint32_t*)(self + 0xa0)) + *(uint32_t*)(self + 0x50)) + *(uint32_t*)(self + 0x40)) + (((uint64_t)(*(uint32_t*)(self + 0xc0) + *(uint32_t*)(self + 0x60)) + (((uint64_t)(*(uint32_t*)(self + 0x80) + *(uint32_t*)(self + 0x70)) + (uint64_t)0xe) * (uint64_t)2)) * (uint64_t)2)) * (uint64_t)2)));
}
}   // namespace f4m_141fa3480

// @f4 0x141fa34d0
namespace f4m_141fa34d0 {
struct Record_141fa34d0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    int value;
};
int FUN_141fa34d0(const Record_141fa34d0* record)
{
    return record->value;
}
}   // namespace f4m_141fa34d0

// @f4 0x141fa34e0
namespace f4m_141fa34e0 {
extern const __m128 DAT_143828650;
extern const __m128 DAT_143828480;

extern "C" {
int FUN_141fa3850(const void* self, const unsigned short* offsets, int track, unsigned char component);
int FUN_141fa3870(const void* self, const unsigned __int64* offsets, int track, unsigned char component);
}

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
};

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }

    __forceinline float& operator()(int i)
    {
        return ((float*)&m_quad)[i];
    }

    __forceinline const float& operator()(int i) const
    {
        return ((const float*)&m_quad)[i];
    }
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline hkQuaternionf& operator=(const hkQuaternionf& other)
    {
        m_vec.m_quad = other.m_vec.m_quad;
        return *this;
    }

    __forceinline void setIdentity()
    {
        m_vec.m_quad = DAT_143828650;
    }
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;

    __forceinline void setIdentity()
    {
        m_translation.setZero();
        m_rotation.setIdentity();
        m_scale.m_quad = DAT_143828480;
    }
};

class hkaAnimation
{
public:
    char m_pad[56];
};

class hkaLosslessCompressedAnimation : public hkaAnimation
{
private:
    hkArray<float> m_dynamicTranslations;
    hkArray<float> m_staticTranslations;
    hkArray<unsigned __int64> m_translationTypeAndOffsets;
    hkArray<hkQuaternionf> m_dynamicRotations;
    hkArray<hkQuaternionf> m_staticRotations;
    hkArray<unsigned short> m_rotationTypeAndOffsets;
    hkArray<float> m_dynamicScales;
    hkArray<float> m_staticScales;
    hkArray<unsigned __int64> m_scaleTypeAndOffsets;
    hkArray<float> m_floats;
    int m_numFrames;

    template <typename T>
    unsigned short getOffset(const T* offsets, int track, unsigned char component) const;

    void getFrameTransform(int frame, int track, hkQsTransformf& outTransform) const;
};

// src: PC_PDB_2019 0x141fa34e0
void hkaLosslessCompressedAnimation::getFrameTransform(int frame, int track, hkQsTransformf& outTransform) const
{
    int numDynamicTranslations = m_dynamicTranslations.m_size / m_numFrames;
    int numDynamicRotations = m_dynamicRotations.m_size / m_numFrames;
    int numDynamicScales = m_dynamicScales.m_size / m_numFrames;

    outTransform.setIdentity();

    for (unsigned char i = 0; i < 3; ++i)
    {
        const unsigned __int64* offsets = m_translationTypeAndOffsets.m_data;
        int type = FUN_141fa3870(this, offsets, track, i);
        if (type == 1)
        {
            int offset = getOffset(offsets, track, i);
            outTransform.m_translation(i) = m_staticTranslations.m_data[offset];
        }
        else if (type == 2)
        {
            size_t offset = getOffset(offsets, track, i);
            offset += (size_t)frame * numDynamicTranslations;
            outTransform.m_translation(i) = m_dynamicTranslations.m_data[offset];
        }
    }

    const unsigned short* rotOffsets = m_rotationTypeAndOffsets.m_data;
    int rotType = FUN_141fa3850(this, rotOffsets, track, 0);
    if (rotType == 1)
    {
        int offset = getOffset(rotOffsets, track, 0);
        outTransform.m_rotation = m_staticRotations.m_data[offset];
    }
    else if (rotType == 2)
    {
        size_t offset = getOffset(rotOffsets, track, 0);
        offset += (size_t)frame * numDynamicRotations;
        outTransform.m_rotation = m_dynamicRotations.m_data[offset];
    }

    for (unsigned char i = 0; i < 3; ++i)
    {
        const unsigned __int64* offsets = m_scaleTypeAndOffsets.m_data;
        int type = FUN_141fa3870(this, offsets, track, i);
        if (type == 1)
        {
            int offset = getOffset(offsets, track, i);
            outTransform.m_scale(i) = m_staticScales.m_data[offset];
        }
        else if (type == 2)
        {
            size_t offset = getOffset(offsets, track, i);
            offset += (size_t)frame * numDynamicScales;
            outTransform.m_scale(i) = m_dynamicScales.m_data[offset];
        }
    }
}
}   // namespace f4m_141fa34e0

// @f4 0x141fa36f0
namespace f4m_141fa36f0 {
class hkVector4f
{
public:
    const float& operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

namespace hkMath
{
    // Inline helper: |x - y| > tolerance, evaluated on SIMD scalars (force-inlined like the HK_FORCE_INLINE math it stands for).
    __forceinline bool notEqual(float x, float y, float tolerance)
    {
        __m128 d = _mm_sub_ss(_mm_load_ss(&x), _mm_load_ss(&y));
        d = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d), 1), 1));
        return _mm_ucomigt_ss(d, _mm_load_ss(&tolerance)) ? true : false;
    }
}

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaLosslessCompressedAnimation : public hkaAnimation
{
public:
    enum LosslessTrackType
    {
        LOSSLESS_STATIC = 0,
        LOSSLESS_REFERENCE = 1,
        LOSSLESS_DYNAMIC = 2
    };

private:
    LosslessTrackType compare(const hkVector4f& firstFrame, const hkVector4f& currentFrame, const hkVector4f& referenceFrame, int comp, float tolerance);
};

// Classifies one component: equal to the reference within tolerance (static), equal to the first frame (reference)
// or varying (dynamic).
// src: PC_PDB_2019 0x141fa36f0
hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::compare(const hkVector4f& firstFrame, const hkVector4f& currentFrame, const hkVector4f& referenceFrame, int comp, float tolerance)
{
    if (!hkMath::notEqual(currentFrame(comp), referenceFrame(comp), tolerance))
        return LOSSLESS_STATIC;
    if (!hkMath::notEqual(currentFrame(comp), firstFrame(comp), tolerance))
        return LOSSLESS_REFERENCE;
    return LOSSLESS_DYNAMIC;
}
}   // namespace f4m_141fa36f0

// @f4 0x141fa3790
namespace f4m_141fa3790 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkQuaternionf
{
    float unknown000[4];
};

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType compare(const hkQuaternionf& firstFrame, const hkQuaternionf& currentFrame, const hkQuaternionf& referenceFrame, float tolerance);
};

hkaLosslessCompressedAnimation::LosslessTrackType FUN_141fa3790(hkaLosslessCompressedAnimation* const this_ptr, const hkQuaternionf& firstFrame, const hkQuaternionf& currentFrame, const hkQuaternionf& referenceFrame, float tolerance)
{
    __m128 tolerance_vec = _mm_set1_ps(tolerance);
    __m128 current = _mm_load_ps((const float*)&currentFrame);
    __m128 diff = _mm_sub_ps(current, _mm_load_ps((const float*)&referenceFrame));
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    if (_mm_movemask_ps(_mm_cmple_ps(diff, tolerance_vec)) == 0xf)
        return (hkaLosslessCompressedAnimation::LosslessTrackType)0;

    __m128 first_diff = _mm_sub_ps(current, _mm_load_ps((const float*)&firstFrame));
    first_diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(first_diff), 1), 1));
    int mask = _mm_movemask_ps(_mm_cmple_ps(first_diff, tolerance_vec));
    return (hkaLosslessCompressedAnimation::LosslessTrackType)(1 + (mask != 0xf));
}
}   // namespace f4m_141fa3790

// @f4 0x141fa37e0
namespace f4m_141fa37e0 {
// src: PC_PDB_2019 0x141fa37e0
// hkArrayUtil::constructWithCopy<hkQuaternionf>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkQuaternionf
{
public:
	hkQuaternionf& operator=(const hkQuaternionf& q)
	{
		m_quad = q.m_quad;
		return *this;
	}

private:
	__m128 m_quad;
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkQuaternionf>(hkQuaternionf* t, int n, hkQuaternionf const& tcopy, hkTrait::TraitBool<1>);
}   // namespace f4m_141fa37e0

// @f4 0x141fa3810
namespace f4m_141fa3810 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    unsigned short FUN_141fa3810(const unsigned short* typeAndOffset, int track, unsigned char component) const;
};

unsigned short hkaLosslessCompressedAnimation::FUN_141fa3810(const unsigned short* typeAndOffset, int track, unsigned char component) const
{
    uint64_t value = typeAndOffset[track];
    return static_cast<unsigned short>((value >> (component <<= 4)) >> 2);
}
}   // namespace f4m_141fa3810

// @f4 0x141fa3830
namespace f4m_141fa3830 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    uint16_t FUN_141fa3830(const uint64_t* typeAndOffset, int track, uint8_t component) const;
};

uint16_t hkaLosslessCompressedAnimation::FUN_141fa3830(const uint64_t* typeAndOffset, int track, uint8_t component) const
{
    uint64_t value = typeAndOffset[track];
    uint8_t shift = component * 16;
    return static_cast<uint16_t>((value >> shift >> 2) & 0x3fff);
}
}   // namespace f4m_141fa3830

// @f4 0x141fa3850
namespace f4m_141fa3850 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType FUN_141fa3850(const uint16_t* typeAndOffset, int track, uint8_t component) const;
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::FUN_141fa3850(const uint16_t* typeAndOffset, int track, uint8_t component) const
{
    uint64_t value = typeAndOffset[track];
    uint8_t shift = component * 16;
    return static_cast<LosslessTrackType>((value >> shift) & 3);
}
}   // namespace f4m_141fa3850

// @f4 0x141fa3870
namespace f4m_141fa3870 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType FUN_141fa3870(const uint64_t* typeAndOffset, int track, unsigned char component) const;
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::FUN_141fa3870(const uint64_t* typeAndOffset, int track, unsigned char component) const
{
    return (LosslessTrackType)((typeAndOffset[track] >> (uint8_t)(component << 4)) & 3);
}
}   // namespace f4m_141fa3870

// @f4 0x141fa3890
namespace f4m_141fa3890 {
class hkaLosslessCompressedAnimation
{
    template<class Offset>
    void setOffset(Offset* offsets, int trackIndex, unsigned char component, unsigned short offset);
};

// src: PC_PDB_2019 0x141fa3890
template<>
void hkaLosslessCompressedAnimation::setOffset<unsigned short>(unsigned short* offsets, int trackIndex,
                                                              unsigned char component, unsigned short offset)
{
    const unsigned int bitsPerComponent = 16;
    const unsigned int typeBits = 2;
    unsigned short& packed = offsets[trackIndex];
    const hkUlong shift = static_cast<hkUlong>(component) * bitsPerComponent;
    const unsigned short offsetMask = static_cast<unsigned short>(0xFFFCull << shift);
    const unsigned short shiftedOffset = static_cast<unsigned short>(static_cast<unsigned int>(offset) << (shift + typeBits));
    packed = static_cast<unsigned short>(shiftedOffset | (packed & ~offsetMask));
}
}   // namespace f4m_141fa3890

// @f4 0x141fa38d0
namespace f4m_141fa38d0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    void FUN_141fa38d0(uint64_t* typeAndOffset, int track, uint8_t component, uint16_t offset);
};

void hkaLosslessCompressedAnimation::FUN_141fa38d0(uint64_t* typeAndOffset, int track, uint8_t component, uint16_t offset)
{
    uint64_t* entry = typeAndOffset + track;
    uint64_t value = (uint64_t)offset << ((uint64_t)component * 16 + 2);
    uint64_t mask = ~(0xfffcULL << ((uint64_t)component * 16));
    *entry = value | (*entry & mask);
}
}   // namespace f4m_141fa38d0

// @f4 0x141fa3910
namespace f4m_141fa3910 {
class hkaLosslessCompressedAnimation {
public:
    enum LosslessTrackType : int;

private:
    template <class T>
    void setType(T* typeAndOffset, int track, unsigned char component, LosslessTrackType type);
};

// src: PC_PDB_2019 0x141fa3910
template <>
void hkaLosslessCompressedAnimation::setType<unsigned short>(unsigned short* typeAndOffset, int track, unsigned char component, hkaLosslessCompressedAnimation::LosslessTrackType type)
{
    unsigned short* slot = &typeAndOffset[track];
    uint64_t shift = static_cast<uint64_t>(component) << 4;
    unsigned short bits = static_cast<unsigned short>(static_cast<unsigned short>(type) << shift);
    unsigned short mask = static_cast<unsigned short>(~(3ull << shift));
    *slot = static_cast<unsigned short>((*slot & mask) | bits);
}
}   // namespace f4m_141fa3910

// @f4 0x141fa3940
namespace f4m_141fa3940 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    void FUN_141fa3940(uint64_t* values, int index, uint8_t shift, LosslessTrackType type);
};

void hkaLosslessCompressedAnimation::FUN_141fa3940(uint64_t* values, int index, uint8_t shift, LosslessTrackType type)
{
    uint64_t scaledShift = (uint64_t)shift * 16;
    uint64_t bits = (uint64_t)type << scaledShift;
    uint64_t mask = ~(3ULL << scaledShift);
    uint64_t* target = &values[index];
    *target = (*target & mask) | bits;
}
}   // namespace f4m_141fa3940

// @f4 0x141fa3970
namespace f4m_141fa3970 {
struct Table_141fa3970
{
    void* data;
};

void* FUN_141fa3970(Table_141fa3970* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace f4m_141fa3970

// @f4 0x141fa3980
namespace f4m_141fa3980 {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

void FUN_1414d7200(void*, Object*, int);

void FUN_141fa3980(Object* apArg1, void* apArg2, __m128 aArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x10);
    }
    void* value2 = (uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 16);
    _mm_store_ps((float*)value2, aArg3);
    apArg1->m8 = apArg1->m8 + 1;
}
}   // namespace f4m_141fa3980

// @f4 0x141fa39e0
namespace f4m_141fa39e0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

class hkContainerHeapAllocator;
class hkContainerTempAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141fa39e0
template <>
void hkArray<hkQuaternionf, hkContainerHeapAllocator>::pushBack(const hkQuaternionf& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(DAT_14382a4d0, this, sizeof(hkQuaternionf));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_vec.m_quad);
    ++m_size;
}
}   // namespace f4m_141fa39e0

// @f4 0x141fa3a80
namespace f4m_141fa3a80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
    int m40; // +0x40
    unsigned int m44; // +0x44
    void* m48; // +0x48
    int m50; // +0x50
    unsigned int m54; // +0x54
    uint8_t pad58[0x28];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
};

extern unsigned char DAT_142ea9f78[];
void FUN_141a61680(void*, void*, void*);
void FUN_141fa3bf0(void*, void*, void*, void*);
void FUN_141fa67e0(void*);
void FUN_1420162d0(void*);

void* FUN_141fa3a80(Object2* apArg1, Object* apArg2, void* apArg3)
{
    unsigned char tmp[48];
    FUN_141a61680(apArg1, apArg2->m18, apArg3);
    apArg1->m0 = DAT_142ea9f78;
    apArg1->m44 = 0x80000000;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m54)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0x80000000;
    FUN_1420162d0(tmp);
    FUN_141fa3bf0(apArg1, apArg2, apArg3, tmp);
    FUN_141fa67e0(tmp);
    return apArg1;
}
}   // namespace f4m_141fa3a80

// @f4 0x141fa3b20
namespace f4m_141fa3b20 {
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

class hkaAnimationBinding;
class hkaSkeleton;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    char pad[0x30];
protected:
    hkaAnimation(const hkaAnimation& other);
};

class hkaAnimationBinding
{
public:
    char pad[0x18];
    hkaAnimation* m_animation;
};

class hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
    struct CompressionParams;
    hkaPredictiveCompressedAnimation(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params);

    hkArray<unsigned char> m_compressedData;
    hkArray<unsigned short> m_intData;
    int m_intArrayOffsets[10];
    hkArray<float> m_floatData;
private:
    void build(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params);
};

// src: PC_PDB_2019 0x141fa3b20
hkaPredictiveCompressedAnimation::hkaPredictiveCompressedAnimation(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params)
    : hkaAnimation(*binding.m_animation)
{
    build(binding, skeleton, params);
}
}   // namespace f4m_141fa3b20

// @f4 0x141fa3bc0
namespace f4m_141fa3bc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea9f78[];
void FUN_141fa5dd0(Object*, int);

void* FUN_141fa3bc0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ea9f78;
    if (apArg2 != 0)
    {
        FUN_141fa5dd0(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_141fa3bc0
