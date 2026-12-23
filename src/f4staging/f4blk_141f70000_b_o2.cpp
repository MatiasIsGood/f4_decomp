// src/f4staging/f4blk_141f70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f7b190
namespace f4m_141f7b190 {
void FUN_141f78270(void* object, int flags);

extern const char DAT_142e84f08;

struct ConstraintSetTail_141f7b190 {
    uint8_t enabled;
};

struct ConstraintSetObject_141f7b190 {
    const void* vtable;
    uint8_t unk08[0x18];
    uint64_t* slot20;
    uint32_t words[2];
    ConstraintSetTail_141f7b190 tail;
};

static inline void ClearWord_141f7b190(uint32_t* word, uint32_t value)
{
    *word = value;
}

ConstraintSetObject_141f7b190* FUN_141f7b190(ConstraintSetObject_141f7b190* object)
{
    FUN_141f78270(object, 4);
    const void** vtableSlot = &object->vtable;
    *vtableSlot = (const void*)&DAT_142e84f08;
    ClearWord_141f7b190(&object->words[1], 0x80000000u);
    object->slot20 = 0;
    ClearWord_141f7b190(&object->words[0], 0);
    object->tail.enabled = 0;
    return object;
}
}   // namespace f4m_141f7b190

// @f4 0x141f7b1d0
namespace f4m_141f7b1d0 {
unsigned char* FUN_141f7b1d0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f7b1d0

// @f4 0x141f7b1e0
namespace f4m_141f7b1e0 {
class hclBendStiffnessConstraintSet;

unsigned int FUN_141f7b1e0(const hclBendStiffnessConstraintSet*)
{
    return 0x1u;
}
}   // namespace f4m_141f7b1e0

// @f4 0x141f7b1f0
namespace f4m_141f7b1f0 {
// src: symbol map
class hkVector4f;

// src: symbol map
class hkSimdFloat32;

// src: RTTI
class hclSimClothData
{
public:
	struct ParticleData;
};

struct SimClothDataView_141f7b1f0
{
	char pad00[0x38];
	const hclSimClothData::ParticleData* particleDatas;
};

// src: RTTI
class hclSimClothInstance
{
public:
	char pad00[0x10];
	const SimClothDataView_141f7b1f0* m_simClothData;
	hkVector4f* m_particlePositions;
};

// src: RTTI
class hclClothInstance;

struct ProfilerContext_141f7b1f0
{
	char pad00[8];
	char* current;
	char pad10[8];
	char* end;
};

struct ProfilerEntry_141f7b1f0
{
	const char* name;
	unsigned int time;
	unsigned int pad0C;
};

extern DWORD DAT_145b02f18;
extern const char DAT_142c630d0[];

// src: symbol map 0x141f7b310
void solveBendStiffnessBatch(int, hkVector4f*, const hclSimClothData::ParticleData*, const void*, const hkSimdFloat32&);
// src: symbol map 0x141f7b4b0
void solveBendStiffnessRestPoseConfigBatch(int, hkVector4f*, const hclSimClothData::ParticleData*, const void*, const hkSimdFloat32&);

// src: RTTI
class hclBendStiffnessConstraintSet
{
public:
	virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

	char pad08[0x18];
	const void* m_links;
	int m_numLinks;
	int m_linksCapacity;
	bool m_useRestPoseConfig;
};

// src: PC_PDB_2019 0x141f7b1f0
void hclBendStiffnessConstraintSet::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
	if (constraintStiffness > 0.0f)
	{
		hkVector4f* positions = simClothInstance->m_particlePositions;
		const hclSimClothData::ParticleData* particles = simClothInstance->m_simClothData->particleDatas;

		ProfilerContext_141f7b1f0* context = static_cast<ProfilerContext_141f7b1f0*>(TlsGetValue(DAT_145b02f18));
		if (context->current < context->end)
		{
			ProfilerEntry_141f7b1f0* entry = reinterpret_cast<ProfilerEntry_141f7b1f0*>(context->current);
			entry->name = "TtSolve Bend Stiffness";
			entry->time = static_cast<unsigned int>(__rdtsc());
			context->current = reinterpret_cast<char*>(entry + 1);
		}

		const __m128 stiffness = _mm_set1_ps(constraintStiffness);

		if (!m_useRestPoseConfig)
		{
			solveBendStiffnessBatch(m_numLinks, positions, particles, m_links, reinterpret_cast<const hkSimdFloat32&>(stiffness));
		}
		else
		{
			solveBendStiffnessRestPoseConfigBatch(m_numLinks, positions, particles, m_links, reinterpret_cast<const hkSimdFloat32&>(stiffness));
		}

		if (context->current < context->end)
		{
			ProfilerEntry_141f7b1f0* entry = reinterpret_cast<ProfilerEntry_141f7b1f0*>(context->current);
			entry->name = DAT_142c630d0;
			entry->time = static_cast<unsigned int>(__rdtsc());
			context->current = reinterpret_cast<char*>(entry + 1);
		}
	}
}
}   // namespace f4m_141f7b1f0

