// src/f4staging/f4blk_1429d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429dc2c0
namespace f4m_1429dc2c0 {
// src: PC_PDB_2019 0x1429dc2c0: fAIAcquireObjectDistance. One definition, two functions: its dynamic initializer 0x1429dc2c0 and its atexit
// destructor 0x142b71bd0.
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4000.0f);
}   // namespace f4m_1429dc2c0

// @f4 0x1429dc330
namespace f4m_1429dc330 {
// src: PC_PDB_2019 0x1429dc330: fAIActivateHeight. One definition, two functions: its dynamic initializer 0x1429dc330 and its atexit
// destructor 0x142b71c10.
SettingT<GameSettingCollection> fAIActivateHeight("fAIActivateHeight", 200.0f);
}   // namespace f4m_1429dc330

// @f4 0x1429dc3a0
namespace f4m_1429dc3a0 {
// src: PC_PDB_2019 0x1429dc3a0: fAIActivateReach. One definition, two functions: its dynamic initializer 0x1429dc3a0 and its atexit
// destructor 0x142b71c50.
SettingT<GameSettingCollection> fAIActivateReach("fAIActivateReach", 300.0f);
}   // namespace f4m_1429dc3a0

// @f4 0x1429dc410
namespace f4m_1429dc410 {
// src: PC_PDB_2019 0x1429dc410: fAIActorPackTargetHeadTrackMod. One definition, two functions: its dynamic initializer 0x1429dc410 and its atexit
// destructor 0x142b71c90.
SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod("fAIActorPackTargetHeadTrackMod", 2.0f);
}   // namespace f4m_1429dc410

// @f4 0x1429dc480
namespace f4m_1429dc480 {
// src: PC_PDB_2019 0x1429dc480: fAIAimBlockedHalfCircleRadius. One definition, two functions: its dynamic initializer 0x1429dc480 and its atexit
// destructor 0x142b71cd0.
SettingT<GameSettingCollection> fAIAimBlockedHalfCircleRadius("fAIAimBlockedHalfCircleRadius", 250.0f);
}   // namespace f4m_1429dc480

// @f4 0x1429dc4f0
namespace f4m_1429dc4f0 {
// src: PC_PDB_2019 0x1429dc4f0: fAIAimBlockedToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dc4f0 and its atexit
// destructor 0x142b71d10.
SettingT<GameSettingCollection> fAIAimBlockedToleranceDegrees("fAIAimBlockedToleranceDegrees", 10.0f);
}   // namespace f4m_1429dc4f0

// @f4 0x1429dc640
namespace f4m_1429dc640 {
// src: PC_PDB_2019 0x1429dc640: fAIButtonDelayOnInterrupt. One definition, two functions: its dynamic initializer 0x1429dc640 and its atexit
// destructor 0x142b71dd0.
SettingT<GameSettingCollection> fAIButtonDelayOnInterrupt("fAIButtonDelayOnInterrupt", 0.08f);
}   // namespace f4m_1429dc640

// @f4 0x1429dc6b0
namespace f4m_1429dc6b0 {
// src: PC_PDB_2019 0x1429dc6b0: fAICallCommandDistance. One definition, two functions: its dynamic initializer 0x1429dc6b0 and its atexit
// destructor 0x142b71e10.
SettingT<GameSettingCollection> fAICallCommandDistance("fAICallCommandDistance", 1500.0f);
}   // namespace f4m_1429dc6b0

// @f4 0x1429dc720
namespace f4m_1429dc720 {
// src: PC_PDB_2019 0x1429dc720: fAICanInterruptGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dc720 and its atexit
// destructor 0x142b71e50.
SettingT<GameSettingCollection> fAICanInterruptGreetingTimer("fAICanInterruptGreetingTimer", 2.0f);
}   // namespace f4m_1429dc720

// @f4 0x1429dc790
namespace f4m_1429dc790 {
// src: PC_PDB_2019 0x1429dc790: fAICommentTimeWindow. One definition, two functions: its dynamic initializer 0x1429dc790 and its atexit
// destructor 0x142b71e90.
SettingT<GameSettingCollection> fAICommentTimeWindow("fAICommentTimeWindow", 1.0f);
}   // namespace f4m_1429dc790

// @f4 0x1429dc800
namespace f4m_1429dc800 {
// src: PC_PDB_2019 0x1429dc800: fAICommentWaitingForPlayerInput. One definition, two functions: its dynamic initializer 0x1429dc800 and its atexit
// destructor 0x142b71ed0.
SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput("fAICommentWaitingForPlayerInput", 10.0f);
}   // namespace f4m_1429dc800

// @f4 0x1429dc870
namespace f4m_1429dc870 {
// src: PC_PDB_2019 0x1429dc870: fAIConversationExploreTime. One definition, two functions: its dynamic initializer 0x1429dc870 and its atexit
// destructor 0x142b71f10.
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
}   // namespace f4m_1429dc870

// @f4 0x1429dc950
namespace f4m_1429dc950 {
// src: PC_PDB_2019 0x1429dc950: fAIDelayShowDialogueMenuonFocus. One definition, two functions: its dynamic initializer 0x1429dc950 and its atexit
// destructor 0x142b71f90.
SettingT<GameSettingCollection> fAIDelayShowDialogueMenuonFocus("fAIDelayShowDialogueMenuonFocus", 1.0f);
}   // namespace f4m_1429dc950

