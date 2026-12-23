// src/f4staging/f4blk_1429d0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429deb00
namespace f4m_1429deb00 {
// src: PC_PDB_2019 0x1429deb00: fAIRangeSideSwitchCooldown. One definition, two functions: its dynamic initializer 0x1429deb00 and its atexit
// destructor 0x142b732d0.
SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown("fAIRangeSideSwitchCooldown", 5.0f);
}   // namespace f4m_1429deb00
