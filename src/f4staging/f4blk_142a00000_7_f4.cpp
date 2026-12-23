// src/f4staging/f4blk_142a00000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a07040
namespace f4m_142a07040 {
// src: PC_PDB_2019 0x142a07040: fCombatPathingSpeedValueRun. One definition, two functions: its dynamic initializer 0x142a07040 and its atexit
// destructor 0x142b8a5d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueRun("fCombatPathingSpeedValueRun", 2.0f);
}   // namespace f4m_142a07040

// @f4 0x142a07200
namespace f4m_142a07200 {
// src: PC_PDB_2019 0x142a07200: fCombatPathingStopDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07200 and its atexit
// destructor 0x142b8a6d0.
SettingT<GameSettingCollection> fCombatPathingStopDecelerationMult("fCombatPathingStopDecelerationMult", 4.0f);
}   // namespace f4m_142a07200

// @f4 0x142a07270
namespace f4m_142a07270 {
// src: PC_PDB_2019 0x142a07270: fCombatPathingStopImmediateDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07270 and its atexit
// destructor 0x142b8a710.
SettingT<GameSettingCollection> fCombatPathingStopImmediateDecelerationMult("fCombatPathingStopImmediateDecelerationMult", 100000.0f);
}   // namespace f4m_142a07270

// @f4 0x142a072e0
namespace f4m_142a072e0 {
// src: PC_PDB_2019 0x142a072e0: fCombatPathingStraightPathCheckDistance. One definition, two functions: its dynamic initializer 0x142a072e0 and its atexit
// destructor 0x142b8a750.
SettingT<GameSettingCollection> fCombatPathingStraightPathCheckDistance("fCombatPathingStraightPathCheckDistance", 384.0f);
}   // namespace f4m_142a072e0

// @f4 0x142a073c0
namespace f4m_142a073c0 {
// src: PC_PDB_2019 0x142a073c0: fCombatPathingStraightPathRadiusMin. One definition, two functions: its dynamic initializer 0x142a073c0 and its atexit
// destructor 0x142b8a7d0.
SettingT<GameSettingCollection> fCombatPathingStraightPathRadiusMin("fCombatPathingStraightPathRadiusMin", 8.0f);
}   // namespace f4m_142a073c0

// @f4 0x142a07430
namespace f4m_142a07430 {
// src: PC_PDB_2019 0x142a07430: fCombatPathingStraightPathSideEndOffsetMult. One definition, two functions: its dynamic initializer 0x142a07430 and its atexit
// destructor 0x142b8a810.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideEndOffsetMult("fCombatPathingStraightPathSideEndOffsetMult", 1.0f);
}   // namespace f4m_142a07430

// @f4 0x142a074a0
namespace f4m_142a074a0 {
// src: PC_PDB_2019 0x142a074a0: fCombatPathingStraightPathSideStartOffsetMult. One definition, two functions: its dynamic initializer 0x142a074a0 and its atexit
// destructor 0x142b8a850.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideStartOffsetMult("fCombatPathingStraightPathSideStartOffsetMult", 1.0f);
}   // namespace f4m_142a074a0

// @f4 0x142a07510
namespace f4m_142a07510 {
// src: PC_PDB_2019 0x142a07510: fCombatPathingStraightRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07510 and its atexit
// destructor 0x142b8a890.
SettingT<GameSettingCollection> fCombatPathingStraightRayCastPathDistance("fCombatPathingStraightRayCastPathDistance", 1024.0f);
}   // namespace f4m_142a07510

// @f4 0x142a07580
namespace f4m_142a07580 {
// src: PC_PDB_2019 0x142a07580: fCombatPathingTeleportNodeHeightOffset. One definition, two functions: its dynamic initializer 0x142a07580 and its atexit
// destructor 0x142b8a8d0.
SettingT<GameSettingCollection> fCombatPathingTeleportNodeHeightOffset("fCombatPathingTeleportNodeHeightOffset", -1024.0f);
}   // namespace f4m_142a07580

// @f4 0x142a075f0
namespace f4m_142a075f0 {
// src: PC_PDB_2019 0x142a075f0: fCombatPathingTunnelControllerUpdateTime. One definition, two functions: its dynamic initializer 0x142a075f0 and its atexit
// destructor 0x142b8a910.
SettingT<GameSettingCollection> fCombatPathingTunnelControllerUpdateTime("fCombatPathingTunnelControllerUpdateTime", 0.1f);
}   // namespace f4m_142a075f0

