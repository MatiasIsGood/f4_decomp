// src/f4staging/f4blk_141f90000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9e030
namespace f4m_141f9e030 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea9cb8[];
extern unsigned char DAT_14382a4d0[];

void* FUN_141f9e030(Object* apArg1)
{
    apArg1->m0 = DAT_142ea9cb8;
    int value = (&apArg1->m54)[0];
    apArg1->m50 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m48, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m48 = 0;
    apArg1->m54 = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f9e030

// @f4 0x141f9e110
namespace f4m_141f9e110 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_141f9e110(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f9e110

// @f4 0x141f9e140
namespace f4m_141f9e140 {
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

void FUN_141f9e140(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f9e140

// @f4 0x141f9e190
namespace f4m_141f9e190 {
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

void FUN_141f9e190(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f9e190

// @f4 0x141f9e200
namespace f4m_141f9e200 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ReferenceFrameSampleAllocator {
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    enum hkaReferenceFrameTypeEnum {
        REFERENCE_FRAME_DEFAULT = 1,
        REFERENCE_FRAME_PARAMETRIC = 2,
    };

    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    hkaDefaultAnimatedReferenceFrame& operator=(const hkaDefaultAnimatedReferenceFrame& other);
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f, ReferenceFrameSampleAllocator> m_referenceFrameSamples;
};

// src: PC_PDB_2019 0x141f9e200
hkaDefaultAnimatedReferenceFrame& hkaDefaultAnimatedReferenceFrame::operator=(
    const hkaDefaultAnimatedReferenceFrame& other)
{
    m_frameType = other.m_frameType;
    m_up = other.m_up;
    m_forward = other.m_forward;
    m_duration = other.m_duration;

    m_referenceFrameSamples = other.m_referenceFrameSamples;
    return *this;
}
}   // namespace f4m_141f9e200

// @f4 0x141f9e380
namespace f4m_141f9e380 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct hkVec16 { char data[16]; };

struct hkArrayVec16
{
    hkArrayVec16() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~hkArrayVec16() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVec16));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    hkVec16* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() throw() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual ~hkaAnimatedReferenceFrame() throw() {}
    char pad[0x48 - 0x10];
};

class __declspec(novtable) hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    virtual ~hkaDefaultAnimatedReferenceFrame() throw() {}
    hkArrayVec16 m_referenceFrameSamples;   // 0x48
    char pad2[0x60 - 0x58];
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame() throw() {}

    void operator delete(void* p, size_t nbytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* FUN_141f9e380(uint32_t flags);
};

void* hkaParameterizedReferenceFrame::FUN_141f9e380(uint32_t flags)
{
    this->hkaParameterizedReferenceFrame::~hkaParameterizedReferenceFrame();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace f4m_141f9e380

// @f4 0x141f9e4d0
namespace f4m_141f9e4d0 {
struct IntArray_141f9e4d0 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

struct IntArrayOwner_141f9e4d0 {
    uint32_t unk00;     
    uint32_t unk04;     
    uint32_t unk08;     
    uint32_t unk0c;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
    uint32_t unk1c;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_141f9e4d0* array, uint32_t allocatorTag);

void FUN_141f9e4d0(IntArrayOwner_141f9e4d0* owner, int32_t value)
{
    IntArray_141f9e4d0* array = (IntArray_141f9e4d0*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_141f9e4d0

// @f4 0x141f9ea30
namespace f4m_141f9ea30 {
class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    enum hkaReferenceFrameTypeEnum { REFERENCE_FRAME_DEFAULT = 1, REFERENCE_FRAME_PARAMETRIC = 2 };
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

extern const hkVector4f DAT_143828480;
extern const hkVector4f DAT_142db9e90;

static hkSimdFloat32 SampleReciprocal(hkSimdFloat32 value)
{
    const __m128 estimate = _mm_rcp_ps(value.m_real);
    const __m128 error = _mm_sub_ps(DAT_142db9e90.getQuad(), _mm_mul_ps(value.m_real, estimate));
    return hkSimdFloat32::convert(_mm_mul_ps(error, estimate));
}

// src: PDB 1.10.155
void hkaDefaultAnimatedReferenceFrame::getReferenceFrame(float time, hkQsTransformf& frame) const
{
    const hkSimdFloat32 timestamp = hkSimdFloat32::fromFloat(time);
    const int count = m_referenceFrameSamples.getSize();
    const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
    const hkSimdFloat32 interval = SampleReciprocal(hkSimdFloat32::fromInt32(count - 1)) * duration;

    hkVector4f sample;
    if (timestamp.isGreaterEqual(duration)) {
        sample = m_referenceFrameSamples[count - 1];
    } else if (timestamp.isLessZero()) {
        sample = m_referenceFrameSamples[0];
    } else {
        const hkSimdFloat32 sampleIndex = SampleReciprocal(interval) * timestamp;
        int index;
        sampleIndex.storeSaturateInt32(&index);
        hkSimdFloat32 fraction = sampleIndex - hkSimdFloat32::fromInt32(index);
        if (index > count - 2) {
            index = count - 2;
            fraction = sampleIndex - hkSimdFloat32::fromInt32(index);
        }
        sample.setInterpolate(m_referenceFrameSamples[index], m_referenceFrameSamples[index + 1], fraction);
    }
    frame.setTranslation(sample);
    frame.m_rotation.setAxisAngle(m_up, sample.getComponent<3>());
    frame.setScale(DAT_143828480);
}
}   // namespace f4m_141f9ea30
