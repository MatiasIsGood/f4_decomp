// src/f4staging/f4blk_142b80000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b8a010
namespace f4m_142b8a010 {
// src: PC_PDB_2019 0x142a06630: fCombatPathingFindValidNavmeshLocationOffset. One definition, two functions: its dynamic initializer 0x142a06630 and its atexit
// destructor 0x142b8a010.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationOffset("fCombatPathingFindValidNavmeshLocationOffset", 0.01f);
}   // namespace f4m_142b8a010

// @f4 0x142b8a050
namespace f4m_142b8a050 {
// src: PC_PDB_2019 0x142a066a0: fCombatPathingFloatHeightOffset. One definition, two functions: its dynamic initializer 0x142a066a0 and its atexit
// destructor 0x142b8a050.
SettingT<GameSettingCollection> fCombatPathingFloatHeightOffset("fCombatPathingFloatHeightOffset", 64.0f);
}   // namespace f4m_142b8a050

// @f4 0x142b8a090
namespace f4m_142b8a090 {
// src: PC_PDB_2019 0x142a06710: fCombatPathingGetPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a06710 and its atexit
// destructor 0x142b8a090.
SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold("fCombatPathingGetPathDistanceThreshold", 128.0f);
}   // namespace f4m_142b8a090

// @f4 0x142b8a0d0
namespace f4m_142b8a0d0 {
// src: PC_PDB_2019 0x142a06780: fCombatPathingGoalRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a06780 and its atexit
// destructor 0x142b8a0d0.
SettingT<GameSettingCollection> fCombatPathingGoalRayCastPathDistance("fCombatPathingGoalRayCastPathDistance", 512.0f);
}   // namespace f4m_142b8a0d0

// @f4 0x142b8a110
namespace f4m_142b8a110 {
// src: PC_PDB_2019 0x142a067f0: fCombatPathingHeightOffsetMult. One definition, two functions: its dynamic initializer 0x142a067f0 and its atexit
// destructor 0x142b8a110.
SettingT<GameSettingCollection> fCombatPathingHeightOffsetMult("fCombatPathingHeightOffsetMult", 3.0f);
}   // namespace f4m_142b8a110

// @f4 0x142b8a150
namespace f4m_142b8a150 {
// src: PC_PDB_2019 0x142a06860: fCombatPathingIncompletePathMinDistance. One definition, two functions: its dynamic initializer 0x142a06860 and its atexit
// destructor 0x142b8a150.
SettingT<GameSettingCollection> fCombatPathingIncompletePathMinDistance("fCombatPathingIncompletePathMinDistance", 64.0f);
}   // namespace f4m_142b8a150

// @f4 0x142b8a190
namespace f4m_142b8a190 {
// src: PC_PDB_2019 0x142a068d0: fCombatPathingInitialHeadingSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a068d0 and its atexit
// destructor 0x142b8a190.
SettingT<GameSettingCollection> fCombatPathingInitialHeadingSpeedThreshold("fCombatPathingInitialHeadingSpeedThreshold", 96.0f);
}   // namespace f4m_142b8a190

// @f4 0x142b8a1d0
namespace f4m_142b8a1d0 {
// src: PC_PDB_2019 0x142a06940: fCombatPathingLocationCenterOffsetMult. One definition, two functions: its dynamic initializer 0x142a06940 and its atexit
// destructor 0x142b8a1d0.
SettingT<GameSettingCollection> fCombatPathingLocationCenterOffsetMult("fCombatPathingLocationCenterOffsetMult", 0.02f);
}   // namespace f4m_142b8a1d0

// @f4 0x142b8a210
namespace f4m_142b8a210 {
// src: PC_PDB_2019 0x142a069b0: fCombatPathingNormalizedRotationSpeed. One definition, two functions: its dynamic initializer 0x142a069b0 and its atexit
// destructor 0x142b8a210.
SettingT<GameSettingCollection> fCombatPathingNormalizedRotationSpeed("fCombatPathingNormalizedRotationSpeed", 2.25f);
}   // namespace f4m_142b8a210

