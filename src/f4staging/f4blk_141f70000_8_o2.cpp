// src/f4staging/f4blk_141f70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f78270
namespace f4m_141f78270 {
extern "C" void* DAT_142e842b8;
extern "C" const char DAT_142cbbfc0[];
extern "C" void FUN_1414b0120(void* self, const char* name);

struct hclConstraintSet_141f78270 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" hclConstraintSet_141f78270* FUN_141f78270(hclConstraintSet_141f78270* self, uint32_t value)
{
    self->unk08 = 0xFFFF0001;
    self->vtable = &DAT_142e842b8;
    FUN_1414b0120(reinterpret_cast<uint8_t*>(self) + 0x10, DAT_142cbbfc0);
    self->unk18 = value;
    return self;
}
}   // namespace f4m_141f78270

// @f4 0x141f782c0
namespace f4m_141f782c0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_142e842b8[];
void FUN_1414b01c0(void* apThis);
extern void* DAT_142c4a7c0[];

void FUN_141f782c0(Object* apThis)
{
	apThis->pVtable = DAT_142e842b8;
	FUN_1414b01c0(&apThis->k10);
	apThis->pVtable = DAT_142c4a7c0;
}
}   // namespace f4m_141f782c0

// @f4 0x141f78300
namespace f4m_141f78300 {
class hclConstraintSet;

int FUN_141f78300(const hclConstraintSet*)
{
    return 0;
}
}   // namespace f4m_141f78300

