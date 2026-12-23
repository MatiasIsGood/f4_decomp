// src/f4staging/f4blk_142a00000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a04410
namespace f4m_142a04410 {
// src: PC_PDB_2019 0x142a04410: fCombatMagicUsePotionWaitTime. One definition, two functions: its dynamic initializer 0x142a04410 and its atexit
// destructor 0x142b88c90.
SettingT<GameSettingCollection> fCombatMagicUsePotionWaitTime("fCombatMagicUsePotionWaitTime", 3.0f);
}   // namespace f4m_142a04410

// @f4 0x142a04480
namespace f4m_142a04480 {
// src: PC_PDB_2019 0x142a04480: fCombatMagicWardAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a04480 and its atexit
// destructor 0x142b88cd0.
SettingT<GameSettingCollection> fCombatMagicWardAttackRangeDistance("fCombatMagicWardAttackRangeDistance", 384.0f);
}   // namespace f4m_142a04480
