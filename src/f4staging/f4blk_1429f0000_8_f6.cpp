// src/f4staging/f4blk_1429f0000_8_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f8010
namespace f4m_1429f8010 {
// src: PC_PDB_2019 0x1429f8010: fCombatCoverEnterDistanceSpeedMultMax. One definition, two functions: its dynamic initializer 0x1429f8010 and its atexit
// destructor 0x142b81c90.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMax("fCombatCoverEnterDistanceSpeedMultMax", 1.0f);
}   // namespace f4m_1429f8010

// @f4 0x1429f8080
namespace f4m_1429f8080 {
// src: PC_PDB_2019 0x1429f8080: fCombatCoverEnterDistanceSpeedMultMin. One definition, two functions: its dynamic initializer 0x1429f8080 and its atexit
// destructor 0x142b81cd0.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMin("fCombatCoverEnterDistanceSpeedMultMin", 0.33f);
}   // namespace f4m_1429f8080

// @f4 0x1429f80f0
namespace f4m_1429f80f0 {
// src: PC_PDB_2019 0x1429f80f0: fCombatCoverEnterSprintDistanceMax. One definition, two functions: its dynamic initializer 0x1429f80f0 and its atexit
// destructor 0x142b81d10.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMax("fCombatCoverEnterSprintDistanceMax", 768.0f);
}   // namespace f4m_1429f80f0

// @f4 0x1429f8160
namespace f4m_1429f8160 {
// src: PC_PDB_2019 0x1429f8160: fCombatCoverEnterSprintDistanceMin. One definition, two functions: its dynamic initializer 0x1429f8160 and its atexit
// destructor 0x142b81d50.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMin("fCombatCoverEnterSprintDistanceMin", 384.0f);
}   // namespace f4m_1429f8160

// @f4 0x1429f81d0
namespace f4m_1429f81d0 {
// src: PC_PDB_2019 0x1429f81d0: fCombatCoverEnterTweenTime. One definition, two functions: its dynamic initializer 0x1429f81d0 and its atexit
// destructor 0x142b81d90.
SettingT<GameSettingCollection> fCombatCoverEnterTweenTime("fCombatCoverEnterTweenTime", 0.1f);
}   // namespace f4m_1429f81d0

// @f4 0x1429f8240
namespace f4m_1429f8240 {
// src: PC_PDB_2019 0x1429f8240: fCombatCoverEnteredCoverRecentlyTime. One definition, two functions: its dynamic initializer 0x1429f8240 and its atexit
// destructor 0x142b81dd0.
SettingT<GameSettingCollection> fCombatCoverEnteredCoverRecentlyTime("fCombatCoverEnteredCoverRecentlyTime", 1.0f);
}   // namespace f4m_1429f8240

// @f4 0x1429f82b0
namespace f4m_1429f82b0 {
// src: PC_PDB_2019 0x1429f82b0: fCombatCoverFindCoverWalkAngle. One definition, two functions: its dynamic initializer 0x1429f82b0 and its atexit
// destructor 0x142b81e10.
SettingT<GameSettingCollection> fCombatCoverFindCoverWalkAngle("fCombatCoverFindCoverWalkAngle", 135.0f);
}   // namespace f4m_1429f82b0

// @f4 0x1429f8320
namespace f4m_1429f8320 {
// src: PC_PDB_2019 0x1429f8320: fCombatCoverFlankChanceMax. One definition, two functions: its dynamic initializer 0x1429f8320 and its atexit
// destructor 0x142b81e50.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMax("fCombatCoverFlankChanceMax", 0.33f);
}   // namespace f4m_1429f8320

// @f4 0x1429f8390
namespace f4m_1429f8390 {
// src: PC_PDB_2019 0x1429f8390: fCombatCoverFlankChanceMid. One definition, two functions: its dynamic initializer 0x1429f8390 and its atexit
// destructor 0x142b81e90.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMid("fCombatCoverFlankChanceMid", 0.2f);
}   // namespace f4m_1429f8390

// @f4 0x1429f8400
namespace f4m_1429f8400 {
// src: PC_PDB_2019 0x1429f8400: fCombatCoverFlankChanceMin. One definition, two functions: its dynamic initializer 0x1429f8400 and its atexit
// destructor 0x142b81ed0.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMin("fCombatCoverFlankChanceMin", 0.05f);
}   // namespace f4m_1429f8400

