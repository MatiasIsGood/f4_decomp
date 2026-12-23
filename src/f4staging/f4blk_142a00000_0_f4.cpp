// src/f4staging/f4blk_142a00000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a00040
namespace f4m_142a00040 {
// src: PC_PDB_2019 0x142a00040: fCombatFleeAllyDistanceMax. One definition, two functions: its dynamic initializer 0x142a00040 and its atexit
// destructor 0x142b865d0.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMax("fCombatFleeAllyDistanceMax", 4096.0f);
}   // namespace f4m_142a00040

// @f4 0x142a000b0
namespace f4m_142a000b0 {
// src: PC_PDB_2019 0x142a000b0: fCombatFleeAllyDistanceMin. One definition, two functions: its dynamic initializer 0x142a000b0 and its atexit
// destructor 0x142b86610.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMin("fCombatFleeAllyDistanceMin", 1536.0f);
}   // namespace f4m_142a000b0

// @f4 0x142a00120
namespace f4m_142a00120 {
// src: PC_PDB_2019 0x142a00120: fCombatFleeAllyRadius. One definition, two functions: its dynamic initializer 0x142a00120 and its atexit
// destructor 0x142b86650.
SettingT<GameSettingCollection> fCombatFleeAllyRadius("fCombatFleeAllyRadius", 64.0f);
}   // namespace f4m_142a00120

// @f4 0x142a00200
namespace f4m_142a00200 {
// src: PC_PDB_2019 0x142a00200: fCombatFleeCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a00200 and its atexit
// destructor 0x142b866d0.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin("fCombatFleeCoverDistanceMin", 1024.0f);
}   // namespace f4m_142a00200

// @f4 0x142a00270
namespace f4m_142a00270 {
// src: PC_PDB_2019 0x142a00270: fCombatFleeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a00270 and its atexit
// destructor 0x142b86710.
SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance("fCombatFleeCoverSearchDistance", 4096.0f);
}   // namespace f4m_142a00270

// @f4 0x142a002e0
namespace f4m_142a002e0 {
// src: PC_PDB_2019 0x142a002e0: fCombatFleeCoverSearchRadius. One definition, two functions: its dynamic initializer 0x142a002e0 and its atexit
// destructor 0x142b86750.
SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius("fCombatFleeCoverSearchRadius", 3072.0f);
}   // namespace f4m_142a002e0

// @f4 0x142a00350
namespace f4m_142a00350 {
// src: PC_PDB_2019 0x142a00350: fCombatFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a00350 and its atexit
// destructor 0x142b86790.
SettingT<GameSettingCollection> fCombatFleeDistanceExterior("fCombatFleeDistanceExterior", 4096.0f);
}   // namespace f4m_142a00350

// @f4 0x142a003c0
namespace f4m_142a003c0 {
// src: PC_PDB_2019 0x142a003c0: fCombatFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a003c0 and its atexit
// destructor 0x142b867d0.
SettingT<GameSettingCollection> fCombatFleeDistanceInterior("fCombatFleeDistanceInterior", 2048.0f);
}   // namespace f4m_142a003c0

// @f4 0x142a00430
namespace f4m_142a00430 {
// src: PC_PDB_2019 0x142a00430: fCombatFleeDoorDistanceMax. One definition, two functions: its dynamic initializer 0x142a00430 and its atexit
// destructor 0x142b86810.
SettingT<GameSettingCollection> fCombatFleeDoorDistanceMax("fCombatFleeDoorDistanceMax", 1024.0f);
}   // namespace f4m_142a00430

// @f4 0x142a004a0
namespace f4m_142a004a0 {
// src: PC_PDB_2019 0x142a004a0: fCombatFleeDoorTargetCheckDistance. One definition, two functions: its dynamic initializer 0x142a004a0 and its atexit
// destructor 0x142b86850.
SettingT<GameSettingCollection> fCombatFleeDoorTargetCheckDistance("fCombatFleeDoorTargetCheckDistance", 128.0f);
}   // namespace f4m_142a004a0

// @f4 0x142a00510
namespace f4m_142a00510 {
// src: PC_PDB_2019 0x142a00510: fCombatFleeInitialDoorRestrictChance. One definition, two functions: its dynamic initializer 0x142a00510 and its atexit
// destructor 0x142b86890.
SettingT<GameSettingCollection> fCombatFleeInitialDoorRestrictChance("fCombatFleeInitialDoorRestrictChance", 0.75f);
}   // namespace f4m_142a00510