// @f4 0x142b8a250
namespace f4m_142b8a250 {
// src: PC_PDB_2019 0x142a06a20: fCombatPathingObstacleAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a06a20 and its atexit
// destructor 0x142b8a250.
SettingT<GameSettingCollection> fCombatPathingObstacleAvoidNodeCost("fCombatPathingObstacleAvoidNodeCost", 1.0f);
}   // namespace f4m_142b8a250

// @f4 0x142b8a290
namespace f4m_142b8a290 {
// src: PC_PDB_2019 0x142a06a90: fCombatPathingPreferredAreaCostMult. One definition, two functions: its dynamic initializer 0x142a06a90 and its atexit
// destructor 0x142b8a290.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaCostMult("fCombatPathingPreferredAreaCostMult", 0.5f);
}   // namespace f4m_142b8a290

// @f4 0x142b8a2d0
namespace f4m_142b8a2d0 {
// src: PC_PDB_2019 0x142a06b00: fCombatPathingPreferredAreaExitCost. One definition, two functions: its dynamic initializer 0x142a06b00 and its atexit
// destructor 0x142b8a2d0.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaExitCost("fCombatPathingPreferredAreaExitCost", 256.0f);
}   // namespace f4m_142b8a2d0

// @f4 0x142b8a310
namespace f4m_142b8a310 {
// src: PC_PDB_2019 0x142a06b70: fCombatPathingRefLocationUpdateDistance. One definition, two functions: its dynamic initializer 0x142a06b70 and its atexit
// destructor 0x142b8a310.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateDistance("fCombatPathingRefLocationUpdateDistance", 32.0f);
}   // namespace f4m_142b8a310

// @f4 0x142b8a350
namespace f4m_142b8a350 {
// src: PC_PDB_2019 0x142a06be0: fCombatPathingRefLocationUpdateTimeDistanceMax. One definition, two functions: its dynamic initializer 0x142a06be0 and its atexit
// destructor 0x142b8a350.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMax("fCombatPathingRefLocationUpdateTimeDistanceMax", 4096.0f);
}   // namespace f4m_142b8a350

// @f4 0x142b8a390
namespace f4m_142b8a390 {
// src: PC_PDB_2019 0x142a06c50: fCombatPathingRefLocationUpdateTimeDistanceMin. One definition, two functions: its dynamic initializer 0x142a06c50 and its atexit
// destructor 0x142b8a390.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMin("fCombatPathingRefLocationUpdateTimeDistanceMin", 1024.0f);
}   // namespace f4m_142b8a390

// @f4 0x142b8a3d0
namespace f4m_142b8a3d0 {
// src: PC_PDB_2019 0x142a06cc0: fCombatPathingRefLocationUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a06cc0 and its atexit
// destructor 0x142b8a3d0.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMax("fCombatPathingRefLocationUpdateTimeMax", 2.5f);
}   // namespace f4m_142b8a3d0

// @f4 0x142b8a410
namespace f4m_142b8a410 {
// src: PC_PDB_2019 0x142a06d30: fCombatPathingRefLocationUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a06d30 and its atexit
// destructor 0x142b8a410.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMin("fCombatPathingRefLocationUpdateTimeMin", 0.25f);
}   // namespace f4m_142b8a410

// @f4 0x142b8a450
namespace f4m_142b8a450 {
// src: PC_PDB_2019 0x142a06da0: fCombatPathingRetryWaitTime. One definition, two functions: its dynamic initializer 0x142a06da0 and its atexit
// destructor 0x142b8a450.
SettingT<GameSettingCollection> fCombatPathingRetryWaitTime("fCombatPathingRetryWaitTime", 0.25f);
}   // namespace f4m_142b8a450