// @f4 0x141f78310
namespace f4m_141f78310 {
unsigned char* FUN_141f78310(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f78310

// @f4 0x141f78320
namespace f4m_141f78320 {
class hclConstraintSet;

int FUN_141f78320(const hclConstraintSet*)
{
    return 0;
}
}   // namespace f4m_141f78320

// @f4 0x141f78330
namespace f4m_141f78330 {
class hclConstraintSet;

// src: RTTI (slot 7 of hclConstraintSet's vtable, shared with 13 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141f78330(hclConstraintSet* object)
{
}
}   // namespace f4m_141f78330

// @f4 0x141f78340
namespace f4m_141f78340 {
class hclConstraintSet;

// src: RTTI (slot 8 of hclConstraintSet's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141f78340(hclConstraintSet* object)
{
}
}   // namespace f4m_141f78340

// @f4 0x141f78350
namespace f4m_141f78350 {
struct Self141f78350 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self141f78350* FUN_141f78350(Self141f78350* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_141f78350

// @f4 0x141f78360
namespace f4m_141f78360 {
extern "C" {
    extern __m128 DAT_142db9ea0; 
    extern __m128 DAT_142db9eb0; 
}



















__m128 FUN_141f78360(__m128 input)
{
    __m128 three = DAT_142db9ea0;
    __m128 half = DAT_142db9eb0;

    __m128 rsqrt_val = _mm_rsqrt_ps(input);
    
    
    __m128 inv_input = _mm_mul_ps(input, rsqrt_val);
    inv_input = _mm_mul_ps(inv_input, rsqrt_val);

    
    __m128 diff = _mm_sub_ps(three, inv_input);

    
    __m128 scale = _mm_mul_ps(half, rsqrt_val);
    __m128 result = _mm_mul_ps(diff, scale);

    return result;
}
}   // namespace f4m_141f78360

// @f4 0x141f78520
namespace f4m_141f78520 {
struct hclAntiPinchConstraintData
{
	uint8_t unk00[0x28];
	int m_numParticles;       // 28
	uint32_t unk2C;           // 2C
	float m_enterThreshold;   // 30
	float m_exitThreshold;    // 34
};

class hclAntiPinchConstraintInstanceData
{
public:
	enum State { STATE_FREE = 0, STATE_PINCHED = 1, STATE_ENTERING = 2, STATE_EXITING = 3 };

	void step(float timeStep);

	uint8_t unk00[0x20];
	float* m_timers;                          // 20
	uint64_t unk28;                           // 28
	uint8_t* m_states;                        // 30
	uint64_t unk38;                           // 38
	const hclAntiPinchConstraintData* m_data; // 40
};

// src: PC_PDB_2019 0x141f78520
void hclAntiPinchConstraintInstanceData::step(float timeStep)
{
	for (int i = 0; i < m_data->m_numParticles; ++i) {
		switch (m_states[i]) {
		case STATE_ENTERING:
			m_timers[i] += timeStep;
			if (m_timers[i] > m_data->m_enterThreshold)
				m_states[i] = STATE_PINCHED;
			break;
		case STATE_EXITING:
			m_timers[i] += timeStep;
			if (m_timers[i] > m_data->m_exitThreshold)
				m_states[i] = STATE_FREE;
			break;
		}
	}
}
}   // namespace f4m_141f78520

// @f4 0x141f785b0
namespace f4m_141f785b0 {
// The derived-class vtable.  src: RTTI (??_7hclAntiPinchConstraintSet@@6B@)
extern "C" void* DAT_142e84318[];

// The base-class constructor.  src: traced callee
extern "C" void FUN_141f78270(void* self, uint32_t type);

// The anti-pinch constraint set.  src: RTTI (hclAntiPinchConstraintSet)
struct Object
{
    void*    m_pVTable;    // +0x00
    uint8_t  m_pad08[0x18];
    uint64_t m_uField20;   // +0x20
    uint32_t m_uField28;   // +0x28
    volatile uint32_t m_uField2c;   // +0x2c
};

// Initialises the constraint set and its defaults.  src: RTTI
Object* FUN_141f785b0(Object* self)
{
    FUN_141f78270(self, 0x13);
    self->m_pVTable = DAT_142e84318;
    self->m_uField2c = 0x80000000;
    self->m_uField20 = 0;
    self->m_uField28 = 0;
    return self;
}
}   // namespace f4m_141f785b0

// @f4 0x141f78660
namespace f4m_141f78660 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;

// Per-thread block allocator interface.
class BlockAllocator
{
public:
    virtual ~BlockAllocator();
    virtual void* Allocate(int size);
    virtual void Free(void* memory, int size);
};

// Per-thread state; the heap allocator is at 0x58.
struct ThreadState
{
    uint8_t unknown00[0x58];
    BlockAllocator* heap;  // 0x58
};

class hclAntiPinchConstraintSet;
struct hclAntiPinchConstraintSetInstance;

hclAntiPinchConstraintSetInstance* FUN_141f78390(void* memory, void* context, const hclAntiPinchConstraintSet* set);

// Cloth constraint set that keeps vertices from pinching together.
class hclAntiPinchConstraintSet
{
public:
    virtual ~hclAntiPinchConstraintSet();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual hclAntiPinchConstraintSetInstance* FUN_141f78660(void* context) const;
};

// Creates a runtime instance of this set in a 0x48-byte block from the thread's heap.
hclAntiPinchConstraintSetInstance* hclAntiPinchConstraintSet::FUN_141f78660(void* context) const
{
    ThreadState* state = static_cast<ThreadState*>(TlsGetValue(DAT_145b02960));
    void* memory = state->heap->Allocate(0x48);
    return memory ? FUN_141f78390(memory, context, this) : 0;
}
}   // namespace f4m_141f78660

// @f4 0x141f786c0
namespace f4m_141f786c0 {
unsigned char* FUN_141f786c0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f786c0

// @f4 0x141f786d0
namespace f4m_141f786d0 {
class hclAntiPinchConstraintSet {
public:
    int FUN_141f786d0() const;
};

int hclAntiPinchConstraintSet::FUN_141f786d0() const
{
    return 1;
}
}   // namespace f4m_141f786d0

// @f4 0x141f786e0
namespace f4m_141f786e0 {
// FUN_141f786e0: hclAntiPinchConstraintSet, virtual function slot 7.
struct TransitionEntry_141f786e0 {
    uint16_t a;
    uint16_t index;
};

void FUN_141fb0650(void* target, int value, int index, int zero);

class hclAntiPinchConstraintSet {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void FUN_141f786e0(void* target);

    char pad8[0x18];
    TransitionEntry_141f786e0* entries;
    int count;
    char pad2c[0x10];
    int value;
};

void hclAntiPinchConstraintSet::FUN_141f786e0(void* target)
{
    for (int i = 0; i < count; ++i) {
        FUN_141fb0650(target, value, entries[i].index, 0);
    }
}
}   // namespace f4m_141f786e0

// @f4 0x141f78750
namespace f4m_141f78750 {
class hkMemoryAllocator;

template <typename T>
class hkArrayBase {
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

class hclBuffer {
public:
    char m_pad00[0x20];
    unsigned char m_flags;
    char m_pad21[0xdf];
    int m_bufferIdx;
};

class hclClothInstance : public hkReferencedObject {
public:
    const void* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<void*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
};

class hclSimClothInstance : public hkReferencedObject {
public:
    struct ConstraintInstanceData {
        int m_constraintIndex;
        void* m_data;
    };

    char m_pad10[0xa0];
    hkArray<ConstraintInstanceData, hkContainerHeapAllocator> m_constraintInstanceDatas;
    hkArray<ConstraintInstanceData, hkContainerHeapAllocator> m_antiPinchConstraintInstanceDatas;

    void* getAntiPinchInstanceData(int index) const
    {
        for (int i = 0; i < m_antiPinchConstraintInstanceDatas.getSize(); ++i) {
            if (m_antiPinchConstraintInstanceDatas[i].m_constraintIndex == index)
                return m_antiPinchConstraintInstanceDatas[i].m_data;
        }
        return 0;
    }
};

struct hclSimdVectorAccessor;
struct hclFloatVectorAccessor;

class hclConstraintSet : public hkReferencedObject {
public:
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const = 0;

    const char* m_name;
    unsigned int m_constraintId;
    unsigned int m_type;
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <typename ACCESSOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& buffer, void* instanceData) const;

    char m_perParticleData[0x10];
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    unsigned int m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f78750
void hclAntiPinchConstraintSet::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
    const hclBuffer* referenceBuffer = clothInstance->m_buffers[m_referenceMeshBufferIdx];
    const hclBuffer& buffer = *clothInstance->m_buffers[referenceBuffer->m_bufferIdx];

    void* instanceData = simClothInstance->getAntiPinchInstanceData(index);

    if (buffer.m_flags & 1)
        applyConstraintSetGeneric<hclSimdVectorAccessor>(simClothInstance, buffer, instanceData);
    else
        applyConstraintSetGeneric<hclFloatVectorAccessor>(simClothInstance, buffer, instanceData);
}
}   // namespace f4m_141f78750

// @f4 0x141f787f0
namespace f4m_141f787f0 {
extern "C" {
    extern uint32_t DAT_145b02f18;
    extern const char DAT_142c630d0[];
    extern __declspec(align(16)) const hkInt32 DAT_143828680[4];
    extern __declspec(align(16)) const hkInt32 DAT_143828480[4];
}

namespace hkMath {
    extern __declspec(align(16)) const hkInt32 DAT_142db9ea0[4];
    extern __declspec(align(16)) const hkInt32 DAT_142db9eb0[4];

    __forceinline static hkQuadFloat32 __cdecl quadRsqrt23(const hkQuadFloat32& r)
    {
        const hkQuadFloat32 e = _mm_rsqrt_ps(r);
        const hkQuadFloat32 he = _mm_mul_ps(*(__m128*)DAT_142db9eb0, e);
        const hkQuadFloat32 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
        return _mm_mul_ps(he, _mm_sub_ps(*(__m128*)DAT_142db9ea0, ree));
    }
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrt;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return _mm_mul_ps(self.m_real, hkMath::quadRsqrt23(self.m_real)); break;
        case HK_ACC_12_BIT: return _mm_mul_ps(self.m_real, _mm_rsqrt_ps(self.m_real)); break;
        default:            return _mm_sqrt_ps(self.m_real); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrt<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrtInv;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return hkMath::quadRsqrt23(self.m_real); break;
        case HK_ACC_12_BIT: return _mm_rsqrt_ps(self.m_real); break;
        default:            return _mm_setzero_ps(); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrtInv<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

struct SimdRealWrap : public hkSimdFloat32 {
    __forceinline explicit SimdRealWrap(const hkSimdFloat32& x) { m_real = x.m_real; }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrt23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrt<A, S>::apply(*this));
    }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrtInv23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrtInv<A, S>::apply(*this));
    }
};

struct Vec4Wrap : public hkVector4f {
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 length23() const
    {
        const hkSimdFloat32 len2 = lengthSquared<N>();
        return static_cast<const SimdRealWrap&>(len2).sqrt23<A, S>();
    }
};

class ClothMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct ClothMonitorTimerCmd {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

class ClothMonitorFrameInfo {
public:
    ClothMonitorStream* m_stream;
    __forceinline explicit ClothMonitorFrameInfo(const char* name)
    {
        ClothMonitorStream* stream = static_cast<ClothMonitorStream*>(TlsGetValue(DAT_145b02f18));
        m_stream = stream;
        if (stream->m_end < stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(stream->m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void finish()
    {
        char* end = m_stream->m_end;
        if (end < m_stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(end);
            h->m_commandAndMonitor = DAT_142c630d0;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_stream->m_end = end + 16;
        }
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};

struct hclFloatVectorAccessor {
    const hclVectorBuffer* m_buffer;
    __forceinline explicit hclFloatVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    __forceinline hkVector4f getVector(uint16_t index) const
    {
        hkVector4f v;
        v.load<4, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
            static_cast<const char*>(m_buffer->m_bufferStart) + index * m_buffer->m_stride));
        return v;
    }
};


class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
    };
    struct CollidableTransformMap {
        int32_t m_transformSetIndex;
        hkArray<uint32_t, hkContainerHeapAllocator> m_transformIndices;
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;
    };
    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<float, hkContainerHeapAllocator> m_particleDatas;
    hkArray<uint16_t, hkContainerHeapAllocator> m_fixedParticles;
    hkArray<uint16_t, hkContainerHeapAllocator> m_triangleIndices;
    hkArray<uint8_t, hkContainerHeapAllocator> m_triangleFlips;
    float m_totalMass;
    CollidableTransformMap m_collidableTransformMap;
    hkArray<const void*, hkContainerHeapAllocator> m_perInstanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_staticConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_antiPinchConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_simClothPoses;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkArray<uint32_t, hkContainerHeapAllocator> m_staticCollisionMasks;
    hkArray<hkBool, hkContainerHeapAllocator> m_perParticlePinchDetectionEnabledFlags;
    hkArray<const void*, hkContainerHeapAllocator> m_collidablePinchingDatas;
    uint16_t m_minPinchedParticleIndex;
    uint16_t m_maxPinchedParticleIndex;
};

class hclContactPointSet {
public:
    void* m_contactPoints;
    uint16_t* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    char* m_contactPinchPriority;
    int32_t m_numContactPoints;
};

class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
    hkArray<void*, hkContainerHeapAllocator> m_constraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_antiPinchConstraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_instanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_worldCollidables;
    void* m_landscapePlanes;
    void* m_landscapeTriangles;
    void* m_landscapeConvexes;
    float m_lastTimeStepUsed;
    float m_effectiveGlobalDampingInv;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkTransformf m_previousTransferWorldFromModel;
    hkVector4f* m_forceAccumulator;
    hkArray<const void*, hkContainerHeapAllocator> m_allActions;
    hkArray<int32_t, hkContainerHeapAllocator> m_allActionIds;
    hclContactPointSet m_contactPointSet;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, uint32_t> m_type;
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    enum ParticleState {
        STATE_FREE = 0,
        STATE_PINCHED = 1,
        STATE_TO_ANIM = 2,
        STATE_TO_SIM = 3
    };

    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        hkArray<float, hkContainerHeapAllocator> m_transitionTimers;
        hkArray<hkEnum<ParticleState, uint8_t>, hkContainerHeapAllocator> m_particleStates;
    };

private:
    template <typename VECTOR_ACCESSOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f787f0
template <>
void hclAntiPinchConstraintSet::applyConstraintSetGeneric<hclFloatVectorAccessor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData) const
{
    ClothMonitorFrameInfo timer("TtAnti-Pinch Constraints");

    Runtime* runtime = static_cast<Runtime*>(constraintData);
    hkSimdFloat32 toAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toAnimPeriod));
    hkSimdFloat32 toSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toSimPeriod));
    hkSimdFloat32 maxSimDist = hkSimdFloat32::convert(_mm_set_ps1(m_toSimMaxDistance));
    hkSimdFloat32 invToSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toSimPeriod));
    hkSimdFloat32 invToAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toAnimPeriod));

    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    uint16_t minPinched = simClothData->m_minPinchedParticleIndex;

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        hkBool isPinched = simClothInstance->m_contactPointSet.m_particlePinched[pIdx - minPinched];
        ParticleState state = runtime->m_particleStates[i];

        switch (state) {
        case STATE_FREE:
        case STATE_TO_SIM:
            if (isPinched) {
                runtime->m_particleStates[i] = STATE_TO_ANIM;
                runtime->m_transitionTimers[i] = 0.0f;
                runtime->m_referenceDistances[i] = 3.40282e+38f;
            }
            break;
        case STATE_PINCHED:
        case STATE_TO_ANIM:
            if (!isPinched) {
                runtime->m_particleStates[i] = STATE_TO_SIM;
                runtime->m_transitionTimers[i] = 0.0f;
            }
            break;
        default:
            break;
        }
    }

    hclFloatVectorAccessor refPositions(referenceBuffer.m_positions);

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        uint16_t refIdx = m_perParticleData[i].m_referenceVertex;
        ParticleState state = runtime->m_particleStates[i];
        if (state == STATE_FREE) {
            continue;
        }

        hkSimdFloat32 t = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_transitionTimers[i]));

        switch (state) {
        case STATE_PINCHED: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            simClothInstance->m_particlePositions[pIdx] = refWorld;
            break;
        }
        case STATE_TO_ANIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)DAT_143828680);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                runtime->m_referenceDistances[i] = dist.getReal();
            } else if (t.isGreaterEqual(toAnimPeriod)) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else {
                hkSimdFloat32 refDist = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_referenceDistances[i]));
                hkSimdFloat32 one = hkSimdFloat32::convert(*(__m128*)DAT_143828480);
                hkSimdFloat32 maxDist = (one - t * invToAnimPeriod) * refDist;
                if (dist.isGreater(maxDist)) {
                    hkSimdFloat32 dist2 = dist * dist;
                    hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    hkSimdFloat32 scale = invDist * (maxDist - dist);
                    simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
                }
            }
            break;
        }
        case STATE_TO_SIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)DAT_143828680);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else if (t.isLess(toSimPeriod)) {
                hkSimdFloat32 clampedDist = dist;
                if (clampedDist.isGreater(maxSimDist)) {
                    clampedDist = maxSimDist;
                }
                hkSimdFloat32 dist2 = clampedDist * clampedDist;
                hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                simClothInstance->m_particlePositions[pIdx] = refWorld;
                hkSimdFloat32 scale = (t * invToSimPeriod * clampedDist) * invDist;
                simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
            }
            break;
        }
        default:
            break;
        }
    }

    timer.finish();
}
}   // namespace f4m_141f787f0

