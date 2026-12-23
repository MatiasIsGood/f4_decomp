// src/f4staging/f4blk_142c00000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c02020
namespace f4m_142c02020 {
// src: PC_PDB_2019 0x142b38c10: fFindMaxSpeedMinParamIncrementPercentSC. One definition, two functions: its dynamic initializer 0x142b38c10 and its atexit
// destructor 0x142c02020.
SettingT<INISettingCollection> fFindMaxSpeedMinParamIncrementPercentSC("fFindMaxSpeedMinParamIncrementPercent:Pathfinding", 0.1f);
}   // namespace f4m_142c02020

// @f4 0x142c02060
namespace f4m_142c02060 {
// src: PC_PDB_2019 0x142b38ce0: iFindMaxSpeedMinIterationCountSC. One definition, two functions: its dynamic initializer 0x142b38ce0 and its atexit
// destructor 0x142c02060.
SettingT<INISettingCollection> iFindMaxSpeedMinIterationCountSC("iFindMaxSpeedMinIterationCount:Pathfinding", 10);
}   // namespace f4m_142c02060

// @f4 0x142c020a0
namespace f4m_142c020a0 {
// src: PC_PDB_2019 0x142b38d80: bBackgroundPathing. One definition, two functions: its dynamic initializer 0x142b38d80 and its atexit
// destructor 0x142c020a0.
SettingT<INISettingCollection> bBackgroundPathing("bBackgroundPathing:Pathfinding", true);
}   // namespace f4m_142c020a0

// @f4 0x142c020e0
namespace f4m_142c020e0 {
// src: PC_PDB_2019 0x142b38de0: bDisableUnloadedPathsSC. One definition, two functions: its dynamic initializer 0x142b38de0 and its atexit
// destructor 0x142c020e0.
SettingT<INISettingCollection> bDisableUnloadedPathsSC("bDisableUnloadedPaths:Pathfinding", false);
}   // namespace f4m_142c020e0

// @f4 0x142c02120
namespace f4m_142c02120 {
// src: PC_PDB_2019 0x142b38e60: fPathManagerDebugInfoWindowSC. One definition, two functions: its dynamic initializer 0x142b38e60 and its atexit
// destructor 0x142c02120.
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);
}   // namespace f4m_142c02120

// @f4 0x142c02160
namespace f4m_142c02160 {
// src: PC_PDB_2019 0x142b38f10: iMaxQueuedPathingRequests. One definition, two functions: its dynamic initializer 0x142b38f10 and its atexit
// destructor 0x142c02160.
SettingT<INISettingCollection> iMaxQueuedPathingRequests("iMaxQueuedPathingRequests:Pathfinding", 50);
}   // namespace f4m_142c02160

// @f4 0x142c021e0
namespace f4m_142c021e0 {
// src: PC_PDB_2019 0x142b392c0: fPOVSmootherAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142b392c0 and its atexit
// destructor 0x142c021e0.
SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);
}   // namespace f4m_142c021e0

// @f4 0x142c02670
namespace f4m_142c02670 {
// src: PC_PDB_2019 0x142b3a500: fTweenerAnimDurationOffsetS. One definition, two functions: its dynamic initializer 0x142b3a500 and its atexit
// destructor 0x142c02670.
SettingT<INISettingCollection> fTweenerAnimDurationOffsetS("fTweenerAnimDurationOffset:Pathfinding", 0.1f);
}   // namespace f4m_142c02670

// @f4 0x142c026c0
namespace f4m_142c026c0 {
// src: PC_PDB_2019 0x142b3a6f0: bWarnIfHighLevelSearchFailsS. One definition, two functions: its dynamic initializer 0x142b3a6f0 and its atexit
// destructor 0x142c026c0.
SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);
}   // namespace f4m_142c026c0

// @f4 0x142c02700
namespace f4m_142c02700 {
// src: PC_PDB_2019 0x142b3a770: fMinimalUsePathingCostSC. One definition, two functions: its dynamic initializer 0x142b3a770 and its atexit
// destructor 0x142c02700.
SettingT<INISettingCollection> fMinimalUsePathingCostSC("fMinimalUsePathingCost:Pathfinding", 409600.0f);
}   // namespace f4m_142c02700

// @f4 0x142c027d0
namespace f4m_142c027d0 {
// src: PC_PDB_2019 0x142b3ac30: fBackPedalAngle. One definition, two functions: its dynamic initializer 0x142b3ac30 and its atexit
// destructor 0x142c027d0.
SettingT<INISettingCollection> fBackPedalAngle("fBackPedalAngle:Pathfinding", 160.0f);
}   // namespace f4m_142c027d0

// @f4 0x142c02910
namespace f4m_142c02910 {
// src: PC_PDB_2019 0x142b3b0b0: fMaxDistFromPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b0b0 and its atexit
// destructor 0x142c02910.
SettingT<INISettingCollection> fMaxDistFromPathRadiusMult("fMaxDistFromPathRadiusMult:Pathfinding", 5.0f);
}   // namespace f4m_142c02910

// @f4 0x142c02990
namespace f4m_142c02990 {
// src: PC_PDB_2019 0x142b3b190: fRotateTowardsPathThreshold. One definition, two functions: its dynamic initializer 0x142b3b190 and its atexit
// destructor 0x142c02990.
SettingT<INISettingCollection> fRotateTowardsPathThreshold("fRotateTowardsPathThreshold:Pathfinding", 5.0f);
}   // namespace f4m_142c02990