// @f4 0x1429f8470
namespace f4m_1429f8470 {
// src: PC_PDB_2019 0x1429f8470: fCombatCoverFlankInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f8470 and its atexit
// destructor 0x142b81f10.
SettingT<GameSettingCollection> fCombatCoverFlankInvalidAttackFailedBonus("fCombatCoverFlankInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_1429f8470

// @f4 0x1429f8550
namespace f4m_1429f8550 {
// src: PC_PDB_2019 0x1429f8550: fCombatCoverFlankSearchDistance. One definition, two functions: its dynamic initializer 0x1429f8550 and its atexit
// destructor 0x142b81f90.
SettingT<GameSettingCollection> fCombatCoverFlankSearchDistance("fCombatCoverFlankSearchDistance", 8192.0f);
}   // namespace f4m_1429f8550

// @f4 0x1429f85c0
namespace f4m_1429f85c0 {
// src: PC_PDB_2019 0x1429f85c0: fCombatCoverFlankSearchRadius. One definition, two functions: its dynamic initializer 0x1429f85c0 and its atexit
// destructor 0x142b81fd0.
SettingT<GameSettingCollection> fCombatCoverFlankSearchRadius("fCombatCoverFlankSearchRadius", 6144.0f);
}   // namespace f4m_1429f85c0

// @f4 0x1429f8630
namespace f4m_1429f8630 {
// src: PC_PDB_2019 0x1429f8630: fCombatCoverFlankTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f8630 and its atexit
// destructor 0x142b82010.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimAngle("fCombatCoverFlankTargetAimAngle", 30.0f);
}   // namespace f4m_1429f8630

// @f4 0x1429f86a0
namespace f4m_1429f86a0 {
// src: PC_PDB_2019 0x1429f86a0: fCombatCoverFlankTargetAimCone. One definition, two functions: its dynamic initializer 0x1429f86a0 and its atexit
// destructor 0x142b82050.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimCone("fCombatCoverFlankTargetAimCone", 30.0f);
}   // namespace f4m_1429f86a0

// @f4 0x1429f8710
namespace f4m_1429f8710 {
// src: PC_PDB_2019 0x1429f8710: fCombatCoverFlankTargetAimConeOffset. One definition, two functions: its dynamic initializer 0x1429f8710 and its atexit
// destructor 0x142b82090.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimConeOffset("fCombatCoverFlankTargetAimConeOffset", 10.0f);
}   // namespace f4m_1429f8710

// @f4 0x1429f8780
namespace f4m_1429f8780 {
// src: PC_PDB_2019 0x1429f8780: fCombatCoverFlankTargetAimDelta. One definition, two functions: its dynamic initializer 0x1429f8780 and its atexit
// destructor 0x142b820d0.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimDelta("fCombatCoverFlankTargetAimDelta", 3.0f);
}   // namespace f4m_1429f8780

// @f4 0x1429f88d0
namespace f4m_1429f88d0 {
// src: PC_PDB_2019 0x1429f88d0: fCombatCoverGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429f88d0 and its atexit
// destructor 0x142b82190.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult("fCombatCoverGoalHeuristicOutsideRangeMult", 2.0f);
}   // namespace f4m_1429f88d0

// @f4 0x1429f8940
namespace f4m_1429f8940 {
// src: PC_PDB_2019 0x1429f8940: fCombatCoverGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429f8940 and its atexit
// destructor 0x142b821d0.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty("fCombatCoverGoalHeuristicOutsideRangePenalty", 1024.0f);
}   // namespace f4m_1429f8940

// @f4 0x1429f89b0
namespace f4m_1429f89b0 {
// src: PC_PDB_2019 0x1429f89b0: fCombatCoverLastVisibleLocationDistance. One definition, two functions: its dynamic initializer 0x1429f89b0 and its atexit
// destructor 0x142b82210.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationDistance("fCombatCoverLastVisibleLocationDistance", 128.0f);
}   // namespace f4m_1429f89b0

// @f4 0x1429f8a20
namespace f4m_1429f8a20 {
// src: PC_PDB_2019 0x1429f8a20: fCombatCoverLastVisibleLocationTime. One definition, two functions: its dynamic initializer 0x1429f8a20 and its atexit
// destructor 0x142b82250.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationTime("fCombatCoverLastVisibleLocationTime", 7.5f);
}   // namespace f4m_1429f8a20

// @f4 0x1429f8a90
namespace f4m_1429f8a90 {
// src: PC_PDB_2019 0x1429f8a90: fCombatCoverLedgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f8a90 and its atexit
// destructor 0x142b82290.
SettingT<GameSettingCollection> fCombatCoverLedgeOffsetDistance("fCombatCoverLedgeOffsetDistance", 128.0f);
}   // namespace f4m_1429f8a90

// @f4 0x1429f8b00
namespace f4m_1429f8b00 {
// src: PC_PDB_2019 0x1429f8b00: fCombatCoverLedgePartialCheckHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b00 and its atexit
// destructor 0x142b822d0.
SettingT<GameSettingCollection> fCombatCoverLedgePartialCheckHeightMult("fCombatCoverLedgePartialCheckHeightMult", 0.8f);
}   // namespace f4m_1429f8b00

// @f4 0x1429f8b70
namespace f4m_1429f8b70 {
// src: PC_PDB_2019 0x1429f8b70: fCombatCoverLedgePartialHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b70 and its atexit
// destructor 0x142b82310.
SettingT<GameSettingCollection> fCombatCoverLedgePartialHeightMult("fCombatCoverLedgePartialHeightMult", 0.5f);
}   // namespace f4m_1429f8b70

// @f4 0x1429f8be0
namespace f4m_1429f8be0 {
// src: PC_PDB_2019 0x1429f8be0: fCombatCoverLocationUpdateActorRadiusMult. One definition, two functions: its dynamic initializer 0x1429f8be0 and its atexit
// destructor 0x142b82350.
SettingT<GameSettingCollection> fCombatCoverLocationUpdateActorRadiusMult("fCombatCoverLocationUpdateActorRadiusMult", 4.0f);
}   // namespace f4m_1429f8be0

// @f4 0x1429f8c50
namespace f4m_1429f8c50 {
// src: PC_PDB_2019 0x1429f8c50: fCombatCoverLowNarrowCoverHeightMult. One definition, two functions: its dynamic initializer 0x1429f8c50 and its atexit
// destructor 0x142b82390.
SettingT<GameSettingCollection> fCombatCoverLowNarrowCoverHeightMult("fCombatCoverLowNarrowCoverHeightMult", 0.875f);
}   // namespace f4m_1429f8c50

// @f4 0x1429f8cc0
namespace f4m_1429f8cc0 {
// src: PC_PDB_2019 0x1429f8cc0: fCombatCoverMantleCollisionQueryDistance. One definition, two functions: its dynamic initializer 0x1429f8cc0 and its atexit
// destructor 0x142b823d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryDistance("fCombatMantleCollisionQueryDistance", 64.0f);
}   // namespace f4m_1429f8cc0

// @f4 0x1429f8d30
namespace f4m_1429f8d30 {
// src: PC_PDB_2019 0x1429f8d30: fCombatCoverMantleCollisionQueryForwardOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8d30 and its atexit
// destructor 0x142b82410.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCover("fCombatMantleCollisionQueryForwardOffsetCover", 36.0f);
}   // namespace f4m_1429f8d30

// @f4 0x1429f8da0
namespace f4m_1429f8da0 {
// src: PC_PDB_2019 0x1429f8da0: fCombatCoverMantleCollisionQueryForwardOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8da0 and its atexit
// destructor 0x142b82450.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCrouch("fCombatMantleCollisionQueryForwardOffsetCrouch", 53.0f);
}   // namespace f4m_1429f8da0

// @f4 0x1429f8e10
namespace f4m_1429f8e10 {
// src: PC_PDB_2019 0x1429f8e10: fCombatCoverMantleCollisionQueryHeight. One definition, two functions: its dynamic initializer 0x1429f8e10 and its atexit
// destructor 0x142b82490.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeight("fCombatMantleCollisionQueryHeight", 96.0f);
}   // namespace f4m_1429f8e10

// @f4 0x1429f8e80
namespace f4m_1429f8e80 {
// src: PC_PDB_2019 0x1429f8e80: fCombatCoverMantleCollisionQueryHeightThreshold. One definition, two functions: its dynamic initializer 0x1429f8e80 and its atexit
// destructor 0x142b824d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeightThreshold("fCombatMantleCollisionQueryHeightThreshold", 2.0f);
}   // namespace f4m_1429f8e80

// @f4 0x1429f8ef0
namespace f4m_1429f8ef0 {
// src: PC_PDB_2019 0x1429f8ef0: fCombatCoverMantleCollisionQueryHorizontalOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8ef0 and its atexit
// destructor 0x142b82510.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCover("fCombatMantleCollisionQueryHorizontalOffsetCover", 15.0f);
}   // namespace f4m_1429f8ef0

// @f4 0x1429f8f60
namespace f4m_1429f8f60 {
// src: PC_PDB_2019 0x1429f8f60: fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8f60 and its atexit
// destructor 0x142b82550.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch("fCombatMantleCollisionQueryHorizontalOffsetCrouch", -6.0f);
}   // namespace f4m_1429f8f60

// @f4 0x1429f8fd0
namespace f4m_1429f8fd0 {
// src: PC_PDB_2019 0x1429f8fd0: fCombatCoverMantleCollisionQueryResultOffset. One definition, two functions: its dynamic initializer 0x1429f8fd0 and its atexit
// destructor 0x142b82590.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryResultOffset("fCombatMantleCollisionQueryResultOffset", 5.0f);
}   // namespace f4m_1429f8fd0