// @f4 0x142b8a490
namespace f4m_142b8a490 {
// src: PC_PDB_2019 0x142a06e10: fCombatPathingRotationAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06e10 and its atexit
// destructor 0x142b8a490.
SettingT<GameSettingCollection> fCombatPathingRotationAccelerationMult("fCombatPathingRotationAccelerationMult", 2.0f);
}   // namespace f4m_142b8a490

// @f4 0x142b8a4d0
namespace f4m_142b8a4d0 {
// src: PC_PDB_2019 0x142a06e80: fCombatPathingSpeedValueFastRun. One definition, two functions: its dynamic initializer 0x142a06e80 and its atexit
// destructor 0x142b8a4d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastRun("fCombatPathingSpeedValueFastRun", 2.25f);
}   // namespace f4m_142b8a4d0

// @f4 0x142b8a510
namespace f4m_142b8a510 {
// src: PC_PDB_2019 0x142a06ef0: fCombatPathingSpeedValueFastWalk. One definition, two functions: its dynamic initializer 0x142a06ef0 and its atexit
// destructor 0x142b8a510.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastWalk("fCombatPathingSpeedValueFastWalk", 1.167f);
}   // namespace f4m_142b8a510

// @f4 0x142b8a550
namespace f4m_142b8a550 {
// src: PC_PDB_2019 0x142a06f60: fCombatPathingSpeedValueJog. One definition, two functions: its dynamic initializer 0x142a06f60 and its atexit
// destructor 0x142b8a550.
SettingT<GameSettingCollection> fCombatPathingSpeedValueJog("fCombatPathingSpeedValueJog", 1.33f);
}   // namespace f4m_142b8a550

// @f4 0x142b8a590
namespace f4m_142b8a590 {
// src: PC_PDB_2019 0x142a06fd0: fCombatPathingSpeedValueNone. One definition, two functions: its dynamic initializer 0x142a06fd0 and its atexit
// destructor 0x142b8a590.
SettingT<GameSettingCollection> fCombatPathingSpeedValueNone("fCombatPathingSpeedValueNone", 0.0f);
}   // namespace f4m_142b8a590

// @f4 0x142b8a5d0
namespace f4m_142b8a5d0 {
// src: PC_PDB_2019 0x142a07040: fCombatPathingSpeedValueRun. One definition, two functions: its dynamic initializer 0x142a07040 and its atexit
// destructor 0x142b8a5d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueRun("fCombatPathingSpeedValueRun", 2.0f);
}   // namespace f4m_142b8a5d0

// @f4 0x142b8a610
namespace f4m_142b8a610 {
// src: PC_PDB_2019 0x142a070b0: fCombatPathingSpeedValueSlowRun. One definition, two functions: its dynamic initializer 0x142a070b0 and its atexit
// destructor 0x142b8a610.
SettingT<GameSettingCollection> fCombatPathingSpeedValueSlowRun("fCombatPathingSpeedValueSlowRun", 1.66f);
}   // namespace f4m_142b8a610

// @f4 0x142b8a650
namespace f4m_142b8a650 {
// src: PC_PDB_2019 0x142a07120: fCombatPathingSpeedValueWalk. One definition, two functions: its dynamic initializer 0x142a07120 and its atexit
// destructor 0x142b8a650.
SettingT<GameSettingCollection> fCombatPathingSpeedValueWalk("fCombatPathingSpeedValueWalk", 1.0f);
}   // namespace f4m_142b8a650

// @f4 0x142b8a690
namespace f4m_142b8a690 {
// src: PC_PDB_2019 0x142a07190: fCombatPathingStartRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07190 and its atexit
// destructor 0x142b8a690.
SettingT<GameSettingCollection> fCombatPathingStartRayCastPathDistance("fCombatPathingStartRayCastPathDistance", 512.0f);
}   // namespace f4m_142b8a690

