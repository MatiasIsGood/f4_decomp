// src/f4staging/f4blk_142a00000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a01620
namespace f4m_142a01620 {
// src: PC_PDB_2019 0x142a01620: fCombatGroupMemberKilledGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a01620 and its atexit
// destructor 0x142b87250.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMax("fCombatGroupMemberKilledGlanceTimeMax", 0.67f);
}   // namespace f4m_142a01620