// @f4 0x141f78d10
namespace f4m_141f78d10 {
extern "C" {
    extern uint32_t DAT_145b02f18;
    extern const char DAT_142c630d0[];
    extern __declspec(align(16)) const hkInt32 DAT_143828680[4];
    extern __declspec(align(16)) const hkInt32 DAT_143828480[4];
}

namespace hkMath {
    extern __declspec(align(16)) const hkInt32 DAT_142db9ea0[4];
    extern __declspec(align(16)) const hkInt32 DAT_142db9eb0[4];

    __forceinline static hkQuadFloat32 __cdecl quadRsqrt23(const hkQuadFloat32& r)
    {
        const hkQuadFloat32 e = _mm_rsqrt_ps(r);
        const hkQuadFloat32 he = _mm_mul_ps(*(__m128*)DAT_142db9eb0, e);
        const hkQuadFloat32 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
        return _mm_mul_ps(he, _mm_sub_ps(*(__m128*)DAT_142db9ea0, ree));
    }
}

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrt;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return _mm_mul_ps(self.m_real, hkMath::quadRsqrt23(self.m_real)); break;
        case HK_ACC_12_BIT: return _mm_mul_ps(self.m_real, _mm_rsqrt_ps(self.m_real)); break;
        default:            return _mm_sqrt_ps(self.m_real); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrt<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrt<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
struct SimdUnrollSqrtInv;

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_IGNORE> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        switch (A) {
        case HK_ACC_23_BIT: return hkMath::quadRsqrt23(self.m_real); break;
        case HK_ACC_12_BIT: return _mm_rsqrt_ps(self.m_real); break;
        default:            return _mm_setzero_ps(); break;
        }
    }
};