// @f4 0x142a00580
namespace f4m_142a00580 {
// src: PC_PDB_2019 0x142a00580: fCombatFleeLastDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a00580 and its atexit
// destructor 0x142b868d0.
SettingT<GameSettingCollection> fCombatFleeLastDoorRestrictTime("fCombatFleeLastDoorRestrictTime", 30.0f);
}   // namespace f4m_142a00580

// @f4 0x142a005f0
namespace f4m_142a005f0 {
// src: PC_PDB_2019 0x142a005f0: fCombatFleePanicChance. One definition, two functions: its dynamic initializer 0x142a005f0 and its atexit
// destructor 0x142b86910.
SettingT<GameSettingCollection> fCombatFleePanicChance("fCombatFleePanicChance", 0.5f);
}   // namespace f4m_142a005f0

// @f4 0x142a00660
namespace f4m_142a00660 {
// src: PC_PDB_2019 0x142a00660: fCombatFleeTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a00660 and its atexit
// destructor 0x142b86950.
SettingT<GameSettingCollection> fCombatFleeTargetAvoidRadius("fCombatFleeTargetAvoidRadius", 256.0f);
}   // namespace f4m_142a00660

// @f4 0x142a006d0
namespace f4m_142a006d0 {
// src: PC_PDB_2019 0x142a006d0: fCombatFleeTargetGatherRadius. One definition, two functions: its dynamic initializer 0x142a006d0 and its atexit
// destructor 0x142b86990.
SettingT<GameSettingCollection> fCombatFleeTargetGatherRadius("fCombatFleeTargetGatherRadius", 3072.0f);
}   // namespace f4m_142a006d0

// @f4 0x142a00740
namespace f4m_142a00740 {
// src: PC_PDB_2019 0x142a00740: fCombatFleeUseDoorChance. One definition, two functions: its dynamic initializer 0x142a00740 and its atexit
// destructor 0x142b869d0.
SettingT<GameSettingCollection> fCombatFleeUseDoorChance("fCombatFleeUseDoorChance", 0.33f);
}   // namespace f4m_142a00740

// @f4 0x142a007b0
namespace f4m_142a007b0 {
// src: PC_PDB_2019 0x142a007b0: fCombatFleeUseDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a007b0 and its atexit
// destructor 0x142b86a10.
SettingT<GameSettingCollection> fCombatFleeUseDoorRestrictTime("fCombatFleeUseDoorRestrictTime", 15.0f);
}   // namespace f4m_142a007b0

// @f4 0x142a00820
namespace f4m_142a00820 {
// src: PC_PDB_2019 0x142a00820: fCombatFlightEffectiveDistance. One definition, two functions: its dynamic initializer 0x142a00820 and its atexit
// destructor 0x142b86a50.
SettingT<GameSettingCollection> fCombatFlightEffectiveDistance("fCombatFlightEffectiveDistance", 512.0f);
}   // namespace f4m_142a00820

// @f4 0x142a00890
namespace f4m_142a00890 {
// src: PC_PDB_2019 0x142a00890: fCombatFlightMinimumRange. One definition, two functions: its dynamic initializer 0x142a00890 and its atexit
// destructor 0x142b86a90.
SettingT<GameSettingCollection> fCombatFlightMinimumRange("fCombatFlightMinimumRange", 1536.0f);
}   // namespace f4m_142a00890

// @f4 0x142a00900
namespace f4m_142a00900 {
// src: PC_PDB_2019 0x142a00900: fCombatFlyingAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a00900 and its atexit
// destructor 0x142b86ad0.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMax("fCombatFlyingAttackChanceMax", 1.0f);
}   // namespace f4m_142a00900

// @f4 0x142a00970
namespace f4m_142a00970 {
// src: PC_PDB_2019 0x142a00970: fCombatFlyingAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a00970 and its atexit
// destructor 0x142b86b10.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMin("fCombatFlyingAttackChanceMin", 0.0f);
}   // namespace f4m_142a00970

// @f4 0x142a00a50
namespace f4m_142a00a50 {
// src: PC_PDB_2019 0x142a00a50: fCombatFollowTargetAccelerationMult. One definition, two functions: its dynamic initializer 0x142a00a50 and its atexit
// destructor 0x142b86b90.
SettingT<GameSettingCollection> fCombatFollowTargetAccelerationMult("fCombatFollowTargetAccelerationMult", 5.0f);
}   // namespace f4m_142a00a50

