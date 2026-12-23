// src/f4staging/f4blk_142b80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b80010
namespace f4m_142b80010 {
// src: PC_PDB_2019 0x1429f4e30: fCombatCloseRangeTrackTargetDistance. One definition, two functions: its dynamic initializer 0x1429f4e30 and its atexit
// destructor 0x142b80010.
SettingT<GameSettingCollection> fCombatCloseRangeTrackTargetDistance("fCombatCloseRangeTrackTargetDistance", 768.0f);
}   // namespace f4m_142b80010

// @f4 0x142b80050
namespace f4m_142b80050 {
// src: PC_PDB_2019 0x1429f4ea0: fCombatClusterBoundingBoxOffset. One definition, two functions: its dynamic initializer 0x1429f4ea0 and its atexit
// destructor 0x142b80050.
SettingT<GameSettingCollection> fCombatClusterBoundingBoxOffset("fCombatClusterBoundingBoxOffset", 96.0f);
}   // namespace f4m_142b80050

// @f4 0x142b80090
namespace f4m_142b80090 {
// src: PC_PDB_2019 0x1429f4f10: fCombatClusterChooseDirectionThreshold. One definition, two functions: its dynamic initializer 0x1429f4f10 and its atexit
// destructor 0x142b80090.
SettingT<GameSettingCollection> fCombatClusterChooseDirectionThreshold("fCombatClusterChooseDirectionThreshold", 0.5f);
}   // namespace f4m_142b80090

// @f4 0x142b800d0
namespace f4m_142b800d0 {
// src: PC_PDB_2019 0x1429f4f80: fCombatClusterDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4f80 and its atexit
// destructor 0x142b800d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMax("fCombatClusterDistanceMax", 768.0f);
}   // namespace f4m_142b800d0

// @f4 0x142b80110
namespace f4m_142b80110 {
// src: PC_PDB_2019 0x1429f4ff0: fCombatClusterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4ff0 and its atexit
// destructor 0x142b80110.
SettingT<GameSettingCollection> fCombatClusterDistanceMin("fCombatClusterDistanceMin", 384.0f);
}   // namespace f4m_142b80110

// @f4 0x142b80150
namespace f4m_142b80150 {
// src: PC_PDB_2019 0x1429f5060: fCombatClusterDistanceMultDefault. One definition, two functions: its dynamic initializer 0x1429f5060 and its atexit
// destructor 0x142b80150.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDefault("fCombatClusterDistanceMultDefault", 1.0f);
}   // namespace f4m_142b80150

// @f4 0x142b80190
namespace f4m_142b80190 {
// src: PC_PDB_2019 0x1429f50d0: fCombatClusterDistanceMultDoubleCluster. One definition, two functions: its dynamic initializer 0x1429f50d0 and its atexit
// destructor 0x142b80190.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDoubleCluster("fCombatClusterDistanceMultDoubleCluster", 1.33f);
}   // namespace f4m_142b80190

// @f4 0x142b801d0
namespace f4m_142b801d0 {
// src: PC_PDB_2019 0x1429f5140: fCombatClusterDistanceMultSharedCluster. One definition, two functions: its dynamic initializer 0x1429f5140 and its atexit
// destructor 0x142b801d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSharedCluster("fCombatClusterDistanceMultSharedCluster", 0.5f);
}   // namespace f4m_142b801d0

// @f4 0x142b80210
namespace f4m_142b80210 {
// src: PC_PDB_2019 0x1429f51b0: fCombatClusterDistanceMultSingleCluster. One definition, two functions: its dynamic initializer 0x1429f51b0 and its atexit
// destructor 0x142b80210.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSingleCluster("fCombatClusterDistanceMultSingleCluster", 0.75f);
}   // namespace f4m_142b80210

// @f4 0x142b80250
namespace f4m_142b80250 {
// src: PC_PDB_2019 0x1429f5220: fCombatClusterHeadingLookAtTargetWeight. One definition, two functions: its dynamic initializer 0x1429f5220 and its atexit
// destructor 0x142b80250.
SettingT<GameSettingCollection> fCombatClusterHeadingLookAtTargetWeight("fCombatClusterHeadingLookAtTargetWeight", 4.0f);
}   // namespace f4m_142b80250

