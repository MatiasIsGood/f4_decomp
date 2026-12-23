// src/f4staging/f4blk_142c00000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c03120
namespace f4m_142c03120 {
// src: PC_PDB_2019 0x142b3c310: fPathingFaceTargetLenToSourcePadScaleSC. One definition, two functions: its dynamic initializer 0x142b3c310 and its atexit
// destructor 0x142c03120.
SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);
}   // namespace f4m_142c03120

// @f4 0x142c031a0
namespace f4m_142c031a0 {
// src: PC_PDB_2019 0x142b3c640: fTweeningMaxPercentSpeedDeltaSC. One definition, two functions: its dynamic initializer 0x142b3c640 and its atexit
// destructor 0x142c031a0.
SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC("fTweeningMaxPercentSpeedDelta:Pathfinding", 0.2f);
}   // namespace f4m_142c031a0

// @f4 0x142c03300
namespace f4m_142c03300 {
// src: PC_PDB_2019 0x142b3cd30: bFacePathVectorSC. One definition, two functions: its dynamic initializer 0x142b3cd30 and its atexit
// destructor 0x142c03300.
SettingT<INISettingCollection> bFacePathVectorSC("bFacePathVector:Pathfinding", true);
}   // namespace f4m_142c03300

// @f4 0x142c03340
namespace f4m_142c03340 {
// src: PC_PDB_2019 0x142b3cdb0: fMaxCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3cdb0 and its atexit
// destructor 0x142c03340.
SettingT<INISettingCollection> fMaxCollisionTimeSC("fMaxCollisionTime:Pathfinding", 1.0f);
}   // namespace f4m_142c03340

// @f4 0x142c03380
namespace f4m_142c03380 {
// src: PC_PDB_2019 0x142b3ce20: fMinCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3ce20 and its atexit
// destructor 0x142c03380.
SettingT<INISettingCollection> fMinCollisionTimeSC("fMinCollisionTime:Pathfinding", 0.25f);
}   // namespace f4m_142c03380

// @f4 0x142c033c0
namespace f4m_142c033c0 {
// src: PC_PDB_2019 0x142b3ce90: fSlowDownMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3ce90 and its atexit
// destructor 0x142c033c0.
SettingT<INISettingCollection> fSlowDownMultiplierSC("fSlowDownMultiplier:Pathfinding", 0.5f);
}   // namespace f4m_142c033c0

// @f4 0x142c03460
namespace f4m_142c03460 {
// src: PC_PDB_2019 0x142b3d2d0: fFlightBankScaleC. One definition, two functions: its dynamic initializer 0x142b3d2d0 and its atexit
// destructor 0x142c03460.
SettingT<INISettingCollection> fFlightBankScaleC("fFlightBankScale:Pathfinding", 1.0f);
}   // namespace f4m_142c03460

// @f4 0x142c034a0
namespace f4m_142c034a0 {
// src: PC_PDB_2019 0x142b3d340: fFlightDistToStopGoalForEaseInC. One definition, two functions: its dynamic initializer 0x142b3d340 and its atexit
// destructor 0x142c034a0.
SettingT<INISettingCollection> fFlightDistToStopGoalForEaseInC("fFlightDistToStopGoalForEaseIn:Pathfinding", 400.0f);
}   // namespace f4m_142c034a0

// @f4 0x142c034e0
namespace f4m_142c034e0 {
// src: PC_PDB_2019 0x142b3d3b0: fFlightPathFaceTargetDistScaleC. One definition, two functions: its dynamic initializer 0x142b3d3b0 and its atexit
// destructor 0x142c034e0.
SettingT<INISettingCollection> fFlightPathFaceTargetDistScaleC("fFlightPathFaceTargetDistScale:Pathfinding", 1.5f);
}   // namespace f4m_142c034e0

// @f4 0x142c03520
namespace f4m_142c03520 {
// src: PC_PDB_2019 0x142b3d420: fFlightSpeedGainC. One definition, two functions: its dynamic initializer 0x142b3d420 and its atexit
// destructor 0x142c03520.
SettingT<INISettingCollection> fFlightSpeedGainC("fFlightSpeedGain:Pathfinding", 0.03f);
}   // namespace f4m_142c03520

// @f4 0x142c03560
namespace f4m_142c03560 {
// src: PC_PDB_2019 0x142b3d490: fFlightStopGoalEaseInGainC. One definition, two functions: its dynamic initializer 0x142b3d490 and its atexit
// destructor 0x142c03560.
SettingT<INISettingCollection> fFlightStopGoalEaseInGainC("fFlightStopGoalEaseInGain:Pathfinding", 0.1f);
}   // namespace f4m_142c03560

