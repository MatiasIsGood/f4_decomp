// src/f4staging/f4blk_142b80000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b82010
namespace f4m_142b82010 {
// src: PC_PDB_2019 0x1429f8630: fCombatCoverFlankTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f8630 and its atexit
// destructor 0x142b82010.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimAngle("fCombatCoverFlankTargetAimAngle", 30.0f);
}   // namespace f4m_142b82010

// @f4 0x142b82050
namespace f4m_142b82050 {
// src: PC_PDB_2019 0x1429f86a0: fCombatCoverFlankTargetAimCone. One definition, two functions: its dynamic initializer 0x1429f86a0 and its atexit
// destructor 0x142b82050.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimCone("fCombatCoverFlankTargetAimCone", 30.0f);
}   // namespace f4m_142b82050

// @f4 0x142b82090
namespace f4m_142b82090 {
// src: PC_PDB_2019 0x1429f8710: fCombatCoverFlankTargetAimConeOffset. One definition, two functions: its dynamic initializer 0x1429f8710 and its atexit
// destructor 0x142b82090.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimConeOffset("fCombatCoverFlankTargetAimConeOffset", 10.0f);
}   // namespace f4m_142b82090

// @f4 0x142b820d0
namespace f4m_142b820d0 {
// src: PC_PDB_2019 0x1429f8780: fCombatCoverFlankTargetAimDelta. One definition, two functions: its dynamic initializer 0x1429f8780 and its atexit
// destructor 0x142b820d0.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimDelta("fCombatCoverFlankTargetAimDelta", 3.0f);
}   // namespace f4m_142b820d0

// @f4 0x142b82110
namespace f4m_142b82110 {
// src: PC_PDB_2019 0x1429f87f0: fCombatCoverFlankThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f87f0 and its atexit
// destructor 0x142b82110.
SettingT<GameSettingCollection> fCombatCoverFlankThreatenedBonus("fCombatCoverFlankThreatenedBonus", 0.33f);
}   // namespace f4m_142b82110

// @f4 0x142b82150
namespace f4m_142b82150 {
// src: PC_PDB_2019 0x1429f8860: fCombatCoverGoalHeuristicCoverRankMult. One definition, two functions: its dynamic initializer 0x1429f8860 and its atexit
// destructor 0x142b82150.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult("fCombatCoverGoalHeuristicCoverRankMult", 32.0f);
}   // namespace f4m_142b82150

// @f4 0x142b82190
namespace f4m_142b82190 {
// src: PC_PDB_2019 0x1429f88d0: fCombatCoverGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429f88d0 and its atexit
// destructor 0x142b82190.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult("fCombatCoverGoalHeuristicOutsideRangeMult", 2.0f);
}   // namespace f4m_142b82190

// @f4 0x142b821d0
namespace f4m_142b821d0 {
// src: PC_PDB_2019 0x1429f8940: fCombatCoverGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429f8940 and its atexit
// destructor 0x142b821d0.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty("fCombatCoverGoalHeuristicOutsideRangePenalty", 1024.0f);
}   // namespace f4m_142b821d0

// @f4 0x142b82210
namespace f4m_142b82210 {
// src: PC_PDB_2019 0x1429f89b0: fCombatCoverLastVisibleLocationDistance. One definition, two functions: its dynamic initializer 0x1429f89b0 and its atexit
// destructor 0x142b82210.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationDistance("fCombatCoverLastVisibleLocationDistance", 128.0f);
}   // namespace f4m_142b82210

// @f4 0x142b82250
namespace f4m_142b82250 {
// src: PC_PDB_2019 0x1429f8a20: fCombatCoverLastVisibleLocationTime. One definition, two functions: its dynamic initializer 0x1429f8a20 and its atexit
// destructor 0x142b82250.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationTime("fCombatCoverLastVisibleLocationTime", 7.5f);
}   // namespace f4m_142b82250

// @f4 0x142b82290
namespace f4m_142b82290 {
// src: PC_PDB_2019 0x1429f8a90: fCombatCoverLedgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f8a90 and its atexit
// destructor 0x142b82290.
SettingT<GameSettingCollection> fCombatCoverLedgeOffsetDistance("fCombatCoverLedgeOffsetDistance", 128.0f);
}   // namespace f4m_142b82290

