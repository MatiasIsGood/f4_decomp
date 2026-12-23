// src/f4staging/f4blk_1418d0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1418df710
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1418df710 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkQsTransformf;
// Binds an animation to a skeleton.  src: PC_PDB_2019 (class name)
class hkaAnimationBinding : public hkReferencedObject {
};
class hkaSkeletonMapper;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;

// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name, constructor)
class hkaAnimationControl : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkaAnimationControl(const hkaAnimationBinding* binding);

    // Slot order: src: PC_PDB_2019 (vtable of hkaDefaultAnimationControl)
    virtual void update(float stepDelta) = 0;
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const = 0;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const = 0;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const = 0;
    virtual int getNumberOfTransformTracks() const;
    virtual int getNumberOfFloatTracks() const;
    virtual int getNumTransformTrackToBoneIndices() const;
    virtual const short* getTransformTrackToBoneIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumFloatTrackToFloatSlotIndices() const;
    virtual const short* getFloatTrackToFloatSlotIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumPartitionIndices() const;
    virtual const short* getPartitionIndices() const;
    virtual const hkaSkeletonMapper* getSkeletonMapper() const;

    float m_localTime;                                  // +10
    float m_weight;                                     // +14
    // The track weights.  src: reasoned
    uint8_t pad18[0x20];
    hkRefPtr<const hkaAnimationBinding> m_binding;      // +38
    // The listeners and motion track weight.  src: reasoned
    uint8_t pad40[0x18];
};

// An animation control with ease curves, cropping and an optional skeleton mapper.
// src: PC_PDB_2019 (class name, field names and types of 0x1418df860)
class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
    enum EaseStatus { EASING_IN, EASED_IN, EASING_OUT, EASED_OUT };

    hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEasedIn, int maxCycles);

    virtual void update(float stepDelta);
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const;

    // src: PC_PDB_2019 (bound name)
    void setSkeletonMapper(const hkaSkeletonMapper* mapper);

    float m_masterWeight;
    float m_playbackSpeed;
    unsigned int m_overflowCount;
    unsigned int m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// Starts a control at full speed and weight, eased in or out, with default ease curves.
// src: PC_PDB_2019 0x1418df710
hkaDefaultAnimationControl::hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEasedIn, int maxCycles)
    : hkaAnimationControl(binding)
{
    m_binding = binding;
    m_masterWeight = 1.0f;
    m_playbackSpeed = 1.0f;
    m_overflowCount = 0;
    m_underflowCount = 0;
    m_easeInCurve.set(0.0f, 0.0f, 1.0f, 1.0f);
    m_easeOutCurve.set(1.0f, 1.0f, 0.0f, 0.0f);
    m_maxCycles = maxCycles;
    m_mapper = 0;
    if (startEasedIn) {
        m_easeStatus = EASED_IN;
        m_weight = 1.0f;
    } else {
        m_easeStatus = EASED_OUT;
        m_weight = 0.0f;
    }
    m_cropStartAmountLocalTime = 0.0f;
    m_cropEndAmountLocalTime = 0.0f;
    m_easeInvDuration = 10.0f;
    m_easeT = 1.0f;
}
}   // namespace f4m_1418df710
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418df860
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1418df860 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline


// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    HK_FORCE_INLINE void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkQsTransformf;
class hkaAnimationBinding;
class hkaSkeletonMapper;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;

// The base of animation controls: plays one binding.  src: PC_PDB_2019 (class name, constructor)
class hkaAnimationControl : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    hkaAnimationControl(const hkaAnimationBinding* binding);

    // Slot order: src: PC_PDB_2019 (vtable of hkaDefaultAnimationControl)
    virtual void update(float stepDelta) = 0;
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const = 0;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const = 0;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const = 0;
    virtual int getNumberOfTransformTracks() const;
    virtual int getNumberOfFloatTracks() const;
    virtual int getNumTransformTrackToBoneIndices() const;
    virtual const short* getTransformTrackToBoneIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumFloatTrackToFloatSlotIndices() const;
    virtual const short* getFloatTrackToFloatSlotIndices() const;
    // src: reasoned (unnamed slot between the named ones)
    virtual int getNumPartitionIndices() const;
    virtual const short* getPartitionIndices() const;
    virtual const hkaSkeletonMapper* getSkeletonMapper() const;

    // The local time, weight and track weights.  src: reasoned
    uint8_t pad10[0x28];
    // Held by a counted reference.  src: reasoned
    const hkaAnimationBinding* m_binding;
    // The listeners and motion track weight.  src: reasoned
    uint8_t pad40[0x18];
};

// An animation control with ease curves, cropping and an optional skeleton mapper.
// src: PC_PDB_2019 (class name, field names and types of 0x1418df860)
class hkaDefaultAnimationControl : public hkaAnimationControl {
public:
    enum EaseStatus { EASING_IN, EASED_IN, EASING_OUT, EASED_OUT };

