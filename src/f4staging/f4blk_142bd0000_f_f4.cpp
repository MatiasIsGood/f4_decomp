// src/f4staging/f4blk_142bd0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bdf620
namespace f4m_142bdf620 {
// src: PC_PDB_2019 0x142aa8280: bAllowQueuedEventsSentS. One definition, two functions: its dynamic initializer 0x142aa8280 and its atexit
// destructor 0x142bdf620.
SettingT<INISettingCollection> bAllowQueuedEventsSentS("bAllowQueuedEventsSent:Animation", true);
}   // namespace f4m_142bdf620

// @f4 0x142bdf670
namespace f4m_142bdf670 {
// src: PC_PDB_2019 0x142aa82f0: fActivateDoorFailedTimer. One definition, two functions: its dynamic initializer 0x142aa82f0 and its atexit
// destructor 0x142bdf670.
SettingT<INISettingCollection> fActivateDoorFailedTimer("fActivateDoorFailedTimer:Pathing", 5.0f);
}   // namespace f4m_142bdf670

// @f4 0x142bdf6b0
namespace f4m_142bdf6b0 {
// src: PC_PDB_2019 0x142aa8380: fDeathForceCleared. One definition, two functions: its dynamic initializer 0x142aa8380 and its atexit
// destructor 0x142bdf6b0.
SettingT<INISettingCollection> fDeathForceCleared("fDeathForceCleared:Combat", 1.0f);
}   // namespace f4m_142bdf6b0

// @f4 0x142bdf730
namespace f4m_142bdf730 {
// src: PC_PDB_2019 0x142aa8470: fINIDetectDoorsForPathingTime. One definition, two functions: its dynamic initializer 0x142aa8470 and its atexit
// destructor 0x142bdf730.
SettingT<INISettingCollection> fINIDetectDoorsForPathingTime("fINIDetectDoorsForPathingTime:Pathing", 0.5f);
}   // namespace f4m_142bdf730

// @f4 0x142bdf770
namespace f4m_142bdf770 {
// src: PC_PDB_2019 0x142aa8520: fMotionFeedbackMinAngleDelta. One definition, two functions: its dynamic initializer 0x142aa8520 and its atexit
// destructor 0x142bdf770.
SettingT<INISettingCollection> fMotionFeedbackMinAngleDelta("fMotionFeedbackMinAngleDelta:Animation", 20.0f);
}   // namespace f4m_142bdf770

// @f4 0x142bdf7b0
namespace f4m_142bdf7b0 {
// src: PC_PDB_2019 0x142aa8590: fMotionFeedbackMinSpeed. One definition, two functions: its dynamic initializer 0x142aa8590 and its atexit
// destructor 0x142bdf7b0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeed("fMotionFeedbackMinSpeed:Animation", 5.0f);
}   // namespace f4m_142bdf7b0

// @f4 0x142bdf7f0
namespace f4m_142bdf7f0 {
// src: PC_PDB_2019 0x142aa8600: fMotionFeedbackMinSpeedDelta. One definition, two functions: its dynamic initializer 0x142aa8600 and its atexit
// destructor 0x142bdf7f0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeedDelta("fMotionFeedbackMinSpeedDelta:Animation", 25.0f);
}   // namespace f4m_142bdf7f0

// @f4 0x142bdf830
namespace f4m_142bdf830 {
// src: PC_PDB_2019 0x142aa8670: fMotionFeedbackMinTime. One definition, two functions: its dynamic initializer 0x142aa8670 and its atexit
// destructor 0x142bdf830.
SettingT<INISettingCollection> fMotionFeedbackMinTime("fMotionFeedbackMinTime:Animation", 0.5f);
}   // namespace f4m_142bdf830

// @f4 0x142bdf910
namespace f4m_142bdf910 {
// src: PC_PDB_2019 0x142aa87a0: iFlightLandingSearchMaxAttempts. One definition, two functions: its dynamic initializer 0x142aa87a0 and its atexit
// destructor 0x142bdf910.
SettingT<INISettingCollection> iFlightLandingSearchMaxAttempts("iFlightLandingSearchMaxAttempts:Pathfinding", 5);
}   // namespace f4m_142bdf910

// @f4 0x142bdfbd0
namespace f4m_142bdfbd0 {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace f4m_142bdfbd0

// @f4 0x142bdfc10
namespace f4m_142bdfc10 {
// src: PC_PDB_2019 0x142aa8d00: fAimDownDegrees. One definition, two functions: its dynamic initializer 0x142aa8d00 and its atexit
// destructor 0x142bdfc10.
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);
}   // namespace f4m_142bdfc10

// @f4 0x142bdfc50
namespace f4m_142bdfc50 {
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
}   // namespace f4m_142bdfc50

// @f4 0x142bdfc90
namespace f4m_142bdfc90 {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace f4m_142bdfc90

// @f4 0x142bdfcd0
namespace f4m_142bdfcd0 {
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);
}   // namespace f4m_142bdfcd0

// @f4 0x142bdfd10
namespace f4m_142bdfd10 {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace f4m_142bdfd10

// @f4 0x142bdfd50
namespace f4m_142bdfd50 {
// src: PC_PDB_2019 0x142aa8f50: fFurnitureAnimationTimeout. One definition, two functions: its dynamic initializer 0x142aa8f50 and its atexit
// destructor 0x142bdfd50.
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);
}   // namespace f4m_142bdfd50

// @f4 0x142bdfd90
namespace f4m_142bdfd90 {
// src: PC_PDB_2019 0x142aa8fc0: fFurnitureWalkingEntryMinAcceptableDistance. One definition, two functions: its dynamic initializer 0x142aa8fc0 and its atexit
// destructor 0x142bdfd90.
SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation", 60.0f);
}   // namespace f4m_142bdfd90

// @f4 0x142bdfdd0
namespace f4m_142bdfdd0 {
// src: PC_PDB_2019 0x142aa9070: fMountDismountTimeoutG. One definition, two functions: its dynamic initializer 0x142aa9070 and its atexit
// destructor 0x142bdfdd0.
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);
}   // namespace f4m_142bdfdd0

// @f4 0x142bdfe10
namespace f4m_142bdfe10 {
// src: PC_PDB_2019 0x142aa90e0: fMovementBlockedTimer. One definition, two functions: its dynamic initializer 0x142aa90e0 and its atexit
// destructor 0x142bdfe10.
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
}   // namespace f4m_142bdfe10