// @f4 0x142a07660
namespace f4m_142a07660 {
// src: PC_PDB_2019 0x142a07660: fCombatPathingTunnelExitSearchCost. One definition, two functions: its dynamic initializer 0x142a07660 and its atexit
// destructor 0x142b8a950.
SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost("fCombatPathingTunnelExitSearchCost", 0.0f);
}   // namespace f4m_142a07660

// @f4 0x142a076d0
namespace f4m_142a076d0 {
// src: PC_PDB_2019 0x142a076d0: fCombatPathingTunnelHavokSearchDistance. One definition, two functions: its dynamic initializer 0x142a076d0 and its atexit
// destructor 0x142b8a990.
SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance("fCombatPathingTunnelHavokSearchDistance", 2048.0f);
}   // namespace f4m_142a076d0

// @f4 0x142a07740
namespace f4m_142a07740 {
// src: PC_PDB_2019 0x142a07740: fCombatPathingTunnelMaximumTime. One definition, two functions: its dynamic initializer 0x142a07740 and its atexit
// destructor 0x142b8a9d0.
SettingT<GameSettingCollection> fCombatPathingTunnelMaximumTime("fCombatPathingTunnelMaximumTime", 7.5f);
}   // namespace f4m_142a07740

// @f4 0x142a077b0
namespace f4m_142a077b0 {
// src: PC_PDB_2019 0x142a077b0: fCombatPathingTunnelRestrictTime. One definition, two functions: its dynamic initializer 0x142a077b0 and its atexit
// destructor 0x142b8aa10.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictTime("fCombatPathingTunnelRestrictTime", 5.0f);
}   // namespace f4m_142a077b0

// @f4 0x142a07820
namespace f4m_142a07820 {
// src: PC_PDB_2019 0x142a07820: fCombatPathingTunnelRestrictedSearchCost. One definition, two functions: its dynamic initializer 0x142a07820 and its atexit
// destructor 0x142b8aa50.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost("fCombatPathingTunnelRestrictedSearchCost", 1536.0f);
}   // namespace f4m_142a07820

// @f4 0x142a07890
namespace f4m_142a07890 {
// src: PC_PDB_2019 0x142a07890: fCombatPathingTunnelSearchCostDistanceMax. One definition, two functions: its dynamic initializer 0x142a07890 and its atexit
// destructor 0x142b8aa90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax("fCombatPathingTunnelSearchCostDistanceMax", 768.0f);
}   // namespace f4m_142a07890

// @f4 0x142a07900
namespace f4m_142a07900 {
// src: PC_PDB_2019 0x142a07900: fCombatPathingTunnelSearchCostDistanceMin. One definition, two functions: its dynamic initializer 0x142a07900 and its atexit
// destructor 0x142b8aad0.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin("fCombatPathingTunnelSearchCostDistanceMin", 256.0f);
}   // namespace f4m_142a07900

// @f4 0x142a07970
namespace f4m_142a07970 {
// src: PC_PDB_2019 0x142a07970: fCombatPathingTunnelSearchCostMax. One definition, two functions: its dynamic initializer 0x142a07970 and its atexit
// destructor 0x142b8ab10.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax("fCombatPathingTunnelSearchCostMax", 1024.0f);
}   // namespace f4m_142a07970

// @f4 0x142a079e0
namespace f4m_142a079e0 {
// src: PC_PDB_2019 0x142a079e0: fCombatPathingTunnelSearchCostMin. One definition, two functions: its dynamic initializer 0x142a079e0 and its atexit
// destructor 0x142b8ab50.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin("fCombatPathingTunnelSearchCostMin", 384.0f);
}   // namespace f4m_142a079e0

// @f4 0x142a07a50
namespace f4m_142a07a50 {
// src: PC_PDB_2019 0x142a07a50: fCombatPathingTunnelSearchCurvedPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a07a50 and its atexit
// destructor 0x142b8ab90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin("fCombatPathingTunnelSearchCurvedPathDistanceMin", 512.0f);
}   // namespace f4m_142a07a50