// @f4 0x142b822d0
namespace f4m_142b822d0 {
// src: PC_PDB_2019 0x1429f8b00: fCombatCoverLedgePartialCheckHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b00 and its atexit
// destructor 0x142b822d0.
SettingT<GameSettingCollection> fCombatCoverLedgePartialCheckHeightMult("fCombatCoverLedgePartialCheckHeightMult", 0.8f);
}   // namespace f4m_142b822d0

// @f4 0x142b82310
namespace f4m_142b82310 {
// src: PC_PDB_2019 0x1429f8b70: fCombatCoverLedgePartialHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b70 and its atexit
// destructor 0x142b82310.
SettingT<GameSettingCollection> fCombatCoverLedgePartialHeightMult("fCombatCoverLedgePartialHeightMult", 0.5f);
}   // namespace f4m_142b82310

// @f4 0x142b82350
namespace f4m_142b82350 {
// src: PC_PDB_2019 0x1429f8be0: fCombatCoverLocationUpdateActorRadiusMult. One definition, two functions: its dynamic initializer 0x1429f8be0 and its atexit
// destructor 0x142b82350.
SettingT<GameSettingCollection> fCombatCoverLocationUpdateActorRadiusMult("fCombatCoverLocationUpdateActorRadiusMult", 4.0f);
}   // namespace f4m_142b82350

// @f4 0x142b82390
namespace f4m_142b82390 {
// src: PC_PDB_2019 0x1429f8c50: fCombatCoverLowNarrowCoverHeightMult. One definition, two functions: its dynamic initializer 0x1429f8c50 and its atexit
// destructor 0x142b82390.
SettingT<GameSettingCollection> fCombatCoverLowNarrowCoverHeightMult("fCombatCoverLowNarrowCoverHeightMult", 0.875f);
}   // namespace f4m_142b82390

// @f4 0x142b823d0
namespace f4m_142b823d0 {
// src: PC_PDB_2019 0x1429f8cc0: fCombatCoverMantleCollisionQueryDistance. One definition, two functions: its dynamic initializer 0x1429f8cc0 and its atexit
// destructor 0x142b823d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryDistance("fCombatMantleCollisionQueryDistance", 64.0f);
}   // namespace f4m_142b823d0

// @f4 0x142b82410
namespace f4m_142b82410 {
// src: PC_PDB_2019 0x1429f8d30: fCombatCoverMantleCollisionQueryForwardOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8d30 and its atexit
// destructor 0x142b82410.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCover("fCombatMantleCollisionQueryForwardOffsetCover", 36.0f);
}   // namespace f4m_142b82410

// @f4 0x142b82450
namespace f4m_142b82450 {
// src: PC_PDB_2019 0x1429f8da0: fCombatCoverMantleCollisionQueryForwardOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8da0 and its atexit
// destructor 0x142b82450.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCrouch("fCombatMantleCollisionQueryForwardOffsetCrouch", 53.0f);
}   // namespace f4m_142b82450

// @f4 0x142b82490
namespace f4m_142b82490 {
// src: PC_PDB_2019 0x1429f8e10: fCombatCoverMantleCollisionQueryHeight. One definition, two functions: its dynamic initializer 0x1429f8e10 and its atexit
// destructor 0x142b82490.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeight("fCombatMantleCollisionQueryHeight", 96.0f);
}   // namespace f4m_142b82490

// @f4 0x142b824d0
namespace f4m_142b824d0 {
// src: PC_PDB_2019 0x1429f8e80: fCombatCoverMantleCollisionQueryHeightThreshold. One definition, two functions: its dynamic initializer 0x1429f8e80 and its atexit
// destructor 0x142b824d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeightThreshold("fCombatMantleCollisionQueryHeightThreshold", 2.0f);
}   // namespace f4m_142b824d0

// @f4 0x142b82510
namespace f4m_142b82510 {
// src: PC_PDB_2019 0x1429f8ef0: fCombatCoverMantleCollisionQueryHorizontalOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8ef0 and its atexit
// destructor 0x142b82510.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCover("fCombatMantleCollisionQueryHorizontalOffsetCover", 15.0f);
}   // namespace f4m_142b82510