// @f4 0x141f7b4b0
namespace f4m_141f7b4b0 {
extern "C" const __m128 DAT_142c5b760;  // Packed 1.0f.

class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

struct BendStiffnessLink
{
    float fUnknown00;  // meaning unknown
    float fUnknown04;  // meaning unknown
    float fUnknown08;  // meaning unknown
    float fUnknown0C;  // meaning unknown
    float fUnknown10;  // meaning unknown
    float fUnknown14;  // meaning unknown
    hkUint16 uiUnknown18;  // meaning unknown
    hkUint16 uiUnknown1A;  // meaning unknown
    hkUint16 uiUnknown1C;  // meaning unknown
    hkUint16 uiUnknown1E;  // meaning unknown
};

// src: PC_PDB_2019 0x141f7b4b0
void solveBendStiffnessRestPoseConfigBatch(int batchSize, hkVector4f* positions,
    hclSimClothData::ParticleData const* datas, void const* linkData,
    hkSimdFloat32 const& constraintStiffness)
{
    hkVector4f* __restrict output = positions;
    const BendStiffnessLink* links = static_cast<const BendStiffnessLink*>(linkData);
    for (int i = 0; i < batchSize; ++i)
    {
        const BendStiffnessLink& link = links[i];
        const int particleA = link.uiUnknown18;
        const int particleB = link.uiUnknown1A;
        const int particleC = link.uiUnknown1C;
        const int particleD = link.uiUnknown1E;

        const hclSimClothData::ParticleData& dataA = datas[particleA];
        const hclSimClothData::ParticleData& dataB = datas[particleB];
        const hclSimClothData::ParticleData& dataC = datas[particleC];
        const hclSimClothData::ParticleData& dataD = datas[particleD];

        const hkVector4f posA = output[particleA];
        const hkVector4f posC = output[particleC];
        const hkVector4f posB = output[particleB];
        const hkVector4f posD = output[particleD];

        hkVector4f edgeA;
        edgeA.setSub(posA, posC);
        hkVector4f edgeB;
        edgeB.setSub(posB, posC);
        hkVector4f edgeD;
        edgeD.setSub(posD, posC);

        hkVector4f normalA;
        normalA.setCross(edgeD, edgeA);
        hkVector4f normalB;
        normalB.setCross(edgeB, edgeD);
        const hkSimdFloat32 lengthA = normalA.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        const hkSimdFloat32 lengthB = normalB.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        hkVector4f normal;
        normal.setAdd(normalB, normalA);
        normal.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

        const hkSimdFloat32 invEdgeLengthSquared =
            hkSimdFloat32::convert(DAT_142c5b760) / edgeD.lengthSquared<3>();

        const hkSimdFloat32 weightA(link.fUnknown00);
        const hkSimdFloat32 weightB(link.fUnknown04);
        const hkSimdFloat32 weightC(link.fUnknown08);
        const hkSimdFloat32 weightD(link.fUnknown0C);

        hkVector4f curvature;
        curvature.setMul(posB, weightB);
        curvature.addMul(posA, weightA);
        curvature.addMul(posC, weightC);
        curvature.addMul(posD, weightD);

        const hkSimdFloat32 restCurvature(link.fUnknown14);
        hkVector4f restPose;
        restPose.setMul(lengthB * lengthA * invEdgeLengthSquared, normal);
        curvature.addMul(restPose, restCurvature);

        const hkSimdFloat32 stiffness(constraintStiffness.getReal() * link.fUnknown10);
        output[particleA].setAddMul(posA, curvature, stiffness * weightA * hkSimdFloat32(dataA.m_invMass));
        output[particleB].setAddMul(posB, curvature, stiffness * weightB * hkSimdFloat32(dataB.m_invMass));
        output[particleC].setAddMul(posC, curvature, stiffness * weightC * hkSimdFloat32(dataC.m_invMass));
        output[particleD].setAddMul(posD, curvature, stiffness * weightD * hkSimdFloat32(dataD.m_invMass));
    }
}
}   // namespace f4m_141f7b4b0

