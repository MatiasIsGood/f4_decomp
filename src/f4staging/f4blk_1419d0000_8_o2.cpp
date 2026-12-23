// src/f4staging/f4blk_1419d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419d80a0
namespace f4m_1419d80a0 {
struct NpLinAtom
{
    uint8_t pad00[2];
    uint8_t selector;
};

struct NpMatrix
{
    __m128 col[3];
    __m128 translation;
};

class NpJacobianBuilder
{
public:
    static void buildJacobianFromLinAtom(const NpLinAtom* atom, const void* in,
        const NpMatrix* baseA, const NpMatrix* baseB, void* out);
};

extern "C" void hk1dLinearBilateralConstraintBuildJacobian(void* bp, const void* in, void* out);

// src: PC_PDB_2019 0x1419d80a0
void NpJacobianBuilder::buildJacobianFromLinAtom(const NpLinAtom* atom, const void* in,
    const NpMatrix* baseA, const NpMatrix* baseB, void* out)
{
    __m128 bp[3];
    bp[0] = baseA->translation;
    bp[1] = baseB->translation;
    bp[2] = baseB->col[atom->selector];
    hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
}
}   // namespace f4m_1419d80a0

// @f4 0x1419d80f0
namespace f4m_1419d80f0 {
struct Vec4Array_1419d80f0 {
    __m128 entries[4];   
};

struct Control_1419d80f0 {
    uint8_t unk00;       
    uint8_t unk01;       
    uint8_t index;       
    uint8_t unk03;       
    float unk04;         
    float unk08;         
};

struct CallData_1419d80f0 {
    __m128 first;        
    __m128 second;       
    __m128 third;        
    float unk30;         
    float unk34;         
};

void FUN_1419e8260(CallData_1419d80f0* data, void* arg2, void* arg5, const Vec4Array_1419d80f0* transforms);

void FUN_1419d80f0(const Control_1419d80f0* control, void* arg2, const Vec4Array_1419d80f0* source, const Vec4Array_1419d80f0* transforms, void* arg5)
{
    CallData_1419d80f0 data;
    data.first = source->entries[3];
    data.second = transforms->entries[3];
    data.third = transforms->entries[control->index];
    data.unk30 = control->unk04;
    data.unk34 = control->unk08;
    FUN_1419e8260(&data, arg2, arg5, transforms);
}
}   // namespace f4m_1419d80f0

// @f4 0x1419d8150
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1419d8150 {
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatTwo

// src: reasoned names from the stabilization limits and solver input.
struct NpSetupStabilizationAtom
{
    hkUint16 m_type;
    hkUint8 m_enabled;
    hkFloat32 m_maxLinearImpulse;
    hkFloat32 m_maxAngularImpulse;
    hkFloat32 m_maxAngle;
};

struct NpSolverBody
{
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
    hkVector4 m_centerOfMass;
    hkVector4 m_inverseInertia;
    hkTransform m_coreFromWorld;

    const hkRotation& getCoreFromWorldMatrix() const { return m_coreFromWorld.getRotation(); }
};

struct NpStabilizationInput
{
    hkFloat32 m_deltaTime;
    hkFloat32 m_substepDeltaTime;
    hkFloat32 m_invH;
    hkFloat32 m_invSubstepDeltaTime;
    hkVector4 m_virtualMassFactor;
    hkVector4 m_impulseFactor;
    const NpSolverBody* m_bodyA;
    const NpSolverBody* m_bodyB;
};

class NpJacobianBuilder
{
public:
    static void setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                           const hkTransform& baseA, const hkTransform& baseB,
                                           hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                           hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void* noOut);
};