// @f4 0x142b82550
namespace f4m_142b82550 {
// src: PC_PDB_2019 0x1429f8f60: fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8f60 and its atexit
// destructor 0x142b82550.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch("fCombatMantleCollisionQueryHorizontalOffsetCrouch", -6.0f);
}   // namespace f4m_142b82550

// @f4 0x142b82590
namespace f4m_142b82590 {
// src: PC_PDB_2019 0x1429f8fd0: fCombatCoverMantleCollisionQueryResultOffset. One definition, two functions: its dynamic initializer 0x1429f8fd0 and its atexit
// destructor 0x142b82590.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryResultOffset("fCombatMantleCollisionQueryResultOffset", 5.0f);
}   // namespace f4m_142b82590

// @f4 0x142b825d0
namespace f4m_142b825d0 {
// src: PC_PDB_2019 0x1429f9040: fCombatCoverMantleCollisionQueryTestOffset. One definition, two functions: its dynamic initializer 0x1429f9040 and its atexit
// destructor 0x142b825d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryTestOffset("fCombatMantleCollisionQueryTestOffset", 4.0f);
}   // namespace f4m_142b825d0

// @f4 0x142b82610
namespace f4m_142b82610 {
// src: PC_PDB_2019 0x1429f90b0: fCombatCoverMantleHeightDeltaAbove. One definition, two functions: its dynamic initializer 0x1429f90b0 and its atexit
// destructor 0x142b82610.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaAbove("fCombatCoverMantleHeightDeltaAbove", 64.0f);
}   // namespace f4m_142b82610

// @f4 0x142b82650
namespace f4m_142b82650 {
// src: PC_PDB_2019 0x1429f9120: fCombatCoverMantleHeightDeltaBelow. One definition, two functions: its dynamic initializer 0x1429f9120 and its atexit
// destructor 0x142b82650.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaBelow("fCombatCoverMantleHeightDeltaBelow", 32.0f);
}   // namespace f4m_142b82650

// @f4 0x142b82690
namespace f4m_142b82690 {
// src: PC_PDB_2019 0x1429f9190: fCombatCoverMidPointMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f9190 and its atexit
// destructor 0x142b82690.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer("fCombatCoverMidPointMaxRangeBuffer", 256.0f);
}   // namespace f4m_142b82690

// @f4 0x142b826d0
namespace f4m_142b826d0 {
// src: PC_PDB_2019 0x1429f9200: fCombatCoverMidPointMaxThreatAngle. One definition, two functions: its dynamic initializer 0x1429f9200 and its atexit
// destructor 0x142b826d0.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxThreatAngle("fCombatCoverMidPointMaxThreatAngle", 75.0f);
}   // namespace f4m_142b826d0

// @f4 0x142b82710
namespace f4m_142b82710 {
// src: PC_PDB_2019 0x1429f9270: fCombatCoverMinHeightMult. One definition, two functions: its dynamic initializer 0x1429f9270 and its atexit
// destructor 0x142b82710.
SettingT<GameSettingCollection> fCombatCoverMinHeightMult("fCombatCoverMinHeightMult", 0.5f);
}   // namespace f4m_142b82710

// @f4 0x142b82750
namespace f4m_142b82750 {
// src: PC_PDB_2019 0x1429f92e0: fCombatCoverMinimumActiveRange. One definition, two functions: its dynamic initializer 0x1429f92e0 and its atexit
// destructor 0x142b82750.
SettingT<GameSettingCollection> fCombatCoverMinimumActiveRange("fCombatCoverMinimumActiveRange", 192.0f);
}   // namespace f4m_142b82750

// @f4 0x142b82790
namespace f4m_142b82790 {
// src: PC_PDB_2019 0x1429f9350: fCombatCoverMinimumRange. One definition, two functions: its dynamic initializer 0x1429f9350 and its atexit
// destructor 0x142b82790.
SettingT<GameSettingCollection> fCombatCoverMinimumRange("fCombatCoverMinimumRange", 512.0f);
}   // namespace f4m_142b82790

