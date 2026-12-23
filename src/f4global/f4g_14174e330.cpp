#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkDiagonalizedMassProperties
{
    float m_volume;
    float m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;

    void pack(const hkMassProperties& mp);
};

extern "C" const __m128 DAT_142dc3ea0;
extern "C" const __m128 DAT_142dc3ec0;

extern "C" void FUN_141767e90(hkMatrix3f* inertia, hkRotationf* principalAxis);
extern "C" void FUN_14169aa80(hkQuaternionf* quaternion, const hkRotationf* principalAxis);

// src: PC_PDB_2019 0x14174e330
void hkDiagonalizedMassProperties::pack(const hkMassProperties& mp)
{
    m_centerOfMass = mp.m_centerOfMass;
    m_mass = mp.m_mass;
    m_volume = mp.m_volume;

    hkMatrix3f inertia = mp.m_inertiaTensor;
    hkRotationf principalAxis;
    FUN_141767e90(&inertia, &principalAxis);

    m_inertiaTensor = inertia.getColumn<0>();

    hkVector4fComparison yAxis;
    yAxis.m_mask = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142dc3ea0));
    m_inertiaTensor.setSelect(yAxis, inertia.getColumn<1>(), m_inertiaTensor);

    hkVector4fComparison zAxis;
    zAxis.m_mask = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142dc3ec0));
    m_inertiaTensor.setSelect(zAxis, inertia.getColumn<2>(), m_inertiaTensor);
    const __m128 blend2 = m_inertiaTensor.m_quad;

    const __m128 volume = _mm_set1_ps(mp.m_volume);
    const __m128 blendCopy = blend2;
    const __m128 unpacked = _mm_unpackhi_ps(blendCopy, volume);
    m_inertiaTensor.m_quad = _mm_shuffle_ps(blend2, unpacked, 0xC4);

    FUN_14169aa80(&m_majorAxisSpace, &principalAxis);
}