// @f4 0x142b8a6d0
namespace f4m_142b8a6d0 {
// src: PC_PDB_2019 0x142a07200: fCombatPathingStopDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07200 and its atexit
// destructor 0x142b8a6d0.
SettingT<GameSettingCollection> fCombatPathingStopDecelerationMult("fCombatPathingStopDecelerationMult", 4.0f);
}   // namespace f4m_142b8a6d0

// @f4 0x142b8a710
namespace f4m_142b8a710 {
// src: PC_PDB_2019 0x142a07270: fCombatPathingStopImmediateDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07270 and its atexit
// destructor 0x142b8a710.
SettingT<GameSettingCollection> fCombatPathingStopImmediateDecelerationMult("fCombatPathingStopImmediateDecelerationMult", 100000.0f);
}   // namespace f4m_142b8a710

// @f4 0x142b8a750
namespace f4m_142b8a750 {
// src: PC_PDB_2019 0x142a072e0: fCombatPathingStraightPathCheckDistance. One definition, two functions: its dynamic initializer 0x142a072e0 and its atexit
// destructor 0x142b8a750.
SettingT<GameSettingCollection> fCombatPathingStraightPathCheckDistance("fCombatPathingStraightPathCheckDistance", 384.0f);
}   // namespace f4m_142b8a750

// @f4 0x142b8a790
namespace f4m_142b8a790 {
// src: PC_PDB_2019 0x142a07350: fCombatPathingStraightPathIntervalDistance. One definition, two functions: its dynamic initializer 0x142a07350 and its atexit
// destructor 0x142b8a790.
SettingT<GameSettingCollection> fCombatPathingStraightPathIntervalDistance("fCombatPathingStraightPathIntervalDistance", 32.0f);
}   // namespace f4m_142b8a790

// @f4 0x142b8a7d0
namespace f4m_142b8a7d0 {
// src: PC_PDB_2019 0x142a073c0: fCombatPathingStraightPathRadiusMin. One definition, two functions: its dynamic initializer 0x142a073c0 and its atexit
// destructor 0x142b8a7d0.
SettingT<GameSettingCollection> fCombatPathingStraightPathRadiusMin("fCombatPathingStraightPathRadiusMin", 8.0f);
}   // namespace f4m_142b8a7d0

// @f4 0x142b8a810
namespace f4m_142b8a810 {
// src: PC_PDB_2019 0x142a07430: fCombatPathingStraightPathSideEndOffsetMult. One definition, two functions: its dynamic initializer 0x142a07430 and its atexit
// destructor 0x142b8a810.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideEndOffsetMult("fCombatPathingStraightPathSideEndOffsetMult", 1.0f);
}   // namespace f4m_142b8a810

// @f4 0x142b8a850
namespace f4m_142b8a850 {
// src: PC_PDB_2019 0x142a074a0: fCombatPathingStraightPathSideStartOffsetMult. One definition, two functions: its dynamic initializer 0x142a074a0 and its atexit
// destructor 0x142b8a850.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideStartOffsetMult("fCombatPathingStraightPathSideStartOffsetMult", 1.0f);
}   // namespace f4m_142b8a850

// @f4 0x142b8a890
namespace f4m_142b8a890 {
// src: PC_PDB_2019 0x142a07510: fCombatPathingStraightRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07510 and its atexit
// destructor 0x142b8a890.
SettingT<GameSettingCollection> fCombatPathingStraightRayCastPathDistance("fCombatPathingStraightRayCastPathDistance", 1024.0f);
}   // namespace f4m_142b8a890

// @f4 0x142b8a8d0
namespace f4m_142b8a8d0 {
// src: PC_PDB_2019 0x142a07580: fCombatPathingTeleportNodeHeightOffset. One definition, two functions: its dynamic initializer 0x142a07580 and its atexit
// destructor 0x142b8a8d0.
SettingT<GameSettingCollection> fCombatPathingTeleportNodeHeightOffset("fCombatPathingTeleportNodeHeightOffset", -1024.0f);
}   // namespace f4m_142b8a8d0

