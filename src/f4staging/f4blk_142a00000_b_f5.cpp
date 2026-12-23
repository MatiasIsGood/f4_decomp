// src/f4staging/f4blk_142a00000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0b100
namespace f4m_142a0b100 {
// src: PC_PDB_2019 0x142a0b100: fCombatRangedGunReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a0b100 and its atexit
// destructor 0x142b8cad0.
SettingT<GameSettingCollection> fCombatRangedGunReloadClipPercent("fCombatRangedGunReloadClipPercent", 0.67f);
}   // namespace f4m_142a0b100

// @f4 0x142a0b640
namespace f4m_142a0b640 {
// src: PC_PDB_2019 0x142a0b640: fCombatRangedGunSuppressionBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a0b640 and its atexit
// destructor 0x142b8cdd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMid("fCombatRangedGunSuppressionBurstFireTimeMid", 2.0f);
}   // namespace f4m_142a0b640

// @f4 0x142a0b800
namespace f4m_142a0b800 {
// src: PC_PDB_2019 0x142a0b800: fCombatRangedGunSuppressionFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0b800 and its atexit
// destructor 0x142b8ced0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMin("fCombatRangedGunSuppressionFireWaitRecoilTimeMin", 0.0f);
}   // namespace f4m_142a0b800

// @f4 0x142a0be20
namespace f4m_142a0be20 {
// src: PC_PDB_2019 0x142a0be20: fCombatRangedMovementInitialDelayTime. One definition, two functions: its dynamic initializer 0x142a0be20 and its atexit
// destructor 0x142b8d250.
SettingT<GameSettingCollection> fCombatRangedMovementInitialDelayTime("fCombatRangedMovementInitialDelayTime", 0.01f);
}   // namespace f4m_142a0be20
