// src/f4staging/f4blk_1429f0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f7050
namespace f4m_1429f7050 {
// src: PC_PDB_2019 0x1429f7050: fCombatCoverChangeDirectionAngle. One definition, two functions: its dynamic initializer 0x1429f7050 and its atexit
// destructor 0x142b81390.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionAngle("fCombatCoverChangeDirectionAngle", 10.0f);
}   // namespace f4m_1429f7050

// @f4 0x1429f70c0
namespace f4m_1429f70c0 {
// src: PC_PDB_2019 0x1429f70c0: fCombatCoverChangeDirectionWaitTime. One definition, two functions: its dynamic initializer 0x1429f70c0 and its atexit
// destructor 0x142b813d0.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionWaitTime("fCombatCoverChangeDirectionWaitTime", 1.0f);
}   // namespace f4m_1429f70c0

// @f4 0x1429f7130
namespace f4m_1429f7130 {
// src: PC_PDB_2019 0x1429f7130: fCombatCoverChangePositionChance. One definition, two functions: its dynamic initializer 0x1429f7130 and its atexit
// destructor 0x142b81410.
SettingT<GameSettingCollection> fCombatCoverChangePositionChance("fCombatCoverChangePositionChance", 0.25f);
}   // namespace f4m_1429f7130

// @f4 0x1429f71a0
namespace f4m_1429f71a0 {
// src: PC_PDB_2019 0x1429f71a0: fCombatCoverChangePositionEnterDistance. One definition, two functions: its dynamic initializer 0x1429f71a0 and its atexit
// destructor 0x142b81450.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterDistance("fCombatCoverChangePositionEnterDistance", 16.0f);
}   // namespace f4m_1429f71a0

// @f4 0x1429f7210
namespace f4m_1429f7210 {
// src: PC_PDB_2019 0x1429f7210: fCombatCoverChangePositionEnterTime. One definition, two functions: its dynamic initializer 0x1429f7210 and its atexit
// destructor 0x142b81490.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterTime("fCombatCoverChangePositionEnterTime", 0.33f);
}   // namespace f4m_1429f7210

// @f4 0x1429f7280
namespace f4m_1429f7280 {
// src: PC_PDB_2019 0x1429f7280: fCombatCoverChangePositionInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f7280 and its atexit
// destructor 0x142b814d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionInvalidAttackFailedBonus("fCombatCoverChangePositionInvalidAttackFailedBonus", 1.0f);
}   // namespace f4m_1429f7280

// @f4 0x1429f72f0
namespace f4m_1429f72f0 {
// src: PC_PDB_2019 0x1429f72f0: fCombatCoverChangePositionNarrowEnterDistance. One definition, two functions: its dynamic initializer 0x1429f72f0 and its atexit
// destructor 0x142b81510.
SettingT<GameSettingCollection> fCombatCoverChangePositionNarrowEnterDistance("fCombatCoverChangePositionNarrowEnterDistance", 64.0f);
}   // namespace f4m_1429f72f0

// @f4 0x1429f7360
namespace f4m_1429f7360 {
// src: PC_PDB_2019 0x1429f7360: fCombatCoverChangePositionRadius. One definition, two functions: its dynamic initializer 0x1429f7360 and its atexit
// destructor 0x142b81550.
SettingT<GameSettingCollection> fCombatCoverChangePositionRadius("fCombatCoverChangePositionRadius", 512.0f);
}   // namespace f4m_1429f7360

// @f4 0x1429f73d0
namespace f4m_1429f73d0 {
// src: PC_PDB_2019 0x1429f73d0: fCombatCoverChangePositionSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429f73d0 and its atexit
// destructor 0x142b81590.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMin("fCombatCoverChangePositionSearchDistanceMin", 128.0f);
}   // namespace f4m_1429f73d0

// @f4 0x1429f7440
namespace f4m_1429f7440 {
// src: PC_PDB_2019 0x1429f7440: fCombatCoverChangePositionSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429f7440 and its atexit
// destructor 0x142b815d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMult("fCombatCoverChangePositionSearchDistanceMult", 1.5f);
}   // namespace f4m_1429f7440

// @f4 0x1429f74b0
namespace f4m_1429f74b0 {
// src: PC_PDB_2019 0x1429f74b0: fCombatCoverChangePositionThreatDirectionBonus. One definition, two functions: its dynamic initializer 0x1429f74b0 and its atexit
// destructor 0x142b81610.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatDirectionBonus("fCombatCoverChangePositionThreatDirectionBonus", 1.0f);
}   // namespace f4m_1429f74b0

// @f4 0x1429f7520
namespace f4m_1429f7520 {
// src: PC_PDB_2019 0x1429f7520: fCombatCoverChangePositionThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f7520 and its atexit
// destructor 0x142b81650.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatenedBonus("fCombatCoverChangePositionThreatenedBonus", 0.5f);
}   // namespace f4m_1429f7520