// @f4 0x1429dc9c0
namespace f4m_1429dc9c0 {
// src: PC_PDB_2019 0x1429dc9c0: fAIDialogueDistance. One definition, two functions: its dynamic initializer 0x1429dc9c0 and its atexit
// destructor 0x142b71fd0.
SettingT<GameSettingCollection> fAIDialogueDistance("fAIDialogueDistance", 170.0f);
}   // namespace f4m_1429dc9c0

// @f4 0x1429dca30
namespace f4m_1429dca30 {
// src: PC_PDB_2019 0x1429dca30: fAIDialogueGunDownTimer. One definition, two functions: its dynamic initializer 0x1429dca30 and its atexit
// destructor 0x142b72010.
SettingT<GameSettingCollection> fAIDialogueGunDownTimer("fAIDialogueGunDownTimer", 0.5f);
}   // namespace f4m_1429dca30

// @f4 0x1429dcaa0
namespace f4m_1429dcaa0 {
// src: PC_PDB_2019 0x1429dcaa0: fAIDistanceRadiusForceToMinLocation. One definition, two functions: its dynamic initializer 0x1429dcaa0 and its atexit
// destructor 0x142b72050.
SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation("fAIDistanceRadiusForceToMinLocation", 25.0f);
}   // namespace f4m_1429dcaa0

// @f4 0x1429dcb10
namespace f4m_1429dcb10 {
// src: PC_PDB_2019 0x1429dcb10: fAIDistanceRadiusMinLocation. One definition, two functions: its dynamic initializer 0x1429dcb10 and its atexit
// destructor 0x142b72090.
SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation("fAIDistanceRadiusMinLocation", 100.0f);
}   // namespace f4m_1429dcb10

// @f4 0x1429dcb80
namespace f4m_1429dcb80 {
// src: PC_PDB_2019 0x1429dcb80: fAIDistanceTeammateDrawWeapon. One definition, two functions: its dynamic initializer 0x1429dcb80 and its atexit
// destructor 0x142b720d0.
SettingT<GameSettingCollection> fAIDistanceTeammateDrawWeapon("fAIDistanceTeammateDrawWeapon", 2000.0f);
}   // namespace f4m_1429dcb80

// @f4 0x1429dcbf0
namespace f4m_1429dcbf0 {
// src: PC_PDB_2019 0x1429dcbf0: fAIEnergyLevelBase. One definition, two functions: its dynamic initializer 0x1429dcbf0 and its atexit
// destructor 0x142b72110.
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
}   // namespace f4m_1429dcbf0

// @f4 0x1429dcc60
namespace f4m_1429dcc60 {
// src: PC_PDB_2019 0x1429dcc60: fAIEnergyLevelMult. One definition, two functions: its dynamic initializer 0x1429dcc60 and its atexit
// destructor 0x142b72150.
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
}   // namespace f4m_1429dcc60

// @f4 0x1429dccd0
namespace f4m_1429dccd0 {
// src: PC_PDB_2019 0x1429dccd0: fAIEscortFastTravelMaxDistFromPath. One definition, two functions: its dynamic initializer 0x1429dccd0 and its atexit
// destructor 0x142b72190.
SettingT<GameSettingCollection> fAIEscortFastTravelMaxDistFromPath("fAIEscortFastTravelMaxDistFromPath", 5000.0f);
}   // namespace f4m_1429dccd0

// @f4 0x1429dcd40
namespace f4m_1429dcd40 {
// src: PC_PDB_2019 0x1429dcd40: fAIEscortHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429dcd40 and its atexit
// destructor 0x142b721d0.
SettingT<GameSettingCollection> fAIEscortHysteresisWidth("fAIEscortHysteresisWidth", 50.0f);
}   // namespace f4m_1429dcd40

// @f4 0x1429dcdb0
namespace f4m_1429dcdb0 {
// src: PC_PDB_2019 0x1429dcdb0: fAIEscortStartStopDelayTime. One definition, two functions: its dynamic initializer 0x1429dcdb0 and its atexit
// destructor 0x142b72210.
SettingT<GameSettingCollection> fAIEscortStartStopDelayTime("fAIEscortStartStopDelayTime", 1.0f);
}   // namespace f4m_1429dcdb0

// @f4 0x1429dce20
namespace f4m_1429dce20 {
// src: PC_PDB_2019 0x1429dce20: fAIEscortWaitDistanceExterior. One definition, two functions: its dynamic initializer 0x1429dce20 and its atexit
// destructor 0x142b72250.
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
}   // namespace f4m_1429dce20

// @f4 0x1429dce90
namespace f4m_1429dce90 {
// src: PC_PDB_2019 0x1429dce90: fAIEscortWaitDistanceInterior. One definition, two functions: its dynamic initializer 0x1429dce90 and its atexit
// destructor 0x142b72290.
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
}   // namespace f4m_1429dce90

// @f4 0x1429dcf00
namespace f4m_1429dcf00 {
// src: PC_PDB_2019 0x1429dcf00: fAIExclusiveGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dcf00 and its atexit
// destructor 0x142b722d0.
SettingT<GameSettingCollection> fAIExclusiveGreetingTimer("fAIExclusiveGreetingTimer", 2.0f);
}   // namespace f4m_1429dcf00

// @f4 0x1429dcf70
namespace f4m_1429dcf70 {
// src: PC_PDB_2019 0x1429dcf70: fAIExteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429dcf70 and its atexit
// destructor 0x142b72310.
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1000.0f);
}   // namespace f4m_1429dcf70

// @f4 0x1429dcfe0
namespace f4m_1429dcfe0 {
// src: PC_PDB_2019 0x1429dcfe0: fAIExteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429dcfe0 and its atexit
// destructor 0x142b72350.
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 450.0f);
}   // namespace f4m_1429dcfe0
