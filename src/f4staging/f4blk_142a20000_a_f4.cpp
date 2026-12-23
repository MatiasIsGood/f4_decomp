// src/f4staging/f4blk_142a20000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a2a5f0
namespace f4m_142a2a5f0 {
// src: PC_PDB_2019 0x142a2a5f0: fChaseDetectionTimerSetting. One definition, two functions: its dynamic initializer 0x142a2a5f0 and its atexit
// destructor 0x142b9e9b0.
SettingT<GameSettingCollection> fChaseDetectionTimerSetting("fChaseDetectionTimerSetting", 3.0f);
}   // namespace f4m_142a2a5f0

// @f4 0x142a2a660
namespace f4m_142a2a660 {
// src: PC_PDB_2019 0x142a2a660: fClothingArmorBase. One definition, two functions: its dynamic initializer 0x142a2a660 and its atexit
// destructor 0x142b9e9f0.
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
}   // namespace f4m_142a2a660