// @f4 0x1429f7590
namespace f4m_1429f7590 {
// src: PC_PDB_2019 0x1429f7590: fCombatCoverChangePositionTurnSpeed. One definition, two functions: its dynamic initializer 0x1429f7590 and its atexit
// destructor 0x142b81690.
SettingT<GameSettingCollection> fCombatCoverChangePositionTurnSpeed("fCombatCoverChangePositionTurnSpeed", 180.0f);
}   // namespace f4m_1429f7590

// @f4 0x1429f7600
namespace f4m_1429f7600 {
// src: PC_PDB_2019 0x1429f7600: fCombatCoverChangePositionWaitTime. One definition, two functions: its dynamic initializer 0x1429f7600 and its atexit
// destructor 0x142b816d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionWaitTime("fCombatCoverChangePositionWaitTime", 0.25f);
}   // namespace f4m_1429f7600

// @f4 0x1429f7670
namespace f4m_1429f7670 {
// src: PC_PDB_2019 0x1429f7670: fCombatCoverChangeStanceChance. One definition, two functions: its dynamic initializer 0x1429f7670 and its atexit
// destructor 0x142b81710.
SettingT<GameSettingCollection> fCombatCoverChangeStanceChance("fCombatCoverChangeStanceChance", 0.33f);
}   // namespace f4m_1429f7670

// @f4 0x1429f76e0
namespace f4m_1429f76e0 {
// src: PC_PDB_2019 0x1429f76e0: fCombatCoverChangeStanceThreatenedInvalidBonus. One definition, two functions: its dynamic initializer 0x1429f76e0 and its atexit
// destructor 0x142b81750.
SettingT<GameSettingCollection> fCombatCoverChangeStanceThreatenedInvalidBonus("fCombatCoverChangeStanceThreatenedInvalidBonus", 0.5f);
}   // namespace f4m_1429f76e0

// @f4 0x1429f7750
namespace f4m_1429f7750 {
// src: PC_PDB_2019 0x1429f7750: fCombatCoverCheckCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7750 and its atexit
// destructor 0x142b81790.
SettingT<GameSettingCollection> fCombatCoverCheckCoverAngleOffset("fCombatCoverCheckCoverAngleOffset", -10.0f);
}   // namespace f4m_1429f7750

// @f4 0x1429f77c0
namespace f4m_1429f77c0 {
// src: PC_PDB_2019 0x1429f77c0: fCombatCoverCheckCoverEdgeVertexThreshold. One definition, two functions: its dynamic initializer 0x1429f77c0 and its atexit
// destructor 0x142b817d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverEdgeVertexThreshold("fCombatCoverCheckCoverEdgeVertexThreshold", 4.0f);
}   // namespace f4m_1429f77c0

// @f4 0x1429f7830
namespace f4m_1429f7830 {
// src: PC_PDB_2019 0x1429f7830: fCombatCoverCheckCoverHeightMin. One definition, two functions: its dynamic initializer 0x1429f7830 and its atexit
// destructor 0x142b81810.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin("fCombatCoverCheckCoverHeightMin", 64.0f);
}   // namespace f4m_1429f7830

// @f4 0x1429f78a0
namespace f4m_1429f78a0 {
// src: PC_PDB_2019 0x1429f78a0: fCombatCoverCheckCoverHeightOffset. One definition, two functions: its dynamic initializer 0x1429f78a0 and its atexit
// destructor 0x142b81850.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset("fCombatCoverCheckCoverHeightOffset", 32.0f);
}   // namespace f4m_1429f78a0

// @f4 0x1429f7910
namespace f4m_1429f7910 {
// src: PC_PDB_2019 0x1429f7910: fCombatCoverCheckCoverLocationInitialTime. One definition, two functions: its dynamic initializer 0x1429f7910 and its atexit
// destructor 0x142b81890.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationInitialTime("fCombatCoverCheckCoverLocationInitialTime", 0.5f);
}   // namespace f4m_1429f7910

// @f4 0x1429f7980
namespace f4m_1429f7980 {
// src: PC_PDB_2019 0x1429f7980: fCombatCoverCheckCoverLocationUpdateTime. One definition, two functions: its dynamic initializer 0x1429f7980 and its atexit
// destructor 0x142b818d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationUpdateTime("fCombatCoverCheckCoverLocationUpdateTime", 0.25f);
}   // namespace f4m_1429f7980

// @f4 0x1429f79f0
namespace f4m_1429f79f0 {
// src: PC_PDB_2019 0x1429f79f0: fCombatCoverCheckCoverMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f79f0 and its atexit
// destructor 0x142b81910.
SettingT<GameSettingCollection> fCombatCoverCheckCoverMaxRangeBuffer("fCombatCoverCheckCoverMaxRangeBuffer", 384.0f);
}   // namespace f4m_1429f79f0

// @f4 0x1429f7a60
namespace f4m_1429f7a60 {
// src: PC_PDB_2019 0x1429f7a60: fCombatCoverCheckCoverPartialNarrowCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7a60 and its atexit
// destructor 0x142b81950.
SettingT<GameSettingCollection> fCombatCoverCheckCoverPartialNarrowCoverAngleOffset("fCombatCoverCheckCoverPartialNarrowCoverAngleOffset", -5.0f);
}   // namespace f4m_1429f7a60