// @f4 0x142b80290
namespace f4m_142b80290 {
// src: PC_PDB_2019 0x1429f5290: fCombatClusterPreferredAreaOffset. One definition, two functions: its dynamic initializer 0x1429f5290 and its atexit
// destructor 0x142b80290.
SettingT<GameSettingCollection> fCombatClusterPreferredAreaOffset("fCombatClusterPreferredAreaOffset", 64.0f);
}   // namespace f4m_142b80290

// @f4 0x142b802d0
namespace f4m_142b802d0 {
// src: PC_PDB_2019 0x1429f5300: fCombatContinousDamageTime. One definition, two functions: its dynamic initializer 0x1429f5300 and its atexit
// destructor 0x142b802d0.
SettingT<GameSettingCollection> fCombatContinousDamageTime("fCombatContinousDamageTime", 1.0f);
}   // namespace f4m_142b802d0

// @f4 0x142b80310
namespace f4m_142b80310 {
// src: PC_PDB_2019 0x1429f5370: fCombatContinuousAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5370 and its atexit
// destructor 0x142b80310.
SettingT<GameSettingCollection> fCombatContinuousAttackInitialUpdateTime("fCombatContinuousAttackInitialUpdateTime", 2.0f);
}   // namespace f4m_142b80310

// @f4 0x142b80350
namespace f4m_142b80350 {
// src: PC_PDB_2019 0x1429f53e0: fCombatContinuousAttackTime. One definition, two functions: its dynamic initializer 0x1429f53e0 and its atexit
// destructor 0x142b80350.
SettingT<GameSettingCollection> fCombatContinuousAttackTime("fCombatContinuousAttackTime", 1.5f);
}   // namespace f4m_142b80350

// @f4 0x142b80390
namespace f4m_142b80390 {
// src: PC_PDB_2019 0x1429f5450: fCombatContinuousAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5450 and its atexit
// destructor 0x142b80390.
SettingT<GameSettingCollection> fCombatContinuousAttackUpdateTime("fCombatContinuousAttackUpdateTime", 1.0f);
}   // namespace f4m_142b80390

// @f4 0x142b803d0
namespace f4m_142b803d0 {
// src: PC_PDB_2019 0x1429f54c0: fCombatCoverActiveRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f54c0 and its atexit
// destructor 0x142b803d0.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMax("fCombatCoverActiveRangeMultMax", 1.0f);
}   // namespace f4m_142b803d0

// @f4 0x142b80410
namespace f4m_142b80410 {
// src: PC_PDB_2019 0x1429f5530: fCombatCoverActiveRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5530 and its atexit
// destructor 0x142b80410.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMin("fCombatCoverActiveRangeMultMin", 0.75f);
}   // namespace f4m_142b80410

// @f4 0x142b80450
namespace f4m_142b80450 {
// src: PC_PDB_2019 0x1429f55a0: fCombatCoverActiveRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f55a0 and its atexit
// destructor 0x142b80450.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMax("fCombatCoverActiveRangeOffsetMax", 2048.0f);
}   // namespace f4m_142b80450

// @f4 0x142b80490
namespace f4m_142b80490 {
// src: PC_PDB_2019 0x1429f5610: fCombatCoverActiveRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f5610 and its atexit
// destructor 0x142b80490.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMin("fCombatCoverActiveRangeOffsetMin", 0.0f);
}   // namespace f4m_142b80490

// @f4 0x142b804d0
namespace f4m_142b804d0 {
// src: PC_PDB_2019 0x1429f5680: fCombatCoverAdvanceChanceMax. One definition, two functions: its dynamic initializer 0x1429f5680 and its atexit
// destructor 0x142b804d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMax("fCombatCoverAdvanceChanceMax", 0.75f);
}   // namespace f4m_142b804d0

// @f4 0x142b80510
namespace f4m_142b80510 {
// src: PC_PDB_2019 0x1429f56f0: fCombatCoverAdvanceChanceMid. One definition, two functions: its dynamic initializer 0x1429f56f0 and its atexit
// destructor 0x142b80510.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMid("fCombatCoverAdvanceChanceMid", 0.5f);
}   // namespace f4m_142b80510