// @f4 0x142b8a910
namespace f4m_142b8a910 {
// src: PC_PDB_2019 0x142a075f0: fCombatPathingTunnelControllerUpdateTime. One definition, two functions: its dynamic initializer 0x142a075f0 and its atexit
// destructor 0x142b8a910.
SettingT<GameSettingCollection> fCombatPathingTunnelControllerUpdateTime("fCombatPathingTunnelControllerUpdateTime", 0.1f);
}   // namespace f4m_142b8a910

// @f4 0x142b8a950
namespace f4m_142b8a950 {
// src: PC_PDB_2019 0x142a07660: fCombatPathingTunnelExitSearchCost. One definition, two functions: its dynamic initializer 0x142a07660 and its atexit
// destructor 0x142b8a950.
SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost("fCombatPathingTunnelExitSearchCost", 0.0f);
}   // namespace f4m_142b8a950

// @f4 0x142b8a990
namespace f4m_142b8a990 {
// src: PC_PDB_2019 0x142a076d0: fCombatPathingTunnelHavokSearchDistance. One definition, two functions: its dynamic initializer 0x142a076d0 and its atexit
// destructor 0x142b8a990.
SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance("fCombatPathingTunnelHavokSearchDistance", 2048.0f);
}   // namespace f4m_142b8a990

// @f4 0x142b8a9d0
namespace f4m_142b8a9d0 {
// src: PC_PDB_2019 0x142a07740: fCombatPathingTunnelMaximumTime. One definition, two functions: its dynamic initializer 0x142a07740 and its atexit
// destructor 0x142b8a9d0.
SettingT<GameSettingCollection> fCombatPathingTunnelMaximumTime("fCombatPathingTunnelMaximumTime", 7.5f);
}   // namespace f4m_142b8a9d0

// @f4 0x142b8aa10
namespace f4m_142b8aa10 {
// src: PC_PDB_2019 0x142a077b0: fCombatPathingTunnelRestrictTime. One definition, two functions: its dynamic initializer 0x142a077b0 and its atexit
// destructor 0x142b8aa10.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictTime("fCombatPathingTunnelRestrictTime", 5.0f);
}   // namespace f4m_142b8aa10

// @f4 0x142b8aa50
namespace f4m_142b8aa50 {
// src: PC_PDB_2019 0x142a07820: fCombatPathingTunnelRestrictedSearchCost. One definition, two functions: its dynamic initializer 0x142a07820 and its atexit
// destructor 0x142b8aa50.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost("fCombatPathingTunnelRestrictedSearchCost", 1536.0f);
}   // namespace f4m_142b8aa50

// @f4 0x142b8aa90
namespace f4m_142b8aa90 {
// src: PC_PDB_2019 0x142a07890: fCombatPathingTunnelSearchCostDistanceMax. One definition, two functions: its dynamic initializer 0x142a07890 and its atexit
// destructor 0x142b8aa90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax("fCombatPathingTunnelSearchCostDistanceMax", 768.0f);
}   // namespace f4m_142b8aa90

// @f4 0x142b8aad0
namespace f4m_142b8aad0 {
// src: PC_PDB_2019 0x142a07900: fCombatPathingTunnelSearchCostDistanceMin. One definition, two functions: its dynamic initializer 0x142a07900 and its atexit
// destructor 0x142b8aad0.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin("fCombatPathingTunnelSearchCostDistanceMin", 256.0f);
}   // namespace f4m_142b8aad0

// @f4 0x142b8ab10
namespace f4m_142b8ab10 {
// src: PC_PDB_2019 0x142a07970: fCombatPathingTunnelSearchCostMax. One definition, two functions: its dynamic initializer 0x142a07970 and its atexit
// destructor 0x142b8ab10.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax("fCombatPathingTunnelSearchCostMax", 1024.0f);
}   // namespace f4m_142b8ab10

