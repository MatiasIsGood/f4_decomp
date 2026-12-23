// src/f4staging/f4blk_141920000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14192b750
namespace f4m_14192b750 {
// addr: 0x14192b750
// src: reasoned
// hkpFixedConstraintData::setMaximumLinearImpulse

extern "C" float DAT_142cbf224;

class hkpConstraintData_14192b750
{
public:
    virtual ~hkpConstraintData_14192b750();

private:
    unsigned char m_state[0x18];    // 0x08, state of the base constraint data
};

class hkpFixedConstraintData_14192b750 : public hkpConstraintData_14192b750
{
public:
    struct Atoms_14192b750
    {
        unsigned char m_state[0x94];        // 0x00
        float m_maximumLinearImpulse;       // 0x94
        unsigned char m_gap[0x0D];          // 0x98
        bool m_limitValid;                  // 0xA5
    };

    virtual void reservedSlot();
    virtual void setMaximumLinearImpulse(float maxLinearImpulse);

    Atoms_14192b750 m_atoms;                // 0x20
};

void FUN_14192b750(hkpFixedConstraintData_14192b750* self, float maxLinearImpulse)
{
    self->m_atoms.m_maximumLinearImpulse = maxLinearImpulse;
    self->m_atoms.m_limitValid = 3.40282e38f > maxLinearImpulse;
}
}   // namespace f4m_14192b750

// @f4 0x14192b870
namespace f4m_14192b870 {
extern float DAT_142cbf224;

struct Object_14192b870
{
    uint8_t unk00[0xc8];
    float value;              
};

struct Result_14192b870
{
    uint32_t unk00;
    uint32_t unk04;
};

void FUN_14192b870(Object_14192b870* object, bool flag, Result_14192b870* result)
{
    if (!flag && DAT_142cbf224 == object->value)
    {
        result->unk00 = 0;
        result->unk04 = 0;
        return;
    }

    result->unk04 = 6;
    result->unk00 = 0x30;
}
}   // namespace f4m_14192b870
