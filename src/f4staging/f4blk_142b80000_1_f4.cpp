// src/f4staging/f4blk_142b80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b81010
namespace f4m_142b81010 {
// src: PC_PDB_2019 0x1429f6a30: fCombatCoverBlindFireChanceBonusLastAttackedTime. One definition, two functions: its dynamic initializer 0x1429f6a30 and its atexit
// destructor 0x142b81010.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusLastAttackedTime("fCombatCoverBlindFireChanceBonusLastAttackedTime", 5.0f);
}   // namespace f4m_142b81010

// @f4 0x142b81050
namespace f4m_142b81050 {
// src: PC_PDB_2019 0x1429f6aa0: fCombatCoverBlindFireChanceBonusMult. One definition, two functions: its dynamic initializer 0x1429f6aa0 and its atexit
// destructor 0x142b81050.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusMult("fCombatCoverBlindFireChanceBonus", 3.0f);
}   // namespace f4m_142b81050

// @f4 0x142b81090
namespace f4m_142b81090 {
// src: PC_PDB_2019 0x1429f6b10: fCombatCoverBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6b10 and its atexit
// destructor 0x142b81090.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMax("fCombatCoverBlindFireChanceMax", 0.33f);
}   // namespace f4m_142b81090

// @f4 0x142b810d0
namespace f4m_142b810d0 {
// src: PC_PDB_2019 0x1429f6b80: fCombatCoverBlindFireChanceMid. One definition, two functions: its dynamic initializer 0x1429f6b80 and its atexit
// destructor 0x142b810d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMid("fCombatCoverBlindFireChanceMid", 0.2f);
}   // namespace f4m_142b810d0

// @f4 0x142b81110
namespace f4m_142b81110 {
// src: PC_PDB_2019 0x1429f6bf0: fCombatCoverBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f6bf0 and its atexit
// destructor 0x142b81110.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMin("fCombatCoverBlindFireChanceMin", 0.05f);
}   // namespace f4m_142b81110

// @f4 0x142b81150
namespace f4m_142b81150 {
// src: PC_PDB_2019 0x1429f6c60: fCombatCoverBlindFireMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6c60 and its atexit
// destructor 0x142b81150.
SettingT<GameSettingCollection> fCombatCoverBlindFireMaxWaitTime("fCombatCoverBlindFireMaxWaitTime", 2.0f);
}   // namespace f4m_142b81150

// @f4 0x142b81190
namespace f4m_142b81190 {
// src: PC_PDB_2019 0x1429f6cd0: fCombatCoverBlindFireMinRateOfFire. One definition, two functions: its dynamic initializer 0x1429f6cd0 and its atexit
// destructor 0x142b81190.
SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire("fCombatCoverBlindFireMinRateOfFire", 1.0f);
}   // namespace f4m_142b81190

// @f4 0x142b811d0
namespace f4m_142b811d0 {
// src: PC_PDB_2019 0x1429f6d40: fCombatCoverBlindFireSuppressUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6d40 and its atexit
// destructor 0x142b811d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireSuppressUpdateTime("fCombatCoverBlindFireSuppressUpdateTime", 0.25f);
}   // namespace f4m_142b811d0

// @f4 0x142b81210
namespace f4m_142b81210 {
// src: PC_PDB_2019 0x1429f6db0: fCombatCoverBlindFireThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f6db0 and its atexit
// destructor 0x142b81210.
SettingT<GameSettingCollection> fCombatCoverBlindFireThreatenedBonus("fCombatCoverBlindFireThreatenedBonus", 0.5f);
}   // namespace f4m_142b81210

// @f4 0x142b81250
namespace f4m_142b81250 {
// src: PC_PDB_2019 0x1429f6e20: fCombatCoverBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6e20 and its atexit
// destructor 0x142b81250.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMax("fCombatCoverBlindFireTimeMax", 4.0f);
}   // namespace f4m_142b81250

// @f4 0x142b81290
namespace f4m_142b81290 {
// src: PC_PDB_2019 0x1429f6e90: fCombatCoverBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f6e90 and its atexit
// destructor 0x142b81290.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMin("fCombatCoverBlindFireTimeMin", 2.0f);
}   // namespace f4m_142b81290

// @f4 0x142b812d0
namespace f4m_142b812d0 {
// src: PC_PDB_2019 0x1429f6f00: fCombatCoverChangeCoverChance. One definition, two functions: its dynamic initializer 0x1429f6f00 and its atexit
// destructor 0x142b812d0.
SettingT<GameSettingCollection> fCombatCoverChangeCoverChance("fCombatCoverChangeCoverChance", 0.01f);
}   // namespace f4m_142b812d0

