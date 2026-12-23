// src/f4staging/f4blk_142b80000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b85010
namespace f4m_142b85010 {
// src: PC_PDB_2019 0x1429fda30: fCombatEvadeMinPathDistance. One definition, two functions: its dynamic initializer 0x1429fda30 and its atexit
// destructor 0x142b85010.
SettingT<GameSettingCollection> fCombatEvadeMinPathDistance("fCombatEvadeMinPathDistance", 256.0f);
}   // namespace f4m_142b85010

// @f4 0x142b85050
namespace f4m_142b85050 {
// src: PC_PDB_2019 0x1429fdaa0: fCombatEvadeReactionTime. One definition, two functions: its dynamic initializer 0x1429fdaa0 and its atexit
// destructor 0x142b85050.
SettingT<GameSettingCollection> fCombatEvadeReactionTime("fCombatEvadeReactionTime", 0.25f);
}   // namespace f4m_142b85050

// @f4 0x142b85090
namespace f4m_142b85090 {
// src: PC_PDB_2019 0x1429fdb10: fCombatEvadeRestartPathDistance. One definition, two functions: its dynamic initializer 0x1429fdb10 and its atexit
// destructor 0x142b85090.
SettingT<GameSettingCollection> fCombatEvadeRestartPathDistance("fCombatEvadeRestartPathDistance", 64.0f);
}   // namespace f4m_142b85090

// @f4 0x142b850d0
namespace f4m_142b850d0 {
// src: PC_PDB_2019 0x1429fdb80: fCombatEvadeThreatAngle. One definition, two functions: its dynamic initializer 0x1429fdb80 and its atexit
// destructor 0x142b850d0.
SettingT<GameSettingCollection> fCombatEvadeThreatAngle("fCombatEvadeThreatAngle", 20.0f);
}   // namespace f4m_142b850d0

// @f4 0x142b85110
namespace f4m_142b85110 {
// src: PC_PDB_2019 0x1429fdbf0: fCombatFallbackChanceMax. One definition, two functions: its dynamic initializer 0x1429fdbf0 and its atexit
// destructor 0x142b85110.
SettingT<GameSettingCollection> fCombatFallbackChanceMax("fCombatFallbackChanceMax", 0.5f);
}   // namespace f4m_142b85110

// @f4 0x142b85150
namespace f4m_142b85150 {
// src: PC_PDB_2019 0x1429fdc60: fCombatFallbackChanceMin. One definition, two functions: its dynamic initializer 0x1429fdc60 and its atexit
// destructor 0x142b85150.
SettingT<GameSettingCollection> fCombatFallbackChanceMin("fCombatFallbackChanceMin", 0.0f);
}   // namespace f4m_142b85150

// @f4 0x142b85190
namespace f4m_142b85190 {
// src: PC_PDB_2019 0x1429fdcd0: fCombatFallbackDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdcd0 and its atexit
// destructor 0x142b85190.
SettingT<GameSettingCollection> fCombatFallbackDistanceMax("fCombatFallbackDistanceMax", 256.0f);
}   // namespace f4m_142b85190

// @f4 0x142b851d0
namespace f4m_142b851d0 {
// src: PC_PDB_2019 0x1429fdd40: fCombatFallbackDistanceMin. One definition, two functions: its dynamic initializer 0x1429fdd40 and its atexit
// destructor 0x142b851d0.
SettingT<GameSettingCollection> fCombatFallbackDistanceMin("fCombatFallbackDistanceMin", 96.0f);
}   // namespace f4m_142b851d0

// @f4 0x142b85210
namespace f4m_142b85210 {
// src: PC_PDB_2019 0x1429fddb0: fCombatFallbackMaxAngle. One definition, two functions: its dynamic initializer 0x1429fddb0 and its atexit
// destructor 0x142b85210.
SettingT<GameSettingCollection> fCombatFallbackMaxAngle("fCombatFallbackMaxAngle", 20.0f);
}   // namespace f4m_142b85210

// @f4 0x142b85250
namespace f4m_142b85250 {
// src: PC_PDB_2019 0x1429fde20: fCombatFallbackMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429fde20 and its atexit
// destructor 0x142b85250.
SettingT<GameSettingCollection> fCombatFallbackMinMovementDistance("fCombatFallbackMinMovementDistance", 64.0f);
}   // namespace f4m_142b85250

