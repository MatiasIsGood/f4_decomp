// src/f4staging/f4blk_1429f0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fd9c0
namespace f4m_1429fd9c0 {
// src: PC_PDB_2019 0x1429fd9c0: fCombatEvadeMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429fd9c0 and its atexit
// destructor 0x142b84fd0.
SettingT<GameSettingCollection> fCombatEvadeMinDistanceMult("fCombatEvadeMinDistanceMult", 0.5f);
}   // namespace f4m_1429fd9c0

// @f4 0x1429fdc60
namespace f4m_1429fdc60 {
// src: PC_PDB_2019 0x1429fdc60: fCombatFallbackChanceMin. One definition, two functions: its dynamic initializer 0x1429fdc60 and its atexit
// destructor 0x142b85150.
SettingT<GameSettingCollection> fCombatFallbackChanceMin("fCombatFallbackChanceMin", 0.0f);
}   // namespace f4m_1429fdc60

// @f4 0x1429fdf00
namespace f4m_1429fdf00 {
// src: PC_PDB_2019 0x1429fdf00: fCombatFallbackWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fdf00 and its atexit
// destructor 0x142b852d0.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMin("fCombatFallbackWaitTimeMin", 0.75f);
}   // namespace f4m_1429fdf00
