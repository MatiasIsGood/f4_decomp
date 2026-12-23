// src/f4staging/f4blk_142a00000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a08230
namespace f4m_142a08230 {
// src: PC_PDB_2019 0x142a08230: fCombatRangedBowAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x142a08230 and its atexit
// destructor 0x142b8b010.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonus("fCombatRangedBowAttackChanceLastAttackBonus", 0.5f);
}   // namespace f4m_142a08230

// @f4 0x142a08540
namespace f4m_142a08540 {
// src: PC_PDB_2019 0x142a08540: fCombatRangedBowAttackHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a08540 and its atexit
// destructor 0x142b8b1d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMinDistance("fCombatRangedBowAttackHoldTimeMinDistance", 256.0f);
}   // namespace f4m_142a08540

// @f4 0x142a08700
namespace f4m_142a08700 {
// src: PC_PDB_2019 0x142a08700: fCombatRangedGrenadeExplosionRadiusPower. One definition, two functions: its dynamic initializer 0x142a08700 and its atexit
// destructor 0x142b8b2d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeExplosionRadiusPower("fCombatRangedGrenadeExplosionRadiusPower", 0.25f);
}   // namespace f4m_142a08700

// @f4 0x142a08f50
namespace f4m_142a08f50 {
// src: PC_PDB_2019 0x142a08f50: fCombatRangedGrenadeThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a08f50 and its atexit
// destructor 0x142b8b790.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMin("fCombatRangedGrenadeThrowChanceMultTimeMin", 7.5f);
}   // namespace f4m_142a08f50
