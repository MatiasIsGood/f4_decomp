// src/f4staging/f4blk_142a80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a80040
namespace f4m_142a80040 {
// src: PC_PDB_2019 0x142a80040: uNotificationPostDisplayCooldown. One definition, two functions: its dynamic initializer 0x142a80040 and its atexit
// destructor 0x142bca500.
SettingT<INISettingCollection> uNotificationPostDisplayCooldown("uNotificationPostDisplayCooldown:Interface", 2000u);
}   // namespace f4m_142a80040

// @f4 0x142a800a0
namespace f4m_142a800a0 {
// src: PC_PDB_2019 0x142a800a0: uNotificationSyncedXPStartDelayMS. One definition, two functions: its dynamic initializer 0x142a800a0 and its atexit
// destructor 0x142bca540.
SettingT<INISettingCollection> uNotificationSyncedXPStartDelayMS("uNotificationSyncedXPStartDelayMS:Interface", 1000u);
}   // namespace f4m_142a800a0

// @f4 0x142a80100
namespace f4m_142a80100 {
// src: PC_PDB_2019 0x142a80100: uObjectiveVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a80100 and its atexit
// destructor 0x142bca580.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Max("uObjectiveVignetteDisplayTime_Max:Interface", 8000u);
}   // namespace f4m_142a80100

// @f4 0x142a80160
namespace f4m_142a80160 {
// src: PC_PDB_2019 0x142a80160: uObjectiveVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80160 and its atexit
// destructor 0x142bca5c0.
SettingT<INISettingCollection> uObjectiveVignetteDisplayTime_Min("uObjectiveVignetteDisplayTime_Min:Interface", 4000u);
}   // namespace f4m_142a80160

// @f4 0x142a801c0
namespace f4m_142a801c0 {
// src: PC_PDB_2019 0x142a801c0: uQuestVignetteDisplayTime_Max. One definition, two functions: its dynamic initializer 0x142a801c0 and its atexit
// destructor 0x142bca600.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Max("uQuestVignetteDisplayTime_Max:Interface", 10000u);
}   // namespace f4m_142a801c0

// @f4 0x142a80220
namespace f4m_142a80220 {
// src: PC_PDB_2019 0x142a80220: uQuestVignetteDisplayTime_Min. One definition, two functions: its dynamic initializer 0x142a80220 and its atexit
// destructor 0x142bca640.
SettingT<INISettingCollection> uQuestVignetteDisplayTime_Min("uQuestVignetteDisplayTime_Min:Interface", 6000u);
}   // namespace f4m_142a80220

// @f4 0x142a80280
namespace f4m_142a80280 {
// src: PC_PDB_2019 0x142a80280: uXPCooldownTimer. One definition, two functions: its dynamic initializer 0x142a80280 and its atexit
// destructor 0x142bca680.
SettingT<INISettingCollection> uXPCooldownTimer("uXPCooldownTimer:Interface", 250u);
}   // namespace f4m_142a80280

// @f4 0x142a802e0
namespace f4m_142a802e0 {
// src: PC_PDB_2019 0x142a802e0: uXPLevelUpDelay. One definition, two functions: its dynamic initializer 0x142a802e0 and its atexit
// destructor 0x142bca6c0.
SettingT<INISettingCollection> uXPLevelUpDelay("uXPLevelUpDelay:Interface", 5250u);
}   // namespace f4m_142a802e0

// @f4 0x142a80340
namespace f4m_142a80340 {
// src: PC_PDB_2019 0x142a80340: uXPNormalDelay. One definition, two functions: its dynamic initializer 0x142a80340 and its atexit
// destructor 0x142bca700.
SettingT<INISettingCollection> uXPNormalDelay("uXPNormalDelay:Interface", 1000u);
}   // namespace f4m_142a80340

// @f4 0x142a803a0
namespace f4m_142a803a0 {
// src: PC_PDB_2019 0x142a803a0: uXPSoundCooldownTimer. One definition, two functions: its dynamic initializer 0x142a803a0 and its atexit
// destructor 0x142bca740.
SettingT<INISettingCollection> uXPSoundCooldownTimer("uXPSoundCooldownTimer:Interface", 1000u);
}   // namespace f4m_142a803a0

// @f4 0x142a80940
namespace f4m_142a80940 {
// src: PC_PDB_2019 0x142a80940: bAutoSizeQuickContainer. One definition, two functions: its dynamic initializer 0x142a80940 and its atexit
// destructor 0x142bcaa50.
SettingT<INISettingCollection> bAutoSizeQuickContainer("bAutoSizeQuickContainer:Interface", false);
}   // namespace f4m_142a80940

// @f4 0x142a80d30
namespace f4m_142a80d30 {
// src: PC_PDB_2019 0x142a80d30: uQCInventorySortThreshold. One definition, two functions: its dynamic initializer 0x142a80d30 and its atexit
// destructor 0x142bcabf0.
SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);
}   // namespace f4m_142a80d30

// @f4 0x142a80ee0
namespace f4m_142a80ee0 {
// src: PC_PDB_2019 0x142a80ee0: uRadCounterFadeInDurationMS. One definition, two functions: its dynamic initializer 0x142a80ee0 and its atexit
// destructor 0x142bcacc0.
SettingT<INISettingCollection> uRadCounterFadeInDurationMS("uRadCounterFadeInDurationMS:Interface", 100u);
}   // namespace f4m_142a80ee0

// @f4 0x142a80f40
namespace f4m_142a80f40 {
// src: PC_PDB_2019 0x142a80f40: uRadCounterFadeOutDurationMS. One definition, two functions: its dynamic initializer 0x142a80f40 and its atexit
// destructor 0x142bcad00.
SettingT<INISettingCollection> uRadCounterFadeOutDurationMS("uRadCounterFadeOutDurationMS:Interface", 250u);
}   // namespace f4m_142a80f40