// @f4 0x142b8ab50
namespace f4m_142b8ab50 {
// src: PC_PDB_2019 0x142a079e0: fCombatPathingTunnelSearchCostMin. One definition, two functions: its dynamic initializer 0x142a079e0 and its atexit
// destructor 0x142b8ab50.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin("fCombatPathingTunnelSearchCostMin", 384.0f);
}   // namespace f4m_142b8ab50

// @f4 0x142b8ab90
namespace f4m_142b8ab90 {
// src: PC_PDB_2019 0x142a07a50: fCombatPathingTunnelSearchCurvedPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a07a50 and its atexit
// destructor 0x142b8ab90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin("fCombatPathingTunnelSearchCurvedPathDistanceMin", 512.0f);
}   // namespace f4m_142b8ab90

// @f4 0x142b8abd0
namespace f4m_142b8abd0 {
// src: PC_PDB_2019 0x142a07ac0: fCombatPathingTunnelSpeed. One definition, two functions: its dynamic initializer 0x142a07ac0 and its atexit
// destructor 0x142b8abd0.
SettingT<GameSettingCollection> fCombatPathingTunnelSpeed("fCombatPathingTunnelSpeed", 768.0f);
}   // namespace f4m_142b8abd0

// @f4 0x142b8ac10
namespace f4m_142b8ac10 {
// src: PC_PDB_2019 0x142a07b30: fCombatPathingTunnelTimeMax. One definition, two functions: its dynamic initializer 0x142a07b30 and its atexit
// destructor 0x142b8ac10.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMax("fCombatPathingTunnelTimeMax", 2.0f);
}   // namespace f4m_142b8ac10

// @f4 0x142b8ac50
namespace f4m_142b8ac50 {
// src: PC_PDB_2019 0x142a07ba0: fCombatPathingTunnelTimeMin. One definition, two functions: its dynamic initializer 0x142a07ba0 and its atexit
// destructor 0x142b8ac50.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMin("fCombatPathingTunnelTimeMin", 0.5f);
}   // namespace f4m_142b8ac50

// @f4 0x142b8ac90
namespace f4m_142b8ac90 {
// src: PC_PDB_2019 0x142a07c10: fCombatPathingUpdatePathCostMult. One definition, two functions: its dynamic initializer 0x142a07c10 and its atexit
// destructor 0x142b8ac90.
SettingT<GameSettingCollection> fCombatPathingUpdatePathCostMult("fCombatPathingUpdatePathCostMult", 0.67f);
}   // namespace f4m_142b8ac90

// @f4 0x142b8acd0
namespace f4m_142b8acd0 {
// src: PC_PDB_2019 0x142a07c80: fCombatPerchAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a07c80 and its atexit
// destructor 0x142b8acd0.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMax("fCombatPerchAttackChanceMax", 1.0f);
}   // namespace f4m_142b8acd0

// @f4 0x142b8ad10
namespace f4m_142b8ad10 {
// src: PC_PDB_2019 0x142a07cf0: fCombatPerchAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a07cf0 and its atexit
// destructor 0x142b8ad10.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMin("fCombatPerchAttackChanceMin", 0.0f);
}   // namespace f4m_142b8ad10

// @f4 0x142b8ad50
namespace f4m_142b8ad50 {
// src: PC_PDB_2019 0x142a07d60: fCombatPerchAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a07d60 and its atexit
// destructor 0x142b8ad50.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMax("fCombatPerchAttackTimeMax", 15.0f);
}   // namespace f4m_142b8ad50

// @f4 0x142b8ad90
namespace f4m_142b8ad90 {
// src: PC_PDB_2019 0x142a07dd0: fCombatPerchAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a07dd0 and its atexit
// destructor 0x142b8ad90.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMin("fCombatPerchAttackTimeMin", 7.5f);
}   // namespace f4m_142b8ad90

