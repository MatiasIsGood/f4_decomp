// src/f4staging/f4blk_142bc0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc80b0
namespace f4m_142bc80b0 {
// src: PC_PDB_2019 0x142a78560: uAmmoCounterFadeTimeMS. One definition, two functions: its dynamic initializer 0x142a78560 and its atexit
// destructor 0x142bc80b0.
SettingT<INISettingCollection> uAmmoCounterFadeTimeMS("uAmmoCounterFadeTimeMS:Interface", 10000u);
}   // namespace f4m_142bc80b0

// @f4 0x142bc8280
namespace f4m_142bc8280 {
// src: PC_PDB_2019 0x142a789f0: bShowCompass. One definition, two functions: its dynamic initializer 0x142a789f0 and its atexit
// destructor 0x142bc8280.
SettingT<INIPrefSettingCollection> bShowCompass("bShowCompass:Interface", true);
}   // namespace f4m_142bc8280

// @f4 0x142bc8350
namespace f4m_142bc8350 {
// src: PC_PDB_2019 0x142a78c80: fCompMarkerY. One definition, two functions: its dynamic initializer 0x142a78c80 and its atexit
// destructor 0x142bc8350.
SettingT<INISettingCollection> fCompMarkerY("fCompMarkerY:Interface", -3.0f);
}   // namespace f4m_142bc8350

// @f4 0x142bc8390
namespace f4m_142bc8390 {
// src: PC_PDB_2019 0x142a78cf0: fCompassViewAngleMultiplier. One definition, two functions: its dynamic initializer 0x142a78cf0 and its atexit
// destructor 0x142bc8390.
SettingT<INISettingCollection> fCompassViewAngleMultiplier("fAestheticMaskTuningFactor:Interface", 1.15f);
}   // namespace f4m_142bc8390

// @f4 0x142bc8460
namespace f4m_142bc8460 {
// src: PC_PDB_2019 0x142a78f50: fDefaultFadePerSecond. One definition, two functions: its dynamic initializer 0x142a78f50 and its atexit
// destructor 0x142bc8460.
SettingT<INISettingCollection> fDefaultFadePerSecond("fDefaultFadePerSecond:Interface", 1000.0f);
}   // namespace f4m_142bc8460

// @f4 0x142bc8750
namespace f4m_142bc8750 {
// src: PC_PDB_2019 0x142a79750: fCrosshairAlphaPercent. One definition, two functions: its dynamic initializer 0x142a79750 and its atexit
// destructor 0x142bc8750.
SettingT<INISettingCollection> fCrosshairAlphaPercent("fCrosshairAlphaPercent:Interface", 100.0f);
}   // namespace f4m_142bc8750

// @f4 0x142bc8830
namespace f4m_142bc8830 {
// src: PC_PDB_2019 0x142a79a10: uDirectionalHitIndicatorLifespan. One definition, two functions: its dynamic initializer 0x142a79a10 and its atexit
// destructor 0x142bc8830.
SettingT<GameSettingCollection> uDirectionalHitIndicatorLifespan("uDirectionalHitIndicatorLifespan", 1000u);
}   // namespace f4m_142bc8830

// @f4 0x142bc88f0
namespace f4m_142bc88f0 {
// src: PC_PDB_2019 0x142a79b90: fSpacingBetweenStarAndSkull. One definition, two functions: its dynamic initializer 0x142a79b90 and its atexit
// destructor 0x142bc88f0.
SettingT<INISettingCollection> fSpacingBetweenStarAndSkull("fSpacingBetweenStarAndSkull:Interface", 4.0f);
}   // namespace f4m_142bc88f0

// @f4 0x142bc89b0
namespace f4m_142bc89b0 {
// src: PC_PDB_2019 0x142a79cc0: uHUDMessageThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142a79cc0 and its atexit
// destructor 0x142bc89b0.
SettingT<INISettingCollection> uHUDMessageThrottleTimeMS("uHUDMessageThrottleTimeMS:Interface", 5000u);
}   // namespace f4m_142bc89b0

// @f4 0x142bc8a80
namespace f4m_142bc8a80 {
// src: PC_PDB_2019 0x142a79e30: bWrapLevelPercentBetween. One definition, two functions: its dynamic initializer 0x142a79e30 and its atexit
// destructor 0x142bc8a80.
SettingT<INISettingCollection> bWrapLevelPercentBetween("bWrapLevelPercentBetween:Interface", true);
}   // namespace f4m_142bc8a80

// @f4 0x142bc8b50
namespace f4m_142bc8b50 {
// src: PC_PDB_2019 0x142a7a0a0: fExplosiveIndicatorEvalRange. One definition, two functions: its dynamic initializer 0x142a7a0a0 and its atexit
// destructor 0x142bc8b50.
SettingT<GameSettingCollection> fExplosiveIndicatorEvalRange("fExplosiveIndicatorEvalRange", 1024.0f);
}   // namespace f4m_142bc8b50

// @f4 0x142bc8b90
namespace f4m_142bc8b90 {
// src: PC_PDB_2019 0x142a7a110: fExplosiveIndicatorMinDamage. One definition, two functions: its dynamic initializer 0x142a7a110 and its atexit
// destructor 0x142bc8b90.
SettingT<GameSettingCollection> fExplosiveIndicatorMinDamage("fExplosiveIndicatorMinDamage", 0.0001f);
}   // namespace f4m_142bc8b90

// @f4 0x142bc8bd0
namespace f4m_142bc8bd0 {
// src: PC_PDB_2019 0x142a7a180: fExplosiveIndicatorMinTime. One definition, two functions: its dynamic initializer 0x142a7a180 and its atexit
// destructor 0x142bc8bd0.
SettingT<GameSettingCollection> fExplosiveIndicatorMinTime("fExplosiveIndicatorMinTime", 3.0f);
}   // namespace f4m_142bc8bd0

// @f4 0x142bc8c10
namespace f4m_142bc8c10 {
// src: PC_PDB_2019 0x142a7a1f0: fExplosiveIndicatorRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a7a1f0 and its atexit
// destructor 0x142bc8c10.
SettingT<GameSettingCollection> fExplosiveIndicatorRadiusBuffer("fExplosiveIndicatorRadiusBuffer", 512.0f);
}   // namespace f4m_142bc8c10

// @f4 0x142bc8cd0
namespace f4m_142bc8cd0 {
// src: PC_PDB_2019 0x142a7a3e0: uFatigueWarningDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a7a3e0 and its atexit
// destructor 0x142bc8cd0.
SettingT<INISettingCollection> uFatigueWarningDisplayDurationMS("uFatigueWarningDisplayDurationMS:Interface", 1000u);
}   // namespace f4m_142bc8cd0
