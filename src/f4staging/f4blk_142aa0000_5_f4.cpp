// src/f4staging/f4blk_142aa0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa51a0
namespace f4m_142aa51a0 {
// src: PC_PDB_2019 0x142aa51a0: bBackgroundLoadLipFiles. One definition, two functions: its dynamic initializer 0x142aa51a0 and its atexit
// destructor 0x142bdd230.
SettingT<INISettingCollection> bBackgroundLoadLipFiles("bBackgroundLoadLipFiles:BackgroundLoad", true);
}   // namespace f4m_142aa51a0

// @f4 0x142aa5200
namespace f4m_142aa5200 {
// src: PC_PDB_2019 0x142aa5200: bDialogueDelayMenuExit. One definition, two functions: its dynamic initializer 0x142aa5200 and its atexit
// destructor 0x142bdd270.
SettingT<INISettingCollection> bDialogueDelayMenuExit("bDialogueDelayMenuExit:Dialogue", true);
}   // namespace f4m_142aa5200

// @f4 0x142aa5260
namespace f4m_142aa5260 {
// src: PC_PDB_2019 0x142aa5260: bDisableAllGore. One definition, two functions: its dynamic initializer 0x142aa5260 and its atexit
// destructor 0x142bdd2b0.
SettingT<INISettingCollection> bDisableAllGore("bDisableAllGore:General", false);
}   // namespace f4m_142aa5260

// @f4 0x142aa52c0
namespace f4m_142aa52c0 {
// src: PC_PDB_2019 0x142aa52c0: bDisableHeadTracking. One definition, two functions: its dynamic initializer 0x142aa52c0 and its atexit
// destructor 0x142bdd2f0.
SettingT<INISettingCollection> bDisableHeadTracking("bDisableHeadTracking:HeadTracking", false);
}   // namespace f4m_142aa52c0

// @f4 0x142aa5320
namespace f4m_142aa5320 {
// src: PC_PDB_2019 0x142aa5320: bDisableNPCAttacks. One definition, two functions: its dynamic initializer 0x142aa5320 and its atexit
// destructor 0x142bdd330.
SettingT<INISettingCollection> bDisableNPCAttacks("bDisableNPCAttacks:Combat", false);
}   // namespace f4m_142aa5320

// @f4 0x142aa5380
namespace f4m_142aa5380 {
// src: PC_PDB_2019 0x142aa5380: bDismemberOneLimb. One definition, two functions: its dynamic initializer 0x142aa5380 and its atexit
// destructor 0x142bdd370.
SettingT<INISettingCollection> bDismemberOneLimb("bDismemberOneLimb:Combat", true);
}   // namespace f4m_142aa5380

// @f4 0x142aa5560
namespace f4m_142aa5560 {
// src: PC_PDB_2019 0x142aa5560: bPlayHitLocationIdles. One definition, two functions: its dynamic initializer 0x142aa5560 and its atexit
// destructor 0x142bdd4b0.
SettingT<INISettingCollection> bPlayHitLocationIdles("bPlayHitLocationIdles:Combat", true);
}   // namespace f4m_142aa5560

// @f4 0x142aa55c0
namespace f4m_142aa55c0 {
// src: PC_PDB_2019 0x142aa55c0: bPlayStaggers. One definition, two functions: its dynamic initializer 0x142aa55c0 and its atexit
// destructor 0x142bdd4f0.
SettingT<INISettingCollection> bPlayStaggers("bPlayStaggers:Combat", true);
}   // namespace f4m_142aa55c0

// @f4 0x142aa5620
namespace f4m_142aa5620 {
// src: PC_PDB_2019 0x142aa5620: bShowMissingLipWarnings. One definition, two functions: its dynamic initializer 0x142aa5620 and its atexit
// destructor 0x142bdd530.
SettingT<INISettingCollection> bShowMissingLipWarnings("bShowMissingLipWarnings:MESSAGES", true);
}   // namespace f4m_142aa5620

// @f4 0x142aa5680
namespace f4m_142aa5680 {
// src: PC_PDB_2019 0x142aa5680: bTrackAllDeaths. One definition, two functions: its dynamic initializer 0x142aa5680 and its atexit
// destructor 0x142bdd570.
SettingT<INISettingCollection> bTrackAllDeaths("bTrackAllDeaths:General", false);
}   // namespace f4m_142aa5680

// @f4 0x142aa5740
namespace f4m_142aa5740 {
// src: PC_PDB_2019 0x142aa5740: bUseCustomCCShapes. One definition, two functions: its dynamic initializer 0x142aa5740 and its atexit
// destructor 0x142bdd5f0.
SettingT<INISettingCollection> bUseCustomCCShapes("bUseCustomCCShapes:Havok", true);
}   // namespace f4m_142aa5740

// @f4 0x142aa57a0
namespace f4m_142aa57a0 {
// src: PC_PDB_2019 0x142aa57a0: bUseHitLocationAnim. One definition, two functions: its dynamic initializer 0x142aa57a0 and its atexit
// destructor 0x142bdd630.
SettingT<INISettingCollection> bUseHitLocationAnim("bUseHitLocationAnim:Combat", true);
}   // namespace f4m_142aa57a0

// @f4 0x142aa5800
namespace f4m_142aa5800 {
// src: PC_PDB_2019 0x142aa5800: bUseMovementBlockedPackage. One definition, two functions: its dynamic initializer 0x142aa5800 and its atexit
// destructor 0x142bdd670.
SettingT<INISettingCollection> bUseMovementBlockedPackage("bUseMovementBlockedPackage:General", false);
}   // namespace f4m_142aa5800

// @f4 0x142aa58c0
namespace f4m_142aa58c0 {
// src: PC_PDB_2019 0x142aa58c0: bUseScreenSpaceControlsSC. One definition, two functions: its dynamic initializer 0x142aa58c0 and its atexit
// destructor 0x142bdd6f0.
SettingT<INISettingCollection> bUseScreenSpaceControlsSC("bUseScreenSpaceMovement:Controls", true);
}   // namespace f4m_142aa58c0

// @f4 0x142aa5920
namespace f4m_142aa5920 {
// src: PC_PDB_2019 0x142aa5920: bUseVelocityObstaclesSC. One definition, two functions: its dynamic initializer 0x142aa5920 and its atexit
// destructor 0x142bdd730.
SettingT<INISettingCollection> bUseVelocityObstaclesSC("bUseVelocityObstacles:Pathfinding", true);
}   // namespace f4m_142aa5920

// @f4 0x142aa5980
namespace f4m_142aa5980 {
// src: PC_PDB_2019 0x142aa5980: bVATSSmartCameraCheckDebug. One definition, two functions: its dynamic initializer 0x142aa5980 and its atexit
// destructor 0x142bdd770.
SettingT<INISettingCollection> bVATSSmartCameraCheckDebug("bVATSSmartCameraCheckDebug:VATS", false);
}   // namespace f4m_142aa5980
