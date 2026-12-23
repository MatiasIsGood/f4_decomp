// src/f4staging/f4blk_1401a0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401aaf60
namespace f4m_1401aaf60 {
extern "C" float __cdecl ceilf(float value);

// src: PC_PDB_2019 0x1401aaf60
float ceil(float value)
{
    return ceilf(value);
}
}   // namespace f4m_1401aaf60