    hkaDefaultAnimationControl(const hkaDefaultAnimationControl& other);

    virtual void update(float stepDelta);
    virtual void getFutureTime(float timestep, float& localTimeOut, int& loopsOut) const;
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    virtual void samplePartialTracks(unsigned int maxTransformTracks, hkQsTransformf* transformTracksOut,
                                     unsigned int maxFloatTracks, float* floatTracksOut) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const;

    // src: PC_PDB_2019 (bound name)
    void setSkeletonMapper(const hkaSkeletonMapper* mapper);

    float m_masterWeight;
    float m_playbackSpeed;
    unsigned int m_overflowCount;
    unsigned int m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// Copies the playback state and ease curves; listeners are not copied, and the mapper is rebuilt.
// src: PC_PDB_2019 0x1418df860
hkaDefaultAnimationControl::hkaDefaultAnimationControl(const hkaDefaultAnimationControl& other)
    : hkaAnimationControl(other.m_binding)
{
    m_masterWeight = other.m_masterWeight;
    m_playbackSpeed = other.m_playbackSpeed;
    m_overflowCount = other.m_overflowCount;
    m_underflowCount = other.m_underflowCount;
    m_easeInCurve = other.m_easeInCurve;
    m_easeOutCurve = other.m_easeOutCurve;
    m_easeInvDuration = other.m_easeInvDuration;
    m_easeT = other.m_easeT;
    m_easeStatus = other.m_easeStatus;
    m_cropStartAmountLocalTime = other.m_cropStartAmountLocalTime;
    m_cropEndAmountLocalTime = other.m_cropEndAmountLocalTime;
    setSkeletonMapper(other.getSkeletonMapper());
}
}   // namespace f4m_1418df860
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418dff00
namespace f4m_1418dff00 {
typedef int8_t hkInt8;
typedef uint8_t hkUint8;
typedef int16_t hkInt16;
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkBool
{
public:
    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

template<typename BITS, typename STORAGE>
class hkFlags
{
public:
    STORAGE m_storage;
};

template<typename T>
class hkRefPtr
{
public:
    T* m_pntr;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbStateMachineEventPropertyArray;
enum hkbNodeType {};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState {};

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4]; // the Havok header's own member
};

class hkbClipTriggerArray;
class hkaDefaultAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaAnimationControlListener;

class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v)
    {
        m_quad = v.m_quad;
        return *this;
    }

    __m128 m_quad;
};

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline float max2(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&x), _mm_load_ss(&y))); }
    __forceinline int hkFloatToInt(const float& r) { return _mm_cvtt_ss2si(_mm_load_ss(&r)); }
}

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};

    hkEnum<AnimationType, int> m_type;
    float m_duration;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    void mapExtractedMotion(const hkQsTransformf& deltaMotionIn, hkQsTransformf& deltaMotionOut) const;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    struct Implementation;

    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

// hkMemoryRouter::s_memoryRouter (the thread-local slot index)
extern DWORD DAT_145b02960;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);

    // (Havok's class allocator: HK_DECLARE_CLASS_ALLOCATOR)
    static void* operator new(size_t nbytes) throw() { return hkMemoryRouter::getInstance().heap().blockAlloc(int(nbytes)); }
    static void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, int(nbytes)); }

    hkRefPtr<const hkaSkeletonMapper> m_mapper;
    hkArray<hkInt16, hkContainerHeapAllocator> m_partitionMap;
    hkArray<hkInt16, hkContainerHeapAllocator> m_srcPartitionIndices;
    hkArray<hkInt16, hkContainerHeapAllocator> m_dstPartitionIndices;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
protected:
    void getExtractedMotionDeltaReferenceFrameInternal(float deltaTime, hkQsTransformf& deltaMotionOut, float cropStartAmountLocalTime, float cropEndAmountLocalTime) const;

public:
    float m_localTime;
    float m_weight;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transformTrackWeights;
    hkArray<hkUint8, hkContainerHeapAllocator> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*, hkContainerHeapAllocator> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    enum EaseStatus {};

    void setSkeletonMapper(const hkaSkeletonMapper* mapper);

    float m_masterWeight;
    float m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    EaseStatus m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<hkaDefaultAnimationControlListener*, hkContainerHeapAllocator> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// Drops the current mapper data and, for a non-null mapper, makes new mapper data for this binding.
// src: PC_PDB_2019 0x1418dff00
void hkaDefaultAnimationControl::setSkeletonMapper(const hkaSkeletonMapper* mapper)
{
    if (m_mapper)
        m_mapper->removeReference();

    if (mapper)
        m_mapper = new hkaDefaultAnimationControlMapperData(mapper, m_binding.m_pntr);
    else
        m_mapper = 0;
}
}   // namespace f4m_1418dff00
