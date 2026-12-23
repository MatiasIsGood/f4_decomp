// src/f4staging/f4blk_142a70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a7fa40
namespace f4m_142a7fa40 {
// src: PC_PDB_2019 0x142a7fa40: bShowPowerArmorCompassMarker. One definition, two functions: its dynamic initializer 0x142a7fa40 and its atexit
// destructor 0x142bca170.
SettingT<INISettingCollection> bShowPowerArmorCompassMarker("bShowPowerArmorCompassMarker:Interface", false);
}   // namespace f4m_142a7fa40

// @f4 0x142a7faa0
namespace f4m_142a7faa0 {
// src: PC_PDB_2019 0x142a7faa0: bShowQuickLoadingMessage. One definition, two functions: its dynamic initializer 0x142a7faa0 and its atexit
// destructor 0x142bca1b0.
SettingT<INISettingCollection> bShowQuickLoadingMessage("bShowQuickLoadingMessage:Interface", false);
}   // namespace f4m_142a7faa0

// @f4 0x142a7fb80
namespace f4m_142a7fb80 {
// src: PC_PDB_2019 0x142a7fb80: iSurvivalBumpDownMessageDelayCount. One definition, two functions: its dynamic initializer 0x142a7fb80 and its atexit
// destructor 0x142bca1f0.
SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount("iSurvivalBumpDownMessageDelayCount:Interface", 5);
}   // namespace f4m_142a7fb80

// @f4 0x142a7fbe0
namespace f4m_142a7fbe0 {
// src: PC_PDB_2019 0x142a7fbe0: uSaveLoadMessageMinDuration. One definition, two functions: its dynamic initializer 0x142a7fbe0 and its atexit
// destructor 0x142bca230.
SettingT<INISettingCollection> uSaveLoadMessageMinDuration("uSaveLoadMessageMinDuration:Interface", 1500u);
}   // namespace f4m_142a7fbe0

// @f4 0x142a7fde0
namespace f4m_142a7fde0 {
// src: PC_PDB_2019 0x142a7fde0: bCanPlayAnotherSoundIfAlreadyDisplaying. One definition, two functions: its dynamic initializer 0x142a7fde0 and its atexit
// destructor 0x142bca380.
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
}   // namespace f4m_142a7fde0

// @f4 0x142a7ff20
namespace f4m_142a7ff20 {
// src: PC_PDB_2019 0x142a7ff20: uDelayBeforePlayingXPSoundMS. One definition, two functions: its dynamic initializer 0x142a7ff20 and its atexit
// destructor 0x142bca440.
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);
}   // namespace f4m_142a7ff20

// @f4 0x142a7ff80
namespace f4m_142a7ff80 {
// src: PC_PDB_2019 0x142a7ff80: uDelayBetweenLastObjectiveAndQuestCompleteOrFailed. One definition, two functions: its dynamic initializer 0x142a7ff80 and its atexit
// destructor 0x142bca480.
SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface", 1000u);
}   // namespace f4m_142a7ff80

// @f4 0x142a7ffe0
namespace f4m_142a7ffe0 {
// src: PC_PDB_2019 0x142a7ffe0: uLocationTextDisplayTime. One definition, two functions: its dynamic initializer 0x142a7ffe0 and its atexit
// destructor 0x142bca4c0.
SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
}   // namespace f4m_142a7ffe0
