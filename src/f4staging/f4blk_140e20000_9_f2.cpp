// src/f4staging/f4blk_140e20000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e290b0
namespace f4m_140e290b0 {
// Elapsed time since the stored start hour (+0x48), wrapping past midnight (DAT_142cb8f90 hours), scaled by
// DAT_142d305c0 over the value of global 0x3a (FUN_140152c90; value at +0x30). The current hour comes from the
// calendar in DAT_1458d0ac0 (FUN_140d1dae0). Real names unknown.

extern const float DAT_142cb8f90;   // hours per day
extern const float DAT_142d305c0;   // scale numerator

struct Global140e290b0
{
    char unk00[0x30];
    float value;   // 30
};

Global140e290b0* FUN_140152c90(uint32_t index);

struct Calendar140e290b0;
extern Calendar140e290b0* DAT_1458d0ac0;
float FUN_140d1dae0(Calendar140e290b0* calendar);

struct Timer140e290b0
{
    float GetElapsed() const;

    char unk00[0x48];
    float startHour;   // 48
};

float Timer140e290b0::GetElapsed() const
{
    Global140e290b0* global = FUN_140152c90(0x3a);
    float now = FUN_140d1dae0(DAT_1458d0ac0);
    if (now < startHour)
        now += DAT_142cb8f90;
    return (DAT_142d305c0 / global->value) * (now - startHour);
}
}   // namespace f4m_140e290b0
