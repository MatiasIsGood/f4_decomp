// src/f4staging/f4blk_142b70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b71010
namespace f4m_142b71010 {
// src: PC_PDB_2019 0x1429daf00: fSecundaSpeed. One definition, two functions: its dynamic initializer 0x1429daf00 and its atexit
// destructor 0x142b71010.
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
}   // namespace f4m_142b71010

// @f4 0x142b71090
namespace f4m_142b71090 {
// src: PC_PDB_2019 0x1429dafe0: fSkyStaticFadeLength. One definition, two functions: its dynamic initializer 0x1429dafe0 and its atexit
// destructor 0x142b71090.
SettingT<INISettingCollection> fSkyStaticFadeLength("fSkyStaticFadeLength:Weather", 1000.0f);
}   // namespace f4m_142b71090

// @f4 0x142b71110
namespace f4m_142b71110 {
// src: PC_PDB_2019 0x1429db100: fUnderwaterFullDepth. One definition, two functions: its dynamic initializer 0x1429db100 and its atexit
// destructor 0x142b71110.
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1000.0f);
}   // namespace f4m_142b71110

// @f4 0x142b71150
namespace f4m_142b71150 {
// src: PC_PDB_2019 0x1429db170: fWeatherDurationMax. One definition, two functions: its dynamic initializer 0x1429db170 and its atexit
// destructor 0x142b71150.
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);
}   // namespace f4m_142b71150

// @f4 0x142b71190
namespace f4m_142b71190 {
// src: PC_PDB_2019 0x1429db1e0: fWeatherDurationMin. One definition, two functions: its dynamic initializer 0x1429db1e0 and its atexit
// destructor 0x142b71190.
SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
}   // namespace f4m_142b71190

// @f4 0x142b711d0
namespace f4m_142b711d0 {
// src: PC_PDB_2019 0x1429db250: fWeatherFlashAmbient. One definition, two functions: its dynamic initializer 0x1429db250 and its atexit
// destructor 0x142b711d0.
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);
}   // namespace f4m_142b711d0

// @f4 0x142b71210
namespace f4m_142b71210 {
// src: PC_PDB_2019 0x1429db2c0: fWeatherFlashDirectional. One definition, two functions: its dynamic initializer 0x1429db2c0 and its atexit
// destructor 0x142b71210.
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);
}   // namespace f4m_142b71210

// @f4 0x142b71250
namespace f4m_142b71250 {
// src: PC_PDB_2019 0x1429db330: fWeatherFlashDuration. One definition, two functions: its dynamic initializer 0x1429db330 and its atexit
// destructor 0x142b71250.
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
}   // namespace f4m_142b71250

// @f4 0x142b71290
namespace f4m_142b71290 {
// src: PC_PDB_2019 0x1429db3a0: fWeatherTransAccel. One definition, two functions: its dynamic initializer 0x1429db3a0 and its atexit
// destructor 0x142b71290.
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
}   // namespace f4m_142b71290

// @f4 0x142b712d0
namespace f4m_142b712d0 {
// src: PC_PDB_2019 0x1429db410: fWeatherTransMax. One definition, two functions: its dynamic initializer 0x1429db410 and its atexit
// destructor 0x142b712d0.
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 1.0f);
}   // namespace f4m_142b712d0

// @f4 0x142b71310
namespace f4m_142b71310 {
// src: PC_PDB_2019 0x1429db480: fWeatherTransMin. One definition, two functions: its dynamic initializer 0x1429db480 and its atexit
// destructor 0x142b71310.
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);
}   // namespace f4m_142b71310

// @f4 0x142b71350
namespace f4m_142b71350 {
// src: PC_PDB_2019 0x1429db4f0: fWindHighestFrequency. One definition, two functions: its dynamic initializer 0x1429db4f0 and its atexit
// destructor 0x142b71350.
SettingT<INISettingCollection> fWindHighestFrequency("fWindHighestFrequency:Weather", 4.0f);
}   // namespace f4m_142b71350

// @f4 0x142b71390
namespace f4m_142b71390 {
// src: PC_PDB_2019 0x1429db560: fWindInteriorCellSpeed. One definition, two functions: its dynamic initializer 0x1429db560 and its atexit
// destructor 0x142b71390.
SettingT<INISettingCollection> fWindInteriorCellSpeed("fWindInteriorCellSpeed:Weather", 0.1f);
}   // namespace f4m_142b71390

// @f4 0x142b713d0
namespace f4m_142b713d0 {
// src: PC_PDB_2019 0x1429db5d0: fWindInteriorCellTurbulence. One definition, two functions: its dynamic initializer 0x1429db5d0 and its atexit
// destructor 0x142b713d0.
SettingT<INISettingCollection> fWindInteriorCellTurbulence("fWindInteriorCellTurbulence:Weather", 0.1f);
}   // namespace f4m_142b713d0