// @f4 0x141f7b890
namespace f4m_141f7b890 {
// hclBendStiffnessConstraintSetMx::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142e85588[];

// hclConstraintSet::hclConstraintSet  // src: PDB 1.10.155
void FUN_141f78270(void* apThis, unsigned int auiType);

struct Batch;
struct Single;

// src: PDB 1.10.155
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Init()
    {
        m_capacityAndFlags = (int)0x80000000;
        m_data = nullptr;
        m_size = 0;
    }
};

// src: PDB 1.10.155
struct hkBool
{
    char m_bool;
};

// src: PDB 1.10.155
struct hclBendStiffnessConstraintSetMx
{
    const void* __vftable;                        // 0x00
    unsigned char _pad0[0x20 - 0x08];             // 0x08
    hkArray<Batch> m_batches;                     // 0x20
    hkArray<Single> m_singles;                    // 0x30
    hkBool m_useRestPoseConfig;                   // 0x40
};

// hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx  // src: PDB 1.10.155
hclBendStiffnessConstraintSetMx* FUN_141f7b890(hclBendStiffnessConstraintSetMx* apThis)
{
    FUN_141f78270(apThis, 0x10);
    apThis->__vftable = DAT_142e85588;
    apThis->m_batches.Init();
    apThis->m_singles.Init();
    return apThis;
}
}   // namespace f4m_141f7b890

// @f4 0x141f7b8e0
namespace f4m_141f7b8e0 {
unsigned char* FUN_141f7b8e0(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141f7b8e0

// @f4 0x141f7b8f0
namespace f4m_141f7b8f0 {
class hclBendStiffnessConstraintSetMx;

unsigned int FUN_141f7b8f0(const hclBendStiffnessConstraintSetMx*)
{
    return 0x1u;
}
}   // namespace f4m_141f7b8f0

// @f4 0x141f7b900
namespace f4m_141f7b900 {
extern unsigned long DAT_145b02f18;

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->m_time = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hclClothInstance;
class hclSimClothInstance {
public:
    hkVector4f* getPositions() { return m_positions; }

private:
    unsigned char m_instanceState[0x18];
    hkVector4f* m_positions;
};

template <class Batch> struct hclMxBatchReaderCpu;

class hclBendStiffnessConstraintSetMx {
public:
    virtual void apply(hclSimClothInstance* simCloth, const hclClothInstance* cloth, int step,
                       float stiffness, bool finalStep) const;

private:
    struct Batch;
    template <class Reader> void _solveBatches(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    template <class Reader> void _solveBatchesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSinglesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;

    unsigned char m_batchState[0x38];
    bool m_useRestPoseConfig;
};

// src: PC_PDB_2019 0x141f7b900
void hclBendStiffnessConstraintSetMx::apply(hclSimClothInstance* simCloth, const hclClothInstance*, int,
                                           float stiffness, bool) const
{
    if (!(stiffness > 0.0f)) {
        return;
    }

    hkVector4f* positions = simCloth->getPositions();
    hkMonitorStream& monitor = hkMonitorStream::getInstance();
    monitor.addTimerCommand("TtBend Stiffness MX");

    typedef hclMxBatchReaderCpu<Batch> BatchReader;
    if (!m_useRestPoseConfig) {
        _solveBatches<BatchReader>(positions, hkSimdFloat32(stiffness));
        _solveSingles(positions, hkSimdFloat32(stiffness));
    } else {
        _solveBatchesRestPoseConfig<BatchReader>(positions, hkSimdFloat32(stiffness));
        _solveSinglesRestPoseConfig(positions, hkSimdFloat32(stiffness));
    }

    monitor.addTimerCommand("Et");
}
}   // namespace f4m_141f7b900
