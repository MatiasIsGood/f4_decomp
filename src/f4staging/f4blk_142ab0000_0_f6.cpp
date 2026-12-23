// src/f4staging/f4blk_142ab0000_0_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab0470
namespace f4m_142ab0470 {
// src: PC_PDB_2019 0x142ab0470: bForceFirstPersonLerpGraph_G. One definition, two functions: its dynamic initializer 0x142ab0470 and its atexit
// destructor 0x142be5a20.
SettingT<INISettingCollection> bForceFirstPersonLerpGraph_G("bForceFirstPersonLerpGraph:Controls", false);
}   // namespace f4m_142ab0470

// @f4 0x142ab04d0
namespace f4m_142ab04d0 {
// src: PC_PDB_2019 0x142ab04d0: bGamePadRumble_G. One definition, two functions: its dynamic initializer 0x142ab04d0 and its atexit
// destructor 0x142be5a60.
SettingT<INIPrefSettingCollection> bGamePadRumble_G("bGamePadRumble:Controls", true);
}   // namespace f4m_142ab04d0

// @f4 0x142ab0530
namespace f4m_142ab0530 {
// src: PC_PDB_2019 0x142ab0530: bInvertYValues_G. One definition, two functions: its dynamic initializer 0x142ab0530 and its atexit
// destructor 0x142be5aa0.
SettingT<INIPrefSettingCollection> bInvertYValues_G("bInvertYValues:Controls", false);
}   // namespace f4m_142ab0530

// @f4 0x142ab0600
namespace f4m_142ab0600 {
// src: PC_PDB_2019 0x142ab0600: fAttackQueueThresholdSec. One definition, two functions: its dynamic initializer 0x142ab0600 and its atexit
// destructor 0x142be5c10.
SettingT<INISettingCollection> fAttackQueueThresholdSec("fAttackQueueThresholdSec:Controls", 0.1667f);
}   // namespace f4m_142ab0600
