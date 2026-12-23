// src/f4staging/f4blk_141880000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141889910
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141889910 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


static __forceinline hkSimdFloat32 trackWeightFromUint8(const hkUint8& w)
{
    hkSimdFloat32 r;
    r.setFromUint8(w);
    r.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
    return r;
}

class hkaSampleAndCombineUtils {
public:
    struct FloatBlendParameters {
        const float* m_floatTracksIn;
        int m_maxFloatTrackIndex;
        int m_numFloatSlots;
        float m_masterWeight;
        const unsigned char* m_perFloatTrackWeights;
        const short* m_floatTrackToFloatSlotMapping;
    };
    static void blendNormalFloat(FloatBlendParameters& params, float* accumulationInOut, float* accumulatedWeightsInOut);
};

// src: PC_PDB_2019 0x141889910
void hkaSampleAndCombineUtils::blendNormalFloat(FloatBlendParameters& params, float* accumulationInOut, float* accumulatedWeightsInOut)
{
    const int maxIndex = params.m_maxFloatTrackIndex;
    if (params.m_floatTrackToFloatSlotMapping) {
        for (int i = 0; i <= maxIndex; i++) {
            const short slot = params.m_floatTrackToFloatSlotMapping[i];
            if (slot >= 0 && (hkUint16)slot < params.m_numFloatSlots) {
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(params.m_masterWeight);
    weight.mul(params.m_perFloatTrackWeights ? trackWeightFromUint8(params.m_perFloatTrackWeights[i]) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                hkSimdFloat32 acc; acc.load<1>(&accumulationInOut[slot]);
                hkSimdFloat32 value; value.load<1>(&params.m_floatTracksIn[i]);
                acc.setAddMul(acc, value, weight);
                acc.store<1>(&accumulationInOut[slot]);
                hkSimdFloat32 accWeight; accWeight.load<1>(&accumulatedWeightsInOut[slot]);
                accWeight.add(weight);
                accWeight.store<1>(&accumulatedWeightsInOut[slot]);
            }
        }
    } else {
        for (int i = 0; i <= maxIndex; i++) {
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(params.m_masterWeight);
    weight.mul(params.m_perFloatTrackWeights ? trackWeightFromUint8(params.m_perFloatTrackWeights[i]) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            hkSimdFloat32 acc; acc.load<1>(&accumulationInOut[i]);
            hkSimdFloat32 value; value.load<1>(&params.m_floatTracksIn[i]);
            acc.setAddMul(acc, value, weight);
            acc.store<1>(&accumulationInOut[i]);
            if (accumulatedWeightsInOut) {
                hkSimdFloat32 accWeight; accWeight.load<1>(&accumulatedWeightsInOut[i]);
                accWeight.add(weight);
                accWeight.store<1>(&accumulatedWeightsInOut[i]);
            }
        }
    }
}
}   // namespace f4m_141889910
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141889ac0
namespace f4m_141889ac0 {
struct hkBool { char m_bool; };

class hkaSampleAndCombineUtils
{
public:
    static int getMaxTrackIndex(const short* trackToBoneMapping, const unsigned char* perTrackWeights, unsigned int numBones, unsigned int numTracks, hkBool hasPartitions);
};

// src: PC_PDB_2019 0x141889ac0
int hkaSampleAndCombineUtils::getMaxTrackIndex(const short* trackToBoneMapping, const unsigned char* perTrackWeights, unsigned int numBones, unsigned int numTracks, hkBool hasPartitions)
{
    if (trackToBoneMapping && !hasPartitions.m_bool)
    {
        for (int i = (int)numTracks - 1; i >= 0; --i)
        {
            short bone = trackToBoneMapping[i];
            if (bone >= 0 && (unsigned int)bone < numBones && (!perTrackWeights || perTrackWeights[i] > 0))
                return i;
        }
        return -1;
    }
    return (numTracks < numBones ? numTracks : numBones) - 1;
}
}   // namespace f4m_141889ac0

// @f4 0x141889b20
namespace f4m_141889b20 {
class __declspec(align(16)) hkSimdFloat32
{
public:
    __m128 m_real;
    void setFromFloat(const float& x) { const __m128 xx = _mm_load_ss(&x); m_real = _mm_shuffle_ps(xx, xx, 0); }
    static hkSimdFloat32 fromFloat(const float& x) { hkSimdFloat32 r; r.setFromFloat(x); return r; }
};
typedef const hkSimdFloat32& hkSimdFloat32Parameter;

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
    void mul(hkSimdFloat32Parameter s) { m_quad = _mm_mul_ps(m_quad, s.m_real); }
};

class __declspec(align(16)) hkQuaternionf
{
public:
    __m128 m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSampleAndCombineUtils
{
public:
    static void scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms);
};

// src: PC_PDB_2019 0x141889b20
void hkaSampleAndCombineUtils::scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms)
{
    const hkSimdFloat32 s = hkSimdFloat32::fromFloat(scaleR);
    for (int i = 0; i < numTransforms; i++)
        poseInOut[i].m_translation.mul(s);
}
}   // namespace f4m_141889b20

// @f4 0x141889b60
namespace f4m_141889b60 {
struct Source_141889b60 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    void* unk38;
    uint64_t unk40;
    void* unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
};

void FUN_141889b90(void* a, void* b, void* c, uint32_t d, void* e, uint32_t f);