// @f4 0x142c029d0
namespace f4m_142c029d0 {
// src: PC_PDB_2019 0x142b3b200: fShortPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b200 and its atexit
// destructor 0x142c029d0.
SettingT<INISettingCollection> fShortPathRadiusMult("fShortPathRadiusMult:Pathfinding", 2.0f);
}   // namespace f4m_142c029d0

// @f4 0x142c02a10
namespace f4m_142c02a10 {
// src: PC_PDB_2019 0x142b3b2b0: fTeleportNodeAngleToleranceSC. One definition, two functions: its dynamic initializer 0x142b3b2b0 and its atexit
// destructor 0x142c02a10.
SettingT<INISettingCollection> fTeleportNodeAngleToleranceSC("fTeleportNodeAngleTolerance:Pathfinding", 5.0f);
}   // namespace f4m_142c02a10

// @f4 0x142c02a60
namespace f4m_142c02a60 {
// src: PC_PDB_2019 0x142b3b320: uiMaxFailedUpdatesWaitingForPath. One definition, two functions: its dynamic initializer 0x142b3b320 and its atexit
// destructor 0x142c02a60.
SettingT<INISettingCollection> uiMaxFailedUpdatesWaitingForPath("uiMaxFailedUpdatesWaitingForPath:Pathfinding", 60u);
}   // namespace f4m_142c02a60

// @f4 0x142c02ab0
namespace f4m_142c02ab0 {
// src: PC_PDB_2019 0x142b3b450: fAvoidPreferredTriangleCrossingMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b450 and its atexit
// destructor 0x142c02ab0.
SettingT<INISettingCollection> fAvoidPreferredTriangleCrossingMultiplierSC("fAvoidPreferredTriangleCrossingMultiplier:Pathfinding", 10.0f);
}   // namespace f4m_142c02ab0

// @f4 0x142c02af0
namespace f4m_142c02af0 {
// src: PC_PDB_2019 0x142b3b4c0: fAvoidPreferredTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b4c0 and its atexit
// destructor 0x142c02af0.
SettingT<INISettingCollection> fAvoidPreferredTriangleMultiplierSC("fAvoidPreferredTriangleMultiplier:Pathfinding", 3.0f);
}   // namespace f4m_142c02af0

// @f4 0x142c02b30
namespace f4m_142c02b30 {
// src: PC_PDB_2019 0x142b3b530: fBadTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b530 and its atexit
// destructor 0x142c02b30.
SettingT<INISettingCollection> fBadTriangleMultiplierSC("fBadTriangleMultiplier:Pathfinding", 100.0f);
}   // namespace f4m_142c02b30

// @f4 0x142c02b70
namespace f4m_142c02b70 {
// src: PC_PDB_2019 0x142b3b5a0: fMaxEdgeLengthSC. One definition, two functions: its dynamic initializer 0x142b3b5a0 and its atexit
// destructor 0x142c02b70.
SettingT<INISettingCollection> fMaxEdgeLengthSC("fMaxEdgeLength:Pathfinding", 512.0f);
}   // namespace f4m_142c02b70

// @f4 0x142c02bb0
namespace f4m_142c02bb0 {
// src: PC_PDB_2019 0x142b3b610: fPathingLargeActorRadius. One definition, two functions: its dynamic initializer 0x142b3b610 and its atexit
// destructor 0x142c02bb0.
SettingT<INISettingCollection> fPathingLargeActorRadius("fPathingLargeActorRadius:Pathfinding", 80.0f);
}   // namespace f4m_142c02bb0

// @f4 0x142c02bf0
namespace f4m_142c02bf0 {
// src: PC_PDB_2019 0x142b3b680: fPreferredTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b680 and its atexit
// destructor 0x142c02bf0.
SettingT<INISettingCollection> fPreferredTriangleMultiplierSC("fPreferredTriangleMultiplier:Pathfinding", 0.01f);
}   // namespace f4m_142c02bf0

// @f4 0x142c02c30
namespace f4m_142c02c30 {
// src: PC_PDB_2019 0x142b3b6f0: fWaterTriangleCostMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b6f0 and its atexit
// destructor 0x142c02c30.
SettingT<INISettingCollection> fWaterTriangleCostMultiplierSC("fWaterTriangleCostMultiplier:Pathfinding", 4.0f);
}   // namespace f4m_142c02c30

// @f4 0x142c02c70
namespace f4m_142c02c70 {
// src: PC_PDB_2019 0x142b3b760: fWaterTriangleCrossingCostMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b760 and its atexit
// destructor 0x142c02c70.
SettingT<INISettingCollection> fWaterTriangleCrossingCostMultiplierSC("fWaterTriangleCrossingCostMultiplier:Pathfinding", 5.0f);
}   // namespace f4m_142c02c70

// @f4 0x142c02cb0
namespace f4m_142c02cb0 {
// src: PC_PDB_2019 0x142b3b830: fMaxFitnessMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b830 and its atexit
// destructor 0x142c02cb0.
SettingT<INISettingCollection> fMaxFitnessMultiplierSC("fMaxFitnessMultiplier:Pathfinding", 2.0f);
}   // namespace f4m_142c02cb0
