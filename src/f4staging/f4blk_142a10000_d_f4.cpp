// src/f4staging/f4blk_142a10000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1d050
namespace f4m_142a1d050 {
// src: PC_PDB_2019 0x142a1d050: fDamageWeaponMult. One definition, two functions: its dynamic initializer 0x142a1d050 and its atexit
// destructor 0x142b96db0.
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);
}   // namespace f4m_142a1d050

// @f4 0x142a1d130
namespace f4m_142a1d130 {
// src: PC_PDB_2019 0x142a1d130: fDangerousObjectExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d130 and its atexit
// destructor 0x142b96e30.
SettingT<GameSettingCollection> fDangerousObjectExplosionRadius("fDangerousObjectExplosionRadius", 100.0f);
}   // namespace f4m_142a1d130

// @f4 0x142a1d1a0
namespace f4m_142a1d1a0 {
// src: PC_PDB_2019 0x142a1d1a0: fDangerousProjectileExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d1a0 and its atexit
// destructor 0x142b96e70.
SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage("fDangerousProjectileExplosionDamage", 5.0f);
}   // namespace f4m_142a1d1a0

// @f4 0x142a1d210
namespace f4m_142a1d210 {
// src: PC_PDB_2019 0x142a1d210: fDangerousProjectileExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d210 and its atexit
// destructor 0x142b96eb0.
SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius("fDangerousProjectileExplosionRadius", 30.0f);
}   // namespace f4m_142a1d210

// @f4 0x142a1d590
namespace f4m_142a1d590 {
// src: PC_PDB_2019 0x142a1d590: fDeathForceRangedDamageMin. One definition, two functions: its dynamic initializer 0x142a1d590 and its atexit
// destructor 0x142b970b0.
SettingT<GameSettingCollection> fDeathForceRangedDamageMin("fDeathForceRangedDamageMin", 0.1f);
}   // namespace f4m_142a1d590

// @f4 0x142a1d8a0
namespace f4m_142a1d8a0 {
// src: PC_PDB_2019 0x142a1d8a0: fDispMeleeRoFHitsPerFile. One definition, two functions: its dynamic initializer 0x142a1d8a0 and its atexit
// destructor 0x142b97270.
SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile("fDispMeleeRoFHitsPerFile", 5.0f);
}   // namespace f4m_142a1d8a0

// @f4 0x142a1d980
namespace f4m_142a1d980 {
// src: PC_PDB_2019 0x142a1d980: fDispRangeMinRangeMult. One definition, two functions: its dynamic initializer 0x142a1d980 and its atexit
// destructor 0x142b972f0.
SettingT<GameSettingCollection> fDispRangeMinRangeMult("fDispRangeMinRangeMult", 0.0468f);
}   // namespace f4m_142a1d980

// @f4 0x142a1d9f0
namespace f4m_142a1d9f0 {
// src: PC_PDB_2019 0x142a1d9f0: fDispRoFMaxShotsPerSecond. One definition, two functions: its dynamic initializer 0x142a1d9f0 and its atexit
// destructor 0x142b97330.
SettingT<GameSettingCollection> fDispRoFMaxShotsPerSecond("fDispRoFMaxShotsPerSecond", 10.0f);
}   // namespace f4m_142a1d9f0

// @f4 0x142a1da60
namespace f4m_142a1da60 {
// src: PC_PDB_2019 0x142a1da60: fDispRoFMult. One definition, two functions: its dynamic initializer 0x142a1da60 and its atexit
// destructor 0x142b97370.
SettingT<GameSettingCollection> fDispRoFMult("fDispRoFMult", 10.0f);
}   // namespace f4m_142a1da60

// @f4 0x142a1dad0
namespace f4m_142a1dad0 {
// src: PC_PDB_2019 0x142a1dad0: fDispRoFShotsPerFile. One definition, two functions: its dynamic initializer 0x142a1dad0 and its atexit
// destructor 0x142b973b0.
SettingT<GameSettingCollection> fDispRoFShotsPerFile("fDispRoFShotsPerFile", 20.0f);
}   // namespace f4m_142a1dad0

// @f4 0x142a1db40
namespace f4m_142a1db40 {
// src: PC_PDB_2019 0x142a1db40: fEmbeddedWeaponSwitchChance. One definition, two functions: its dynamic initializer 0x142a1db40 and its atexit
// destructor 0x142b973f0.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchChance("fEmbeddedWeaponSwitchChance", 0.5f);
}   // namespace f4m_142a1db40

// @f4 0x142a1dbb0
namespace f4m_142a1dbb0 {
// src: PC_PDB_2019 0x142a1dbb0: fEmbeddedWeaponSwitchTime. One definition, two functions: its dynamic initializer 0x142a1dbb0 and its atexit
// destructor 0x142b97430.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchTime("fEmbeddedWeaponSwitchTime", 5.0f);
}   // namespace f4m_142a1dbb0

// @f4 0x142a1dc20
namespace f4m_142a1dc20 {
// src: PC_PDB_2019 0x142a1dc20: fEnemyHealthBarTimer. One definition, two functions: its dynamic initializer 0x142a1dc20 and its atexit
// destructor 0x142b97470.
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 5.5f);
}   // namespace f4m_142a1dc20

// @f4 0x142a1dc90
namespace f4m_142a1dc90 {
// src: PC_PDB_2019 0x142a1dc90: fEnergyArmorBase. One definition, two functions: its dynamic initializer 0x142a1dc90 and its atexit
// destructor 0x142b974b0.
SettingT<GameSettingCollection> fEnergyArmorBase("fEnergyArmorBase", 0.0f);
}   // namespace f4m_142a1dc90

// @f4 0x142a1dd70
namespace f4m_142a1dd70 {
// src: PC_PDB_2019 0x142a1dd70: fEnergyArmorFactor. One definition, two functions: its dynamic initializer 0x142a1dd70 and its atexit
// destructor 0x142b97530.
SettingT<GameSettingCollection> fEnergyArmorFactor("fEnergyArmorFactor", 1.0f);
}   // namespace f4m_142a1dd70