// @f4 0x142b827d0
namespace f4m_142b827d0 {
// src: PC_PDB_2019 0x1429f93c0: fCombatCoverMinimumRangeSize. One definition, two functions: its dynamic initializer 0x1429f93c0 and its atexit
// destructor 0x142b827d0.
SettingT<GameSettingCollection> fCombatCoverMinimumRangeSize("fCombatCoverMinimumRangeSize", 128.0f);
}   // namespace f4m_142b827d0

// @f4 0x142b82810
namespace f4m_142b82810 {
// src: PC_PDB_2019 0x1429f9430: fCombatCoverObstacleMovedTime. One definition, two functions: its dynamic initializer 0x1429f9430 and its atexit
// destructor 0x142b82810.
SettingT<GameSettingCollection> fCombatCoverObstacleMovedTime("fCombatCoverObstacleMovedTime", 1.0f);
}   // namespace f4m_142b82810

// @f4 0x142b82850
namespace f4m_142b82850 {
// src: PC_PDB_2019 0x1429f94a0: fCombatCoverPairedRushChanceMax. One definition, two functions: its dynamic initializer 0x1429f94a0 and its atexit
// destructor 0x142b82850.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMax("fCombatCoverPairedRushChanceMax", 1.0f);
}   // namespace f4m_142b82850

// @f4 0x142b82890
namespace f4m_142b82890 {
// src: PC_PDB_2019 0x1429f9510: fCombatCoverPairedRushChanceMid. One definition, two functions: its dynamic initializer 0x1429f9510 and its atexit
// destructor 0x142b82890.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMid("fCombatCoverPairedRushChanceMid", 0.75f);
}   // namespace f4m_142b82890

// @f4 0x142b828d0
namespace f4m_142b828d0 {
// src: PC_PDB_2019 0x1429f9580: fCombatCoverPairedRushChanceMin. One definition, two functions: its dynamic initializer 0x1429f9580 and its atexit
// destructor 0x142b828d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMin("fCombatCoverPairedRushChanceMin", 0.25f);
}   // namespace f4m_142b828d0

// @f4 0x142b82910
namespace f4m_142b82910 {
// src: PC_PDB_2019 0x1429f95f0: fCombatCoverPairedRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f95f0 and its atexit
// destructor 0x142b82910.
SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime("fCombatCoverPairedRushCoverSearchDelayTime", 10.0f);
}   // namespace f4m_142b82910

// @f4 0x142b82950
namespace f4m_142b82950 {
// src: PC_PDB_2019 0x1429f9660: fCombatCoverPairedRushDestinationRadius. One definition, two functions: its dynamic initializer 0x1429f9660 and its atexit
// destructor 0x142b82950.
SettingT<GameSettingCollection> fCombatCoverPairedRushDestinationRadius("fCombatCoverPairedRushDestinationRadius", 128.0f);
}   // namespace f4m_142b82950

// @f4 0x142b82990
namespace f4m_142b82990 {
// src: PC_PDB_2019 0x1429f96d0: fCombatCoverPairedRushFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429f96d0 and its atexit
// destructor 0x142b82990.
SettingT<GameSettingCollection> fCombatCoverPairedRushFindPartnerDistance("fCombatCoverPairedRushFindPartnerDistance", 768.0f);
}   // namespace f4m_142b82990

// @f4 0x142b829d0
namespace f4m_142b829d0 {
// src: PC_PDB_2019 0x1429f9740: fCombatCoverPairedRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9740 and its atexit
// destructor 0x142b829d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime("fCombatCoverPairedRushInitialUpdateTime", 2.0f);
}   // namespace f4m_142b829d0

// @f4 0x142b82a10
namespace f4m_142b82a10 {
// src: PC_PDB_2019 0x1429f97b0: fCombatCoverPairedRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f97b0 and its atexit
// destructor 0x142b82a10.
SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime("fCombatCoverPairedRushUpdateTime", 1.0f);
}   // namespace f4m_142b82a10

// @f4 0x142b82a50
namespace f4m_142b82a50 {
// src: PC_PDB_2019 0x1429f9820: fCombatCoverPairedRushVisibilityMax. One definition, two functions: its dynamic initializer 0x1429f9820 and its atexit
// destructor 0x142b82a50.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMax("fCombatCoverPairedRushVisibilityMax", 0.5f);
}   // namespace f4m_142b82a50

