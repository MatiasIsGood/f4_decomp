// src/f4staging/f4blk_141fa0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fa8070
namespace f4m_141fa8070 {
class hkaSkeleton;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

class hkaAnimation : public hkReferencedObject {
public:
  virtual ~hkaAnimation();
  enum AnimationType : int;
  hkEnum<AnimationType, int> m_type;
  float m_duration;
  int m_numberOfTransformTracks;
  int m_numberOfFloatTracks;
  hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;

protected:
  hkaAnimation(const hkaAnimation&);
};

class hkaAnimationBinding : public hkReferencedObject {
public:
  const char* m_originalSkeletonName;
  hkRefPtr<hkaAnimation> m_animation;
};

class hkaQuantizedAnimation : public hkaAnimation {
public:
  class TrackCompressionParams {
  public:
    TrackCompressionParams();
    float m_rotationTolerance;
    float m_translationTolerance;
    float m_scaleTolerance;
    float m_floatingTolerance;
  };

  hkaQuantizedAnimation(const hkaAnimationBinding&, const hkaSkeleton&,
                        const TrackCompressionParams&);

  hkArray<hkUint8> m_data;
  unsigned m_endian;
  const hkaSkeleton* m_skeleton;
};

class hkaQuantizedAnimationBuilder {
public:
  hkaQuantizedAnimationBuilder(hkaQuantizedAnimation&);
  hkArray<hkUint8>& m_data;
  unsigned& m_endian;
  const hkaSkeleton*& m_skeleton;
  hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

typedef hkaQuantizedAnimation::TrackCompressionParams TrackParams;
typedef hkArrayBase<TrackParams> TrackParamsView;

// initialize takes two const array references. Cleanup retains both buffers and
// capacities across the call, so pass the base headers and keep ownership local.
extern void FUN_141fa89e0(hkaQuantizedAnimationBuilder*, const hkaAnimationBinding&,
                          const hkaSkeleton&, const TrackParamsView&, const TrackParamsView&);

static __forceinline void fillTracks(hkMemoryAllocator& heap, int& numBytes,
                                     TrackParamsView& view, hkArray<TrackParams>& storage,
                                     int capacity, const TrackParams& param) {
  const int count = capacity;
  TrackParams* data;
  if (capacity) {
    numBytes = capacity * int(sizeof(TrackParams));
    data = static_cast<TrackParams*>(heap.bufAlloc(numBytes));
    capacity = numBytes / int(sizeof(TrackParams));
  } else {
    data = 0;
  }
  const int flags = capacity ? capacity : TrackParamsView::DONT_DEALLOCATE_FLAG;
  view._setDataUnchecked(data, count, flags);
  storage._setDataUnchecked(data, count, flags);
  hkArrayUtil::constructWithCopy(data, count, param, hkTrait::TypeIsClass());
}

// src: PC_PDB_2019 0x141fa8070
hkaQuantizedAnimation::hkaQuantizedAnimation(
    const hkaAnimationBinding& binding, const hkaSkeleton& skeleton,
    const TrackCompressionParams& param)
    : hkaAnimation(*binding.m_animation) {
  hkMemoryAllocator& heap = hkContainerHeapAllocator::s_alloc;
  int numBytes;
  TrackParamsView tparams((hkFinishLoadedObjectFlag()));
  hkArray<TrackParams> transformStorage;
  fillTracks(heap, numBytes, tparams, transformStorage,
             binding.m_animation->m_numberOfTransformTracks, param);

  TrackParamsView fparams((hkFinishLoadedObjectFlag()));
  hkArray<TrackParams> floatStorage;
  fillTracks(heap, numBytes, fparams, floatStorage,
             binding.m_animation->m_numberOfFloatTracks, param);

  hkaQuantizedAnimationBuilder builder(*this);
  FUN_141fa89e0(&builder, binding, skeleton, tparams, fparams);
}
}   // namespace f4m_141fa8070

// @f4 0x141fa8270
namespace f4m_141fa8270 {
class hkaAnimation : public hkReferencedObject {
  protected:
    hkaAnimation(const hkaAnimation &);

