// src/f4staging/f4blk_140eb0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140eb33d0
namespace f4m_140eb33d0 {
extern float DAT_142c4b1f0;

struct FUN_140eb33d0_Entry
{
    float value;
    float unk04[2];
};

// Reasoned: the indexed value (12-byte entries at 0xa64), or the default when negative.
struct FUN_140eb33d0_Object
{
    float FUN_140eb33d0(int32_t index) const;

    uint8_t             unk00[0xa64];
    FUN_140eb33d0_Entry entries[1]; // 0xa64
};

float FUN_140eb33d0_Object::FUN_140eb33d0(int32_t index) const
{
    float v = entries[index].value;
    if (v < 0.0f)
        return DAT_142c4b1f0;
    return v;
}
}   // namespace f4m_140eb33d0

// @f4 0x140eb3850
namespace f4m_140eb3850 {
extern uint8_t DAT_143796168;
extern float DAT_14372a770;
extern bool DAT_145ac7bb7;
extern float DAT_142c4b1f0;
extern float DAT_143795a00;

bool FUN_140eb3850(void* object, float value)
{
    bool enabled = DAT_143796168 != 0 && value <= DAT_14372a770;
    if (enabled != DAT_145ac7bb7)
    {
        DAT_145ac7bb7 = enabled;
        if (enabled)
            DAT_143795a00 = DAT_142c4b1f0;
    }
    return enabled;
}
}   // namespace f4m_140eb3850