void FUN_141889b60(void* a, void* b, Source_141889b60* source)
{
    uint32_t f = source->unk60;
    uint32_t d = source->unk30;
    void* e = source->unk48;
    void* c = source->unk38;

    FUN_141889b90(a, b, c, d, e, f);
}
}   // namespace f4m_141889b60

// @f4 0x141889b90
namespace f4m_141889b90 {
class hkaSampleAndCombineUtils
{
public:
    static void copyReferencePose(hkQsTransformf* pose, float* floats, const hkQsTransformf* referencePose,
                                  unsigned int numBones, const float* referenceFloats, unsigned int numFloats);
};

// src: PC_PDB_2019 0x141889b90
void hkaSampleAndCombineUtils::copyReferencePose(hkQsTransformf* pose, float* floats,
                                               const hkQsTransformf* referencePose, unsigned int numBones,
                                               const float* referenceFloats, unsigned int numFloats)
{
    hkString::memCpy16(pose, referencePose, static_cast<int>(numBones * (sizeof(hkQsTransformf) / 16)));
    hkString::memCpy4(floats, referenceFloats, static_cast<int>(numFloats));
}
}   // namespace f4m_141889b90

// @f4 0x141889bf0
namespace f4m_141889bf0 {
int FUN_141889bf0(int apArg1, int apArg2)
{
    return ((unsigned int)apArg1 < (unsigned int)apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_141889bf0

// @f4 0x141889c00
namespace f4m_141889c00 {
// src: PC_PDB_2019 0x141889c00  hkArrayBase<float>::begin
struct hkArrayBase
{
    float* data;              // 0x00
    const float* begin() const;
};

const float* hkArrayBase::begin() const
{
    return data;
}
}   // namespace f4m_141889c00

// @f4 0x141889c10
namespace f4m_141889c10 {
__m128* FUN_141889c10(__m128* result, const uint8_t* value)
{
    int v = *value;
    __m128 x = _mm_cvtsi32_ss(_mm_setzero_ps(), v);
    *result = _mm_shuffle_ps(x, x, 0);
    return result;
}
}   // namespace f4m_141889c10

// @f4 0x141889cf0
namespace f4m_141889cf0 {
class hkbNode;
class hkbEventPayload;

class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    hkbEvent() {}
    hkbEvent(const hkbEvent& o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T>
class hkQueue
{
public:
    void setCapacity(int n);

    __forceinline void increaseCapacity()
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    __forceinline void enqueue(const T& element)
    {
        if (m_elementsInUse >= m_capacity)
        {
            increaseCapacity();
        }
        if (m_tail == m_capacity)
        {
            m_tail = 0;
        }
        m_data[m_tail++] = element;
        m_elementsInUse++;
    }

    __forceinline void dequeue(T& element)
    {
        element = m_data[m_head];
        if (++m_head == m_capacity)
        {
            m_head = 0;
        }
        m_elementsInUse--;
    }

    __forceinline int getSize() const { return m_elementsInUse; }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

class hkbEventQueue
{
public:
    void enqueueAll(hkbEventQueue& queue);
    __forceinline const hkbEvent dequeue()
    {
        hkbEvent e;
        m_queue.dequeue(e);
        return e;
    }
    __forceinline int getSize() const { return m_queue.getSize(); }
    __forceinline void enqueueWithExternalId(hkbEvent event) { m_queue.enqueue(event); }

private:
    hkQueue<hkbEvent> m_queue;
};

// src: PC_PDB_2019 0x141889cf0
void hkbEventQueue::enqueueAll(hkbEventQueue& queue)
{
    int n = queue.getSize();
    for (int i = 0; i < n; i++)
    {
        hkbEvent e = queue.dequeue();
        enqueueWithExternalId(e);
        queue.enqueueWithExternalId(e);
    }
}
}   // namespace f4m_141889cf0

// @f4 0x141889e30
namespace f4m_141889e30 {
class hkbNode;
class hkbEventPayload;

class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    hkbEvent() {}
    hkbEvent(const hkbEvent& o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T>
class hkQueue
{
public:
    void setCapacity(int n);

    __forceinline void increaseCapacity()
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }

    __forceinline void enqueue(const T& element)
    {
        if (m_elementsInUse >= m_capacity)
        {
            increaseCapacity();
        }
        if (m_tail == m_capacity)
        {
            m_tail = 0;
        }
        m_data[m_tail++] = element;
        m_elementsInUse++;
    }

    __forceinline void dequeue(T& element)
    {
        element = m_data[m_head];
        if (++m_head == m_capacity)
        {
            m_head = 0;
        }
        m_elementsInUse--;
    }

    __forceinline int getSize() const { return m_elementsInUse; }

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

class hkbEventQueue
{
public:
    bool contains(const hkbEvent event);
    __forceinline const hkbEvent dequeue()
    {
        hkbEvent e;
        m_queue.dequeue(e);
        return e;
    }
    __forceinline void enqueueWithExternalId(hkbEvent event) { m_queue.enqueue(event); }

private:
    hkQueue<hkbEvent> m_queue;
};

// src: PC_PDB_2019 0x141889e30
bool hkbEventQueue::contains(const hkbEvent event)
{
    bool found = false;
    int size = m_queue.getSize();
    for (int i = 0; i < size; i++)
    {
        hkbEvent e = dequeue();
        if (event.m_id == e.m_id)
        {
            found = true;
        }
        enqueueWithExternalId(e);
    }
    return found;
}
}   // namespace f4m_141889e30