// @f4 0x142a07ac0
namespace f4m_142a07ac0 {
// src: PC_PDB_2019 0x142a07ac0: fCombatPathingTunnelSpeed. One definition, two functions: its dynamic initializer 0x142a07ac0 and its atexit
// destructor 0x142b8abd0.
SettingT<GameSettingCollection> fCombatPathingTunnelSpeed("fCombatPathingTunnelSpeed", 768.0f);
}   // namespace f4m_142a07ac0

// @f4 0x142a07b30
namespace f4m_142a07b30 {
// src: PC_PDB_2019 0x142a07b30: fCombatPathingTunnelTimeMax. One definition, two functions: its dynamic initializer 0x142a07b30 and its atexit
// destructor 0x142b8ac10.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMax("fCombatPathingTunnelTimeMax", 2.0f);
}   // namespace f4m_142a07b30

// @f4 0x142a07ba0
namespace f4m_142a07ba0 {
// src: PC_PDB_2019 0x142a07ba0: fCombatPathingTunnelTimeMin. One definition, two functions: its dynamic initializer 0x142a07ba0 and its atexit
// destructor 0x142b8ac50.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMin("fCombatPathingTunnelTimeMin", 0.5f);
}   // namespace f4m_142a07ba0

// @f4 0x142a07c10
namespace f4m_142a07c10 {
// src: PC_PDB_2019 0x142a07c10: fCombatPathingUpdatePathCostMult. One definition, two functions: its dynamic initializer 0x142a07c10 and its atexit
// destructor 0x142b8ac90.
SettingT<GameSettingCollection> fCombatPathingUpdatePathCostMult("fCombatPathingUpdatePathCostMult", 0.67f);
}   // namespace f4m_142a07c10

// @f4 0x142a07c80
namespace f4m_142a07c80 {
// src: PC_PDB_2019 0x142a07c80: fCombatPerchAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a07c80 and its atexit
// destructor 0x142b8acd0.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMax("fCombatPerchAttackChanceMax", 1.0f);
}   // namespace f4m_142a07c80

// @f4 0x142a07cf0
namespace f4m_142a07cf0 {
// src: PC_PDB_2019 0x142a07cf0: fCombatPerchAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a07cf0 and its atexit
// destructor 0x142b8ad10.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMin("fCombatPerchAttackChanceMin", 0.0f);
}   // namespace f4m_142a07cf0

// @f4 0x142a07d60
namespace f4m_142a07d60 {
// src: PC_PDB_2019 0x142a07d60: fCombatPerchAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a07d60 and its atexit
// destructor 0x142b8ad50.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMax("fCombatPerchAttackTimeMax", 15.0f);
}   // namespace f4m_142a07d60

// @f4 0x142a07dd0
namespace f4m_142a07dd0 {
// src: PC_PDB_2019 0x142a07dd0: fCombatPerchAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a07dd0 and its atexit
// destructor 0x142b8ad90.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMin("fCombatPerchAttackTimeMin", 7.5f);
}   // namespace f4m_142a07dd0

// @f4 0x142a07e40
namespace f4m_142a07e40 {
// src: PC_PDB_2019 0x142a07e40: fCombatPerchMaxTargetAngle. One definition, two functions: its dynamic initializer 0x142a07e40 and its atexit
// destructor 0x142b8add0.
SettingT<GameSettingCollection> fCombatPerchMaxTargetAngle("fCombatPerchMaxTargetAngle", 75.0f);
}   // namespace f4m_142a07e40

// @f4 0x142a07f20
namespace f4m_142a07f20 {
// src: PC_PDB_2019 0x142a07f20: fCombatPositionLOFMinimumRange. One definition, two functions: its dynamic initializer 0x142a07f20 and its atexit
// destructor 0x142b8ae50.
SettingT<GameSettingCollection> fCombatPositionLOFMinimumRange("fCombatPositionLOFMinimumRange", 384.0f);
}   // namespace f4m_142a07f20

// @f4 0x142a07f90
namespace f4m_142a07f90 {
// src: PC_PDB_2019 0x142a07f90: fCombatPositionRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a07f90 and its atexit
// destructor 0x142b8ae90.
SettingT<GameSettingCollection> fCombatPositionRadiusBuffer("fCombatPositionRadiusBuffer", 8.0f);
}   // namespace f4m_142a07f90
