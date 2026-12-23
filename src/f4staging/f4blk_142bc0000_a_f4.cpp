// src/f4staging/f4blk_142bc0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bca170
namespace f4m_142bca170 {
// src: PC_PDB_2019 0x142a7fa40: bShowPowerArmorCompassMarker. One definition, two functions: its dynamic initializer 0x142a7fa40 and its atexit
// destructor 0x142bca170.
SettingT<INISettingCollection> bShowPowerArmorCompassMarker("bShowPowerArmorCompassMarker:Interface", false);
}   // namespace f4m_142bca170

// @f4 0x142bca1b0
namespace f4m_142bca1b0 {
// src: PC_PDB_2019 0x142a7faa0: bShowQuickLoadingMessage. One definition, two functions: its dynamic initializer 0x142a7faa0 and its atexit
// destructor 0x142bca1b0.
SettingT<INISettingCollection> bShowQuickLoadingMessage("bShowQuickLoadingMessage:Interface", false);
}   // namespace f4m_142bca1b0

// @f4 0x142bca1f0
namespace f4m_142bca1f0 {
// src: PC_PDB_2019 0x142a7fb80: iSurvivalBumpDownMessageDelayCount. One definition, two functions: its dynamic initializer 0x142a7fb80 and its atexit
// destructor 0x142bca1f0.
SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount("iSurvivalBumpDownMessageDelayCount:Interface", 5);
}   // namespace f4m_142bca1f0

// @f4 0x142bca230
namespace f4m_142bca230 {
// src: PC_PDB_2019 0x142a7fbe0: uSaveLoadMessageMinDuration. One definition, two functions: its dynamic initializer 0x142a7fbe0 and its atexit
// destructor 0x142bca230.
SettingT<INISettingCollection> uSaveLoadMessageMinDuration("uSaveLoadMessageMinDuration:Interface", 1500u);
}   // namespace f4m_142bca230

// @f4 0x142bca380
namespace f4m_142bca380 {
// src: PC_PDB_2019 0x142a7fde0: bCanPlayAnotherSoundIfAlreadyDisplaying. One definition, two functions: its dynamic initializer 0x142a7fde0 and its atexit
// destructor 0x142bca380.
SettingT<INISettingCollection> bCanPlayAnotherSoundIfAlreadyDisplaying("bCanPlayAnotherSoundIfAlreadyDisplaying:Interface", false);
}   // namespace f4m_142bca380

// @f4 0x142bca3c0
namespace f4m_142bca3c0 {
// src: PC_PDB_2019 0x142a7fe40: fQuestFadePerSecond. One definition, two functions: its dynamic initializer 0x142a7fe40 and its atexit
// destructor 0x142bca3c0.
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);
}   // namespace f4m_142bca3c0

// @f4 0x142bca400
namespace f4m_142bca400 {
// src: PC_PDB_2019 0x142a7feb0: fXPAnimSpeed. One definition, two functions: its dynamic initializer 0x142a7feb0 and its atexit
// destructor 0x142bca400.
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);
}   // namespace f4m_142bca400

// @f4 0x142bca440
namespace f4m_142bca440 {
// src: PC_PDB_2019 0x142a7ff20: uDelayBeforePlayingXPSoundMS. One definition, two functions: its dynamic initializer 0x142a7ff20 and its atexit
// destructor 0x142bca440.
SettingT<INISettingCollection> uDelayBeforePlayingXPSoundMS("uDelayBeforePlayingXPSoundMS:Interface", 317u);
}   // namespace f4m_142bca440

// @f4 0x142bca480
namespace f4m_142bca480 {
// src: PC_PDB_2019 0x142a7ff80: uDelayBetweenLastObjectiveAndQuestCompleteOrFailed. One definition, two functions: its dynamic initializer 0x142a7ff80 and its atexit
// destructor 0x142bca480.
SettingT<INISettingCollection> uDelayBetweenLastObjectiveAndQuestCompleteOrFailed("uDelayBetweenLastObjectiveAndQuestCompleteOrFailed:Interface", 1000u);
}   // namespace f4m_142bca480

// @f4 0x142bca4c0
namespace f4m_142bca4c0 {
// src: PC_PDB_2019 0x142a7ffe0: uLocationTextDisplayTime. One definition, two functions: its dynamic initializer 0x142a7ffe0 and its atexit
// destructor 0x142bca4c0.
SettingT<INISettingCollection> uLocationTextDisplayTime("uLocationTextDisplayTime:Interface", 4000u);
}   // namespace f4m_142bca4c0

// @f4 0x142bca500
namespace f4m_142bca500 {
// src: PC_PDB_2019 0x142a80040: uNotificationPostDisplayCooldown. One definition, two functions: its dynamic initializer 0x142a80040 and its atexit
// destructor 0x142bca500.
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
}   // namespace f4m_142bca500

// @f4 0x142bca540
namespace f4m_142bca540 {
// src: PC_PDB_2019 0x142a800a0: uNotificationSyncedXPStartDelayMS. One definition, two functions: its dynamic initializer 0x142a800a0 and its atexit
// destructor 0x142bca540.
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
}   // namespace f4m_142bca540

// @f4 0x142bca580
namespace f4m_142bca580 {
// src: PC_PDB_2019 0x142a80100: uObjectiveVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a80100 and its atexit
// destructor 0x142bca580.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
}   // namespace f4m_142bca580