// @f4 0x142a00ac0
namespace f4m_142a00ac0 {
// src: PC_PDB_2019 0x142a00ac0: fCombatFollowTargetAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00ac0 and its atexit
// destructor 0x142b86bd0.
SettingT<GameSettingCollection> fCombatFollowTargetAimConeAngle("fCombatFollowTargetAimConeAngle", 120.0f);
}   // namespace f4m_142a00ac0

// @f4 0x142a00b30
namespace f4m_142a00b30 {
// src: PC_PDB_2019 0x142a00b30: fCombatFollowTargetAvoidAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00b30 and its atexit
// destructor 0x142b86c10.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidAimConeAngle("fCombatFollowTargetAvoidAimConeAngle", 90.0f);
}   // namespace f4m_142a00b30

// @f4 0x142a00ba0
namespace f4m_142a00ba0 {
// src: PC_PDB_2019 0x142a00ba0: fCombatFollowTargetAvoidDistanceMult. One definition, two functions: its dynamic initializer 0x142a00ba0 and its atexit
// destructor 0x142b86c50.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidDistanceMult("fCombatFollowTargetAvoidDistanceMult", 1.0f);
}   // namespace f4m_142a00ba0

// @f4 0x142a00c10
namespace f4m_142a00c10 {
// src: PC_PDB_2019 0x142a00c10: fCombatFollowTargetCheckNearPathDistance. One definition, two functions: its dynamic initializer 0x142a00c10 and its atexit
// destructor 0x142b86c90.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistance("fCombatFollowTargetCheckNearPathDistance", 96.0f);
}   // namespace f4m_142a00c10

// @f4 0x142a00c80
namespace f4m_142a00c80 {
// src: PC_PDB_2019 0x142a00c80: fCombatFollowTargetCheckNearPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a00c80 and its atexit
// destructor 0x142b86cd0.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistanceThreshold("fCombatFollowTargetCheckNearPathDistanceThreshold", 64.0f);
}   // namespace f4m_142a00c80

// @f4 0x142a00cf0
namespace f4m_142a00cf0 {
// src: PC_PDB_2019 0x142a00cf0: fCombatFollowTargetDecelerationMult. One definition, two functions: its dynamic initializer 0x142a00cf0 and its atexit
// destructor 0x142b86d10.
SettingT<GameSettingCollection> fCombatFollowTargetDecelerationMult("fCombatFollowTargetDecelerationMult", 5.0f);
}   // namespace f4m_142a00cf0

// @f4 0x142a00d60
namespace f4m_142a00d60 {
// src: PC_PDB_2019 0x142a00d60: fCombatFollowTargetDesiredGoalAngle. One definition, two functions: its dynamic initializer 0x142a00d60 and its atexit
// destructor 0x142b86d50.
SettingT<GameSettingCollection> fCombatFollowTargetDesiredGoalAngle("fCombatFollowTargetDesiredGoalAngle", 135.0f);
}   // namespace f4m_142a00d60

// @f4 0x142a00e40
namespace f4m_142a00e40 {
// src: PC_PDB_2019 0x142a00e40: fCombatFollowTargetMatchAimDistanceMax. One definition, two functions: its dynamic initializer 0x142a00e40 and its atexit
// destructor 0x142b86dd0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMax("fCombatFollowTargetMatchAimDistanceMax", 1024.0f);
}   // namespace f4m_142a00e40

// @f4 0x142a00eb0
namespace f4m_142a00eb0 {
// src: PC_PDB_2019 0x142a00eb0: fCombatFollowTargetMatchAimDistanceMin. One definition, two functions: its dynamic initializer 0x142a00eb0 and its atexit
// destructor 0x142b86e10.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMin("fCombatFollowTargetMatchAimDistanceMin", 768.0f);
}   // namespace f4m_142a00eb0

// @f4 0x142a00f20
namespace f4m_142a00f20 {
// src: PC_PDB_2019 0x142a00f20: fCombatFollowTargetMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00f20 and its atexit
// destructor 0x142b86e50.
SettingT<GameSettingCollection> fCombatFollowTargetMatchSpeedTime("fCombatFollowTargetMatchSpeedTime", 0.5f);
}   // namespace f4m_142a00f20

// @f4 0x142a00f90
namespace f4m_142a00f90 {
// src: PC_PDB_2019 0x142a00f90: fCombatFollowTargetMatchStanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a00f90 and its atexit
// destructor 0x142b86e90.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMax("fCombatFollowTargetMatchStanceDistanceMax", 256.0f);
}   // namespace f4m_142a00f90