// @f4 0x142b8add0
namespace f4m_142b8add0 {
// src: PC_PDB_2019 0x142a07e40: fCombatPerchMaxTargetAngle. One definition, two functions: its dynamic initializer 0x142a07e40 and its atexit
// destructor 0x142b8add0.
SettingT<GameSettingCollection> fCombatPerchMaxTargetAngle("fCombatPerchMaxTargetAngle", 75.0f);
}   // namespace f4m_142b8add0

// @f4 0x142b8ae10
namespace f4m_142b8ae10 {
// src: PC_PDB_2019 0x142a07eb0: fCombatPositionAngleBuffer. One definition, two functions: its dynamic initializer 0x142a07eb0 and its atexit
// destructor 0x142b8ae10.
SettingT<GameSettingCollection> fCombatPositionAngleBuffer("fCombatPositionAngleBuffer", 0.25f);
}   // namespace f4m_142b8ae10

// @f4 0x142b8ae50
namespace f4m_142b8ae50 {
// src: PC_PDB_2019 0x142a07f20: fCombatPositionLOFMinimumRange. One definition, two functions: its dynamic initializer 0x142a07f20 and its atexit
// destructor 0x142b8ae50.
SettingT<GameSettingCollection> fCombatPositionLOFMinimumRange("fCombatPositionLOFMinimumRange", 384.0f);
}   // namespace f4m_142b8ae50

// @f4 0x142b8ae90
namespace f4m_142b8ae90 {
// src: PC_PDB_2019 0x142a07f90: fCombatPositionRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a07f90 and its atexit
// destructor 0x142b8ae90.
SettingT<GameSettingCollection> fCombatPositionRadiusBuffer("fCombatPositionRadiusBuffer", 8.0f);
}   // namespace f4m_142b8ae90

// @f4 0x142b8aed0
namespace f4m_142b8aed0 {
// src: PC_PDB_2019 0x142a08000: fCombatProjectileGrenadeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08000 and its atexit
// destructor 0x142b8aed0.
SettingT<GameSettingCollection> fCombatProjectileGrenadeMaxRangeMult("fCombatProjectileGrenadeMaxRangeMult", 1.0f);
}   // namespace f4m_142b8aed0

// @f4 0x142b8af10
namespace f4m_142b8af10 {
// src: PC_PDB_2019 0x142a08070: fCombatProjectileMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08070 and its atexit
// destructor 0x142b8af10.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeMult("fCombatProjectileMaxRangeMult", 0.9f);
}   // namespace f4m_142b8af10

// @f4 0x142b8af50
namespace f4m_142b8af50 {
// src: PC_PDB_2019 0x142a080e0: fCombatQuestActorOffNavmeshTimeThreshold. One definition, two functions: its dynamic initializer 0x142a080e0 and its atexit
// destructor 0x142b8af50.
SettingT<GameSettingCollection> fCombatQuestActorOffNavmeshTimeThreshold("fCombatQuestActorOffNavmeshTimeThreshold", 10.0f);
}   // namespace f4m_142b8af50

// @f4 0x142b8af90
namespace f4m_142b8af90 {
// src: PC_PDB_2019 0x142a08150: fCombatRangeSize. One definition, two functions: its dynamic initializer 0x142a08150 and its atexit
// destructor 0x142b8af90.
SettingT<GameSettingCollection> fCombatRangeSize("fCombatRangeSize", 256.0f);
}   // namespace f4m_142b8af90

// @f4 0x142b8afd0
namespace f4m_142b8afd0 {
// src: PC_PDB_2019 0x142a081c0: fCombatRangedBowAimVariance. One definition, two functions: its dynamic initializer 0x142a081c0 and its atexit
// destructor 0x142b8afd0.
SettingT<GameSettingCollection> fCombatRangedBowAimVariance("fCombatRangedBowAimVariance", 0.9f);
}   // namespace f4m_142b8afd0
