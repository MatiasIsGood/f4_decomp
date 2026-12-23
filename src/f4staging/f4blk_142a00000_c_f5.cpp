// src/f4staging/f4blk_142a00000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0c1a0
namespace f4m_142a0c1a0 {
// src: PC_PDB_2019 0x142a0c1a0: fCombatRangedThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a0c1a0 and its atexit
// destructor 0x142b8d450.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMax("fCombatRangedThrowChanceMax", 0.1f);
}   // namespace f4m_142a0c1a0

// @f4 0x142a0cb40
namespace f4m_142a0cb40 {
// src: PC_PDB_2019 0x142a0cb40: fCombatSearchCheckDestinationDistanceMax. One definition, two functions: its dynamic initializer 0x142a0cb40 and its atexit
// destructor 0x142b8d9d0.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMax("fCombatSearchCheckDestinationDistanceMax", 384.0f);
}   // namespace f4m_142a0cb40

// @f4 0x142a0cbb0
namespace f4m_142a0cbb0 {
// src: PC_PDB_2019 0x142a0cbb0: fCombatSearchCheckDestinationDistanceMid. One definition, two functions: its dynamic initializer 0x142a0cbb0 and its atexit
// destructor 0x142b8da10.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMid("fCombatSearchCheckDestinationDistanceMid", 256.0f);
}   // namespace f4m_142a0cbb0

// @f4 0x142a0cc20
namespace f4m_142a0cc20 {
// src: PC_PDB_2019 0x142a0cc20: fCombatSearchCheckDestinationDistanceMin. One definition, two functions: its dynamic initializer 0x142a0cc20 and its atexit
// destructor 0x142b8da50.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMin("fCombatSearchCheckDestinationDistanceMin", 128.0f);
}   // namespace f4m_142a0cc20

// @f4 0x142a0cc90
namespace f4m_142a0cc90 {
// src: PC_PDB_2019 0x142a0cc90: fCombatSearchCheckDestinationTime. One definition, two functions: its dynamic initializer 0x142a0cc90 and its atexit
// destructor 0x142b8da90.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationTime("fCombatSearchCheckDestinationTime", 1.0f);
}   // namespace f4m_142a0cc90

// @f4 0x142a0cde0
namespace f4m_142a0cde0 {
// src: PC_PDB_2019 0x142a0cde0: fCombatSearchCheckInterruptUpdateTime. One definition, two functions: its dynamic initializer 0x142a0cde0 and its atexit
// destructor 0x142b8db50.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptUpdateTime("fCombatSearchCheckInterruptUpdateTime", 0.5f);
}   // namespace f4m_142a0cde0
