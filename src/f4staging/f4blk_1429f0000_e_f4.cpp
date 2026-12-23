// src/f4staging/f4blk_1429f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fe050
namespace f4m_1429fe050 {
// src: PC_PDB_2019 0x1429fe050: fCombatFindAllyAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe050 and its atexit
// destructor 0x142b85390.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMin("fCombatFindAllyAttackLocationDistanceMin", 256.0f);
}   // namespace f4m_1429fe050

// @f4 0x1429fe0c0
namespace f4m_1429fe0c0 {
// src: PC_PDB_2019 0x1429fe0c0: fCombatFindAttackLocationAvoidTargetCost. One definition, two functions: its dynamic initializer 0x1429fe0c0 and its atexit
// destructor 0x142b853d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetCost("fCombatFindAttackLocationAvoidTargetCost", 2.0f);
}   // namespace f4m_1429fe0c0

// @f4 0x1429fe130
namespace f4m_1429fe130 {
// src: PC_PDB_2019 0x1429fe130: fCombatFindAttackLocationAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429fe130 and its atexit
// destructor 0x142b85410.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetRadius("fCombatFindAttackLocationAvoidTargetRadius", 256.0f);
}   // namespace f4m_1429fe130

// @f4 0x1429fe1a0
namespace f4m_1429fe1a0 {
// src: PC_PDB_2019 0x1429fe1a0: fCombatFindAttackLocationCheckLOSInitialTime. One definition, two functions: its dynamic initializer 0x1429fe1a0 and its atexit
// destructor 0x142b85450.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSInitialTime("fCombatFindAttackLocationCheckLOSInitialTime", 1.0f);
}   // namespace f4m_1429fe1a0

// @f4 0x1429fe210
namespace f4m_1429fe210 {
// src: PC_PDB_2019 0x1429fe210: fCombatFindAttackLocationCheckLOSUpdateTime. One definition, two functions: its dynamic initializer 0x1429fe210 and its atexit
// destructor 0x142b85490.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSUpdateTime("fCombatFindAttackLocationCheckLOSUpdateTime", 0.25f);
}   // namespace f4m_1429fe210

// @f4 0x1429fe280
namespace f4m_1429fe280 {
// src: PC_PDB_2019 0x1429fe280: fCombatFindAttackLocationFailedDelayTime. One definition, two functions: its dynamic initializer 0x1429fe280 and its atexit
// destructor 0x142b854d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationFailedDelayTime("fCombatFindAttackLocationFailedDelayTime", 5.0f);
}   // namespace f4m_1429fe280

// @f4 0x1429fe2f0
namespace f4m_1429fe2f0 {
// src: PC_PDB_2019 0x1429fe2f0: fCombatFindAttackLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429fe2f0 and its atexit
// destructor 0x142b85510.
SettingT<GameSettingCollection> fCombatFindAttackLocationFindPartnerDistance("fCombatFindAttackLocationFindPartnerDistance", 768.0f);
}   // namespace f4m_1429fe2f0

// @f4 0x1429fe360
namespace f4m_1429fe360 {
// src: PC_PDB_2019 0x1429fe360: fCombatFindAttackLocationGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429fe360 and its atexit
// destructor 0x142b85550.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult("fCombatFindAttackLocationGoalHeuristicOutsideRangeMult", 2.0f);
}   // namespace f4m_1429fe360

// @f4 0x1429fe3d0
namespace f4m_1429fe3d0 {
// src: PC_PDB_2019 0x1429fe3d0: fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429fe3d0 and its atexit
// destructor 0x142b85590.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty("fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty", 1024.0f);
}   // namespace f4m_1429fe3d0

// @f4 0x1429fe440
namespace f4m_1429fe440 {
// src: PC_PDB_2019 0x1429fe440: fCombatFindAttackLocationKeyAngle. One definition, two functions: its dynamic initializer 0x1429fe440 and its atexit
// destructor 0x142b855d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationKeyAngle("fCombatFindAttackLocationKeyAngle", 5.0f);
}   // namespace f4m_1429fe440

// @f4 0x1429fe4b0
namespace f4m_1429fe4b0 {
// src: PC_PDB_2019 0x1429fe4b0: fCombatFindAttackLocationLedgeHeight. One definition, two functions: its dynamic initializer 0x1429fe4b0 and its atexit
// destructor 0x142b85610.
SettingT<GameSettingCollection> fCombatFindAttackLocationLedgeHeight("fCombatFindAttackLocationLedgeHeight", 128.0f);
}   // namespace f4m_1429fe4b0

