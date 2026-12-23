// src/f4staging/f4blk_142a80000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a81180
namespace f4m_142a81180 {
// src: PC_PDB_2019 0x142a81180: fPowerArmorEnvironmentalRadsMultiplier. One definition, two functions: its dynamic initializer 0x142a81180 and its atexit
// destructor 0x142bcae40.
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);
}   // namespace f4m_142a81180

// @f4 0x142a817d0
namespace f4m_142a817d0 {
// src: PC_PDB_2019 0x142a817d0: fMaxSubtitleWidth. One definition, two functions: its dynamic initializer 0x142a817d0 and its atexit
// destructor 0x142bcb160.
SettingT<INISettingCollection> fMaxSubtitleWidth("fMaxSubtitleWidth:Interface", 1000.0f);
}   // namespace f4m_142a817d0
