// src/f4staging/f4blk_142a10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a12b80
namespace f4m_142a12b80 {
// src: PC_PDB_2019 0x142a12b80: fCombatThreatExplosionMinimumRadius. One definition, two functions: its dynamic initializer 0x142a12b80 and its atexit
// destructor 0x142b910d0.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumRadius("fCombatThreatExplosionMinimumRadius", 32.0f);
}   // namespace f4m_142a12b80

// @f4 0x142a12bf0
namespace f4m_142a12bf0 {
// src: PC_PDB_2019 0x142a12bf0: fCombatThreatExplosiveObjectThreatTime. One definition, two functions: its dynamic initializer 0x142a12bf0 and its atexit
// destructor 0x142b91110.
SettingT<GameSettingCollection> fCombatThreatExplosiveObjectThreatTime("fCombatThreatExplosiveObjectThreatTime", 3.0f);
}   // namespace f4m_142a12bf0

// @f4 0x142a12c60
namespace f4m_142a12c60 {
// src: PC_PDB_2019 0x142a12c60: fCombatThreatGrenadeStartTime. One definition, two functions: its dynamic initializer 0x142a12c60 and its atexit
// destructor 0x142b91150.
SettingT<GameSettingCollection> fCombatThreatGrenadeStartTime("fCombatThreatGrenadeStartTime", 0.5f);
}   // namespace f4m_142a12c60

// @f4 0x142a12cd0
namespace f4m_142a12cd0 {
// src: PC_PDB_2019 0x142a12cd0: fCombatThreatLOFExpireTime. One definition, two functions: its dynamic initializer 0x142a12cd0 and its atexit
// destructor 0x142b91190.
SettingT<GameSettingCollection> fCombatThreatLOFExpireTime("fCombatThreatLOFExpireTime", 0.25f);
}   // namespace f4m_142a12cd0

// @f4 0x142a12db0
namespace f4m_142a12db0 {
// src: PC_PDB_2019 0x142a12db0: fCombatThreatLOFSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a12db0 and its atexit
// destructor 0x142b91210.
SettingT<GameSettingCollection> fCombatThreatLOFSpeedThreshold("fCombatThreatLOFSpeedThreshold", 2500.0f);
}   // namespace f4m_142a12db0

// @f4 0x142a12e20
namespace f4m_142a12e20 {
// src: PC_PDB_2019 0x142a12e20: fCombatThreatMeleeExpireTime. One definition, two functions: its dynamic initializer 0x142a12e20 and its atexit
// destructor 0x142b91250.
SettingT<GameSettingCollection> fCombatThreatMeleeExpireTime("fCombatThreatMeleeExpireTime", 0.5f);
}   // namespace f4m_142a12e20

// @f4 0x142a12e90
namespace f4m_142a12e90 {
// src: PC_PDB_2019 0x142a12e90: fCombatThreatMineEndTime. One definition, two functions: its dynamic initializer 0x142a12e90 and its atexit
// destructor 0x142b91290.
SettingT<GameSettingCollection> fCombatThreatMineEndTime("fCombatThreatMineEndTime", 3.0f);
}   // namespace f4m_142a12e90

// @f4 0x142a12fe0
namespace f4m_142a12fe0 {
// src: PC_PDB_2019 0x142a12fe0: fCombatThreatProjectileCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12fe0 and its atexit
// destructor 0x142b91350.
SettingT<GameSettingCollection> fCombatThreatProjectileCacheVelocityTime("fCombatThreatProjectileCacheVelocityTime", 0.1f);
}   // namespace f4m_142a12fe0