// @f4 0x1429fe520
namespace f4m_1429fe520 {
// src: PC_PDB_2019 0x1429fe520: fCombatFindAttackLocationMinimumDistance. One definition, two functions: its dynamic initializer 0x1429fe520 and its atexit
// destructor 0x142b85650.
SettingT<GameSettingCollection> fCombatFindAttackLocationMinimumDistance("fCombatFindAttackLocationMinimumDistance", 16.0f);
}   // namespace f4m_1429fe520

// @f4 0x1429fe590
namespace f4m_1429fe590 {
// src: PC_PDB_2019 0x1429fe590: fCombatFindAttackLocationNearTargetDistance. One definition, two functions: its dynamic initializer 0x1429fe590 and its atexit
// destructor 0x142b85690.
SettingT<GameSettingCollection> fCombatFindAttackLocationNearTargetDistance("fCombatFindAttackLocationNearTargetDistance", 512.0f);
}   // namespace f4m_1429fe590

// @f4 0x1429fe600
namespace f4m_1429fe600 {
// src: PC_PDB_2019 0x1429fe600: fCombatFindAttackLocationSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe600 and its atexit
// destructor 0x142b856d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMax("fCombatFindAttackLocationSearchDistanceMax", 4096.0f);
}   // namespace f4m_1429fe600

// @f4 0x1429fe670
namespace f4m_1429fe670 {
// src: PC_PDB_2019 0x1429fe670: fCombatFindAttackLocationSearchDistanceMid. One definition, two functions: its dynamic initializer 0x1429fe670 and its atexit
// destructor 0x142b85710.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMid("fCombatFindAttackLocationSearchDistanceMid", 2048.0f);
}   // namespace f4m_1429fe670

// @f4 0x1429fe6e0
namespace f4m_1429fe6e0 {
// src: PC_PDB_2019 0x1429fe6e0: fCombatFindAttackLocationSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe6e0 and its atexit
// destructor 0x142b85750.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMin("fCombatFindAttackLocationSearchDistanceMin", 1024.0f);
}   // namespace f4m_1429fe6e0

// @f4 0x1429fe750
namespace f4m_1429fe750 {
// src: PC_PDB_2019 0x1429fe750: fCombatFindLateralAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe750 and its atexit
// destructor 0x142b85790.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMax("fCombatFindLateralAttackLocationDistanceMax", 512.0f);
}   // namespace f4m_1429fe750

// @f4 0x1429fe7c0
namespace f4m_1429fe7c0 {
// src: PC_PDB_2019 0x1429fe7c0: fCombatFindLateralAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe7c0 and its atexit
// destructor 0x142b857d0.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMin("fCombatFindLateralAttackLocationDistanceMin", 64.0f);
}   // namespace f4m_1429fe7c0

// @f4 0x1429fe8a0
namespace f4m_1429fe8a0 {
// src: PC_PDB_2019 0x1429fe8a0: fCombatFindPartnerUsingCoverScoreMult. One definition, two functions: its dynamic initializer 0x1429fe8a0 and its atexit
// destructor 0x142b85850.
SettingT<GameSettingCollection> fCombatFindPartnerUsingCoverScoreMult("fCombatFindPartnerUsingCoverScoreMult", 0.1f);
}   // namespace f4m_1429fe8a0

// @f4 0x1429fe910
namespace f4m_1429fe910 {
// src: PC_PDB_2019 0x1429fe910: fCombatFindValidLocationMinDistance. One definition, two functions: its dynamic initializer 0x1429fe910 and its atexit
// destructor 0x142b85890.
SettingT<GameSettingCollection> fCombatFindValidLocationMinDistance("fCombatFindValidLocationMinDistance", 128.0f);
}   // namespace f4m_1429fe910

// @f4 0x1429fe980
namespace f4m_1429fe980 {
// src: PC_PDB_2019 0x1429fe980: fCombatFlankingAngleOffset. One definition, two functions: its dynamic initializer 0x1429fe980 and its atexit
// destructor 0x142b858d0.
SettingT<GameSettingCollection> fCombatFlankingAngleOffset("fCombatFlankingAngleOffset", 22.5f);
}   // namespace f4m_1429fe980

// @f4 0x1429fe9f0
namespace f4m_1429fe9f0 {
// src: PC_PDB_2019 0x1429fe9f0: fCombatFlankingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fe9f0 and its atexit
// destructor 0x142b85910.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetCostMult("fCombatFlankingAngleOffsetCostMult", 10.0f);
}   // namespace f4m_1429fe9f0

// @f4 0x1429fea60
namespace f4m_1429fea60 {
// src: PC_PDB_2019 0x1429fea60: fCombatFlankingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429fea60 and its atexit
// destructor 0x142b85950.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetMax("fCombatFlankingAngleOffsetMax", 30.0f);
}   // namespace f4m_1429fea60

// @f4 0x1429fead0
namespace f4m_1429fead0 {
// src: PC_PDB_2019 0x1429fead0: fCombatFlankingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429fead0 and its atexit
// destructor 0x142b85990.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistanceMult("fCombatFlankingDirectionDistanceMult", 0.2f);
}   // namespace f4m_1429fead0

