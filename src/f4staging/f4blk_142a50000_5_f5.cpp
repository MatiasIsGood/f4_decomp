// src/f4staging/f4blk_142a50000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a55000
namespace f4m_142a55000 {
// src: PC_PDB_2019 0x142a55000: fActionPointsPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a55000 and its atexit
// destructor 0x142bb7d20.
SettingT<GameSettingCollection> fActionPointsPowerAttackMult("fActionPointsPowerAttackMult", 1.5f);
}   // namespace f4m_142a55000

// @f4 0x142a55070
namespace f4m_142a55070 {
// src: PC_PDB_2019 0x142a55070: fActionPointsReload. One definition, two functions: its dynamic initializer 0x142a55070 and its atexit
// destructor 0x142bb7d60.
SettingT<GameSettingCollection> fActionPointsReload("fActionPointsReload", 10.0f);
}   // namespace f4m_142a55070

// @f4 0x142a550e0
namespace f4m_142a550e0 {
// src: PC_PDB_2019 0x142a550e0: fActionPointsRestoreRate. One definition, two functions: its dynamic initializer 0x142a550e0 and its atexit
// destructor 0x142bb7da0.
SettingT<GameSettingCollection> fActionPointsRestoreRate("fActionPointsRestoreRate", 1.0f);
}   // namespace f4m_142a550e0

// @f4 0x142a55150
namespace f4m_142a55150 {
// src: PC_PDB_2019 0x142a55150: fActionPointsRunAndGunMult. One definition, two functions: its dynamic initializer 0x142a55150 and its atexit
// destructor 0x142bb7de0.
SettingT<GameSettingCollection> fActionPointsRunAndGunMult("fActionPointsRunAndGunMult", 0.5f);
}   // namespace f4m_142a55150

// @f4 0x142a551c0
namespace f4m_142a551c0 {
// src: PC_PDB_2019 0x142a551c0: fActionPointsSwitchWeapon. One definition, two functions: its dynamic initializer 0x142a551c0 and its atexit
// destructor 0x142bb7e20.
SettingT<GameSettingCollection> fActionPointsSwitchWeapon("fActionPointsSwitchWeapon", 1.0f);
}   // namespace f4m_142a551c0

// @f4 0x142a55230
namespace f4m_142a55230 {
// src: PC_PDB_2019 0x142a55230: fActionPointsToggleWeaponDrawn. One definition, two functions: its dynamic initializer 0x142a55230 and its atexit
// destructor 0x142bb7e60.
SettingT<GameSettingCollection> fActionPointsToggleWeaponDrawn("fActionPointsToggleWeaponDrawn", 1.0f);
}   // namespace f4m_142a55230

// @f4 0x142a552a0
namespace f4m_142a552a0 {
// src: PC_PDB_2019 0x142a552a0: fActionPointsVATSMeleeMult. One definition, two functions: its dynamic initializer 0x142a552a0 and its atexit
// destructor 0x142bb7ea0.
SettingT<GameSettingCollection> fActionPointsVATSMeleeMult("fActionPointsVATSMeleeMult", 5.0f);
}   // namespace f4m_142a552a0
