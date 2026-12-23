// src/f4staging/f4blk_142a10000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1f040
namespace f4m_142a1f040 {
// src: PC_PDB_2019 0x142a1f040: fGunDownCombatUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f040 and its atexit
// destructor 0x142b97ff0.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeDown("fGunDownCombatUpdateTimeDown", 0.25f);
}   // namespace f4m_142a1f040

// @f4 0x142a1f0b0
namespace f4m_142a1f0b0 {
// src: PC_PDB_2019 0x142a1f0b0: fGunDownCombatUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f0b0 and its atexit
// destructor 0x142b98030.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeUp("fGunDownCombatUpdateTimeUp", 0.05f);
}   // namespace f4m_142a1f0b0
