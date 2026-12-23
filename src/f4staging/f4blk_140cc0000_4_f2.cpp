// src/f4staging/f4blk_140cc0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cc44d0
namespace f4m_140cc44d0 {
float FUN_14082fa90(); // minimum
float FUN_14082faa0(); // maximum

// True when the value lies within [minimum, maximum].
bool FUN_140cc44d0(float value)
{
    return value >= FUN_14082fa90() && value <= FUN_14082faa0();
}
}   // namespace f4m_140cc44d0
