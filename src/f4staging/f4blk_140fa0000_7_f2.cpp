// src/f4staging/f4blk_140fa0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140fa7c00
namespace f4m_140fa7c00 {
// ConeProjectile::ProcessImpacts  // src: PDB 1.10.155

struct Projectile
{
    virtual bool ProcessImpacts();

    float GetSpeed() const;

    uint8_t m_pad000[0x118];
    uint32_t m_targetCount;
    uint8_t m_pad124[0xFC];
    float m_startRadius;
    char m_pad224[0x08];
    float m_speedThreshold;
    uint8_t m_pad230[0x24];
    float m_impactDistance;
    uint8_t m_pad258[0x08];
    union
    {
        uint64_t m_flags;
        uint8_t m_flagsLow;
    };
};

struct ConeProjectile : Projectile
{
    bool ProcessImpacts() throw();
};

extern float DAT_142d54800;

bool ConeProjectile::ProcessImpacts()
{
    if (((uint8_t)(m_flags >> 22) & 1) || !m_targetCount)
        return false;
    if (m_flagsLow & 1)
    {
        float radius = m_startRadius;
        float delta = GetSpeed() * DAT_142d54800;
        if (m_speedThreshold > 0.0f)
        {
            radius -= fabsf(delta);
            if (radius >= m_impactDistance)
                return false;
        }
    }
    return Projectile::ProcessImpacts();
}
}   // namespace f4m_140fa7c00
