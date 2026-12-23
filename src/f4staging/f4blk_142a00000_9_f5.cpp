// src/f4staging/f4blk_142a00000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a09030
namespace f4m_142a09030 {
// src: PC_PDB_2019 0x142a09030: fCombatRangedGrenadeThrowGroupDelay. One definition, two functions: its dynamic initializer 0x142a09030 and its atexit
// destructor 0x142b8b810.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowGroupDelay("fCombatRangedGrenadeThrowGroupDelay", 5.0f);
}   // namespace f4m_142a09030

// @f4 0x142a09110
namespace f4m_142a09110 {
// src: PC_PDB_2019 0x142a09110: fCombatRangedGrenadeThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a09110 and its atexit
// destructor 0x142b8b890.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowUnreachableDelay("fCombatRangedGrenadeThrowUnreachableDelay", 2.5f);
}   // namespace f4m_142a09110

// @f4 0x142a09ce0
namespace f4m_142a09ce0 {
// src: PC_PDB_2019 0x142a09ce0: fCombatRangedGunBurstFireTimeMin. One definition, two functions: its dynamic initializer 0x142a09ce0 and its atexit
// destructor 0x142b8bf50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin("fCombatRangedGunBurstFireTimeMin", 0.67f);
}   // namespace f4m_142a09ce0
