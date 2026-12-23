// src/f4staging/f4blk_142a00000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0a680
namespace f4m_142a0a680 {
// src: PC_PDB_2019 0x142a0a680: fCombatRangedGunFireWaitCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a680 and its atexit
// destructor 0x142b8c4d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMax("fCombatRangedGunFireWaitCrippledMultipleTimeMax", 2.0f);
}   // namespace f4m_142a0a680

// @f4 0x142a0a920
namespace f4m_142a0a920 {
// src: PC_PDB_2019 0x142a0a920: fCombatRangedGunFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a920 and its atexit
// destructor 0x142b8c650.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax("fCombatRangedGunFireWaitRecoilTimeMax", 1.5f);
}   // namespace f4m_142a0a920

// @f4 0x142a0a990
namespace f4m_142a0a990 {
// src: PC_PDB_2019 0x142a0a990: fCombatRangedGunFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a990 and its atexit
// destructor 0x142b8c690.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin("fCombatRangedGunFireWaitRecoilTimeMin", 0.0f);
}   // namespace f4m_142a0a990

// @f4 0x142a0aca0
namespace f4m_142a0aca0 {
// src: PC_PDB_2019 0x142a0aca0: fCombatRangedGunReadyHeadingAngleMax. One definition, two functions: its dynamic initializer 0x142a0aca0 and its atexit
// destructor 0x142b8c850.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMax("fCombatRangedGunReadyHeadingAngleMax", 45.0f);
}   // namespace f4m_142a0aca0