// @f4 0x142b85290
namespace f4m_142b85290 {
// src: PC_PDB_2019 0x1429fde90: fCombatFallbackWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fde90 and its atexit
// destructor 0x142b85290.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMax("fCombatFallbackWaitTimeMax", 1.5f);
}   // namespace f4m_142b85290

// @f4 0x142b852d0
namespace f4m_142b852d0 {
// src: PC_PDB_2019 0x1429fdf00: fCombatFallbackWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fdf00 and its atexit
// destructor 0x142b852d0.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMin("fCombatFallbackWaitTimeMin", 0.75f);
}   // namespace f4m_142b852d0

// @f4 0x142b85310
namespace f4m_142b85310 {
// src: PC_PDB_2019 0x1429fdf70: fCombatFindAllyAttackLocationAllyRadius. One definition, two functions: its dynamic initializer 0x1429fdf70 and its atexit
// destructor 0x142b85310.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationAllyRadius("fCombatFindAllyAttackLocationAllyRadius", 64.0f);
}   // namespace f4m_142b85310

// @f4 0x142b85350
namespace f4m_142b85350 {
// src: PC_PDB_2019 0x1429fdfe0: fCombatFindAllyAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdfe0 and its atexit
// destructor 0x142b85350.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMax("fCombatFindAllyAttackLocationDistanceMax", 4096.0f);
}   // namespace f4m_142b85350

// @f4 0x142b85390
namespace f4m_142b85390 {
// src: PC_PDB_2019 0x1429fe050: fCombatFindAllyAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe050 and its atexit
// destructor 0x142b85390.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMin("fCombatFindAllyAttackLocationDistanceMin", 256.0f);
}   // namespace f4m_142b85390

// @f4 0x142b853d0
namespace f4m_142b853d0 {
// src: PC_PDB_2019 0x1429fe0c0: fCombatFindAttackLocationAvoidTargetCost. One definition, two functions: its dynamic initializer 0x1429fe0c0 and its atexit
// destructor 0x142b853d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetCost("fCombatFindAttackLocationAvoidTargetCost", 2.0f);
}   // namespace f4m_142b853d0

// @f4 0x142b85410
namespace f4m_142b85410 {
// src: PC_PDB_2019 0x1429fe130: fCombatFindAttackLocationAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429fe130 and its atexit
// destructor 0x142b85410.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetRadius("fCombatFindAttackLocationAvoidTargetRadius", 256.0f);
}   // namespace f4m_142b85410

// @f4 0x142b85450
namespace f4m_142b85450 {
// src: PC_PDB_2019 0x1429fe1a0: fCombatFindAttackLocationCheckLOSInitialTime. One definition, two functions: its dynamic initializer 0x1429fe1a0 and its atexit
// destructor 0x142b85450.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSInitialTime("fCombatFindAttackLocationCheckLOSInitialTime", 1.0f);
}   // namespace f4m_142b85450

// @f4 0x142b85490
namespace f4m_142b85490 {
// src: PC_PDB_2019 0x1429fe210: fCombatFindAttackLocationCheckLOSUpdateTime. One definition, two functions: its dynamic initializer 0x1429fe210 and its atexit
// destructor 0x142b85490.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSUpdateTime("fCombatFindAttackLocationCheckLOSUpdateTime", 0.25f);
}   // namespace f4m_142b85490

// @f4 0x142b854d0
namespace f4m_142b854d0 {
// src: PC_PDB_2019 0x1429fe280: fCombatFindAttackLocationFailedDelayTime. One definition, two functions: its dynamic initializer 0x1429fe280 and its atexit
// destructor 0x142b854d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationFailedDelayTime("fCombatFindAttackLocationFailedDelayTime", 5.0f);
}   // namespace f4m_142b854d0

// @f4 0x142b85510
namespace f4m_142b85510 {
// src: PC_PDB_2019 0x1429fe2f0: fCombatFindAttackLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429fe2f0 and its atexit
// destructor 0x142b85510.
SettingT<GameSettingCollection> fCombatFindAttackLocationFindPartnerDistance("fCombatFindAttackLocationFindPartnerDistance", 768.0f);
}   // namespace f4m_142b85510

