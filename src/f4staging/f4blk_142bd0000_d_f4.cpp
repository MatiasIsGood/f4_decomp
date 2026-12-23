// src/f4staging/f4blk_142bd0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bdd230
namespace f4m_142bdd230 {
// src: PC_PDB_2019 0x142aa51a0: bBackgroundLoadLipFiles. One definition, two functions: its dynamic initializer 0x142aa51a0 and its atexit
// destructor 0x142bdd230.
SettingT<INISettingCollection> bBackgroundLoadLipFiles("bBackgroundLoadLipFiles:BackgroundLoad", true);
}   // namespace f4m_142bdd230

// @f4 0x142bdd270
namespace f4m_142bdd270 {
// src: PC_PDB_2019 0x142aa5200: bDialogueDelayMenuExit. One definition, two functions: its dynamic initializer 0x142aa5200 and its atexit
// destructor 0x142bdd270.
SettingT<INISettingCollection> bDialogueDelayMenuExit("bDialogueDelayMenuExit:Dialogue", true);
}   // namespace f4m_142bdd270

// @f4 0x142bdd2b0
namespace f4m_142bdd2b0 {
// src: PC_PDB_2019 0x142aa5260: bDisableAllGore. One definition, two functions: its dynamic initializer 0x142aa5260 and its atexit
// destructor 0x142bdd2b0.
SettingT<INISettingCollection> bDisableAllGore("bDisableAllGore:General", false);
}   // namespace f4m_142bdd2b0

// @f4 0x142bdd2f0
namespace f4m_142bdd2f0 {
// src: PC_PDB_2019 0x142aa52c0: bDisableHeadTracking. One definition, two functions: its dynamic initializer 0x142aa52c0 and its atexit
// destructor 0x142bdd2f0.
SettingT<INISettingCollection> bDisableHeadTracking("bDisableHeadTracking:HeadTracking", false);
}   // namespace f4m_142bdd2f0

// @f4 0x142bdd330
namespace f4m_142bdd330 {
// src: PC_PDB_2019 0x142aa5320: bDisableNPCAttacks. One definition, two functions: its dynamic initializer 0x142aa5320 and its atexit
// destructor 0x142bdd330.
SettingT<INISettingCollection> bDisableNPCAttacks("bDisableNPCAttacks:Combat", false);
}   // namespace f4m_142bdd330

// @f4 0x142bdd370
namespace f4m_142bdd370 {
// src: PC_PDB_2019 0x142aa5380: bDismemberOneLimb. One definition, two functions: its dynamic initializer 0x142aa5380 and its atexit
// destructor 0x142bdd370.
SettingT<INISettingCollection> bDismemberOneLimb("bDismemberOneLimb:Combat", true);
}   // namespace f4m_142bdd370

// @f4 0x142bdd4b0
namespace f4m_142bdd4b0 {
// src: PC_PDB_2019 0x142aa5560: bPlayHitLocationIdles. One definition, two functions: its dynamic initializer 0x142aa5560 and its atexit
// destructor 0x142bdd4b0.
SettingT<INISettingCollection> bPlayHitLocationIdles("bPlayHitLocationIdles:Combat", true);
}   // namespace f4m_142bdd4b0

// @f4 0x142bdd4f0
namespace f4m_142bdd4f0 {
// src: PC_PDB_2019 0x142aa55c0: bPlayStaggers. One definition, two functions: its dynamic initializer 0x142aa55c0 and its atexit
// destructor 0x142bdd4f0.
SettingT<INISettingCollection> bPlayStaggers("bPlayStaggers:Combat", true);
}   // namespace f4m_142bdd4f0

// @f4 0x142bdd530
namespace f4m_142bdd530 {
// src: PC_PDB_2019 0x142aa5620: bShowMissingLipWarnings. One definition, two functions: its dynamic initializer 0x142aa5620 and its atexit
// destructor 0x142bdd530.
SettingT<INISettingCollection> bShowMissingLipWarnings("bShowMissingLipWarnings:MESSAGES", true);
}   // namespace f4m_142bdd530