// @f4 0x142b71410
namespace f4m_142b71410 {
// src: PC_PDB_2019 0x1429db640: fWindLowestFrequency. One definition, two functions: its dynamic initializer 0x1429db640 and its atexit
// destructor 0x142b71410.
SettingT<INISettingCollection> fWindLowestFrequency("fWindLowestFrequency:Weather", 0.5f);
}   // namespace f4m_142b71410

// @f4 0x142b71450
namespace f4m_142b71450 {
// src: PC_PDB_2019 0x1429db6b0: fWindSpeedHighestHighMultiplier. One definition, two functions: its dynamic initializer 0x1429db6b0 and its atexit
// destructor 0x142b71450.
SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier("fWindSpeedHighestHighMultiplier:Weather", 1.5f);
}   // namespace f4m_142b71450

// @f4 0x142b71490
namespace f4m_142b71490 {
// src: PC_PDB_2019 0x1429db720: fWindSpeedLowestLowMultiplier. One definition, two functions: its dynamic initializer 0x1429db720 and its atexit
// destructor 0x142b71490.
SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier("fWindSpeedLowestLowMultiplier:Weather", 0.0f);
}   // namespace f4m_142b71490

// @f4 0x142b714d0
namespace f4m_142b714d0 {
// src: PC_PDB_2019 0x1429db790: iMasserSize. One definition, two functions: its dynamic initializer 0x1429db790 and its atexit
// destructor 0x142b714d0.
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);
}   // namespace f4m_142b714d0

// @f4 0x142b71510
namespace f4m_142b71510 {
// src: PC_PDB_2019 0x1429db7f0: iSecundaSize. One definition, two functions: its dynamic initializer 0x1429db7f0 and its atexit
// destructor 0x142b71510.
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
}   // namespace f4m_142b71510

// @f4 0x142b715d0
namespace f4m_142b715d0 {
// src: PC_PDB_2019 0x1429db920: fStarsRotateDays. One definition, two functions: its dynamic initializer 0x1429db920 and its atexit
// destructor 0x142b715d0.
SettingT<GameSettingCollection> fStarsRotateDays("fStarsRotateDays", 4.0f);
}   // namespace f4m_142b715d0

// @f4 0x142b71610
namespace f4m_142b71610 {
// src: PC_PDB_2019 0x1429db990: fStarsRotateXAxis. One definition, two functions: its dynamic initializer 0x1429db990 and its atexit
// destructor 0x142b71610.
SettingT<GameSettingCollection> fStarsRotateXAxis("fStarsRotateXAxis", 0.0f);
}   // namespace f4m_142b71610

// @f4 0x142b71650
namespace f4m_142b71650 {
// src: PC_PDB_2019 0x1429dba00: fStarsRotateYAxis. One definition, two functions: its dynamic initializer 0x1429dba00 and its atexit
// destructor 0x142b71650.
SettingT<GameSettingCollection> fStarsRotateYAxis("fStarsRotateYAxis", 0.0f);
}   // namespace f4m_142b71650

// @f4 0x142b71690
namespace f4m_142b71690 {
// src: PC_PDB_2019 0x1429dba70: fStarsRotateZAxis. One definition, two functions: its dynamic initializer 0x1429dba70 and its atexit
// destructor 0x142b71690.
SettingT<GameSettingCollection> fStarsRotateZAxis("fStarsRotateZAxis", 1.0f);
}   // namespace f4m_142b71690

// @f4 0x142b71a50
namespace f4m_142b71a50 {
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
}   // namespace f4m_142b71a50

// @f4 0x142b71bd0
namespace f4m_142b71bd0 {
// src: PC_PDB_2019 0x1429dc2c0: fAIAcquireObjectDistance. One definition, two functions: its dynamic initializer 0x1429dc2c0 and its atexit
// destructor 0x142b71bd0.
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4000.0f);
}   // namespace f4m_142b71bd0

// @f4 0x142b71c10
namespace f4m_142b71c10 {
// src: PC_PDB_2019 0x1429dc330: fAIActivateHeight. One definition, two functions: its dynamic initializer 0x1429dc330 and its atexit
// destructor 0x142b71c10.
SettingT<GameSettingCollection> fAIActivateHeight("fAIActivateHeight", 200.0f);
}   // namespace f4m_142b71c10

// @f4 0x142b71c50
namespace f4m_142b71c50 {
// src: PC_PDB_2019 0x1429dc3a0: fAIActivateReach. One definition, two functions: its dynamic initializer 0x1429dc3a0 and its atexit
// destructor 0x142b71c50.
SettingT<GameSettingCollection> fAIActivateReach("fAIActivateReach", 300.0f);
}   // namespace f4m_142b71c50

// @f4 0x142b71c90
namespace f4m_142b71c90 {
// src: PC_PDB_2019 0x1429dc410: fAIActorPackTargetHeadTrackMod. One definition, two functions: its dynamic initializer 0x1429dc410 and its atexit
// destructor 0x142b71c90.
SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod("fAIActorPackTargetHeadTrackMod", 2.0f);
}   // namespace f4m_142b71c90