// @f4 0x142b81310
namespace f4m_142b81310 {
// src: PC_PDB_2019 0x1429f6f70: fCombatCoverChangeCoverDistance. One definition, two functions: its dynamic initializer 0x1429f6f70 and its atexit
// destructor 0x142b81310.
SettingT<GameSettingCollection> fCombatCoverChangeCoverDistance("fCombatCoverChangeCoverDistance", 1024.0f);
}   // namespace f4m_142b81310

// @f4 0x142b81350
namespace f4m_142b81350 {
// src: PC_PDB_2019 0x1429f6fe0: fCombatCoverChangeCoverInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f6fe0 and its atexit
// destructor 0x142b81350.
SettingT<GameSettingCollection> fCombatCoverChangeCoverInvalidAttackFailedBonus("fCombatCoverChangeCoverInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_142b81350

// @f4 0x142b81390
namespace f4m_142b81390 {
// src: PC_PDB_2019 0x1429f7050: fCombatCoverChangeDirectionAngle. One definition, two functions: its dynamic initializer 0x1429f7050 and its atexit
// destructor 0x142b81390.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionAngle("fCombatCoverChangeDirectionAngle", 10.0f);
}   // namespace f4m_142b81390

// @f4 0x142b813d0
namespace f4m_142b813d0 {
// src: PC_PDB_2019 0x1429f70c0: fCombatCoverChangeDirectionWaitTime. One definition, two functions: its dynamic initializer 0x1429f70c0 and its atexit
// destructor 0x142b813d0.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionWaitTime("fCombatCoverChangeDirectionWaitTime", 1.0f);
}   // namespace f4m_142b813d0

// @f4 0x142b81410
namespace f4m_142b81410 {
// src: PC_PDB_2019 0x1429f7130: fCombatCoverChangePositionChance. One definition, two functions: its dynamic initializer 0x1429f7130 and its atexit
// destructor 0x142b81410.
SettingT<GameSettingCollection> fCombatCoverChangePositionChance("fCombatCoverChangePositionChance", 0.25f);
}   // namespace f4m_142b81410

// @f4 0x142b81450
namespace f4m_142b81450 {
// src: PC_PDB_2019 0x1429f71a0: fCombatCoverChangePositionEnterDistance. One definition, two functions: its dynamic initializer 0x1429f71a0 and its atexit
// destructor 0x142b81450.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterDistance("fCombatCoverChangePositionEnterDistance", 16.0f);
}   // namespace f4m_142b81450

// @f4 0x142b81490
namespace f4m_142b81490 {
// src: PC_PDB_2019 0x1429f7210: fCombatCoverChangePositionEnterTime. One definition, two functions: its dynamic initializer 0x1429f7210 and its atexit
// destructor 0x142b81490.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterTime("fCombatCoverChangePositionEnterTime", 0.33f);
}   // namespace f4m_142b81490

// @f4 0x142b814d0
namespace f4m_142b814d0 {
// src: PC_PDB_2019 0x1429f7280: fCombatCoverChangePositionInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f7280 and its atexit
// destructor 0x142b814d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionInvalidAttackFailedBonus("fCombatCoverChangePositionInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_142b814d0

// @f4 0x142b81510
namespace f4m_142b81510 {
// src: PC_PDB_2019 0x1429f72f0: fCombatCoverChangePositionNarrowEnterDistance. One definition, two functions: its dynamic initializer 0x1429f72f0 and its atexit
// destructor 0x142b81510.
SettingT<GameSettingCollection> fCombatCoverChangePositionNarrowEnterDistance("fCombatCoverChangePositionNarrowEnterDistance", 64.0f);
}   // namespace f4m_142b81510

// @f4 0x142b81550
namespace f4m_142b81550 {
// src: PC_PDB_2019 0x1429f7360: fCombatCoverChangePositionRadius. One definition, two functions: its dynamic initializer 0x1429f7360 and its atexit
// destructor 0x142b81550.
SettingT<GameSettingCollection> fCombatCoverChangePositionRadius("fCombatCoverChangePositionRadius", 512.0f);
}   // namespace f4m_142b81550

// @f4 0x142b81590
namespace f4m_142b81590 {
// src: PC_PDB_2019 0x1429f73d0: fCombatCoverChangePositionSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429f73d0 and its atexit
// destructor 0x142b81590.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMin("fCombatCoverChangePositionSearchDistanceMin", 128.0f);
}   // namespace f4m_142b81590

// @f4 0x142b815d0
namespace f4m_142b815d0 {
// src: PC_PDB_2019 0x1429f7440: fCombatCoverChangePositionSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429f7440 and its atexit
// destructor 0x142b815d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMult("fCombatCoverChangePositionSearchDistanceMult", 1.5f);
}   // namespace f4m_142b815d0

// @f4 0x142b81610
namespace f4m_142b81610 {
// src: PC_PDB_2019 0x1429f74b0: fCombatCoverChangePositionThreatDirectionBonus. One definition, two functions: its dynamic initializer 0x1429f74b0 and its atexit
// destructor 0x142b81610.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatDirectionBonus("fCombatCoverChangePositionThreatDirectionBonus", 1.0f);
}   // namespace f4m_142b81610

// @f4 0x142b81650
namespace f4m_142b81650 {
// src: PC_PDB_2019 0x1429f7520: fCombatCoverChangePositionThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f7520 and its atexit
// destructor 0x142b81650.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatenedBonus("fCombatCoverChangePositionThreatenedBonus", 0.5f);
}   // namespace f4m_142b81650

// @f4 0x142b81690
namespace f4m_142b81690 {
// src: PC_PDB_2019 0x1429f7590: fCombatCoverChangePositionTurnSpeed. One definition, two functions: its dynamic initializer 0x1429f7590 and its atexit
// destructor 0x142b81690.
SettingT<GameSettingCollection> fCombatCoverChangePositionTurnSpeed("fCombatCoverChangePositionTurnSpeed", 180.0f);
}   // namespace f4m_142b81690

// @f4 0x142b816d0
namespace f4m_142b816d0 {
// src: PC_PDB_2019 0x1429f7600: fCombatCoverChangePositionWaitTime. One definition, two functions: its dynamic initializer 0x1429f7600 and its atexit
// destructor 0x142b816d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionWaitTime("fCombatCoverChangePositionWaitTime", 0.25f);
}   // namespace f4m_142b816d0

// @f4 0x142b81710
namespace f4m_142b81710 {
// src: PC_PDB_2019 0x1429f7670: fCombatCoverChangeStanceChance. One definition, two functions: its dynamic initializer 0x1429f7670 and its atexit
// destructor 0x142b81710.
SettingT<GameSettingCollection> fCombatCoverChangeStanceChance("fCombatCoverChangeStanceChance", 0.33f);
}   // namespace f4m_142b81710

// @f4 0x142b81750
namespace f4m_142b81750 {
// src: PC_PDB_2019 0x1429f76e0: fCombatCoverChangeStanceThreatenedInvalidBonus. One definition, two functions: its dynamic initializer 0x1429f76e0 and its atexit
// destructor 0x142b81750.
SettingT<GameSettingCollection> fCombatCoverChangeStanceThreatenedInvalidBonus("fCombatCoverChangeStanceThreatenedInvalidBonus", 0.5f);
}   // namespace f4m_142b81750

// @f4 0x142b81790
namespace f4m_142b81790 {
// src: PC_PDB_2019 0x1429f7750: fCombatCoverCheckCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7750 and its atexit
// destructor 0x142b81790.
SettingT<GameSettingCollection> fCombatCoverCheckCoverAngleOffset("fCombatCoverCheckCoverAngleOffset", -10.0f);
}   // namespace f4m_142b81790

// @f4 0x142b817d0
namespace f4m_142b817d0 {
// src: PC_PDB_2019 0x1429f77c0: fCombatCoverCheckCoverEdgeVertexThreshold. One definition, two functions: its dynamic initializer 0x1429f77c0 and its atexit
// destructor 0x142b817d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverEdgeVertexThreshold("fCombatCoverCheckCoverEdgeVertexThreshold", 4.0f);
}   // namespace f4m_142b817d0

// @f4 0x142b81810
namespace f4m_142b81810 {
// src: PC_PDB_2019 0x1429f7830: fCombatCoverCheckCoverHeightMin. One definition, two functions: its dynamic initializer 0x1429f7830 and its atexit
// destructor 0x142b81810.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin("fCombatCoverCheckCoverHeightMin", 64.0f);
}   // namespace f4m_142b81810

// @f4 0x142b81850
namespace f4m_142b81850 {
// src: PC_PDB_2019 0x1429f78a0: fCombatCoverCheckCoverHeightOffset. One definition, two functions: its dynamic initializer 0x1429f78a0 and its atexit
// destructor 0x142b81850.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset("fCombatCoverCheckCoverHeightOffset", 32.0f);
}   // namespace f4m_142b81850

// @f4 0x142b81890
namespace f4m_142b81890 {
// src: PC_PDB_2019 0x1429f7910: fCombatCoverCheckCoverLocationInitialTime. One definition, two functions: its dynamic initializer 0x1429f7910 and its atexit
// destructor 0x142b81890.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationInitialTime("fCombatCoverCheckCoverLocationInitialTime", 0.5f);
}   // namespace f4m_142b81890

// @f4 0x142b818d0
namespace f4m_142b818d0 {
// src: PC_PDB_2019 0x1429f7980: fCombatCoverCheckCoverLocationUpdateTime. One definition, two functions: its dynamic initializer 0x1429f7980 and its atexit
// destructor 0x142b818d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationUpdateTime("fCombatCoverCheckCoverLocationUpdateTime", 0.25f);
}   // namespace f4m_142b818d0

// @f4 0x142b81910
namespace f4m_142b81910 {
// src: PC_PDB_2019 0x1429f79f0: fCombatCoverCheckCoverMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f79f0 and its atexit
// destructor 0x142b81910.
SettingT<GameSettingCollection> fCombatCoverCheckCoverMaxRangeBuffer("fCombatCoverCheckCoverMaxRangeBuffer", 384.0f);
}   // namespace f4m_142b81910

// @f4 0x142b81950
namespace f4m_142b81950 {
// src: PC_PDB_2019 0x1429f7a60: fCombatCoverCheckCoverPartialNarrowCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7a60 and its atexit
// destructor 0x142b81950.
SettingT<GameSettingCollection> fCombatCoverCheckCoverPartialNarrowCoverAngleOffset("fCombatCoverCheckCoverPartialNarrowCoverAngleOffset", -5.0f);
}   // namespace f4m_142b81950

// @f4 0x142b81990
namespace f4m_142b81990 {
// src: PC_PDB_2019 0x1429f7ad0: fCombatCoverCheckExtendEdgeDistance. One definition, two functions: its dynamic initializer 0x1429f7ad0 and its atexit
// destructor 0x142b81990.
SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance("fCombatCoverCheckExtendEdgeDistance", 64.0f);
}   // namespace f4m_142b81990

// @f4 0x142b819d0
namespace f4m_142b819d0 {
// src: PC_PDB_2019 0x1429f7b40: fCombatCoverCheckGroundHeightOffset. One definition, two functions: its dynamic initializer 0x1429f7b40 and its atexit
// destructor 0x142b819d0.
SettingT<GameSettingCollection> fCombatCoverCheckGroundHeightOffset("fCombatCoverCheckGroundHeightOffset", 32.0f);
}   // namespace f4m_142b819d0

// @f4 0x142b81a10
namespace f4m_142b81a10 {
// src: PC_PDB_2019 0x1429f7bb0: fCombatCoverCheckTargetAngle. One definition, two functions: its dynamic initializer 0x1429f7bb0 and its atexit
// destructor 0x142b81a10.
SettingT<GameSettingCollection> fCombatCoverCheckTargetAngle("fCombatCoverCheckTargetAngle", 60.0f);
}   // namespace f4m_142b81a10

// @f4 0x142b81a50
namespace f4m_142b81a50 {
// src: PC_PDB_2019 0x1429f7c20: fCombatCoverCheckTargetDistance. One definition, two functions: its dynamic initializer 0x1429f7c20 and its atexit
// destructor 0x142b81a50.
SettingT<GameSettingCollection> fCombatCoverCheckTargetDistance("fCombatCoverCheckTargetDistance", 384.0f);
}   // namespace f4m_142b81a50

// @f4 0x142b81a90
namespace f4m_142b81a90 {
// src: PC_PDB_2019 0x1429f7c90: fCombatCoverCrouchEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7c90 and its atexit
// destructor 0x142b81a90.
SettingT<GameSettingCollection> fCombatCoverCrouchEdgeOffsetDistance("fCombatCoverCrouchEdgeOffsetDistance", 24.0f);
}   // namespace f4m_142b81a90

// @f4 0x142b81ad0
namespace f4m_142b81ad0 {
// src: PC_PDB_2019 0x1429f7d00: fCombatCoverEdgeAimHeadingInnerAngleMax. One definition, two functions: its dynamic initializer 0x1429f7d00 and its atexit
// destructor 0x142b81ad0.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMax("fCombatCoverEdgeAimHeadingInnerAngleMax", 30.0f);
}   // namespace f4m_142b81ad0

// @f4 0x142b81b10
namespace f4m_142b81b10 {
// src: PC_PDB_2019 0x1429f7d70: fCombatCoverEdgeAimHeadingInnerAngleMid. One definition, two functions: its dynamic initializer 0x1429f7d70 and its atexit
// destructor 0x142b81b10.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMid("fCombatCoverEdgeAimHeadingInnerAngleMid", 10.0f);
}   // namespace f4m_142b81b10

// @f4 0x142b81b50
namespace f4m_142b81b50 {
// src: PC_PDB_2019 0x1429f7de0: fCombatCoverEdgeAimHeadingInnerAngleMin. One definition, two functions: its dynamic initializer 0x1429f7de0 and its atexit
// destructor 0x142b81b50.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMin("fCombatCoverEdgeAimHeadingInnerAngleMin", -30.0f);
}   // namespace f4m_142b81b50

// @f4 0x142b81b90
namespace f4m_142b81b90 {
// src: PC_PDB_2019 0x1429f7e50: fCombatCoverEdgeAimHeadingOuterAngle. One definition, two functions: its dynamic initializer 0x1429f7e50 and its atexit
// destructor 0x142b81b90.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingOuterAngle("fCombatCoverEdgeAimHeadingOuterAngle", 60.0f);
}   // namespace f4m_142b81b90

// @f4 0x142b81bd0
namespace f4m_142b81bd0 {
// src: PC_PDB_2019 0x1429f7ec0: fCombatCoverEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7ec0 and its atexit
// destructor 0x142b81bd0.
SettingT<GameSettingCollection> fCombatCoverEdgeOffsetDistance("fCombatCoverEdgeOffsetDistance", 12.0f);
}   // namespace f4m_142b81bd0

// @f4 0x142b81c10
namespace f4m_142b81c10 {
// src: PC_PDB_2019 0x1429f7f30: fCombatCoverEnterDistance. One definition, two functions: its dynamic initializer 0x1429f7f30 and its atexit
// destructor 0x142b81c10.
SettingT<GameSettingCollection> fCombatCoverEnterDistance("fCombatCoverEnterDistance", 96.0f);
}   // namespace f4m_142b81c10

// @f4 0x142b81c50
namespace f4m_142b81c50 {
// src: PC_PDB_2019 0x1429f7fa0: fCombatCoverEnterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f7fa0 and its atexit
// destructor 0x142b81c50.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceMin("fCombatCoverEnterDistanceMin", 32.0f);
}   // namespace f4m_142b81c50

// @f4 0x142b81c90
namespace f4m_142b81c90 {
// src: PC_PDB_2019 0x1429f8010: fCombatCoverEnterDistanceSpeedMultMax. One definition, two functions: its dynamic initializer 0x1429f8010 and its atexit
// destructor 0x142b81c90.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMax("fCombatCoverEnterDistanceSpeedMultMax", 1.0f);
}   // namespace f4m_142b81c90

// @f4 0x142b81cd0
namespace f4m_142b81cd0 {
// src: PC_PDB_2019 0x1429f8080: fCombatCoverEnterDistanceSpeedMultMin. One definition, two functions: its dynamic initializer 0x1429f8080 and its atexit
// destructor 0x142b81cd0.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMin("fCombatCoverEnterDistanceSpeedMultMin", 0.33f);
}   // namespace f4m_142b81cd0

// @f4 0x142b81d10
namespace f4m_142b81d10 {
// src: PC_PDB_2019 0x1429f80f0: fCombatCoverEnterSprintDistanceMax. One definition, two functions: its dynamic initializer 0x1429f80f0 and its atexit
// destructor 0x142b81d10.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMax("fCombatCoverEnterSprintDistanceMax", 768.0f);
}   // namespace f4m_142b81d10

// @f4 0x142b81d50
namespace f4m_142b81d50 {
// src: PC_PDB_2019 0x1429f8160: fCombatCoverEnterSprintDistanceMin. One definition, two functions: its dynamic initializer 0x1429f8160 and its atexit
// destructor 0x142b81d50.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMin("fCombatCoverEnterSprintDistanceMin", 384.0f);
}   // namespace f4m_142b81d50

// @f4 0x142b81d90
namespace f4m_142b81d90 {
// src: PC_PDB_2019 0x1429f81d0: fCombatCoverEnterTweenTime. One definition, two functions: its dynamic initializer 0x1429f81d0 and its atexit
// destructor 0x142b81d90.
SettingT<GameSettingCollection> fCombatCoverEnterTweenTime("fCombatCoverEnterTweenTime", 0.1f);
}   // namespace f4m_142b81d90

// @f4 0x142b81dd0
namespace f4m_142b81dd0 {
// src: PC_PDB_2019 0x1429f8240: fCombatCoverEnteredCoverRecentlyTime. One definition, two functions: its dynamic initializer 0x1429f8240 and its atexit
// destructor 0x142b81dd0.
SettingT<GameSettingCollection> fCombatCoverEnteredCoverRecentlyTime("fCombatCoverEnteredCoverRecentlyTime", 1.0f);
}   // namespace f4m_142b81dd0

// @f4 0x142b81e10
namespace f4m_142b81e10 {
// src: PC_PDB_2019 0x1429f82b0: fCombatCoverFindCoverWalkAngle. One definition, two functions: its dynamic initializer 0x1429f82b0 and its atexit
// destructor 0x142b81e10.
SettingT<GameSettingCollection> fCombatCoverFindCoverWalkAngle("fCombatCoverFindCoverWalkAngle", 135.0f);
}   // namespace f4m_142b81e10

// @f4 0x142b81e50
namespace f4m_142b81e50 {
// src: PC_PDB_2019 0x1429f8320: fCombatCoverFlankChanceMax. One definition, two functions: its dynamic initializer 0x1429f8320 and its atexit
// destructor 0x142b81e50.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMax("fCombatCoverFlankChanceMax", 0.33f);
}   // namespace f4m_142b81e50

// @f4 0x142b81e90
namespace f4m_142b81e90 {
// src: PC_PDB_2019 0x1429f8390: fCombatCoverFlankChanceMid. One definition, two functions: its dynamic initializer 0x1429f8390 and its atexit
// destructor 0x142b81e90.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMid("fCombatCoverFlankChanceMid", 0.2f);
}   // namespace f4m_142b81e90

// @f4 0x142b81ed0
namespace f4m_142b81ed0 {
// src: PC_PDB_2019 0x1429f8400: fCombatCoverFlankChanceMin. One definition, two functions: its dynamic initializer 0x1429f8400 and its atexit
// destructor 0x142b81ed0.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMin("fCombatCoverFlankChanceMin", 0.05f);
}   // namespace f4m_142b81ed0

// @f4 0x142b81f10
namespace f4m_142b81f10 {
// src: PC_PDB_2019 0x1429f8470: fCombatCoverFlankInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f8470 and its atexit
// destructor 0x142b81f10.
SettingT<GameSettingCollection> fCombatCoverFlankInvalidAttackFailedBonus("fCombatCoverFlankInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_142b81f10

// @f4 0x142b81f50
namespace f4m_142b81f50 {
// src: PC_PDB_2019 0x1429f84e0: fCombatCoverFlankRestrictionTime. One definition, two functions: its dynamic initializer 0x1429f84e0 and its atexit
// destructor 0x142b81f50.
SettingT<GameSettingCollection> fCombatCoverFlankRestrictionTime("fCombatCoverFlankRestrictionTime", 15.0f);
}   // namespace f4m_142b81f50

// @f4 0x142b81f90
namespace f4m_142b81f90 {
// src: PC_PDB_2019 0x1429f8550: fCombatCoverFlankSearchDistance. One definition, two functions: its dynamic initializer 0x1429f8550 and its atexit
// destructor 0x142b81f90.
SettingT<GameSettingCollection> fCombatCoverFlankSearchDistance("fCombatCoverFlankSearchDistance", 8192.0f);
}   // namespace f4m_142b81f90

// @f4 0x142b81fd0
namespace f4m_142b81fd0 {
// src: PC_PDB_2019 0x1429f85c0: fCombatCoverFlankSearchRadius. One definition, two functions: its dynamic initializer 0x1429f85c0 and its atexit
// destructor 0x142b81fd0.
SettingT<GameSettingCollection> fCombatCoverFlankSearchRadius("fCombatCoverFlankSearchRadius", 6144.0f);
}   // namespace f4m_142b81fd0