// @f4 0x142b80550
namespace f4m_142b80550 {
// src: PC_PDB_2019 0x1429f5760: fCombatCoverAdvanceChanceMin. One definition, two functions: its dynamic initializer 0x1429f5760 and its atexit
// destructor 0x142b80550.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMin("fCombatCoverAdvanceChanceMin", 0.1f);
}   // namespace f4m_142b80550

// @f4 0x142b80590
namespace f4m_142b80590 {
// src: PC_PDB_2019 0x1429f57d0: fCombatCoverAdvanceInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f57d0 and its atexit
// destructor 0x142b80590.
SettingT<GameSettingCollection> fCombatCoverAdvanceInvalidAttackFailedBonus("fCombatCoverAdvanceInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_142b80590

// @f4 0x142b805d0
namespace f4m_142b805d0 {
// src: PC_PDB_2019 0x1429f5840: fCombatCoverAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x1429f5840 and its atexit
// destructor 0x142b805d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMax("fCombatCoverAdvanceMinAdvanceDistanceMax", 256.0f);
}   // namespace f4m_142b805d0

// @f4 0x142b80610
namespace f4m_142b80610 {
// src: PC_PDB_2019 0x1429f58b0: fCombatCoverAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x1429f58b0 and its atexit
// destructor 0x142b80610.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMin("fCombatCoverAdvanceMinAdvanceDistanceMin", 128.0f);
}   // namespace f4m_142b80610

// @f4 0x142b80650
namespace f4m_142b80650 {
// src: PC_PDB_2019 0x1429f5920: fCombatCoverAdvanceOptimalRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429f5920 and its atexit
// destructor 0x142b80650.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMax("fCombatCoverAdvanceOptimalRangeChanceMax", 2.0f);
}   // namespace f4m_142b80650

// @f4 0x142b80690
namespace f4m_142b80690 {
// src: PC_PDB_2019 0x1429f5990: fCombatCoverAdvanceOptimalRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429f5990 and its atexit
// destructor 0x142b80690.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMin("fCombatCoverAdvanceOptimalRangeChanceMin", 1.0f);
}   // namespace f4m_142b80690

// @f4 0x142b806d0
namespace f4m_142b806d0 {
// src: PC_PDB_2019 0x1429f5a00: fCombatCoverAdvanceOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f5a00 and its atexit
// destructor 0x142b806d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMult("fCombatCoverAdvanceOptimalRangeMult", 0.75f);
}   // namespace f4m_142b806d0

// @f4 0x142b80710
namespace f4m_142b80710 {
// src: PC_PDB_2019 0x1429f5a70: fCombatCoverAdvanceOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f5a70 and its atexit
// destructor 0x142b80710.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMax("fCombatCoverAdvanceOptimalRangeMultMax", 2.0f);
}   // namespace f4m_142b80710

// @f4 0x142b80750
namespace f4m_142b80750 {
// src: PC_PDB_2019 0x1429f5ae0: fCombatCoverAdvanceOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5ae0 and its atexit
// destructor 0x142b80750.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMin("fCombatCoverAdvanceOptimalRangeMultMin", 1.0f);
}   // namespace f4m_142b80750

// @f4 0x142b80790
namespace f4m_142b80790 {
// src: PC_PDB_2019 0x1429f5b50: fCombatCoverAdvanceSearchCenterOffset. One definition, two functions: its dynamic initializer 0x1429f5b50 and its atexit
// destructor 0x142b80790.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchCenterOffset("fCombatCoverAdvanceSearchCenterOffset", 512.0f);
}   // namespace f4m_142b80790

// @f4 0x142b807d0
namespace f4m_142b807d0 {
// src: PC_PDB_2019 0x1429f5bc0: fCombatCoverAdvanceSearchDistanceOffset. One definition, two functions: its dynamic initializer 0x1429f5bc0 and its atexit
// destructor 0x142b807d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchDistanceOffset("fCombatCoverAdvanceSearchDistanceOffset", 1024.0f);
}   // namespace f4m_142b807d0

// @f4 0x142b80810
namespace f4m_142b80810 {
// src: PC_PDB_2019 0x1429f5c30: fCombatCoverAdvanceSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429f5c30 and its atexit
// destructor 0x142b80810.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchRadiusOffset("fCombatCoverAdvanceSearchRadiusOffset", 256.0f);
}   // namespace f4m_142b80810

// @f4 0x142b80850
namespace f4m_142b80850 {
// src: PC_PDB_2019 0x1429f5ca0: fCombatCoverAdvanceTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f5ca0 and its atexit
// destructor 0x142b80850.
SettingT<GameSettingCollection> fCombatCoverAdvanceTargetAimAngle("fCombatCoverAdvanceTargetAimAngle", 30.0f);
}   // namespace f4m_142b80850

// @f4 0x142b80890
namespace f4m_142b80890 {
// src: PC_PDB_2019 0x1429f5d10: fCombatCoverAdvanceThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f5d10 and its atexit
// destructor 0x142b80890.
SettingT<GameSettingCollection> fCombatCoverAdvanceThreatenedBonus("fCombatCoverAdvanceThreatenedBonus", 0.33f);
}   // namespace f4m_142b80890

// @f4 0x142b808d0
namespace f4m_142b808d0 {
// src: PC_PDB_2019 0x1429f5d80: fCombatCoverAimHeadingAngle. One definition, two functions: its dynamic initializer 0x1429f5d80 and its atexit
// destructor 0x142b808d0.
SettingT<GameSettingCollection> fCombatCoverAimHeadingAngle("fCombatCoverAimHeadingAngle", 65.0f);
}   // namespace f4m_142b808d0

// @f4 0x142b80910
namespace f4m_142b80910 {
// src: PC_PDB_2019 0x1429f5df0: fCombatCoverAttackCheckAttackTime. One definition, two functions: its dynamic initializer 0x1429f5df0 and its atexit
// destructor 0x142b80910.
SettingT<GameSettingCollection> fCombatCoverAttackCheckAttackTime("fCombatCoverAttackCheckAttackTime", 0.25f);
}   // namespace f4m_142b80910

// @f4 0x142b80950
namespace f4m_142b80950 {
// src: PC_PDB_2019 0x1429f5e60: fCombatCoverAttackFailedMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f5e60 and its atexit
// destructor 0x142b80950.
SettingT<GameSettingCollection> fCombatCoverAttackFailedMaxWaitTime("fCombatCoverAttackFailedMaxWaitTime", 2.5f);
}   // namespace f4m_142b80950

// @f4 0x142b80990
namespace f4m_142b80990 {
// src: PC_PDB_2019 0x1429f5ed0: fCombatCoverAttackLocationInvalidAngleOffset. One definition, two functions: its dynamic initializer 0x1429f5ed0 and its atexit
// destructor 0x142b80990.
SettingT<GameSettingCollection> fCombatCoverAttackLocationInvalidAngleOffset("fCombatCoverAttackLocationInvalidAngleOffset", 10.0f);
}   // namespace f4m_142b80990

// @f4 0x142b809d0
namespace f4m_142b809d0 {
// src: PC_PDB_2019 0x1429f5f40: fCombatCoverAttackLocationThreatenedAimAngle. One definition, two functions: its dynamic initializer 0x1429f5f40 and its atexit
// destructor 0x142b809d0.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedAimAngle("fCombatCoverAttackLocationThreatenedAimAngle", 2.0f);
}   // namespace f4m_142b809d0

// @f4 0x142b80a10
namespace f4m_142b80a10 {
// src: PC_PDB_2019 0x1429f5fb0: fCombatCoverAttackLocationThreatenedLastAttackTime. One definition, two functions: its dynamic initializer 0x1429f5fb0 and its atexit
// destructor 0x142b80a10.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedLastAttackTime("fCombatCoverAttackLocationThreatenedLastAttackTime", 5.0f);
}   // namespace f4m_142b80a10

// @f4 0x142b80a50
namespace f4m_142b80a50 {
// src: PC_PDB_2019 0x1429f6020: fCombatCoverAttackMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6020 and its atexit
// destructor 0x142b80a50.
SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime("fCombatCoverAttackMaxWaitTime", 4.0f);
}   // namespace f4m_142b80a50

// @f4 0x142b80a90
namespace f4m_142b80a90 {
// src: PC_PDB_2019 0x1429f6090: fCombatCoverAttackOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f6090 and its atexit
// destructor 0x142b80a90.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetDistance("fCombatCoverAttackOffsetDistance", 16.0f);
}   // namespace f4m_142b80a90

// @f4 0x142b80ad0
namespace f4m_142b80ad0 {
// src: PC_PDB_2019 0x1429f6100: fCombatCoverAttackOffsetInnerAngle. One definition, two functions: its dynamic initializer 0x1429f6100 and its atexit
// destructor 0x142b80ad0.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetInnerAngle("fCombatCoverAttackOffsetInnerAngle", 30.0f);
}   // namespace f4m_142b80ad0

// @f4 0x142b80b10
namespace f4m_142b80b10 {
// src: PC_PDB_2019 0x1429f6170: fCombatCoverAttackOffsetOuterAngle. One definition, two functions: its dynamic initializer 0x1429f6170 and its atexit
// destructor 0x142b80b10.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetOuterAngle("fCombatCoverAttackOffsetOuterAngle", 45.0f);
}   // namespace f4m_142b80b10

// @f4 0x142b80b50
namespace f4m_142b80b50 {
// src: PC_PDB_2019 0x1429f61e0: fCombatCoverAttackStopAttackedTime. One definition, two functions: its dynamic initializer 0x1429f61e0 and its atexit
// destructor 0x142b80b50.
SettingT<GameSettingCollection> fCombatCoverAttackStopAttackedTime("fCombatCoverAttackStopAttackedTime", 0.5f);
}   // namespace f4m_142b80b50

// @f4 0x142b80b90
namespace f4m_142b80b90 {
// src: PC_PDB_2019 0x1429f6250: fCombatCoverAttackStopBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6250 and its atexit
// destructor 0x142b80b90.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMax("fCombatCoverAttackStopBlindFireChanceMax", 0.75f);
}   // namespace f4m_142b80b90

// @f4 0x142b80bd0
namespace f4m_142b80bd0 {
// src: PC_PDB_2019 0x1429f62c0: fCombatCoverAttackStopBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f62c0 and its atexit
// destructor 0x142b80bd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMin("fCombatCoverAttackStopBlindFireChanceMin", 0.25f);
}   // namespace f4m_142b80bd0

// @f4 0x142b80c10
namespace f4m_142b80c10 {
// src: PC_PDB_2019 0x1429f6330: fCombatCoverAttackStopBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6330 and its atexit
// destructor 0x142b80c10.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMax("fCombatCoverAttackStopBlindFireTimeMax", 5.0f);
}   // namespace f4m_142b80c10

// @f4 0x142b80c50
namespace f4m_142b80c50 {
// src: PC_PDB_2019 0x1429f63a0: fCombatCoverAttackStopBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f63a0 and its atexit
// destructor 0x142b80c50.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMin("fCombatCoverAttackStopBlindFireTimeMin", 2.5f);
}   // namespace f4m_142b80c50

// @f4 0x142b80c90
namespace f4m_142b80c90 {
// src: PC_PDB_2019 0x1429f6410: fCombatCoverAttackStopChanceMax. One definition, two functions: its dynamic initializer 0x1429f6410 and its atexit
// destructor 0x142b80c90.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMax("fCombatCoverAttackStopChanceMax", 0.75f);
}   // namespace f4m_142b80c90

// @f4 0x142b80cd0
namespace f4m_142b80cd0 {
// src: PC_PDB_2019 0x1429f6480: fCombatCoverAttackStopChanceMin. One definition, two functions: its dynamic initializer 0x1429f6480 and its atexit
// destructor 0x142b80cd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMin("fCombatCoverAttackStopChanceMin", 0.25f);
}   // namespace f4m_142b80cd0

// @f4 0x142b80d10
namespace f4m_142b80d10 {
// src: PC_PDB_2019 0x1429f64f0: fCombatCoverAttackStopHealthPercentageMax. One definition, two functions: its dynamic initializer 0x1429f64f0 and its atexit
// destructor 0x142b80d10.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMax("fCombatCoverAttackStopHealthPercentageMax", 0.25f);
}   // namespace f4m_142b80d10

// @f4 0x142b80d50
namespace f4m_142b80d50 {
// src: PC_PDB_2019 0x1429f6560: fCombatCoverAttackStopHealthPercentageMin. One definition, two functions: its dynamic initializer 0x1429f6560 and its atexit
// destructor 0x142b80d50.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMin("fCombatCoverAttackStopHealthPercentageMin", 0.05f);
}   // namespace f4m_142b80d50

// @f4 0x142b80d90
namespace f4m_142b80d90 {
// src: PC_PDB_2019 0x1429f65d0: fCombatCoverAttackStopTargetMinDistance. One definition, two functions: its dynamic initializer 0x1429f65d0 and its atexit
// destructor 0x142b80d90.
SettingT<GameSettingCollection> fCombatCoverAttackStopTargetMinDistance("fCombatCoverAttackStopTargetMinDistance", 384.0f);
}   // namespace f4m_142b80d90

// @f4 0x142b80dd0
namespace f4m_142b80dd0 {
// src: PC_PDB_2019 0x1429f6640: fCombatCoverAttackStopWaitTimePercent. One definition, two functions: its dynamic initializer 0x1429f6640 and its atexit
// destructor 0x142b80dd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopWaitTimePercent("fCombatCoverAttackStopWaitTimePercent", 0.5f);
}   // namespace f4m_142b80dd0

// @f4 0x142b80e10
namespace f4m_142b80e10 {
// src: PC_PDB_2019 0x1429f66b0: fCombatCoverAttackTimeMax. One definition, two functions: its dynamic initializer 0x1429f66b0 and its atexit
// destructor 0x142b80e10.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMax("fCombatCoverAttackTimeMax", 8.0f);
}   // namespace f4m_142b80e10

// @f4 0x142b80e50
namespace f4m_142b80e50 {
// src: PC_PDB_2019 0x1429f6720: fCombatCoverAttackTimeMid. One definition, two functions: its dynamic initializer 0x1429f6720 and its atexit
// destructor 0x142b80e50.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMid("fCombatCoverAttackTimeMid", 4.0f);
}   // namespace f4m_142b80e50

// @f4 0x142b80e90
namespace f4m_142b80e90 {
// src: PC_PDB_2019 0x1429f6790: fCombatCoverAttackTimeMin. One definition, two functions: its dynamic initializer 0x1429f6790 and its atexit
// destructor 0x142b80e90.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMin("fCombatCoverAttackTimeMin", 2.0f);
}   // namespace f4m_142b80e90

// @f4 0x142b80ed0
namespace f4m_142b80ed0 {
// src: PC_PDB_2019 0x1429f6800: fCombatCoverAttackTimeVariance. One definition, two functions: its dynamic initializer 0x1429f6800 and its atexit
// destructor 0x142b80ed0.
SettingT<GameSettingCollection> fCombatCoverAttackTimeVariance("fCombatCoverAttackTimeVariance", 0.33f);
}   // namespace f4m_142b80ed0

// @f4 0x142b80f10
namespace f4m_142b80f10 {
// src: PC_PDB_2019 0x1429f6870: fCombatCoverAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6870 and its atexit
// destructor 0x142b80f10.
SettingT<GameSettingCollection> fCombatCoverAttackUpdateTime("fCombatCoverAttackUpdateTime", 0.25f);
}   // namespace f4m_142b80f10

// @f4 0x142b80f50
namespace f4m_142b80f50 {
// src: PC_PDB_2019 0x1429f68e0: fCombatCoverAttackedFromCoverRecently. One definition, two functions: its dynamic initializer 0x1429f68e0 and its atexit
// destructor 0x142b80f50.
SettingT<GameSettingCollection> fCombatCoverAttackedFromCoverRecently("fCombatCoverAttackedFromCoverRecently", 0.5f);
}   // namespace f4m_142b80f50

// @f4 0x142b80f90
namespace f4m_142b80f90 {
// src: PC_PDB_2019 0x1429f6950: fCombatCoverAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429f6950 and its atexit
// destructor 0x142b80f90.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetRadius("fCombatCoverAvoidTargetRadius", 512.0f);
}   // namespace f4m_142b80f90

// @f4 0x142b80fd0
namespace f4m_142b80fd0 {
// src: PC_PDB_2019 0x1429f69c0: fCombatCoverAvoidTargetUnknownRadius. One definition, two functions: its dynamic initializer 0x1429f69c0 and its atexit
// destructor 0x142b80fd0.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetUnknownRadius("fCombatCoverAvoidTargetUnknownRadius", 128.0f);
}   // namespace f4m_142b80fd0
