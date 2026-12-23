// src/f4staging/f4blk_142a50000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a5b250
namespace f4m_142a5b250 {
// src: PC_PDB_2019 0x142a5b250: fDefaultTimeAheadToCalculateGoalS. One definition, two functions: its dynamic initializer 0x142a5b250 and its atexit
// destructor 0x142bba380.
SettingT<INISettingCollection> fDefaultTimeAheadToCalculateGoalS("fDefaultTimeAheadToCalculateGoal:Pathfinding", 2.0f);
}   // namespace f4m_142a5b250

// @f4 0x142a5b2c0
namespace f4m_142a5b2c0 {
// src: PC_PDB_2019 0x142a5b2c0: fDistanceToStopMultiplierToBuildNewPathS. One definition, two functions: its dynamic initializer 0x142a5b2c0 and its atexit
// destructor 0x142bba3c0.
SettingT<INISettingCollection> fDistanceToStopMultiplierToBuildNewPathS("fDistanceToStopMultiplierToBuildNewPath:Pathfinding", 1.2f);
}   // namespace f4m_142a5b2c0

// @f4 0x142a5b330
namespace f4m_142a5b330 {
// src: PC_PDB_2019 0x142a5b330: fFollowingCompanionFailsAtDistanceRatio. One definition, two functions: its dynamic initializer 0x142a5b330 and its atexit
// destructor 0x142bba400.
SettingT<INISettingCollection> fFollowingCompanionFailsAtDistanceRatio("fFollowingCompanionFailsAtDistanceRatio", 2.0f);
}   // namespace f4m_142a5b330

// @f4 0x142a5b3a0
namespace f4m_142a5b3a0 {
// src: PC_PDB_2019 0x142a5b3a0: fFollowingCompanionPreferredWarpDistance. One definition, two functions: its dynamic initializer 0x142a5b3a0 and its atexit
// destructor 0x142bba440.
SettingT<INISettingCollection> fFollowingCompanionPreferredWarpDistance("fFollowingCompanionPreferredWarpDistance", 400.0f);
}   // namespace f4m_142a5b3a0

// @f4 0x142a5b450
namespace f4m_142a5b450 {
// src: PC_PDB_2019 0x142a5b450: fMaxSpeedPercentageReachedToMakeNewPathS. One definition, two functions: its dynamic initializer 0x142a5b450 and its atexit
// destructor 0x142bba480.
SettingT<INISettingCollection> fMaxSpeedPercentageReachedToMakeNewPathS("fMaxSpeedPercentageReachedToMakeNewPath:Pathfinding", 0.1f);
}   // namespace f4m_142a5b450

// @f4 0x142a5b4c0
namespace f4m_142a5b4c0 {
// src: PC_PDB_2019 0x142a5b4c0: fMaxTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b4c0 and its atexit
// destructor 0x142bba4c0.
SettingT<INISettingCollection> fMaxTimeToStartMovingS("fMaxTimeToStartMoving:Pathfinding", 1.0f);
}   // namespace f4m_142a5b4c0

// @f4 0x142a5b530
namespace f4m_142a5b530 {
// src: PC_PDB_2019 0x142a5b530: fMinTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b530 and its atexit
// destructor 0x142bba500.
SettingT<INISettingCollection> fMinTimeToStartMovingS("fMinTimeToStartMoving:Pathfinding", 0.25f);
}   // namespace f4m_142a5b530

// @f4 0x142a5b5a0
namespace f4m_142a5b5a0 {
// src: PC_PDB_2019 0x142a5b5a0: fPathDistanceOnNewPathToCheckSpeedS. One definition, two functions: its dynamic initializer 0x142a5b5a0 and its atexit
// destructor 0x142bba540.
SettingT<INISettingCollection> fPathDistanceOnNewPathToCheckSpeedS("fDistanceToCheck:Pathfinding", 100.0f);
}   // namespace f4m_142a5b5a0

// @f4 0x142a5b610
namespace f4m_142a5b610 {
// src: PC_PDB_2019 0x142a5b610: fPercentageOfRadiusToStartPathingIntoRequestS. One definition, two functions: its dynamic initializer 0x142a5b610 and its atexit
// destructor 0x142bba580.
SettingT<INISettingCollection> fPercentageOfRadiusToStartPathingIntoRequestS("fPercentageOfRadiusToStartPathingIntoRequest:Pathfinding", 0.8f);
}   // namespace f4m_142a5b610

// @f4 0x142a5b680
namespace f4m_142a5b680 {
// src: PC_PDB_2019 0x142a5b680: fPrecentageMinRadiusToGetFollowersToS. One definition, two functions: its dynamic initializer 0x142a5b680 and its atexit
// destructor 0x142bba5c0.
SettingT<INISettingCollection> fPrecentageMinRadiusToGetFollowersToS("fPrecentageMinRadiusToGetFollowersTo:Pathfinding", 0.9f);
}   // namespace f4m_142a5b680