// @f4 0x142b82a90
namespace f4m_142b82a90 {
// src: PC_PDB_2019 0x1429f9890: fCombatCoverPairedRushVisibilityMin. One definition, two functions: its dynamic initializer 0x1429f9890 and its atexit
// destructor 0x142b82a90.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMin("fCombatCoverPairedRushVisibilityMin", 0.1f);
}   // namespace f4m_142b82a90

// @f4 0x142b82ad0
namespace f4m_142b82ad0 {
// src: PC_PDB_2019 0x1429f9900: fCombatCoverPairedRushVisibilityMultMax. One definition, two functions: its dynamic initializer 0x1429f9900 and its atexit
// destructor 0x142b82ad0.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMax("fCombatCoverPairedRushVisibilityMultMax", 1.0f);
}   // namespace f4m_142b82ad0

// @f4 0x142b82b10
namespace f4m_142b82b10 {
// src: PC_PDB_2019 0x1429f9970: fCombatCoverPairedRushVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429f9970 and its atexit
// destructor 0x142b82b10.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMin("fCombatCoverPairedRushVisibilityMultMin", 0.0f);
}   // namespace f4m_142b82b10

// @f4 0x142b82b50
namespace f4m_142b82b50 {
// src: PC_PDB_2019 0x1429f99e0: fCombatCoverRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f99e0 and its atexit
// destructor 0x142b82b50.
SettingT<GameSettingCollection> fCombatCoverRangeMultMax("fCombatCoverRangeMultMax", 1.25f);
}   // namespace f4m_142b82b50

// @f4 0x142b82b90
namespace f4m_142b82b90 {
// src: PC_PDB_2019 0x1429f9a50: fCombatCoverRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f9a50 and its atexit
// destructor 0x142b82b90.
SettingT<GameSettingCollection> fCombatCoverRangeMultMin("fCombatCoverRangeMultMin", 1.0f);
}   // namespace f4m_142b82b90

// @f4 0x142b82bd0
namespace f4m_142b82bd0 {
// src: PC_PDB_2019 0x1429f9ac0: fCombatCoverRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f9ac0 and its atexit
// destructor 0x142b82bd0.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax("fCombatCoverRangeOffsetMax", 512.0f);
}   // namespace f4m_142b82bd0

// @f4 0x142b82c10
namespace f4m_142b82c10 {
// src: PC_PDB_2019 0x1429f9b30: fCombatCoverRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f9b30 and its atexit
// destructor 0x142b82c10.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin("fCombatCoverRangeOffsetMin", 0.0f);
}   // namespace f4m_142b82c10

// @f4 0x142b82c50
namespace f4m_142b82c50 {
// src: PC_PDB_2019 0x1429f9ba0: fCombatCoverRangeOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429f9ba0 and its atexit
// destructor 0x142b82c50.
SettingT<GameSettingCollection> fCombatCoverRangeOptimalRangeOffset("fCombatCoverRangeOptimalRangeOffset", 256.0f);
}   // namespace f4m_142b82c50

// @f4 0x142b82c90
namespace f4m_142b82c90 {
// src: PC_PDB_2019 0x1429f9c10: fCombatCoverRangeTargetDistanceMax. One definition, two functions: its dynamic initializer 0x1429f9c10 and its atexit
// destructor 0x142b82c90.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMax("fCombatCoverRangeTargetDistanceMax", 2048.0f);
}   // namespace f4m_142b82c90

// @f4 0x142b82cd0
namespace f4m_142b82cd0 {
// src: PC_PDB_2019 0x1429f9c80: fCombatCoverRangeTargetDistanceMin. One definition, two functions: its dynamic initializer 0x1429f9c80 and its atexit
// destructor 0x142b82cd0.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMin("fCombatCoverRangeTargetDistanceMin", 1024.0f);
}   // namespace f4m_142b82cd0

// @f4 0x142b82d10
namespace f4m_142b82d10 {
// src: PC_PDB_2019 0x1429f9cf0: fCombatCoverReservationRadius. One definition, two functions: its dynamic initializer 0x1429f9cf0 and its atexit
// destructor 0x142b82d10.
SettingT<GameSettingCollection> fCombatCoverReservationRadius("fCombatCoverReservationRadius", 24.0f);
}   // namespace f4m_142b82d10

