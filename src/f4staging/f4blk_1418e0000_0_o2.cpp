// src/f4staging/f4blk_1418e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x1418e0010
namespace f4m_1418e0010 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
    uint8_t pad40[0x78];
    Object3* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};


int FUN_1418e0010(Object* apArg1)
{
    if (apArg1->mb8 == 0)
    {
        return apArg1->m38->m28;
    }
    return apArg1->mb8->m40;
}
}   // namespace f4m_1418e0010

// @f4 0x1418e0030
namespace f4m_1418e0030 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
    uint8_t pad40[0x78];
    Object3* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* FUN_1418e0030(Object* apArg1)
{
    if (apArg1->mb8 == 0)
    {
        return apArg1->m38->m20;
    }
    return apArg1->mb8->m38;
}
}   // namespace f4m_1418e0030

// @f4 0x1418e0220
namespace f4m_1418e0220 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkQsTransformf;

struct TrackDispatcher {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(float reference, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights);
};

struct AnimationTarget {
    uint8_t unknown000[0x18];
    TrackDispatcher* unknown018;
};

struct hkaDefaultAnimationControl {
    uint8_t unknown000[0x10];
    float unknown010;
    uint8_t unknown014[0x24];
    AnimationTarget* unknown038;
};

void FUN_1418e0220(const hkaDefaultAnimationControl* object, unsigned int trackCount, hkQsTransformf* transforms, unsigned int count, float* weights)
{
    TrackDispatcher* dispatcher = object->unknown038->unknown018;
    dispatcher->unknown028(object->unknown010, trackCount, transforms, count, weights);
}
}   // namespace f4m_1418e0220

// @f4 0x1418e0260
namespace f4m_1418e0260 {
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

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);

    static void* operator new(size_t nbytes) throw();
    static void operator delete(void* p, size_t nbytes);

    hkRefPtr<const hkaSkeletonMapper> m_mapper;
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

    virtual void getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const;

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

// The extracted motion over deltaTime within the crop, mapped through the skeleton mapper when there is one.
// src: PC_PDB_2019 0x1418e0260
void hkaDefaultAnimationControl::getExtractedMotionDeltaReferenceFrame(float deltaTime, hkQsTransformf& deltaMotionOut) const
{
    hkQsTransformf deltaMotion;
    getExtractedMotionDeltaReferenceFrameInternal(deltaTime, deltaMotion, m_cropStartAmountLocalTime, m_cropEndAmountLocalTime);
    if (!m_mapper)
        deltaMotionOut = deltaMotion;
    else
        m_mapper->m_mapper.m_pntr->mapExtractedMotion(deltaMotion, deltaMotionOut);
}
}   // namespace f4m_1418e0260

// @f4 0x1418e02f0
namespace f4m_1418e02f0 {
extern "C" void* DAT_142dd1ed0;
extern "C" void FUN_1418743d0(const class hkaSkeletonMapper*, const class hkaAnimationBinding*,
                              struct hkArray&, struct hkArray&, struct hkArray&);

class hkaSkeletonMapper
{
public:
    unsigned __int64 m_data;
    unsigned short m_low;
    unsigned short m_state;
};

class hkaAnimationBinding
{
};

struct hkArray
{
    void* m_data;
    int m_size;
    int m_capacity;
};

class hkaDefaultAnimationControlMapperData
{
public:
    void* m_vtable;
    int m_flags;
    hkaSkeletonMapper* m_mapper;
    hkArray m_first;
    hkArray m_second;
    hkArray m_third;

    // src: PC_PDB_2019 0x1418e02f0
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);
};

hkaDefaultAnimationControlMapperData::hkaDefaultAnimationControlMapperData(
    const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding)
{
    hkArray* third = &m_third;
    hkArray* second = &m_second;
    hkArray* first = &m_first;
    m_flags = 0xffff0001;
    m_vtable = &DAT_142dd1ed0;
    first->m_capacity = 0x80000000;
    first->m_data = 0;
    first->m_size = 0;
    second->m_data = 0;
    second->m_size = 0;
    second->m_capacity = 0x80000000;
    third->m_data = 0;
    third->m_size = 0;
    third->m_capacity = 0x80000000;
    m_mapper = (hkaSkeletonMapper*)mapper;
    if (mapper->m_state != 0)
    {
        long* counter = (long*)&mapper->m_low;
        unsigned long expected;
        unsigned long desired;
        do
        {
            expected = *(unsigned long*)counter;
            unsigned long mixed = (expected + 1) ^ expected;
            desired = (mixed & 0xffff) ^ expected;
        } while (_InterlockedCompareExchange(counter, (long)desired, (long)expected) != (long)expected);
    }
    FUN_1418743d0(mapper, binding, *first, *second, *third);
}
}   // namespace f4m_1418e02f0

// @f4 0x1418e0500
namespace f4m_1418e0500 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e0500)

struct hkMemoryAllocator_1418e0500 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e0500 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e0500 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e0500*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e0500<Elem_1418e0500>;
}   // namespace f4m_1418e0500

// @f4 0x1418e0570
namespace f4m_1418e0570 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418e0570(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e0570

// @f4 0x1418e05c0
namespace f4m_1418e05c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1418e05c0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1418e05c0

// @f4 0x1418e0610
namespace f4m_1418e0610 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_1418e0610 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e0610
template <>
void hkRefPtr<Obj_1418e0610>::operator=(Obj_1418e0610* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_1418e0610

// @f4 0x1418e06b0
namespace f4m_1418e06b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418df940(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418e06b0(hkObj* self, uint32_t flags) {
    FUN_1418df940(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418e06b0

// @f4 0x1418e0710
namespace f4m_1418e0710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1418e03a0(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418e0710(hkObj* self, uint32_t flags) {
    FUN_1418e03a0(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418e0710

// @f4 0x1418e0770
namespace f4m_1418e0770 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1418e0770(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418e0770

// @f4 0x1418e07e0
namespace f4m_1418e07e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e07e0)

struct hkMemoryAllocator_1418e07e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418e07e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418e07e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418e07e0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418e07e0<Elem_1418e07e0>;
}   // namespace f4m_1418e07e0