// @f4 0x142b71cd0
namespace f4m_142b71cd0 {
// src: PC_PDB_2019 0x1429dc480: fAIAimBlockedHalfCircleRadius. One definition, two functions: its dynamic initializer 0x1429dc480 and its atexit
// destructor 0x142b71cd0.
SettingT<GameSettingCollection> fAIAimBlockedHalfCircleRadius("fAIAimBlockedHalfCircleRadius", 250.0f);
}   // namespace f4m_142b71cd0

// @f4 0x142b71d10
namespace f4m_142b71d10 {
// src: PC_PDB_2019 0x1429dc4f0: fAIAimBlockedToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dc4f0 and its atexit
// destructor 0x142b71d10.
SettingT<GameSettingCollection> fAIAimBlockedToleranceDegrees("fAIAimBlockedToleranceDegrees", 10.0f);
}   // namespace f4m_142b71d10

// @f4 0x142b71d50
namespace f4m_142b71d50 {
// src: PC_PDB_2019 0x1429dc560: fAIAwareofPlayerTimer. One definition, two functions: its dynamic initializer 0x1429dc560 and its atexit
// destructor 0x142b71d50.
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 5.0f);
}   // namespace f4m_142b71d50

// @f4 0x142b71d90
namespace f4m_142b71d90 {
// src: PC_PDB_2019 0x1429dc5d0: fAIBestHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429dc5d0 and its atexit
// destructor 0x142b71d90.
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 500.0f);
}   // namespace f4m_142b71d90

// @f4 0x142b71dd0
namespace f4m_142b71dd0 {
// src: PC_PDB_2019 0x1429dc640: fAIButtonDelayOnInterrupt. One definition, two functions: its dynamic initializer 0x1429dc640 and its atexit
// destructor 0x142b71dd0.
SettingT<GameSettingCollection> fAIButtonDelayOnInterrupt("fAIButtonDelayOnInterrupt", 0.08f);
}   // namespace f4m_142b71dd0

// @f4 0x142b71e10
namespace f4m_142b71e10 {
// src: PC_PDB_2019 0x1429dc6b0: fAICallCommandDistance. One definition, two functions: its dynamic initializer 0x1429dc6b0 and its atexit
// destructor 0x142b71e10.
SettingT<GameSettingCollection> fAICallCommandDistance("fAICallCommandDistance", 1500.0f);
}   // namespace f4m_142b71e10

// @f4 0x142b71e50
namespace f4m_142b71e50 {
// src: PC_PDB_2019 0x1429dc720: fAICanInterruptGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dc720 and its atexit
// destructor 0x142b71e50.
SettingT<GameSettingCollection> fAICanInterruptGreetingTimer("fAICanInterruptGreetingTimer", 2.0f);
}   // namespace f4m_142b71e50

// @f4 0x142b71e90
namespace f4m_142b71e90 {
// src: PC_PDB_2019 0x1429dc790: fAICommentTimeWindow. One definition, two functions: its dynamic initializer 0x1429dc790 and its atexit
// destructor 0x142b71e90.
SettingT<GameSettingCollection> fAICommentTimeWindow("fAICommentTimeWindow", 1.0f);
}   // namespace f4m_142b71e90

// @f4 0x142b71ed0
namespace f4m_142b71ed0 {
// src: PC_PDB_2019 0x1429dc800: fAICommentWaitingForPlayerInput. One definition, two functions: its dynamic initializer 0x1429dc800 and its atexit
// destructor 0x142b71ed0.
SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput("fAICommentWaitingForPlayerInput", 10.0f);
}   // namespace f4m_142b71ed0

// @f4 0x142b71f10
namespace f4m_142b71f10 {
// src: PC_PDB_2019 0x1429dc870: fAIConversationExploreTime. One definition, two functions: its dynamic initializer 0x1429dc870 and its atexit
// destructor 0x142b71f10.
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
}   // namespace f4m_142b71f10

// @f4 0x142b71f50
namespace f4m_142b71f50 {
// src: PC_PDB_2019 0x1429dc8e0: fAIDefaultSpeechMult. One definition, two functions: its dynamic initializer 0x1429dc8e0 and its atexit
// destructor 0x142b71f50.
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);
}   // namespace f4m_142b71f50

// @f4 0x142b71f90
namespace f4m_142b71f90 {
// src: PC_PDB_2019 0x1429dc950: fAIDelayShowDialogueMenuonFocus. One definition, two functions: its dynamic initializer 0x1429dc950 and its atexit
// destructor 0x142b71f90.
SettingT<GameSettingCollection> fAIDelayShowDialogueMenuonFocus("fAIDelayShowDialogueMenuonFocus", 1.0f);
}   // namespace f4m_142b71f90

// @f4 0x142b71fd0
namespace f4m_142b71fd0 {
// src: PC_PDB_2019 0x1429dc9c0: fAIDialogueDistance. One definition, two functions: its dynamic initializer 0x1429dc9c0 and its atexit
// destructor 0x142b71fd0.
SettingT<GameSettingCollection> fAIDialogueDistance("fAIDialogueDistance", 170.0f);
}   // namespace f4m_142b71fd0
