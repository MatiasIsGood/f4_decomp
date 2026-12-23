// src/f4staging/f4blk_142a00000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0e040
namespace f4m_142a0e040 {
// src: PC_PDB_2019 0x142a0e040: fCombatSearchLocationStandardScore. One definition, two functions: its dynamic initializer 0x142a0e040 and its atexit
// destructor 0x142b8e5d0.
SettingT<GameSettingCollection> fCombatSearchLocationStandardScore("fCombatSearchLocationStandardScore", 0.0f);
}   // namespace f4m_142a0e040

// @f4 0x142a0e200
namespace f4m_142a0e200 {
// src: PC_PDB_2019 0x142a0e200: fCombatSearchSightRadius. One definition, two functions: its dynamic initializer 0x142a0e200 and its atexit
// destructor 0x142b8e6d0.
SettingT<GameSettingCollection> fCombatSearchSightRadius("fCombatSearchSightRadius", 1536.0f);
}   // namespace f4m_142a0e200

// @f4 0x142a0e270
namespace f4m_142a0e270 {
// src: PC_PDB_2019 0x142a0e270: fCombatSearchStartAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e270 and its atexit
// destructor 0x142b8e710.
SettingT<GameSettingCollection> fCombatSearchStartAttackLocationTimeLimit("fCombatSearchStartAttackLocationTimeLimit", 10.0f);
}   // namespace f4m_142a0e270

// @f4 0x142a0e2e0
namespace f4m_142a0e2e0 {
// src: PC_PDB_2019 0x142a0e2e0: fCombatSearchStartDetectionEventTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e2e0 and its atexit
// destructor 0x142b8e750.
SettingT<GameSettingCollection> fCombatSearchStartDetectionEventTimeLimit("fCombatSearchStartDetectionEventTimeLimit", 5.0f);
}   // namespace f4m_142a0e2e0
