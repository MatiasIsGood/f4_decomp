// src/f4staging/f4blk_1429a0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429af720
namespace f4m_1429af720 {
// src: PC_PDB_2019 0x1429af720: fBodyMorphWeaponAdjustMult. One definition, two functions: its dynamic initializer 0x1429af720 and its atexit
// destructor 0x142b59ae0.
SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);
}   // namespace f4m_1429af720
