// src/f4staging/f4blk_142aa0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa8280
namespace f4m_142aa8280 {
// src: PC_PDB_2019 0x142aa8280: bAllowQueuedEventsSentS. One definition, two functions: its dynamic initializer 0x142aa8280 and its atexit
// destructor 0x142bdf620.
SettingT<INISettingCollection> bAllowQueuedEventsSentS("bAllowQueuedEventsSent:Animation", true);
}   // namespace f4m_142aa8280

// @f4 0x142aa82f0
namespace f4m_142aa82f0 {
// src: PC_PDB_2019 0x142aa82f0: fActivateDoorFailedTimer. One definition, two functions: its dynamic initializer 0x142aa82f0 and its atexit
// destructor 0x142bdf670.
SettingT<INISettingCollection> fActivateDoorFailedTimer("fActivateDoorFailedTimer:Pathing", 5.0f);
}   // namespace f4m_142aa82f0

// @f4 0x142aa87a0
namespace f4m_142aa87a0 {
// src: PC_PDB_2019 0x142aa87a0: iFlightLandingSearchMaxAttempts. One definition, two functions: its dynamic initializer 0x142aa87a0 and its atexit
// destructor 0x142bdf910.
SettingT<INISettingCollection> iFlightLandingSearchMaxAttempts("iFlightLandingSearchMaxAttempts:Pathfinding", 5);
}   // namespace f4m_142aa87a0

// @f4 0x142aa8c90
namespace f4m_142aa8c90 {
// src: PC_PDB_2019 0x142aa8c90: fAimChaseLookingMult. One definition, two functions: its dynamic initializer 0x142aa8c90 and its atexit
// destructor 0x142bdfbd0.
SettingT<INISettingCollection> fAimChaseLookingMult("fAimChaseLookingMult:Combat", 3.0f);
}   // namespace f4m_142aa8c90

// @f4 0x142aa8d70
namespace f4m_142aa8d70 {
// src: PC_PDB_2019 0x142aa8d70: fAimUpDegrees. One definition, two functions: its dynamic initializer 0x142aa8d70 and its atexit
// destructor 0x142bdfc50.
SettingT<INISettingCollection> fAimUpDegrees("fAimUpDegrees:Combat", 90.0f);
}   // namespace f4m_142aa8d70

// @f4 0x142aa8de0
namespace f4m_142aa8de0 {
// src: PC_PDB_2019 0x142aa8de0: fApproximateDistanceToWalkSpeedFromStanding. One definition, two functions: its dynamic initializer 0x142aa8de0 and its atexit
// destructor 0x142bdfc90.
SettingT<INISettingCollection> fApproximateDistanceToWalkSpeedFromStanding("fApproximateDistanceToWalkSpeedFromStanding:Animation", 25.0f);
}   // namespace f4m_142aa8de0

// @f4 0x142aa8e70
namespace f4m_142aa8e70 {
// src: PC_PDB_2019 0x142aa8e70: fBetaDeferredKillTimer. One definition, two functions: its dynamic initializer 0x142aa8e70 and its atexit
// destructor 0x142bdfcd0.
SettingT<INISettingCollection> fBetaDeferredKillTimer("fBetaDeferredKillTimer:General", 15.0f);
}   // namespace f4m_142aa8e70

// @f4 0x142aa8ee0
namespace f4m_142aa8ee0 {
// src: PC_PDB_2019 0x142aa8ee0: fFurnitureAnimationStartTimeout. One definition, two functions: its dynamic initializer 0x142aa8ee0 and its atexit
// destructor 0x142bdfd10.
SettingT<INISettingCollection> fFurnitureAnimationStartTimeout("fFurnitureAnimationStartTimeout:Animation", 10.0f);
}   // namespace f4m_142aa8ee0