  public:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    void *m_extractedMotion;
    hkArray<void *> m_annotationTracks;
};

class hkaAnimationBinding : public hkReferencedObject {
  public:
    const char *m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};

class hkaSkeleton;

class hkaQuantizedAnimation : public hkaAnimation {
  public:
    class TrackCompressionParams {
      public:
        TrackCompressionParams();
        float m_rotationTolerance, m_translationTolerance, m_scaleTolerance, m_floatingTolerance;
    };
    struct PerTrackCompressionParams {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<int> m_trackIndexToPaletteIndex, m_floatTrackIndexToPaletteIndex;
    };
    hkArray<hkUint8> m_data;
    unsigned m_endian;
    const hkaSkeleton *m_skeleton;
    hkaQuantizedAnimation(const hkaAnimationBinding &, const hkaSkeleton &, const PerTrackCompressionParams &);
};

class hkaQuantizedAnimationBuilder {
  public:
    hkaQuantizedAnimationBuilder(hkaQuantizedAnimation &);
    hkArray<hkUint8> *m_data;
    unsigned *m_endian;
    const hkaSkeleton **m_skeleton;
    int *m_type;
};

// initialize reads the array headers by reference. Use the base views here because
// the caller frees each buffer using its original capacity after the call.
extern void FUN_141fa89e0(hkaQuantizedAnimationBuilder *, const hkaAnimationBinding &, const hkaSkeleton &,
                          const hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams> &,
                          const hkArrayBase<hkaQuantizedAnimation::TrackCompressionParams> &);

// src: PC_PDB_2019 0x141fa8270
hkaQuantizedAnimation::hkaQuantizedAnimation(const hkaAnimationBinding &binding, const hkaSkeleton &skeleton,
                                             const PerTrackCompressionParams &perTrackParams)
    : hkaAnimation(*binding.m_animation) {

    typedef hkArrayBase<TrackCompressionParams> ParamArray;
    int bytes;
    int transformCapacity = binding.m_animation->m_numberOfTransformTracks;
    const int numTransforms = transformCapacity;
    TrackCompressionParams *transformData;
    if (transformCapacity) {
        bytes = transformCapacity * static_cast<int>(sizeof(TrackCompressionParams));
        transformData = static_cast<TrackCompressionParams *>(hkContainerHeapAllocator().get(0).bufAlloc(bytes));
        transformCapacity = bytes / static_cast<int>(sizeof(TrackCompressionParams));
    } else
        transformData = 0;
    int transformFlags = transformCapacity ? transformCapacity : ParamArray::DONT_DEALLOCATE_FLAG;
    ParamArray transformParams;
    transformParams._setDataUnchecked(transformData, numTransforms, transformFlags);
    hkArrayUtil::construct(transformData, numTransforms, hkTrait::IsPodType<TrackCompressionParams>::type());

    int floatCapacity = binding.m_animation->m_numberOfFloatTracks;
    const int numFloats = floatCapacity;
    TrackCompressionParams *floatData;
    if (floatCapacity) {
        bytes = floatCapacity * static_cast<int>(sizeof(TrackCompressionParams));
        floatData = static_cast<TrackCompressionParams *>(hkContainerHeapAllocator().get(0).bufAlloc(bytes));
        floatCapacity = bytes / static_cast<int>(sizeof(TrackCompressionParams));
    } else
        floatData = 0;
    int floatFlags = floatCapacity ? floatCapacity : ParamArray::DONT_DEALLOCATE_FLAG;
    ParamArray floatParams;
    floatParams._setDataUnchecked(floatData, numFloats, floatFlags);
    hkArrayUtil::construct(floatData, numFloats, hkTrait::IsPodType<TrackCompressionParams>::type());

    if (numTransforms > 0)
        for (unsigned i = 0; i < static_cast<unsigned>(numTransforms); ++i)
            transformData[i] = perTrackParams.m_parameterPalette[perTrackParams.m_trackIndexToPaletteIndex[i]];
    if (numFloats > 0)
        for (unsigned i = 0; i < static_cast<unsigned>(numFloats); ++i)
            floatData[i] = perTrackParams.m_parameterPalette[perTrackParams.m_floatTrackIndexToPaletteIndex[i]];

    hkaQuantizedAnimationBuilder builder(*this);
    FUN_141fa89e0(&builder, binding, skeleton, transformParams, floatParams);

    if (!(floatFlags & ParamArray::DONT_DEALLOCATE_FLAG))
        hkContainerHeapAllocator().get(0).bufFree(floatData,
                                                  (floatFlags & ParamArray::CAPACITY_MASK) *
                                                      static_cast<int>(sizeof(TrackCompressionParams)));
    if (!(transformFlags & ParamArray::DONT_DEALLOCATE_FLAG))
        hkContainerHeapAllocator().get(0).bufFree(transformData,
                                                  (transformFlags & ParamArray::CAPACITY_MASK) *
                                                      static_cast<int>(sizeof(TrackCompressionParams)));
}
}   // namespace f4m_141fa8270

// @f4 0x141fa8540
namespace f4m_141fa8540 {
// src: PC_PDB_2019 0x141fa8540
// Stand-ins for the Havok types used by hkaQuantizedAnimation's constructor.
class hkaSkeleton;
class hkaAnimationBinding;

// The container allocator's vtable: bufFree is its fifth entry.  src: game vtable
struct hkContainerAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* self, void* block, int size);
};

