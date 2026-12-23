// src/f4staging/f4blk_142a10000_1_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a11300
namespace f4m_142a11300 {
// src: PC_PDB_2019 0x142a11300: fCombatTargetSelectorRecentLOSTimeLimit. One definition, two functions: its dynamic initializer 0x142a11300 and its atexit
// destructor 0x142b902d0.
SettingT<GameSettingCollection> fCombatTargetSelectorRecentLOSTimeLimit("fCombatTargetSelectorRecentLOSTimeLimit", 2.0f);
}   // namespace f4m_142a11300
