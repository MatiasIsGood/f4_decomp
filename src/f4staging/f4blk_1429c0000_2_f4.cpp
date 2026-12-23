// src/f4staging/f4blk_1429c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c23e0
namespace f4m_1429c23e0 {
// src: PC_PDB_2019 0x1429c23e0: fArrowWobbleCurve. One definition, two functions: its dynamic initializer 0x1429c23e0 and its atexit
// destructor 0x142b634e0.
SettingT<GameSettingCollection> fArrowWobbleCurve("fArrowWobbleCurve", 1.0f);
}   // namespace f4m_1429c23e0

// @f4 0x1429c2450
namespace f4m_1429c2450 {
// src: PC_PDB_2019 0x1429c2450: fArrowWobbleDuration. One definition, two functions: its dynamic initializer 0x1429c2450 and its atexit
// destructor 0x142b63520.
SettingT<GameSettingCollection> fArrowWobbleDuration("fArrowWobbleDuration", 1.0f);
}   // namespace f4m_1429c2450

// @f4 0x1429c24c0
namespace f4m_1429c24c0 {
// src: PC_PDB_2019 0x1429c24c0: fArrowWobblePeriod. One definition, two functions: its dynamic initializer 0x1429c24c0 and its atexit
// destructor 0x142b63560.
SettingT<GameSettingCollection> fArrowWobblePeriod("fArrowWobblePeriod", 0.05f);
}   // namespace f4m_1429c24c0

// @f4 0x1429c2550
namespace f4m_1429c2550 {
// src: PC_PDB_2019 0x1429c2550: fDefaultRelaunchInterval. One definition, two functions: its dynamic initializer 0x1429c2550 and its atexit
// destructor 0x142b635a0.
SettingT<GameSettingCollection> fDefaultRelaunchInterval("fDefaultRelaunchInterval", 0.25f);
}   // namespace f4m_1429c2550

// @f4 0x1429c2c40
namespace f4m_1429c2c40 {
// src: PC_PDB_2019 0x1429c2c40: fHackLevelMult. One definition, two functions: its dynamic initializer 0x1429c2c40 and its atexit
// destructor 0x142b638a0.
SettingT<GameSettingCollection> fHackLevelMult("fHackLevelMult", 0.25f);
}   // namespace f4m_1429c2c40

// @f4 0x1429c2d30
namespace f4m_1429c2d30 {
// src: PC_PDB_2019 0x1429c2d30: sHackIneligible. One definition, two functions: its dynamic initializer 0x1429c2d30 and its atexit
// destructor 0x142b638e0.
SettingT<GameSettingCollection> sHackIneligible("sHackIneligible", "A %s skill of %d is required to hack this terminal.");
}   // namespace f4m_1429c2d30

// @f4 0x1429c2d90
namespace f4m_1429c2d90 {
// src: PC_PDB_2019 0x1429c2d90: sTerminalActivateText. One definition, two functions: its dynamic initializer 0x1429c2d90 and its atexit
// destructor 0x142b63920.
SettingT<GameSettingCollection> sTerminalActivateText("sTerminalActivateText", "$Use");
}   // namespace f4m_1429c2d90

// @f4 0x1429c2df0
namespace f4m_1429c2df0 {
// src: PC_PDB_2019 0x1429c2df0: sTerminalHeader. One definition, two functions: its dynamic initializer 0x1429c2df0 and its atexit
// destructor 0x142b63960.
SettingT<GameSettingCollection> sTerminalHeader("sTerminalHeader", "Welcome to ROBCO Industries");
}   // namespace f4m_1429c2df0
