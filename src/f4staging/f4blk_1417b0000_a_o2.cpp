// src/f4staging/f4blk_1417b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1417ba080
namespace f4m_1417ba080 {
// src: PC_PDB_2019 0x1417ba080
struct hkResult
{
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkVector4f
{
public:
    __m128 m_quad;
    void setAll(float a) { m_quad = _mm_set1_ps(a); }
    void setXYZ_0(const hkVector4f& v) { m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4)); }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
};

class hkQuaternionf { public: hkVector4f m_vec; void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; } };

extern hkQuaternionf DAT_143828650; // identity quaternion

struct hkDiagonalizedMassProperties
{
    float m_volume;
    float m_mass;
    float pad[2];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

class hknpShape
{
public:
    struct MassConfig
    {
        int m_quality;
        float m_inertiaFactor;
        float m_massOrNegativeDensity;
    };
};

class hknpShapeUtil
{
public:
    static hkResult buildSphereMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f& center, float radius, hkDiagonalizedMassProperties& massPropertiesOut);
};

hkResult hknpShapeUtil::buildSphereMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f& center, float radius, hkDiagonalizedMassProperties& massPropertiesOut)
{
    if (radius > 0.0f)
    {
        float volume = radius * 4.18879032f * radius * radius;
        massPropertiesOut.m_volume = volume;
        float mass = massConfig.m_massOrNegativeDensity;
        if (!(mass >= 0.0f))
            mass = -(mass * volume);
        massPropertiesOut.m_mass = mass;
        float inertia = radius * radius * 0.4f * mass * massConfig.m_inertiaFactor;
        massPropertiesOut.m_inertiaTensor.setAll(inertia);
        massPropertiesOut.m_centerOfMass.setXYZ_0(center);
        massPropertiesOut.m_majorAxisSpace = DAT_143828650;
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace f4m_1417ba080

// @f4 0x1417badf0
namespace f4m_1417badf0 {
void FUN_1417bdd30(void* a, void* b, void* c, void* d, uint8_t flag, void* extra);

void FUN_1417badf0(void* a, void* b, void* c, void* d, void* extra)
{
    FUN_1417bdd30(a, b, c, d, 0, extra);
}
}   // namespace f4m_1417badf0