template <hkMathAccuracyMode A>
struct SimdUnrollSqrtInv<A, HK_SQRT_SET_ZERO> {
    __forceinline static hkSingleFloat32 apply(hkSimdFloat32Parameter self)
    {
        const hkSingleFloat32 equalsZero = _mm_cmple_ps(self.m_real, _mm_setzero_ps());
        const hkSingleFloat32 e = SimdUnrollSqrtInv<A, HK_SQRT_IGNORE>::apply(self);
        return _mm_andnot_ps(equalsZero, e);
    }
};

struct SimdRealWrap : public hkSimdFloat32 {
    __forceinline explicit SimdRealWrap(const hkSimdFloat32& x) { m_real = x.m_real; }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrt23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrt<A, S>::apply(*this));
    }
    template <hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 sqrtInv23() const
    {
        return hkSimdFloat32::convert(SimdUnrollSqrtInv<A, S>::apply(*this));
    }
};

struct Vec4Wrap : public hkVector4f {
    template <int N, hkMathAccuracyMode A, hkMathNegSqrtMode S>
    __forceinline const hkSimdFloat32 length23() const
    {
        const hkSimdFloat32 len2 = lengthSquared<N>();
        return static_cast<const SimdRealWrap&>(len2).sqrt23<A, S>();
    }
};

class ClothMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

struct ClothMonitorTimerCmd {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

class ClothMonitorFrameInfo {
public:
    ClothMonitorStream* m_stream;
    __forceinline explicit ClothMonitorFrameInfo(const char* name)
    {
        ClothMonitorStream* stream = static_cast<ClothMonitorStream*>(TlsGetValue(DAT_145b02f18));
        m_stream = stream;
        if (stream->m_end < stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(stream->m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream->m_end = reinterpret_cast<char*>(h + 1);
        }
    }
    __forceinline void finish()
    {
        char* end = m_stream->m_end;
        if (end < m_stream->m_capacityMinus16) {
            ClothMonitorTimerCmd* h = reinterpret_cast<ClothMonitorTimerCmd*>(end);
            h->m_commandAndMonitor = DAT_142c630d0;
            h->m_time0 = static_cast<uint32_t>(__rdtsc());
            m_stream->m_end = end + 16;
        }
    }
};

struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    hkMatrix4f m_worldFromMesh;
    hkMatrix4f m_meshFromWorld;
    uint32_t m_currentShadowIndex;
};


struct hclSimdVectorAccessor {
    const hclVectorBuffer* m_buffer;
    __forceinline explicit hclSimdVectorAccessor(const hclVectorBuffer& buf)
    {
        m_buffer = &buf;
    }
    __forceinline hkVector4f getVector(uint16_t index) const
    {
        return *reinterpret_cast<const hkVector4f*>(
            static_cast<const char*>(m_buffer->m_bufferStart) + static_cast<size_t>(index) * m_buffer->m_stride);
    }
};

class hclSimClothData : public hkReferencedObject {
public:
    struct OverridableSimulationInfo {
        hkVector4f m_gravity;
        float m_globalDampingPerSecond;
    };
    struct CollidableTransformMap {
        int32_t m_transformSetIndex;
        hkArray<uint32_t, hkContainerHeapAllocator> m_transformIndices;
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;
    };
    OverridableSimulationInfo m_simulationInfo;
    hkStringPtr m_name;
    hkArray<float, hkContainerHeapAllocator> m_particleDatas;
    hkArray<uint16_t, hkContainerHeapAllocator> m_fixedParticles;
    hkArray<uint16_t, hkContainerHeapAllocator> m_triangleIndices;
    hkArray<uint8_t, hkContainerHeapAllocator> m_triangleFlips;
    float m_totalMass;
    CollidableTransformMap m_collidableTransformMap;
    hkArray<const void*, hkContainerHeapAllocator> m_perInstanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_staticConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_antiPinchConstraintSets;
    hkArray<const void*, hkContainerHeapAllocator> m_simClothPoses;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkArray<uint32_t, hkContainerHeapAllocator> m_staticCollisionMasks;
    hkArray<hkBool, hkContainerHeapAllocator> m_perParticlePinchDetectionEnabledFlags;
    hkArray<const void*, hkContainerHeapAllocator> m_collidablePinchingDatas;
    uint16_t m_minPinchedParticleIndex;
    uint16_t m_maxPinchedParticleIndex;
};

class hclContactPointSet {
public:
    void* m_contactPoints;
    uint16_t* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    char* m_contactPinchPriority;
    int32_t m_numContactPoints;
};

class hclSimClothInstance : public hkReferencedObject {
public:
    const hclSimClothData* m_simClothData;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particleNormals;
    hkAabb m_particlesAabb;
    hkAabb m_collisionParticlesAabb;
    hkAabb m_landscapeCollisionParticlesAabb;
    hkArray<void*, hkContainerHeapAllocator> m_constraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_antiPinchConstraintInstanceDatas;
    hkArray<void*, hkContainerHeapAllocator> m_instanceCollidables;
    hkArray<const void*, hkContainerHeapAllocator> m_worldCollidables;
    void* m_landscapePlanes;
    void* m_landscapeTriangles;
    void* m_landscapeConvexes;
    float m_lastTimeStepUsed;
    float m_effectiveGlobalDampingInv;
    hkArray<const void*, hkContainerHeapAllocator> m_actions;
    hkTransformf m_previousTransferWorldFromModel;
    hkVector4f* m_forceAccumulator;
    hkArray<const void*, hkContainerHeapAllocator> m_allActions;
    hkArray<int32_t, hkContainerHeapAllocator> m_allActionIds;
    hclContactPointSet m_contactPointSet;
};

enum hclConstraintSetType {
    HCL_CONSTRAINTSET_INVALID = 0
};

class hclConstraintSet : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkEnum<hclConstraintSetType, uint32_t> m_type;
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    enum ParticleState {
        STATE_FREE = 0,
        STATE_PINCHED = 1,
        STATE_TO_ANIM = 2,
        STATE_TO_SIM = 3
    };

