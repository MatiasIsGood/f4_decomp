// src/f4staging/f4blk_141c60000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c686a0
namespace f4m_141c686a0 {
class NiAVObject;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

extern "C" const NiPoint3 DAT_14384c018;
extern "C" const float DAT_142c48d60;

class NiPSysFieldModifier {
public:
    NiPSysFieldModifier(const char* name, NiAVObject* field, float magnitude, float attenuation,
                        bool useMaxDistance, float maxDistance);
    virtual ~NiPSysFieldModifier();

private:
    char m_modifierState[0x28];
    NiAVObject* m_fieldObject;
    float m_magnitude;
    float m_attenuation;
    bool m_useMaxDistance;
    float m_maxDistance;
    float m_maxDistanceSquared;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
public:
    NiPSysAirFieldModifier(const char* name, NiAVObject* field, float magnitude, float attenuation, bool useMaxDistance,
                           float maxDistance, NiPoint3 direction, float airFriction, float inheritedVelocity,
                           bool inheritRotation, bool componentOnly, bool enableSpread, float spread);
    virtual ~NiPSysAirFieldModifier();
    void SetDirection(const NiPoint3& direction);

private:
    NiPoint3 m_lastPosition;
    float m_lastTime;
    NiPoint3 m_direction;
    NiPoint3 m_unitDirection;
    float m_airFriction;
    float m_inheritedVelocity;
    bool m_inheritRotation;
    bool m_componentOnly;
    bool m_enableSpread;
    float m_spread;
};

static inline float ClampUnit(float value, float upperBound)
{
    if (!(value >= 0.0f))
        value = 0.0f;
    else if (value > upperBound)
        value = upperBound;
    return value;
}

// src: PC_PDB_2019 0x141c686a0
NiPSysAirFieldModifier::NiPSysAirFieldModifier(const char* name, NiAVObject* field, float magnitude, float attenuation,
                                             bool useMaxDistance, float maxDistance, NiPoint3 direction,
                                             float airFriction, float inheritedVelocity, bool inheritRotation,
                                             bool componentOnly, bool enableSpread, float spread)
    : NiPSysFieldModifier(name, field, magnitude, attenuation, useMaxDistance, maxDistance),
      m_inheritRotation(inheritRotation), m_componentOnly(componentOnly), m_enableSpread(enableSpread)
{
    SetDirection(direction);
    const float upperBound = DAT_142c48d60;
    m_airFriction = ClampUnit(airFriction, upperBound);
    m_inheritedVelocity = ClampUnit(inheritedVelocity, upperBound);
    m_spread = ClampUnit(spread, upperBound);
    m_lastPosition = DAT_14384c018;
    m_lastTime = FLT_MAX;
}
}   // namespace f4m_141c686a0