// @f4 0x142b82d50
namespace f4m_142b82d50 {
// src: PC_PDB_2019 0x1429f9d60: fCombatCoverRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f9d60 and its atexit
// destructor 0x142b82d50.
SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime("fCombatCoverRushCoverSearchDelayTime", 10.0f);
}   // namespace f4m_142b82d50

// @f4 0x142b82d90
namespace f4m_142b82d90 {
// src: PC_PDB_2019 0x1429f9dd0: fCombatCoverRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9dd0 and its atexit
// destructor 0x142b82d90.
SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime("fCombatCoverRushInitialUpdateTime", 1.0f);
}   // namespace f4m_142b82d90

// @f4 0x142b82dd0
namespace f4m_142b82dd0 {
// src: PC_PDB_2019 0x1429f9e40: fCombatCoverRushMinAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429f9e40 and its atexit
// destructor 0x142b82dd0.
SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance("fCombatCoverRushMinAdvanceDistance", 256.0f);
}   // namespace f4m_142b82dd0

// @f4 0x142b82e10
namespace f4m_142b82e10 {
// src: PC_PDB_2019 0x1429f9eb0: fCombatCoverRushOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f9eb0 and its atexit
// destructor 0x142b82e10.
SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult("fCombatCoverRushOptimalRangeMult", 1.25f);
}   // namespace f4m_142b82e10

// @f4 0x142b82e50
namespace f4m_142b82e50 {
// src: PC_PDB_2019 0x1429f9f20: fCombatCoverRushSearchDistance. One definition, two functions: its dynamic initializer 0x1429f9f20 and its atexit
// destructor 0x142b82e50.
SettingT<GameSettingCollection> fCombatCoverRushSearchDistance("fCombatCoverRushSearchDistance", 1024.0f);
}   // namespace f4m_142b82e50

// @f4 0x142b82e90
namespace f4m_142b82e90 {
// src: PC_PDB_2019 0x1429f9f90: fCombatCoverRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9f90 and its atexit
// destructor 0x142b82e90.
SettingT<GameSettingCollection> fCombatCoverRushUpdateTime("fCombatCoverRushUpdateTime", 0.25f);
}   // namespace f4m_142b82e90

// @f4 0x142b82ed0
namespace f4m_142b82ed0 {
// src: PC_PDB_2019 0x1429fa000: fCombatCoverSearchCheckAngleOffset. One definition, two functions: its dynamic initializer 0x1429fa000 and its atexit
// destructor 0x142b82ed0.
SettingT<GameSettingCollection> fCombatCoverSearchCheckAngleOffset("fCombatCoverSearchCheckAngleOffset", 5.0f);
}   // namespace f4m_142b82ed0

// @f4 0x142b82f10
namespace f4m_142b82f10 {
// src: PC_PDB_2019 0x1429fa070: fCombatCoverSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa070 and its atexit
// destructor 0x142b82f10.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMax("fCombatCoverSearchDistanceMax", 4096.0f);
}   // namespace f4m_142b82f10

// @f4 0x142b82f50
namespace f4m_142b82f50 {
// src: PC_PDB_2019 0x1429fa0e0: fCombatCoverSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa0e0 and its atexit
// destructor 0x142b82f50.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMin("fCombatCoverSearchDistanceMin", 128.0f);
}   // namespace f4m_142b82f50

// @f4 0x142b82f90
namespace f4m_142b82f90 {
// src: PC_PDB_2019 0x1429fa150: fCombatCoverSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429fa150 and its atexit
// destructor 0x142b82f90.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMult("fCombatCoverSearchDistanceMult", 1.5f);
}   // namespace f4m_142b82f90

// @f4 0x142b82fd0
namespace f4m_142b82fd0 {
// src: PC_PDB_2019 0x1429fa1c0: fCombatCoverSearchFailedDelayMax. One definition, two functions: its dynamic initializer 0x1429fa1c0 and its atexit
// destructor 0x142b82fd0.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMax("fCombatCoverSearchFailedDelayMax", 2.5f);
}   // namespace f4m_142b82fd0