// @f4 0x142b85550
namespace f4m_142b85550 {
// src: PC_PDB_2019 0x1429fe360: fCombatFindAttackLocationGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429fe360 and its atexit
// destructor 0x142b85550.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult("fCombatFindAttackLocationGoalHeuristicOutsideRangeMult", 2.0f);
}   // namespace f4m_142b85550

// @f4 0x142b85590
namespace f4m_142b85590 {
// src: PC_PDB_2019 0x1429fe3d0: fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429fe3d0 and its atexit
// destructor 0x142b85590.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty("fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty", 1024.0f);
}   // namespace f4m_142b85590

// @f4 0x142b855d0
namespace f4m_142b855d0 {
// src: PC_PDB_2019 0x1429fe440: fCombatFindAttackLocationKeyAngle. One definition, two functions: its dynamic initializer 0x1429fe440 and its atexit
// destructor 0x142b855d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationKeyAngle("fCombatFindAttackLocationKeyAngle", 5.0f);
}   // namespace f4m_142b855d0

// @f4 0x142b85610
namespace f4m_142b85610 {
// src: PC_PDB_2019 0x1429fe4b0: fCombatFindAttackLocationLedgeHeight. One definition, two functions: its dynamic initializer 0x1429fe4b0 and its atexit
// destructor 0x142b85610.
SettingT<GameSettingCollection> fCombatFindAttackLocationLedgeHeight("fCombatFindAttackLocationLedgeHeight", 128.0f);
}   // namespace f4m_142b85610

// @f4 0x142b85650
namespace f4m_142b85650 {
// src: PC_PDB_2019 0x1429fe520: fCombatFindAttackLocationMinimumDistance. One definition, two functions: its dynamic initializer 0x1429fe520 and its atexit
// destructor 0x142b85650.
SettingT<GameSettingCollection> fCombatFindAttackLocationMinimumDistance("fCombatFindAttackLocationMinimumDistance", 16.0f);
}   // namespace f4m_142b85650

// @f4 0x142b85690
namespace f4m_142b85690 {
// src: PC_PDB_2019 0x1429fe590: fCombatFindAttackLocationNearTargetDistance. One definition, two functions: its dynamic initializer 0x1429fe590 and its atexit
// destructor 0x142b85690.
SettingT<GameSettingCollection> fCombatFindAttackLocationNearTargetDistance("fCombatFindAttackLocationNearTargetDistance", 512.0f);
}   // namespace f4m_142b85690

// @f4 0x142b856d0
namespace f4m_142b856d0 {
// src: PC_PDB_2019 0x1429fe600: fCombatFindAttackLocationSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe600 and its atexit
// destructor 0x142b856d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMax("fCombatFindAttackLocationSearchDistanceMax", 4096.0f);
}   // namespace f4m_142b856d0

// @f4 0x142b85710
namespace f4m_142b85710 {
// src: PC_PDB_2019 0x1429fe670: fCombatFindAttackLocationSearchDistanceMid. One definition, two functions: its dynamic initializer 0x1429fe670 and its atexit
// destructor 0x142b85710.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMid("fCombatFindAttackLocationSearchDistanceMid", 2048.0f);
}   // namespace f4m_142b85710

// @f4 0x142b85750
namespace f4m_142b85750 {
// src: PC_PDB_2019 0x1429fe6e0: fCombatFindAttackLocationSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe6e0 and its atexit
// destructor 0x142b85750.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMin("fCombatFindAttackLocationSearchDistanceMin", 1024.0f);
}   // namespace f4m_142b85750

// @f4 0x142b85790
namespace f4m_142b85790 {
// src: PC_PDB_2019 0x1429fe750: fCombatFindLateralAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe750 and its atexit
// destructor 0x142b85790.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMax("fCombatFindLateralAttackLocationDistanceMax", 512.0f);
}   // namespace f4m_142b85790

// @f4 0x142b857d0
namespace f4m_142b857d0 {
// src: PC_PDB_2019 0x1429fe7c0: fCombatFindLateralAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe7c0 and its atexit
// destructor 0x142b857d0.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMin("fCombatFindLateralAttackLocationDistanceMin", 64.0f);
}   // namespace f4m_142b857d0

