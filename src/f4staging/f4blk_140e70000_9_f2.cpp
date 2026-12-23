// src/f4staging/f4blk_140e70000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e79ea0
namespace f4m_140e79ea0 {
extern float DAT_145ac7a08;

struct Actor_140e79ea0
{
    char pad00[0x464];
    float value;
};

struct Holder_140e79ea0
{
    bool FUN_140e79ea0();

    char pad00[8];
    Actor_140e79ea0* actor;     // 0x08
};

bool Holder_140e79ea0::FUN_140e79ea0()
{
    if (actor)
    {
        if (actor->value - DAT_145ac7a08 <= 0.0f)
            return true;
    }
    return false;
}
}   // namespace f4m_140e79ea0
