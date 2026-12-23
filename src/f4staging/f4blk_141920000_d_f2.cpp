// src/f4staging/f4blk_141920000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14192d1c0
namespace f4m_14192d1c0 {
struct Range_14192d1c0
{
    uint8_t unk00[0x64];
    float low;   
    float high;  
};

bool* FUN_14192d1c0(Range_14192d1c0* range, bool* result)
{
    float low = range->low;
    if (low > 0.0f && low <= range->high)
        *result = true;
    else
        *result = false;
    return result;
}
}   // namespace f4m_14192d1c0

// @f4 0x14192d500
namespace f4m_14192d500 {
// src: PC_PDB_2019 0x14192d500

class hkpBallAndSocketConstraintData
{
public:
    virtual void setMaximumLinearImpulse(float maxLinearImpulse);

private:
    // The constraint's data block is not described by the shared headers; the
    // impulse limit and the flag saying whether it is a real limit sit here.
    unsigned char m_data[0x4c];
    float m_maxLinearImpulse;
    unsigned char m_state[0xd];
    bool m_maxLinearImpulseSet;
};

void hkpBallAndSocketConstraintData::setMaximumLinearImpulse(float maxLinearImpulse)
{
    m_maxLinearImpulse = maxLinearImpulse;
    m_maxLinearImpulseSet = maxLinearImpulse < 3.40282e38f;
}
}   // namespace f4m_14192d500

// @f4 0x14192d5f0
namespace f4m_14192d5f0 {
extern float DAT_142cbf224;

struct ConstraintData {
    unsigned char pad00[0x68];  // +0x00 .. +0x67
    float m_sentinel;           // +0x68
};

struct RuntimeInfo {
    unsigned int size;     // +0x00
    unsigned int padding;  // +0x04
};

// src: PC_PDB_2019 0x14192d5f0
void FUN_14192d5f0(const ConstraintData* self, bool wantRuntime, RuntimeInfo* infoOut)
{
    if (wantRuntime || DAT_142cbf224 != self->m_sentinel) {
        infoOut->padding = 3;
        infoOut->size = 0x18;
    } else {
        infoOut->size = 0;
        infoOut->padding = 0;
    }
}
}   // namespace f4m_14192d5f0