// @f4 0x1429f7ad0
namespace f4m_1429f7ad0 {
// src: PC_PDB_2019 0x1429f7ad0: fCombatCoverCheckExtendEdgeDistance. One definition, two functions: its dynamic initializer 0x1429f7ad0 and its atexit
// destructor 0x142b81990.
SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance("fCombatCoverCheckExtendEdgeDistance", 64.0f);
}   // namespace f4m_1429f7ad0

// @f4 0x1429f7b40
namespace f4m_1429f7b40 {
// src: PC_PDB_2019 0x1429f7b40: fCombatCoverCheckGroundHeightOffset. One definition, two functions: its dynamic initializer 0x1429f7b40 and its atexit
// destructor 0x142b819d0.
SettingT<GameSettingCollection> fCombatCoverCheckGroundHeightOffset("fCombatCoverCheckGroundHeightOffset", 32.0f);
}   // namespace f4m_1429f7b40

// @f4 0x1429f7bb0
namespace f4m_1429f7bb0 {
// src: PC_PDB_2019 0x1429f7bb0: fCombatCoverCheckTargetAngle. One definition, two functions: its dynamic initializer 0x1429f7bb0 and its atexit
// destructor 0x142b81a10.
SettingT<GameSettingCollection> fCombatCoverCheckTargetAngle("fCombatCoverCheckTargetAngle", 60.0f);
}   // namespace f4m_1429f7bb0

// @f4 0x1429f7c20
namespace f4m_1429f7c20 {
// src: PC_PDB_2019 0x1429f7c20: fCombatCoverCheckTargetDistance. One definition, two functions: its dynamic initializer 0x1429f7c20 and its atexit
// destructor 0x142b81a50.
SettingT<GameSettingCollection> fCombatCoverCheckTargetDistance("fCombatCoverCheckTargetDistance", 384.0f);
}   // namespace f4m_1429f7c20

// @f4 0x1429f7c90
namespace f4m_1429f7c90 {
// src: PC_PDB_2019 0x1429f7c90: fCombatCoverCrouchEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7c90 and its atexit
// destructor 0x142b81a90.
SettingT<GameSettingCollection> fCombatCoverCrouchEdgeOffsetDistance("fCombatCoverCrouchEdgeOffsetDistance", 24.0f);
}   // namespace f4m_1429f7c90

// @f4 0x1429f7d00
namespace f4m_1429f7d00 {
// src: PC_PDB_2019 0x1429f7d00: fCombatCoverEdgeAimHeadingInnerAngleMax. One definition, two functions: its dynamic initializer 0x1429f7d00 and its atexit
// destructor 0x142b81ad0.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMax("fCombatCoverEdgeAimHeadingInnerAngleMax", 30.0f);
}   // namespace f4m_1429f7d00

// @f4 0x1429f7de0
namespace f4m_1429f7de0 {
// src: PC_PDB_2019 0x1429f7de0: fCombatCoverEdgeAimHeadingInnerAngleMin. One definition, two functions: its dynamic initializer 0x1429f7de0 and its atexit
// destructor 0x142b81b50.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMin("fCombatCoverEdgeAimHeadingInnerAngleMin", -30.0f);
}   // namespace f4m_1429f7de0

// @f4 0x1429f7e50
namespace f4m_1429f7e50 {
// src: PC_PDB_2019 0x1429f7e50: fCombatCoverEdgeAimHeadingOuterAngle. One definition, two functions: its dynamic initializer 0x1429f7e50 and its atexit
// destructor 0x142b81b90.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingOuterAngle("fCombatCoverEdgeAimHeadingOuterAngle", 60.0f);
}   // namespace f4m_1429f7e50

// @f4 0x1429f7ec0
namespace f4m_1429f7ec0 {
// src: PC_PDB_2019 0x1429f7ec0: fCombatCoverEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7ec0 and its atexit
// destructor 0x142b81bd0.
SettingT<GameSettingCollection> fCombatCoverEdgeOffsetDistance("fCombatCoverEdgeOffsetDistance", 12.0f);
}   // namespace f4m_1429f7ec0

// @f4 0x1429f7f30
namespace f4m_1429f7f30 {
// src: PC_PDB_2019 0x1429f7f30: fCombatCoverEnterDistance. One definition, two functions: its dynamic initializer 0x1429f7f30 and its atexit
// destructor 0x142b81c10.
SettingT<GameSettingCollection> fCombatCoverEnterDistance("fCombatCoverEnterDistance", 96.0f);
}   // namespace f4m_1429f7f30

// @f4 0x1429f7fa0
namespace f4m_1429f7fa0 {
// src: PC_PDB_2019 0x1429f7fa0: fCombatCoverEnterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f7fa0 and its atexit
// destructor 0x142b81c50.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceMin("fCombatCoverEnterDistanceMin", 32.0f);
}   // namespace f4m_1429f7fa0