struct hkContainerHeapAllocator {
    hkContainerAllocatorVtable* vtable;
};

// src: game data: hkContainerHeapAllocator::Allocator singleton
extern "C" hkContainerHeapAllocator DAT_14382a4d0;

template <class T, class Allocator>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkContainerAllocatorVtable* vt = DAT_14382a4d0.vtable;
            vt->bufFree(&DAT_14382a4d0, m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimation {
public:
    virtual ~hkaAnimation();
protected:
    hkaAnimation(hkaAnimation const& other);
    char m_reserved[48];
};

class hkaAnimationBinding {
public:
    char m_reserved[24];
    hkaAnimation* m_animation;
};

class hkaQuantizedAnimation : public hkaAnimation {
public:
    class TrackCompressionParams {
    public:
        char m_reserved[16];
    };
    hkaQuantizedAnimation(hkaAnimationBinding const& binding, hkaSkeleton const& skeleton,
        hkArray<TrackCompressionParams, hkContainerHeapAllocator> transformParamsPerTrack,
        hkArray<TrackCompressionParams, hkContainerHeapAllocator> floatParamsPerTrack);

    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

class hkaQuantizedAnimationBuilder {
public:
    hkaQuantizedAnimationBuilder(hkaQuantizedAnimation& animation);
    void initialize(hkaAnimationBinding const& binding, hkaSkeleton const& skeleton,
        hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> const& transformParamsPerTrack,
        hkArray<hkaQuantizedAnimation::TrackCompressionParams, hkContainerHeapAllocator> const& floatParamsPerTrack);
    char m_reserved[32];
};

hkaQuantizedAnimation::hkaQuantizedAnimation(hkaAnimationBinding const& binding, hkaSkeleton const& skeleton,
    hkArray<TrackCompressionParams, hkContainerHeapAllocator> transformParamsPerTrack,
    hkArray<TrackCompressionParams, hkContainerHeapAllocator> floatParamsPerTrack)
    : hkaAnimation(*binding.m_animation)
{
    hkaQuantizedAnimationBuilder builder(*this);
    builder.initialize(binding, skeleton, transformParamsPerTrack, floatParamsPerTrack);
}
}   // namespace f4m_141fa8540
