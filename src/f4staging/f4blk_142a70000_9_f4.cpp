// src/f4staging/f4blk_142a70000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a79750
namespace f4m_142a79750 {
// src: PC_PDB_2019 0x142a79750: fCrosshairAlphaPercent. One definition, two functions: its dynamic initializer 0x142a79750 and its atexit
// destructor 0x142bc8750.
SettingT<INISettingCollection> fCrosshairAlphaPercent("fCrosshairAlphaPercent:Interface", 100.0f);
}   // namespace f4m_142a79750

// @f4 0x142a79a10
namespace f4m_142a79a10 {
// src: PC_PDB_2019 0x142a79a10: uDirectionalHitIndicatorLifespan. One definition, two functions: its dynamic initializer 0x142a79a10 and its atexit
// destructor 0x142bc8830.
SettingT<GameSettingCollection> uDirectionalHitIndicatorLifespan("uDirectionalHitIndicatorLifespan", 1000u);
}   // namespace f4m_142a79a10

// @f4 0x142a79cc0
namespace f4m_142a79cc0 {
// src: PC_PDB_2019 0x142a79cc0: uHUDMessageThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142a79cc0 and its atexit
// destructor 0x142bc89b0.
SettingT<INISettingCollection> uHUDMessageThrottleTimeMS("uHUDMessageThrottleTimeMS:Interface", 5000u);
}   // namespace f4m_142a79cc0

// @f4 0x142a79e30
namespace f4m_142a79e30 {
// src: PC_PDB_2019 0x142a79e30: bWrapLevelPercentBetween. One definition, two functions: its dynamic initializer 0x142a79e30 and its atexit
// destructor 0x142bc8a80.
SettingT<INISettingCollection> bWrapLevelPercentBetween("bWrapLevelPercentBetween:Interface", true);
}   // namespace f4m_142a79e30
