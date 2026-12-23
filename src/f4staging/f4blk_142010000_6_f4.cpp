// src/f4staging/f4blk_142010000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142016390
namespace f4m_142016390 {
class hkaPredictiveCompressedAnimation {
public:
    struct TrackCompressionParams {
        float m_staticTranslationTolerance;
        float m_staticRotationTolerance;
        float m_staticScaleTolerance;
        float m_staticFloatTolerance;
        float m_dynamicTranslationTolerance;
        float m_dynamicRotationTolerance;
        float m_dynamicScaleTolerance;
        float m_dynamicFloatTolerance;
        TrackCompressionParams() throw();
        TrackCompressionParams(float a, float b, float c, float d, float e, float f, float g, float h)
            : m_staticTranslationTolerance(a), m_staticRotationTolerance(b), m_staticScaleTolerance(c), m_staticFloatTolerance(d), m_dynamicTranslationTolerance(e), m_dynamicRotationTolerance(f), m_dynamicScaleTolerance(g), m_dynamicFloatTolerance(h) {}
    };
    struct CompressionParams {
        hkArray<TrackCompressionParams, hkContainerHeapAllocator> m_parameterPalette;
        hkArray<unsigned int, hkContainerHeapAllocator> m_trackIndexToPaletteIndex;
        hkArray<unsigned int, hkContainerHeapAllocator> m_floatTrackIndexToPaletteIndex;
        CompressionParams(float afST, float afSR, float afSS, float afSF, float afDT, float afDR, float afDS, float afDF);
    };
};

// src: PC_PDB_2019 0x142016390
hkaPredictiveCompressedAnimation::CompressionParams::CompressionParams(float afST, float afSR, float afSS, float afSF, float afDT, float afDR, float afDS, float afDF)
{
    TrackCompressionParams kDefault;
    m_parameterPalette.pushBack(TrackCompressionParams(afST, afSR, afSS, afSF, afDT, afDR, afDS, afDF));
}
}   // namespace f4m_142016390

// @f4 0x1420164e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1420164e0 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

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
  const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;

  const hkSimdReal sampleTime = hkSimdReal::fromFloat(time);

  hkSimdReal frameFloat;
  hkSimdReal duration;
  duration.load<1>(&m_duration);
  frameFloat.setFromInt32(static_cast<hkInt32>(maxFrameIndex));
  frameFloat.mul(sampleTime / duration);
  frameFloat.zeroIfFalse(duration.greaterZero());

  hkSimdReal floorFrame;
  floorFrame.setFloor(frameFloat);
  floorFrame.storeSaturateInt32(reinterpret_cast<hkInt32 *>(&frame));

  if (frame > maxFrameIndex - 1) {
    frame = maxFrameIndex - 1;
    delta = hkReal(1);
    return;
  }

  hkSimdReal clampedDelta;
  clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
  delta = clampedDelta.getReal();
}

template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
};

class hkaPredictiveCompressedAnimation : public hkaAnimation {
public:
  hkArray<unsigned char> m_compressedData;
  hkArray<unsigned short> m_intData;
  int m_intArrayOffsets[9];
  hkArray<float> m_floatData;
  int m_floatArrayOffsets[3];
  int m_numBones, m_numFloatSlots;
  int m_numFrames, m_firstFloatBlockScaleAndOffsetIndex;
  const hkaSkeleton *m_skeleton;
  virtual void sampleTracks(float time, hkQsTransformf *transformTracksOut,
                            float *floatTracksOut) const;
  void sampleFullPose(unsigned, float, const unsigned char *,
                      const hkQsTransformf *, const float *, int, int,
                      hkQsTransformf *, float *, unsigned char *,
                      unsigned char *) const;
};

// src: PC_PDB_2019 0x1420164e0
void hkaPredictiveCompressedAnimation::sampleTracks(
    float time, hkQsTransformf *transformTracksOut,
    float *floatTracksOut) const {
  const int numBones =
      hkMath::min2(m_numBones, m_skeleton->m_referencePose.getSize());
  const int numFloats =
      hkMath::min2(m_numFloatSlots, m_skeleton->m_referenceFloats.getSize());
  hkLocalBuffer<hkQsTransformf> bones(numBones);
  hkLocalBuffer<float> floats(numFloats);
  hkLocalBuffer<unsigned char> boneWeights(numBones);
  hkLocalBuffer<unsigned char> floatWeights(numFloats);
  hkString::memSet(boneWeights.begin(), 255, numBones);
  hkString::memSet(floatWeights.begin(), 255, numFloats);
  unsigned frameIndex;
  float frameDelta;
  getFrameAndDelta(time, frameIndex, frameDelta);
  sampleFullPose(frameIndex, frameDelta, 0, m_skeleton->m_referencePose.begin(),
                 m_skeleton->m_referenceFloats.begin(), numBones, numFloats,
                 bones.begin(), floats.begin(), boneWeights.begin(),
                 floatWeights.begin());
  for (int bone = 0; bone < numBones; ++bone) {
    if (boneWeights[bone])
      *transformTracksOut++ = bones[bone];
  }
  for (int slot = 0; slot < numFloats; ++slot) {
    if (floatWeights[slot])
      *floatTracksOut++ = floats[slot];
  }
}
}   // namespace f4m_1420164e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