// @f4 0x142b85810
namespace f4m_142b85810 {
// src: PC_PDB_2019 0x1429fe830: fCombatFindPartnerPathingScoreMult. One definition, two functions: its dynamic initializer 0x1429fe830 and its atexit
// destructor 0x142b85810.
SettingT<GameSettingCollection> fCombatFindPartnerPathingScoreMult("fCombatFindPartnerPathingScoreMult", 0.25f);
}   // namespace f4m_142b85810

// @f4 0x142b85850
namespace f4m_142b85850 {
// src: PC_PDB_2019 0x1429fe8a0: fCombatFindPartnerUsingCoverScoreMult. One definition, two functions: its dynamic initializer 0x1429fe8a0 and its atexit
// destructor 0x142b85850.
SettingT<GameSettingCollection> fCombatFindPartnerUsingCoverScoreMult("fCombatFindPartnerUsingCoverScoreMult", 0.1f);
}   // namespace f4m_142b85850

// @f4 0x142b85890
namespace f4m_142b85890 {
// src: PC_PDB_2019 0x1429fe910: fCombatFindValidLocationMinDistance. One definition, two functions: its dynamic initializer 0x1429fe910 and its atexit
// destructor 0x142b85890.
SettingT<GameSettingCollection> fCombatFindValidLocationMinDistance("fCombatFindValidLocationMinDistance", 128.0f);
}   // namespace f4m_142b85890

// @f4 0x142b858d0
namespace f4m_142b858d0 {
// src: PC_PDB_2019 0x1429fe980: fCombatFlankingAngleOffset. One definition, two functions: its dynamic initializer 0x1429fe980 and its atexit
// destructor 0x142b858d0.
SettingT<GameSettingCollection> fCombatFlankingAngleOffset("fCombatFlankingAngleOffset", 22.5f);
}   // namespace f4m_142b858d0

// @f4 0x142b85910
namespace f4m_142b85910 {
// src: PC_PDB_2019 0x1429fe9f0: fCombatFlankingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fe9f0 and its atexit
// destructor 0x142b85910.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetCostMult("fCombatFlankingAngleOffsetCostMult", 10.0f);
}   // namespace f4m_142b85910

// @f4 0x142b85950
namespace f4m_142b85950 {
// src: PC_PDB_2019 0x1429fea60: fCombatFlankingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429fea60 and its atexit
// destructor 0x142b85950.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetMax("fCombatFlankingAngleOffsetMax", 30.0f);
}   // namespace f4m_142b85950

// @f4 0x142b85990
namespace f4m_142b85990 {
// src: PC_PDB_2019 0x1429fead0: fCombatFlankingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429fead0 and its atexit
// destructor 0x142b85990.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistanceMult("fCombatFlankingDirectionDistanceMult", 0.2f);
}   // namespace f4m_142b85990

// @f4 0x142b859d0
namespace f4m_142b859d0 {
// src: PC_PDB_2019 0x1429feb40: fCombatFlankingDirectionDistancePercentMult. One definition, two functions: its dynamic initializer 0x1429feb40 and its atexit
// destructor 0x142b859d0.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentMult("fCombatFlankingDirectionDistancePercentMult", 1.0f);
}   // namespace f4m_142b859d0

// @f4 0x142b85a10
namespace f4m_142b85a10 {
// src: PC_PDB_2019 0x1429febb0: fCombatFlankingDirectionDistancePercentRange. One definition, two functions: its dynamic initializer 0x1429febb0 and its atexit
// destructor 0x142b85a10.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentRange("fCombatFlankingDirectionDistancePercentRange", 0.5f);
}   // namespace f4m_142b85a10

// @f4 0x142b85a50
namespace f4m_142b85a50 {
// src: PC_PDB_2019 0x1429fec20: fCombatFlankingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429fec20 and its atexit
// destructor 0x142b85a50.
SettingT<GameSettingCollection> fCombatFlankingDirectionGoalAngleOffset("fCombatFlankingDirectionGoalAngleOffset", 15.0f);
}   // namespace f4m_142b85a50