// @f4 0x142bdd570
namespace f4m_142bdd570 {
// src: PC_PDB_2019 0x142aa5680: bTrackAllDeaths. One definition, two functions: its dynamic initializer 0x142aa5680 and its atexit
// destructor 0x142bdd570.
SettingT<INISettingCollection> bTrackAllDeaths("bTrackAllDeaths:General", false);
}   // namespace f4m_142bdd570

// @f4 0x142bdd5f0
namespace f4m_142bdd5f0 {
// src: PC_PDB_2019 0x142aa5740: bUseCustomCCShapes. One definition, two functions: its dynamic initializer 0x142aa5740 and its atexit
// destructor 0x142bdd5f0.
SettingT<INISettingCollection> bUseCustomCCShapes("bUseCustomCCShapes:Havok", true);
}   // namespace f4m_142bdd5f0

// @f4 0x142bdd630
namespace f4m_142bdd630 {
// src: PC_PDB_2019 0x142aa57a0: bUseHitLocationAnim. One definition, two functions: its dynamic initializer 0x142aa57a0 and its atexit
// destructor 0x142bdd630.
SettingT<INISettingCollection> bUseHitLocationAnim("bUseHitLocationAnim:Combat", true);
}   // namespace f4m_142bdd630

// @f4 0x142bdd670
namespace f4m_142bdd670 {
// src: PC_PDB_2019 0x142aa5800: bUseMovementBlockedPackage. One definition, two functions: its dynamic initializer 0x142aa5800 and its atexit
// destructor 0x142bdd670.
SettingT<INISettingCollection> bUseMovementBlockedPackage("bUseMovementBlockedPackage:General", false);
}   // namespace f4m_142bdd670

// @f4 0x142bdd6f0
namespace f4m_142bdd6f0 {
// src: PC_PDB_2019 0x142aa58c0: bUseScreenSpaceControlsSC. One definition, two functions: its dynamic initializer 0x142aa58c0 and its atexit
// destructor 0x142bdd6f0.
SettingT<INISettingCollection> bUseScreenSpaceControlsSC("bUseScreenSpaceMovement:Controls", true);
}   // namespace f4m_142bdd6f0

// @f4 0x142bdd730
namespace f4m_142bdd730 {
// src: PC_PDB_2019 0x142aa5920: bUseVelocityObstaclesSC. One definition, two functions: its dynamic initializer 0x142aa5920 and its atexit
// destructor 0x142bdd730.
SettingT<INISettingCollection> bUseVelocityObstaclesSC("bUseVelocityObstacles:Pathfinding", true);
}   // namespace f4m_142bdd730

// @f4 0x142bdd770
namespace f4m_142bdd770 {
// src: PC_PDB_2019 0x142aa5980: bVATSSmartCameraCheckDebug. One definition, two functions: its dynamic initializer 0x142aa5980 and its atexit
// destructor 0x142bdd770.
SettingT<INISettingCollection> bVATSSmartCameraCheckDebug("bVATSSmartCameraCheckDebug:VATS", false);
}   // namespace f4m_142bdd770

// @f4 0x142bdded0
namespace f4m_142bdded0 {
// src: PC_PDB_2019 0x142aa5aa0: fElevatorFadeStartTime. One definition, two functions: its dynamic initializer 0x142aa5aa0 and its atexit
// destructor 0x142bdded0.
SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);
}   // namespace f4m_142bdded0

// @f4 0x142bddf90
namespace f4m_142bddf90 {
// src: PC_PDB_2019 0x142aa5bf0: fFootIKDistance. One definition, two functions: its dynamic initializer 0x142aa5bf0 and its atexit
// destructor 0x142bddf90.
SettingT<INISettingCollection> fFootIKDistance("fFootIKDistance:GamePlay", 1024.0f);
}   // namespace f4m_142bddf90

// @f4 0x142bddfd0
namespace f4m_142bddfd0 {
// src: PC_PDB_2019 0x142aa5c60: fHardLandingDamageThreshold. One definition, two functions: its dynamic initializer 0x142aa5c60 and its atexit
// destructor 0x142bddfd0.
SettingT<INISettingCollection> fHardLandingDamageThreshold("fHardLandingDamageThreshold:Audio", 500.0f);
}   // namespace f4m_142bddfd0
