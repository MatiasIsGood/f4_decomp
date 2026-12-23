// src/f4staging/f4blk_141c60000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cfloat>

// @f4 0x141c69090
namespace f4m_141c69090 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    NiPoint3& operator=(const NiPoint3& kPt) {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    bool operator==(const NiPoint3& kPt) const {
        return (x == kPt.x) && (y == kPt.y) && (z == kPt.z);
    }

    void Unitize();
};

extern const NiPoint3 DAT_1438487a0;
extern const NiPoint3 DAT_145c08da0;
extern const NiPoint3 DAT_14384c018;

class NiPSysFieldModifier {
protected:
    NiPSysFieldModifier();

public:
    virtual void VFunc0();

    uint64_t m_field08;
    uint64_t m_field10;
    uint64_t m_field18;
    uint64_t m_field20;
    uint64_t m_field28;
    uint64_t m_field30;
    uint64_t m_field38;
    uint64_t m_field40;
    uint64_t m_field48;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
protected:
    NiPSysAirFieldModifier();

public:
    void SetDirection(const NiPoint3& kDirection) {
        m_kDirection = kDirection;
        m_kUnitDirection = kDirection;
        m_kUnitDirection.Unitize();
        if (m_kUnitDirection == DAT_145c08da0) {
            m_kUnitDirection = DAT_1438487a0;
        }
    }

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c69090
NiPSysAirFieldModifier::NiPSysAirFieldModifier() :
    m_bInheritRotation(false),
    m_bComponentOnly(false),
    m_bEnableSpread(false)
{
    SetDirection(-DAT_1438487a0);
    m_fAirFriction = 0.0f;
    m_fInheritVelocity = 0.0f;
    m_fSpread = 0.0f;
    m_kLastFieldPosition = DAT_14384c018;
    m_fLastUpdateTime = FLT_MAX;
}
}   // namespace f4m_141c69090

// @f4 0x141c69a40
namespace f4m_141c69a40 {
class NiPoint3 {
public:
    void Unitize();

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    bool operator==(const NiPoint3& other) const { return x == other.x && y == other.y && z == other.z; }

    float x;
    float y;
    float z;
};

// NiPoint3::ZERO and NiPoint3::UNIT_X.
extern NiPoint3 DAT_145c08da0;
extern NiPoint3 DAT_1438487a0;

class NiPSysAirFieldModifier {
public:
    void SetDirection(const NiPoint3& kDirection);

    uint8_t pad00[0x50];
    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c69a40
void NiPSysAirFieldModifier::SetDirection(const NiPoint3& kDirection) {
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();
    if (m_kUnitDirection == DAT_145c08da0) {
        m_kUnitDirection = DAT_1438487a0;
    }
}
}   // namespace f4m_141c69a40

// @f4 0x141c69e00
namespace f4m_141c69e00 {
extern float DAT_142c48d60;

struct FloatTarget
{
    char pad00[0x84];
    float value;
};

struct Controller
{
    char pad00[0x58];
    FloatTarget* target;
};

// src: PC_PDB_2019 0x141c69e00
void FUN_141c69e00(Controller* self, float fValue)
{
    self->target->value = (fValue < 0.0f) ? 0.0f : ((fValue > DAT_142c48d60) ? DAT_142c48d60 : fValue);
}
}   // namespace f4m_141c69e00
