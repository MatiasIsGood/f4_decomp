// src/f4staging/f4blk_142a50000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a5ef40
namespace f4m_142a5ef40 {
// src: PC_PDB_2019 0x142a5ef40: fStandingEnterOnlyWeightMultiplier. One definition, two functions: its dynamic initializer 0x142a5ef40 and its atexit
// destructor 0x142bbb850.
SettingT<INISettingCollection> fStandingEnterOnlyWeightMultiplier("fStandingEnterOnlyWeightMultiplier:AI", 0.5f);
}   // namespace f4m_142a5ef40