// @f4 0x142bca5c0
namespace f4m_142bca5c0 {
// src: PC_PDB_2019 0x142a80160: uObjectiveVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80160 and its atexit
// destructor 0x142bca5c0.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
}   // namespace f4m_142bca5c0

// @f4 0x142bca600
namespace f4m_142bca600 {
// src: PC_PDB_2019 0x142a801c0: uQuestVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a801c0 and its atexit
// destructor 0x142bca600.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
}   // namespace f4m_142bca600

// @f4 0x142bca640
namespace f4m_142bca640 {
// src: PC_PDB_2019 0x142a80220: uQuestVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80220 and its atexit
// destructor 0x142bca640.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
}   // namespace f4m_142bca640

// @f4 0x142bca680
namespace f4m_142bca680 {
// src: PC_PDB_2019 0x142a80280: uXPCooldownTimer. One definition, two functions: its dynamic initializer 0x142a80280 and its atexit
// destructor 0x142bca680.
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
}   // namespace f4m_142bca680

// @f4 0x142bca6c0
namespace f4m_142bca6c0 {
// src: PC_PDB_2019 0x142a802e0: uXPLevelUpDelay. One definition, two functions: its dynamic initializer 0x142a802e0 and its atexit
// destructor 0x142bca6c0.
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
}   // namespace f4m_142bca6c0

// @f4 0x142bca700
namespace f4m_142bca700 {
// src: PC_PDB_2019 0x142a80340: uXPNormalDelay. One definition, two functions: its dynamic initializer 0x142a80340 and its atexit
// destructor 0x142bca700.
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
}   // namespace f4m_142bca700

// @f4 0x142bca740
namespace f4m_142bca740 {
// src: PC_PDB_2019 0x142a803a0: uXPSoundCooldownTimer. One definition, two functions: its dynamic initializer 0x142a803a0 and its atexit
// destructor 0x142bca740.
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
}   // namespace f4m_142bca740

// @f4 0x142bcaa50
namespace f4m_142bcaa50 {
// src: PC_PDB_2019 0x142a80940: bAutoSizeQuickContainer. One definition, two functions: its dynamic initializer 0x142a80940 and its atexit
// destructor 0x142bcaa50.
SettingT<INISettingCollection> bAutoSizeQuickContainer("bAutoSizeQuickContainer:Interface", false);
}   // namespace f4m_142bcaa50

// @f4 0x142bcabf0
namespace f4m_142bcabf0 {
// src: PC_PDB_2019 0x142a80d30: uQCInventorySortThreshold. One definition, two functions: its dynamic initializer 0x142a80d30 and its atexit
// destructor 0x142bcabf0.
SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);
}   // namespace f4m_142bcabf0

// @f4 0x142bcacc0
namespace f4m_142bcacc0 {
// src: PC_PDB_2019 0x142a80ee0: uRadCounterFadeInDurationMS. One definition, two functions: its dynamic initializer 0x142a80ee0 and its atexit
// destructor 0x142bcacc0.
SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
}   // namespace f4m_142bcacc0

// @f4 0x142bcad00
namespace f4m_142bcad00 {
// src: PC_PDB_2019 0x142a80f40: uRadCounterFadeOutDurationMS. One definition, two functions: its dynamic initializer 0x142a80f40 and its atexit
// destructor 0x142bcad00.
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);
}   // namespace f4m_142bcad00

// @f4 0x142bcae00
namespace f4m_142bcae00 {
// src: PC_PDB_2019 0x142a810e0: bAccumulateInstantDamage. One definition, two functions: its dynamic initializer 0x142a810e0 and its atexit
// destructor 0x142bcae00.
SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
}   // namespace f4m_142bcae00

// @f4 0x142bcae40
namespace f4m_142bcae40 {
// src: PC_PDB_2019 0x142a81180: fPowerArmorEnvironmentalRadsMultiplier. One definition, two functions: its dynamic initializer 0x142a81180 and its atexit
// destructor 0x142bcae40.
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);
}   // namespace f4m_142bcae40

// @f4 0x142bcae80
namespace f4m_142bcae80 {
// src: PC_PDB_2019 0x142a81230: uInstantRadiationDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a81230 and its atexit
// destructor 0x142bcae80.
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
}   // namespace f4m_142bcae80

// @f4 0x142bcaec0
namespace f4m_142bcaec0 {
// src: PC_PDB_2019 0x142a81290: uRadRadiationSoundFadeMS. One definition, two functions: its dynamic initializer 0x142a81290 and its atexit
// destructor 0x142bcaec0.
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
}   // namespace f4m_142bcaec0

// @f4 0x142bcaf00
namespace f4m_142bcaf00 {
// src: PC_PDB_2019 0x142a812f0: uRadWarningDisplayTimeMS. One definition, two functions: its dynamic initializer 0x142a812f0 and its atexit
// destructor 0x142bcaf00.
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
}   // namespace f4m_142bcaf00

// @f4 0x142bcaf40
namespace f4m_142bcaf40 {
// src: PC_PDB_2019 0x142a81350: uRadiationSoundDurationMS. One definition, two functions: its dynamic initializer 0x142a81350 and its atexit
// destructor 0x142bcaf40.
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
}   // namespace f4m_142bcaf40