// @f4 0x142c035a0
namespace f4m_142c035a0 {
// src: PC_PDB_2019 0x142b3d500: fFlightStopGoalEaseInScaleC. One definition, two functions: its dynamic initializer 0x142b3d500 and its atexit
// destructor 0x142c035a0.
SettingT<INISettingCollection> fFlightStopGoalEaseInScaleC("fFlightStopGoalEaseInScale:Pathfinding", 0.1f);
}   // namespace f4m_142c035a0

// @f4 0x142c035e0
namespace f4m_142c035e0 {
// src: PC_PDB_2019 0x142b3d570: fFlightTweenGainC. One definition, two functions: its dynamic initializer 0x142b3d570 and its atexit
// destructor 0x142c035e0.
SettingT<INISettingCollection> fFlightTweenGainC("fFlightTweenGain:Pathfinding", 0.1f);
}   // namespace f4m_142c035e0

// @f4 0x142c036c0
namespace f4m_142c036c0 {
// src: PC_PDB_2019 0x142b3da10: fAvoidNodeCostSC. One definition, two functions: its dynamic initializer 0x142b3da10 and its atexit
// destructor 0x142c036c0.
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);
}   // namespace f4m_142c036c0

// @f4 0x142c03950
namespace f4m_142c03950 {
// src: PC_PDB_2019 0x142b3e080: fAngleGainRotationSpeedScaleC. One definition, two functions: its dynamic initializer 0x142b3e080 and its atexit
// destructor 0x142c03950.
SettingT<INISettingCollection> fAngleGainRotationSpeedScaleC("fAngleGainRotationSpeedMinScale:Pathfinding", 0.5f);
}   // namespace f4m_142c03950

// @f4 0x142c03990
namespace f4m_142c03990 {
// src: PC_PDB_2019 0x142b3e0f0: fAngleGainSpeedMinScaleC. One definition, two functions: its dynamic initializer 0x142b3e0f0 and its atexit
// destructor 0x142c03990.
SettingT<INISettingCollection> fAngleGainSpeedMinScaleC("fAngleGainSpeedMinScale:Pathfinding", 0.75f);
}   // namespace f4m_142c03990

// @f4 0x142c03ab0
namespace f4m_142c03ab0 {
// src: PC_PDB_2019 0x142b3ea30: fNavmeshBoundsMinTimeOfImpactSC. One definition, two functions: its dynamic initializer 0x142b3ea30 and its atexit
// destructor 0x142c03ab0.
SettingT<INISettingCollection> fNavmeshBoundsMinTimeOfImpactSC("fNavmeshBoundsMinTimeOfImpact:Pathfinding", 0.0333f);
}   // namespace f4m_142c03ab0

// @f4 0x142c03b10
namespace f4m_142c03b10 {
// src: PC_PDB_2019 0x142b3eca0: bAvoidBoxTriggersFailure. One definition, two functions: its dynamic initializer 0x142b3eca0 and its atexit
// destructor 0x142c03b10.
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
}   // namespace f4m_142c03b10

// @f4 0x142c03b50
namespace f4m_142c03b50 {
// src: PC_PDB_2019 0x142b3ed00: bUseActorAvoidBox. One definition, two functions: its dynamic initializer 0x142b3ed00 and its atexit
// destructor 0x142c03b50.
SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
}   // namespace f4m_142c03b50

// @f4 0x142c03b90
namespace f4m_142c03b90 {
// src: PC_PDB_2019 0x142b3ed60: fDefaultAvoidBoxAvoidNodeRadiusSC. One definition, two functions: its dynamic initializer 0x142b3ed60 and its atexit
// destructor 0x142c03b90.
SettingT<INISettingCollection> fDefaultAvoidBoxAvoidNodeRadiusSC("fDefaultAvoidBoxAvoidNodeRadius:Pathfinding", 32.0f);
}   // namespace f4m_142c03b90

// @f4 0x142c03bd0
namespace f4m_142c03bd0 {
// src: PC_PDB_2019 0x142b3edf0: fMaxDistanceToOpenDoor. One definition, two functions: its dynamic initializer 0x142b3edf0 and its atexit
// destructor 0x142c03bd0.
SettingT<INISettingCollection> fMaxDistanceToOpenDoor("fMaxDistanceToOpenDoor:Pathfinding", 150.0f);
}   // namespace f4m_142c03bd0

// @f4 0x142c03f80
namespace f4m_142c03f80 {
// src: PC_PDB_2019 0x142b402d0: fMaxHeightFromNavmeshToObstacleBoxBottomC. One definition, two functions: its dynamic initializer 0x142b402d0 and its atexit
// destructor 0x142c03f80.
SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);
}   // namespace f4m_142c03f80

// @f4 0x142c03fc0
namespace f4m_142c03fc0 {
// src: PC_PDB_2019 0x142b40340: fMaxHeightFromObstacleBoxTopToNavmeshC. One definition, two functions: its dynamic initializer 0x142b40340 and its atexit
// destructor 0x142c03fc0.
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);
}   // namespace f4m_142c03fc0