// @f4 0x142b85a90
namespace f4m_142b85a90 {
// src: PC_PDB_2019 0x1429fec90: fCombatFlankingDirectionMult. One definition, two functions: its dynamic initializer 0x1429fec90 and its atexit
// destructor 0x142b85a90.
SettingT<GameSettingCollection> fCombatFlankingDirectionMult("fCombatFlankingDirectionMult", 10.0f);
}   // namespace f4m_142b85a90

// @f4 0x142b85ad0
namespace f4m_142b85ad0 {
// src: PC_PDB_2019 0x1429fed00: fCombatFlankingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fed00 and its atexit
// destructor 0x142b85ad0.
SettingT<GameSettingCollection> fCombatFlankingDirectionOffsetCostMult("fCombatFlankingDirectionOffsetCostMult", 5.0f);
}   // namespace f4m_142b85ad0

// @f4 0x142b85b10
namespace f4m_142b85b10 {
// src: PC_PDB_2019 0x1429fed70: fCombatFlankingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429fed70 and its atexit
// destructor 0x142b85b10.
SettingT<GameSettingCollection> fCombatFlankingDirectionRotateAngleOffset("fCombatFlankingDirectionRotateAngleOffset", 15.0f);
}   // namespace f4m_142b85b10

// @f4 0x142b85b50
namespace f4m_142b85b50 {
// src: PC_PDB_2019 0x1429fede0: fCombatFlankingDirectionStartAngleCost. One definition, two functions: its dynamic initializer 0x1429fede0 and its atexit
// destructor 0x142b85b50.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleCost("fCombatFlankingDirectionStartAngleCost", 256.0f);
}   // namespace f4m_142b85b50

// @f4 0x142b85b90
namespace f4m_142b85b90 {
// src: PC_PDB_2019 0x1429fee50: fCombatFlankingDirectionStartAngleMax. One definition, two functions: its dynamic initializer 0x1429fee50 and its atexit
// destructor 0x142b85b90.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMax("fCombatFlankingDirectionStartAngleMax", 30.0f);
}   // namespace f4m_142b85b90

// @f4 0x142b85bd0
namespace f4m_142b85bd0 {
// src: PC_PDB_2019 0x1429feec0: fCombatFlankingDirectionStartAngleMin. One definition, two functions: its dynamic initializer 0x1429feec0 and its atexit
// destructor 0x142b85bd0.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMin("fCombatFlankingDirectionStartAngleMin", 15.0f);
}   // namespace f4m_142b85bd0

// @f4 0x142b85c10
namespace f4m_142b85c10 {
// src: PC_PDB_2019 0x1429fef30: fCombatFlankingDisableAttackTime. One definition, two functions: its dynamic initializer 0x1429fef30 and its atexit
// destructor 0x142b85c10.
SettingT<GameSettingCollection> fCombatFlankingDisableAttackTime("fCombatFlankingDisableAttackTime", 1.0f);
}   // namespace f4m_142b85c10

// @f4 0x142b85c50
namespace f4m_142b85c50 {
// src: PC_PDB_2019 0x1429fefa0: fCombatFlankingDistanceMax. One definition, two functions: its dynamic initializer 0x1429fefa0 and its atexit
// destructor 0x142b85c50.
SettingT<GameSettingCollection> fCombatFlankingDistanceMax("fCombatFlankingDistanceMax", 1024.0f);
}   // namespace f4m_142b85c50

// @f4 0x142b85c90
namespace f4m_142b85c90 {
// src: PC_PDB_2019 0x1429ff010: fCombatFlankingDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff010 and its atexit
// destructor 0x142b85c90.
SettingT<GameSettingCollection> fCombatFlankingDistanceMin("fCombatFlankingDistanceMin", 64.0f);
}   // namespace f4m_142b85c90

// @f4 0x142b85cd0
namespace f4m_142b85cd0 {
// src: PC_PDB_2019 0x1429ff080: fCombatFlankingDistractChanceMax. One definition, two functions: its dynamic initializer 0x1429ff080 and its atexit
// destructor 0x142b85cd0.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMax("fCombatFlankingDistractChanceMax", 1.0f);
}   // namespace f4m_142b85cd0

// @f4 0x142b85d10
namespace f4m_142b85d10 {
// src: PC_PDB_2019 0x1429ff0f0: fCombatFlankingDistractChanceMin. One definition, two functions: its dynamic initializer 0x1429ff0f0 and its atexit
// destructor 0x142b85d10.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMin("fCombatFlankingDistractChanceMin", 0.33f);
}   // namespace f4m_142b85d10