// src: PC_PDB_2019 0x1419d8150
void NpJacobianBuilder::setupStabilizationFromAtom(const NpSetupStabilizationAtom& atom, const NpStabilizationInput& in,
                                                  const hkTransform& baseA, const hkTransform& baseB,
                                                  hkVector4& vLocalArmA, hkVector4& vLocalArmB,
                                                  hkSimdReal& maxAngularImpulse, hkSimdReal& maxLinearImpulse, void*)
{
    const hkTransform& coreFromWorldA = in.m_bodyA->m_coreFromWorld;
    const hkTransform& coreFromWorldB = in.m_bodyB->m_coreFromWorld;
    hkVector4 vArmA;
    hkVector4 vArmB;
    vArmA.setSub(baseA.getTranslation(), coreFromWorldA.getTranslation());
    vArmB.setSub(baseB.getTranslation(), coreFromWorldB.getTranslation());
    vLocalArmA._setRotatedDir(coreFromWorldA.getRotation(), vArmA);
    vLocalArmB._setRotatedDir(coreFromWorldB.getRotation(), vArmB);

    const hkVector4& invInertiaA = in.m_bodyA->m_inverseInertia;
    const hkVector4& invInertiaB = in.m_bodyB->m_inverseInertia;
    const hkSimdReal maxInvInertiaA = invInertiaA.horizontalMax<3>();
    const hkSimdReal maxInvInertiaB = invInertiaB.horizontalMax<3>();
    hkSimdReal maxInvInertiaAB;
    maxInvInertiaAB.setMax(maxInvInertiaA, maxInvInertiaB);

    const hkSimdReal invArmTimesInertiaA = vLocalArmA.lengthInverse<3>() * maxInvInertiaA;
    const hkSimdReal invArmTimesInertiaB = vLocalArmB.lengthInverse<3>() * maxInvInertiaB;
    hkSimdReal maxInvArmTimesInertia;
    maxInvArmTimesInertia.setMax(invArmTimesInertiaA, invArmTimesInertiaB);

    const hkSimdReal minimumInvInertia = hkSimdReal::getConstant<HK_QUADREAL_EPS>();
    maxInvInertiaAB.setMax(maxInvInertiaAB, minimumInvInertia);
    maxInvArmTimesInertia.setMax(maxInvArmTimesInertia, minimumInvInertia);

    const hkSimdReal invH = hkSimdReal::fromFloat(in.m_invH);
    const hkSimdReal maxAngle = hkSimdReal::fromFloat(atom.m_maxAngle);
    const hkSimdReal maxOmega = maxAngle * invH;
    maxAngularImpulse.setMin(maxOmega / maxInvInertiaAB, hkSimdReal::fromFloat(atom.m_maxAngularImpulse));
    maxLinearImpulse.setMin(maxOmega / maxInvArmTimesInertia, hkSimdReal::fromFloat(atom.m_maxLinearImpulse));
}
}   // namespace f4m_1419d8150
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419d8780
namespace f4m_1419d8780 {
struct Input_1419d8780 {
    uint8_t unk00;    
    uint8_t unk01;    
    uint8_t index;    
    uint8_t unk03;    
    float unk04;      
    float unk08;      
};

struct Local_1419d8780 {
    __m128 unk00;  
    __m128 unk10;  
    __m128 unk20;  
    float unk30;   
    float unk34;   
};

void FUN_1419e85a0(Local_1419d8780* local, void* context, void* result, __m128* vectors);

void FUN_1419d8780(Input_1419d8780* input, void* context, __m128* first, __m128* vectors, void* result)
{
    Local_1419d8780 local;
    local.unk00 = first[3];
    local.unk10 = vectors[3];
    local.unk30 = input->unk04;
    local.unk34 = input->unk08;
    local.unk20 = vectors[input->index];
    FUN_1419e85a0(&local, context, result, vectors);
}
}   // namespace f4m_1419d8780

// @f4 0x1419d8890
namespace f4m_1419d8890 {
extern uint8_t DAT_142deff30[];

struct BlendVector_1419d8890
{
    __m128 value;                     
};

struct BlendItem_1419d8890
{
    BlendVector_1419d8890 first;       
    BlendVector_1419d8890 second;      
    BlendVector_1419d8890 third;       
};

struct Control_1419d8890
{
    uint16_t unk00;                   
    uint8_t first;                    
    uint8_t count;                    
};

void FUN_1419e8440(BlendItem_1419d8890* item, void* context, void* output);

void FUN_1419d8890(const Control_1419d8890* control, void* context,
                   const uint8_t* firstBuffer, const uint8_t* secondBuffer,
                   void* output)
{
    uint8_t mode = control->count;
    BlendItem_1419d8890 item;

    if (mode != 2)
    {
        int32_t index = control->first;
        for (; index < control->count + control->first; ++index)
        {
            uint8_t t0 = DAT_142deff30[index];
            uint8_t t1 = DAT_142deff30[index + 1];
            uint8_t t2 = DAT_142deff30[index + 2];

            item.second.value = *reinterpret_cast<const __m128*>(firstBuffer + t0);
            item.first.value = *reinterpret_cast<const __m128*>(firstBuffer + t1);
            item.third.value = *reinterpret_cast<const __m128*>(secondBuffer + t2);
            FUN_1419e8440(&item, context, output);
        }
    }
    else
    {
        uint8_t first = control->first;
        uint8_t packed = DAT_142deff30[first + 2];
        uint8_t index = packed >> 4;
        uint8_t i1 = DAT_142deff30[index + 1];
        uint8_t i2 = DAT_142deff30[index + 2];

        const BlendVector_1419d8890* vectors =
            reinterpret_cast<const BlendVector_1419d8890*>(firstBuffer);

        (&item.first.value)[0] = vectors[index].value;
        (&item.third.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i1);
        (&item.second.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i2);
        FUN_1419e8440(&item, context, output);

        (&item.third.value)[0] = *reinterpret_cast<const __m128*>(secondBuffer + i2);
        __m128 zero = _mm_setzero_ps();
        __m128i signBits = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
        __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0));
        (&item.second.value)[0] = _mm_xor_ps(mask, *reinterpret_cast<const __m128*>(secondBuffer + i1));
        FUN_1419e8440(&item, context, output);
    }
}
}   // namespace f4m_1419d8890
