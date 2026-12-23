// src/f4staging/f4blk_141db0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x141db5000
namespace f4m_141db5000 {
// FUN_141db5000: removes entry a_index (96-byte entries) by moving the last entry into its
// place.

struct Entry96
{
    unsigned long long data[12];
};

struct Entry96List
{
    void FUN_141db5000(int a_index);

    Entry96* entries;
    int count;
};

void Entry96List::FUN_141db5000(int a_index)
{
    --count;
    int last = count;
    if (last != a_index) {
        Entry96* list = entries;
        const unsigned long long* source = list[last].data;
        unsigned long long* destination = list[a_index].data;
        for (unsigned long long i = 0; i < 12; ++i) {
            destination[i] = source[i];
        }
    }
}
}   // namespace f4m_141db5000

// @f4 0x141db5050
namespace f4m_141db5050 {
// Returns the vector with the sign bit of every 32-bit lane cleared.
__m128i FUN_141db5050(const __m128i* value)
{
    return _mm_srli_epi32(_mm_slli_epi32(*value, 1), 1);
}
}   // namespace f4m_141db5050

// @f4 0x141db5070
namespace f4m_141db5070 {
// src: PC_PDB_2019 0x141db5070 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hknpWorldCinfo;

class bhkWorld
{
public:
    bhkWorld(hknpWorldCinfo const&);
    virtual ~bhkWorld();
    uint8_t pad08[0x178];
};

struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

struct hkVector4f_190
{
    hkVector4f_190(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

struct hkVector4f_1A0
{
    hkVector4f_1A0(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class bhkWorldM : public bhkWorld
{
public:
    bhkWorldM(hknpWorldCinfo const&, hkVector4f const&, hkVector4f const&);

    hkVector4f WorldTotalSize;   // 180 hkVector4f
    hkVector4f_190 BorderSize;   // 190 hkVector4f
    hkVector4f_1A0 BroadPhaseSize;   // 1A0 hkVector4f
};

bhkWorldM::bhkWorldM(hknpWorldCinfo const& arInfo, hkVector4f const& arWorldSize, hkVector4f const& arBorderSize)
    : bhkWorld(arInfo), WorldTotalSize(*(const __m128*)((const uint8_t*)&arWorldSize + 0x0)), BorderSize(*(const __m128*)((const uint8_t*)&arBorderSize + 0x0)), BroadPhaseSize(*(const __m128*)((const uint8_t*)&arInfo + 0x90))
{
}
}   // namespace f4m_141db5070

// @f4 0x141db52c0
namespace f4m_141db52c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e433c8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141d6e3b0(Object*, int);

void* FUN_141db52c0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e433c8;
    FUN_141d6e3b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141db52c0

// @f4 0x141db5320
namespace f4m_141db5320 {
struct NiRTTI;
extern const NiRTTI DAT_146544278;

class bhkWorldM {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkWorldM::GetRTTI() const
{
    return &DAT_146544278;
}
}   // namespace f4m_141db5320

// @f4 0x141db5330
namespace f4m_141db5330 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141db5330(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141db5330

// @f4 0x141db5350
namespace f4m_141db5350 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_141db5350(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_141db5350

// @f4 0x141db5f70
namespace f4m_141db5f70 {
extern const float DAT_142c54438;
extern float DAT_143845850;
extern float DAT_143853b50;

// src: PDB 1.10.155
struct RagdollDetector;

// src: PDB 1.10.155
struct RagdollConstrainedSystem {
    void* pRoot3d;
    void* spRagdollSystem;
    RagdollDetector* pDetectionUtil;
    char PenetratedBones[0x10];
    bool bPenetrating;
};

// Layout of the ActiveSystems member: src: PDB 1.10.155
struct ActiveSystemArray : BSTArrayHeapAllocator, BSTArrayBase {
};

extern void FUN_141e1a200(RagdollDetector* detector);
extern int64_t FUN_141b158f0();

// src: PDB 1.10.155
struct RagdollPenetrationUtil {
    char BaseSubobjects[0x10];
    ActiveSystemArray ActiveSystems;
    const void* pWorld;
    int64_t iStartTime;
    int64_t iTargetTime;

    // bhkRagdollPenetrationUtil::ResetSystems  // src: PDB 1.10.155
    void FUN_141db5f70();
};

void RagdollPenetrationUtil::FUN_141db5f70()
{
    for (uint32_t i = 0; i < ActiveSystems.size; ++i) {
        ((RagdollConstrainedSystem**)ActiveSystems.data)[i]->bPenetrating = true;
        FUN_141e1a200(((RagdollConstrainedSystem**)ActiveSystems.data)[i]->pDetectionUtil);
    }

    float scaledUpdateTime = DAT_142c54438 * DAT_143853b50;
    iStartTime = FUN_141b158f0();
    iTargetTime = (int64_t)(DAT_143845850 * scaledUpdateTime);
}
}   // namespace f4m_141db5f70