// @f4 0x142b85d50
namespace f4m_142b85d50 {
// src: PC_PDB_2019 0x1429ff160: fCombatFlankingDistractDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff160 and its atexit
// destructor 0x142b85d50.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMax("fCombatFlankingDistractDistanceMax", 512.0f);
}   // namespace f4m_142b85d50

// @f4 0x142b85d90
namespace f4m_142b85d90 {
// src: PC_PDB_2019 0x1429ff1d0: fCombatFlankingDistractDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff1d0 and its atexit
// destructor 0x142b85d90.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMin("fCombatFlankingDistractDistanceMin", 64.0f);
}   // namespace f4m_142b85d90

// @f4 0x142b85dd0
namespace f4m_142b85dd0 {
// src: PC_PDB_2019 0x1429ff240: fCombatFlankingDistractSwitchDirectionChance. One definition, two functions: its dynamic initializer 0x1429ff240 and its atexit
// destructor 0x142b85dd0.
SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance("fCombatFlankingDistractSwitchDirectionChance", 0.5f);
}   // namespace f4m_142b85dd0

// @f4 0x142b85e10
namespace f4m_142b85e10 {
// src: PC_PDB_2019 0x1429ff2b0: fCombatFlankingDistractTargetLifeTimeMax. One definition, two functions: its dynamic initializer 0x1429ff2b0 and its atexit
// destructor 0x142b85e10.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMax("fCombatFlankingDistractTargetLifeTimeMax", 20.0f);
}   // namespace f4m_142b85e10

// @f4 0x142b85e50
namespace f4m_142b85e50 {
// src: PC_PDB_2019 0x1429ff320: fCombatFlankingDistractTargetLifeTimeMin. One definition, two functions: its dynamic initializer 0x1429ff320 and its atexit
// destructor 0x142b85e50.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMin("fCombatFlankingDistractTargetLifeTimeMin", 4.0f);
}   // namespace f4m_142b85e50

// @f4 0x142b85e90
namespace f4m_142b85e90 {
// src: PC_PDB_2019 0x1429ff390: fCombatFlankingDistractUpdateDistance. One definition, two functions: its dynamic initializer 0x1429ff390 and its atexit
// destructor 0x142b85e90.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance("fCombatFlankingDistractUpdateDistance", 256.0f);
}   // namespace f4m_142b85e90

// @f4 0x142b85ed0
namespace f4m_142b85ed0 {
// src: PC_PDB_2019 0x1429ff400: fCombatFlankingDistractUpdateTime. One definition, two functions: its dynamic initializer 0x1429ff400 and its atexit
// destructor 0x142b85ed0.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime("fCombatFlankingDistractUpdateTime", 0.5f);
}   // namespace f4m_142b85ed0

// @f4 0x142b85f10
namespace f4m_142b85f10 {
// src: PC_PDB_2019 0x1429ff470: fCombatFlankingDistractUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429ff470 and its atexit
// destructor 0x142b85f10.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax("fCombatFlankingDistractUpdateTimeMax", 5.0f);
}   // namespace f4m_142b85f10

// @f4 0x142b85f50
namespace f4m_142b85f50 {
// src: PC_PDB_2019 0x1429ff4e0: fCombatFlankingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429ff4e0 and its atexit
// destructor 0x142b85f50.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax("fCombatFlankingGoalAngleFarMax", 30.0f);
}   // namespace f4m_142b85f50

// @f4 0x142b85f90
namespace f4m_142b85f90 {
// src: PC_PDB_2019 0x1429ff550: fCombatFlankingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429ff550 and its atexit
// destructor 0x142b85f90.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance("fCombatFlankingGoalAngleFarMaxDistance", 1024.0f);
}   // namespace f4m_142b85f90

// @f4 0x142b85fd0
namespace f4m_142b85fd0 {
// src: PC_PDB_2019 0x1429ff5c0: fCombatFlankingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429ff5c0 and its atexit
// destructor 0x142b85fd0.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin("fCombatFlankingGoalAngleFarMin", 10.0f);
}   // namespace f4m_142b85fd0