    struct PerParticle {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertex;
    };

    struct Runtime : public hkReferencedObject {
        hkArray<float, hkContainerHeapAllocator> m_referenceDistances;
        hkArray<float, hkContainerHeapAllocator> m_transitionTimers;
        hkArray<hkEnum<ParticleState, uint8_t>, hkContainerHeapAllocator> m_particleStates;
    };

private:
    template <typename VECTOR_ACCESSOR>
    void applyConstraintSetGeneric(hclSimClothInstance* simClothInstance, const hclBuffer& referenceBuffer, void* constraintData) const;

public:
    hkArray<PerParticle, hkContainerHeapAllocator> m_perParticleData;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    uint32_t m_referenceMeshBufferIdx;
};

// src: PC_PDB_2019 0x141f78d10
template <>
void hclAntiPinchConstraintSet::applyConstraintSetGeneric<hclSimdVectorAccessor>(
    hclSimClothInstance* simClothInstance,
    const hclBuffer& referenceBuffer,
    void* constraintData) const
{
    ClothMonitorFrameInfo timer("TtAnti-Pinch Constraints");

    Runtime* runtime = static_cast<Runtime*>(constraintData);
    hkSimdFloat32 toAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toAnimPeriod));
    hkSimdFloat32 toSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(m_toSimPeriod));
    hkSimdFloat32 maxSimDist = hkSimdFloat32::convert(_mm_set_ps1(m_toSimMaxDistance));
    hkSimdFloat32 invToSimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toSimPeriod));
    hkSimdFloat32 invToAnimPeriod = hkSimdFloat32::convert(_mm_set_ps1(1.0f / m_toAnimPeriod));

    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    uint16_t minPinched = simClothData->m_minPinchedParticleIndex;

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        hkBool isPinched = simClothInstance->m_contactPointSet.m_particlePinched[pIdx - minPinched];
        ParticleState state = runtime->m_particleStates[i];

        switch (state) {
        case STATE_FREE:
        case STATE_TO_SIM:
            if (isPinched) {
                runtime->m_particleStates[i] = STATE_TO_ANIM;
                runtime->m_transitionTimers[i] = 0.0f;
                runtime->m_referenceDistances[i] = 3.40282e+38f;
            }
            break;
        case STATE_PINCHED:
        case STATE_TO_ANIM:
            if (!isPinched) {
                runtime->m_particleStates[i] = STATE_TO_SIM;
                runtime->m_transitionTimers[i] = 0.0f;
            }
            break;
        default:
            break;
        }
    }

    hclSimdVectorAccessor refPositions(referenceBuffer.m_positions);

    for (int32_t i = 0; i < m_perParticleData.getSize(); ++i) {
        uint16_t pIdx = m_perParticleData[i].m_particleIndex;
        uint16_t refIdx = m_perParticleData[i].m_referenceVertex;
        ParticleState state = runtime->m_particleStates[i];
        if (state == STATE_FREE) {
            continue;
        }

        hkSimdFloat32 t = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_transitionTimers[i]));

        switch (state) {
        case STATE_PINCHED: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            simClothInstance->m_particlePositions[pIdx] = refWorld;
            break;
        }
        case STATE_TO_ANIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)DAT_143828680);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                runtime->m_referenceDistances[i] = dist.getReal();
            } else if (t.isGreaterEqual(toAnimPeriod)) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else {
                hkSimdFloat32 refDist = hkSimdFloat32::convert(_mm_set_ps1(runtime->m_referenceDistances[i]));
                hkSimdFloat32 one = hkSimdFloat32::convert(*(__m128*)DAT_143828480);
                hkSimdFloat32 maxDist = (one - t * invToAnimPeriod) * refDist;
                if (dist.isGreater(maxDist)) {
                    hkSimdFloat32 dist2 = dist * dist;
                    hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    hkSimdFloat32 scale = invDist * (maxDist - dist);
                    simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
                }
            }
            break;
        }
        case STATE_TO_SIM: {
            hkVector4f refLocal = refPositions.getVector(refIdx);
            hkVector4f refWorld;
            referenceBuffer.m_worldFromMesh.transformPosition(refLocal, refWorld);
            hkVector4f diff;
            diff.setSub(simClothInstance->m_particlePositions[pIdx], refWorld);
            hkSimdFloat32 eps = hkSimdFloat32::convert(*(__m128*)DAT_143828680);
            hkSimdFloat32 dist = static_cast<const Vec4Wrap&>(diff).length23<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() + eps;
            if (t.isLessEqualZero()) {
                simClothInstance->m_particlePositions[pIdx] = refWorld;
            } else if (t.isLess(toSimPeriod)) {
                hkSimdFloat32 clampedDist = dist;
                if (clampedDist.isGreater(maxSimDist)) {
                    clampedDist = maxSimDist;
                }
                hkSimdFloat32 dist2 = clampedDist * clampedDist;
                hkSimdFloat32 invDist = static_cast<const SimdRealWrap&>(dist2).sqrtInv23<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                simClothInstance->m_particlePositions[pIdx] = refWorld;
                hkSimdFloat32 scale = (t * invToSimPeriod * clampedDist) * invDist;
                simClothInstance->m_particlePositions[pIdx].addMul(scale, diff);
            }
            break;
        }
        default:
            break;
        }
    }

    timer.finish();
}
}   // namespace f4m_141f78d10