// @f4 0x1429feb40
namespace f4m_1429feb40 {
// src: PC_PDB_2019 0x1429feb40: fCombatFlankingDirectionDistancePercentMult. One definition, two functions: its dynamic initializer 0x1429feb40 and its atexit
// destructor 0x142b859d0.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentMult("fCombatFlankingDirectionDistancePercentMult", 1.0f);
}   // namespace f4m_1429feb40

// @f4 0x1429febb0
namespace f4m_1429febb0 {
// src: PC_PDB_2019 0x1429febb0: fCombatFlankingDirectionDistancePercentRange. One definition, two functions: its dynamic initializer 0x1429febb0 and its atexit
// destructor 0x142b85a10.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentRange("fCombatFlankingDirectionDistancePercentRange", 0.5f);
}   // namespace f4m_1429febb0

// @f4 0x1429fec20
namespace f4m_1429fec20 {
// src: PC_PDB_2019 0x1429fec20: fCombatFlankingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429fec20 and its atexit
// destructor 0x142b85a50.
SettingT<GameSettingCollection> fCombatFlankingDirectionGoalAngleOffset("fCombatFlankingDirectionGoalAngleOffset", 15.0f);
}   // namespace f4m_1429fec20

// @f4 0x1429fec90
namespace f4m_1429fec90 {
// src: PC_PDB_2019 0x1429fec90: fCombatFlankingDirectionMult. One definition, two functions: its dynamic initializer 0x1429fec90 and its atexit
// destructor 0x142b85a90.
SettingT<GameSettingCollection> fCombatFlankingDirectionMult("fCombatFlankingDirectionMult", 10.0f);
}   // namespace f4m_1429fec90

// @f4 0x1429fed00
namespace f4m_1429fed00 {
// src: PC_PDB_2019 0x1429fed00: fCombatFlankingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fed00 and its atexit
// destructor 0x142b85ad0.
SettingT<GameSettingCollection> fCombatFlankingDirectionOffsetCostMult("fCombatFlankingDirectionOffsetCostMult", 5.0f);
}   // namespace f4m_1429fed00

// @f4 0x1429fed70
namespace f4m_1429fed70 {
// src: PC_PDB_2019 0x1429fed70: fCombatFlankingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429fed70 and its atexit
// destructor 0x142b85b10.
SettingT<GameSettingCollection> fCombatFlankingDirectionRotateAngleOffset("fCombatFlankingDirectionRotateAngleOffset", 15.0f);
}   // namespace f4m_1429fed70

// @f4 0x1429fede0
namespace f4m_1429fede0 {
// src: PC_PDB_2019 0x1429fede0: fCombatFlankingDirectionStartAngleCost. One definition, two functions: its dynamic initializer 0x1429fede0 and its atexit
// destructor 0x142b85b50.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleCost("fCombatFlankingDirectionStartAngleCost", 256.0f);
}   // namespace f4m_1429fede0

// @f4 0x1429fee50
namespace f4m_1429fee50 {
// src: PC_PDB_2019 0x1429fee50: fCombatFlankingDirectionStartAngleMax. One definition, two functions: its dynamic initializer 0x1429fee50 and its atexit
// destructor 0x142b85b90.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMax("fCombatFlankingDirectionStartAngleMax", 30.0f);
}   // namespace f4m_1429fee50

// @f4 0x1429feec0
namespace f4m_1429feec0 {
// src: PC_PDB_2019 0x1429feec0: fCombatFlankingDirectionStartAngleMin. One definition, two functions: its dynamic initializer 0x1429feec0 and its atexit
// destructor 0x142b85bd0.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMin("fCombatFlankingDirectionStartAngleMin", 15.0f);
}   // namespace f4m_1429feec0

// @f4 0x1429fef30
namespace f4m_1429fef30 {
// src: PC_PDB_2019 0x1429fef30: fCombatFlankingDisableAttackTime. One definition, two functions: its dynamic initializer 0x1429fef30 and its atexit
// destructor 0x142b85c10.
SettingT<GameSettingCollection> fCombatFlankingDisableAttackTime("fCombatFlankingDisableAttackTime", 1.0f);
}   // namespace f4m_1429fef30

// @f4 0x1429fefa0
namespace f4m_1429fefa0 {
// src: PC_PDB_2019 0x1429fefa0: fCombatFlankingDistanceMax. One definition, two functions: its dynamic initializer 0x1429fefa0 and its atexit
// destructor 0x142b85c50.
SettingT<GameSettingCollection> fCombatFlankingDistanceMax("fCombatFlankingDistanceMax", 1024.0f);
}   // namespace f4m_1429fefa0
