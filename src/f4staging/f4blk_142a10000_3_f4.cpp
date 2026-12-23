// src/f4staging/f4blk_142a10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a131a0
namespace f4m_142a131a0 {
// src: PC_PDB_2019 0x142a131a0: fCombatThreatSetupPathEndTime. One definition, two functions: its dynamic initializer 0x142a131a0 and its atexit
// destructor 0x142b91450.
SettingT<GameSettingCollection> fCombatThreatSetupPathEndTime("fCombatThreatSetupPathEndTime", 10.0f);
}   // namespace f4m_142a131a0

// @f4 0x142a13360
namespace f4m_142a13360 {
// src: PC_PDB_2019 0x142a13360: fCombatThreatUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a13360 and its atexit
// destructor 0x142b91550.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMin("fCombatThreatUpdateTimeMin", 0.125f);
}   // namespace f4m_142a13360

// @f4 0x142a133d0
namespace f4m_142a133d0 {
// src: PC_PDB_2019 0x142a133d0: fCombatThreatViewCone. One definition, two functions: its dynamic initializer 0x142a133d0 and its atexit
// destructor 0x142b91590.
SettingT<GameSettingCollection> fCombatThreatViewCone("fCombatThreatViewCone", 120.0f);
}   // namespace f4m_142a133d0

// @f4 0x142a13600
namespace f4m_142a13600 {
// src: PC_PDB_2019 0x142a13600: fCombatUseTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x142a13600 and its atexit
// destructor 0x142b916d0.
SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold("fCombatUseTurretTargetAngleThreshold", 50.0f);
}   // namespace f4m_142a13600

// @f4 0x142a13670
namespace f4m_142a13670 {
// src: PC_PDB_2019 0x142a13670: fCombatUseTurretUpdateTime. One definition, two functions: its dynamic initializer 0x142a13670 and its atexit
// destructor 0x142b91710.
SettingT<GameSettingCollection> fCombatUseTurretUpdateTime("fCombatUseTurretUpdateTime", 0.5f);
}   // namespace f4m_142a13670

// @f4 0x142a13750
namespace f4m_142a13750 {
// src: PC_PDB_2019 0x142a13750: fCombatViewAngleThresholdMin. One definition, two functions: its dynamic initializer 0x142a13750 and its atexit
// destructor 0x142b91790.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMin("fCombatViewAngleThresholdMin", 90.0f);
}   // namespace f4m_142a13750

// @f4 0x142a137c0
namespace f4m_142a137c0 {
// src: PC_PDB_2019 0x142a137c0: fCombatViewDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a137c0 and its atexit
// destructor 0x142b917d0.
SettingT<GameSettingCollection> fCombatViewDistanceThreshold("fCombatViewDistanceThreshold", 384.0f);
}   // namespace f4m_142a137c0

// @f4 0x142a13830
namespace f4m_142a13830 {
// src: PC_PDB_2019 0x142a13830: fCombatViewGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a13830 and its atexit
// destructor 0x142b91810.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMax("fCombatViewGlanceTimeMax", 0.4f);
}   // namespace f4m_142a13830

// @f4 0x142a138a0
namespace f4m_142a138a0 {
// src: PC_PDB_2019 0x142a138a0: fCombatViewGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a138a0 and its atexit
// destructor 0x142b91850.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMin("fCombatViewGlanceTimeMin", 0.25f);
}   // namespace f4m_142a138a0

// @f4 0x142a13980
namespace f4m_142a13980 {
// src: PC_PDB_2019 0x142a13980: fCombatViewPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a13980 and its atexit
// destructor 0x142b918d0.
SettingT<GameSettingCollection> fCombatViewPathDistanceMin("fCombatViewPathDistanceMin", 128.0f);
}   // namespace f4m_142a13980

// @f4 0x142a13a60
namespace f4m_142a13a60 {
// src: PC_PDB_2019 0x142a13a60: fCombatViewPathUpdateTime. One definition, two functions: its dynamic initializer 0x142a13a60 and its atexit
// destructor 0x142b91950.
SettingT<GameSettingCollection> fCombatViewPathUpdateTime("fCombatViewPathUpdateTime", 0.1f);
}   // namespace f4m_142a13a60

// @f4 0x142a13ad0
namespace f4m_142a13ad0 {
// src: PC_PDB_2019 0x142a13ad0: fCombatViewPathWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a13ad0 and its atexit
// destructor 0x142b91990.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMax("fCombatViewPathWaitTimeMax", 5.0f);
}   // namespace f4m_142a13ad0

// @f4 0x142a13c90
namespace f4m_142a13c90 {
// src: PC_PDB_2019 0x142a13c90: iCombatAimMaxIterations. One definition, two functions: its dynamic initializer 0x142a13c90 and its atexit
// destructor 0x142b91a90.
SettingT<GameSettingCollection> iCombatAimMaxIterations("iCombatAimMaxIterations", 10);
}   // namespace f4m_142a13c90

// @f4 0x142a13cf0
namespace f4m_142a13cf0 {
// src: PC_PDB_2019 0x142a13cf0: iCombatAlternateTargetAttractionMinGroupCount. One definition, two functions: its dynamic initializer 0x142a13cf0 and its atexit
// destructor 0x142b91ad0.
SettingT<GameSettingCollection> iCombatAlternateTargetAttractionMinGroupCount("iCombatAlternateTargetAttractionMinGroupCount", 4);
}   // namespace f4m_142a13cf0

// @f4 0x142a13d50
namespace f4m_142a13d50 {
// src: PC_PDB_2019 0x142a13d50: iCombatChargingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13d50 and its atexit
// destructor 0x142b91b10.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetCount("iCombatChargingAngleOffsetCount", 2);
}   // namespace f4m_142a13d50

// @f4 0x142a13db0
namespace f4m_142a13db0 {
// src: PC_PDB_2019 0x142a13db0: iCombatChargingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13db0 and its atexit
// destructor 0x142b91b50.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetGoalCount("iCombatChargingAngleOffsetGoalCount", 2);
}   // namespace f4m_142a13db0

// @f4 0x142a13e10
namespace f4m_142a13e10 {
// src: PC_PDB_2019 0x142a13e10: iCombatChargingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a13e10 and its atexit
// destructor 0x142b91b90.
SettingT<GameSettingCollection> iCombatChargingDirectionOffsetCount("iCombatChargingDirectionOffsetCount", 2);
}   // namespace f4m_142a13e10

// @f4 0x142a13e70
namespace f4m_142a13e70 {
// src: PC_PDB_2019 0x142a13e70: iCombatCoverBlindFireMinClipCount. One definition, two functions: its dynamic initializer 0x142a13e70 and its atexit
// destructor 0x142b91bd0.
SettingT<GameSettingCollection> iCombatCoverBlindFireMinClipCount("iCombatCoverBlindFireMinClipCount", 5);
}   // namespace f4m_142a13e70

// @f4 0x142a13ed0
namespace f4m_142a13ed0 {
// src: PC_PDB_2019 0x142a13ed0: iCombatCoverFlankMemberCount. One definition, two functions: its dynamic initializer 0x142a13ed0 and its atexit
// destructor 0x142b91c10.
SettingT<GameSettingCollection> iCombatCoverFlankMemberCount("iCombatCoverFlankMemberCount", 2);
}   // namespace f4m_142a13ed0

// @f4 0x142a13f30
namespace f4m_142a13f30 {
// src: PC_PDB_2019 0x142a13f30: iCombatCoverMantleCollisionQueryCount. One definition, two functions: its dynamic initializer 0x142a13f30 and its atexit
// destructor 0x142b91c50.
SettingT<GameSettingCollection> iCombatCoverMantleCollisionQueryCount("iCombatMantleCollisionQueryCount", 6);
}   // namespace f4m_142a13f30

// @f4 0x142a13f90
namespace f4m_142a13f90 {
// src: PC_PDB_2019 0x142a13f90: iCombatFlankingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13f90 and its atexit
// destructor 0x142b91c90.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetCount("iCombatFlankingAngleOffsetCount", 2);
}   // namespace f4m_142a13f90

// @f4 0x142a13ff0
namespace f4m_142a13ff0 {
// src: PC_PDB_2019 0x142a13ff0: iCombatFlankingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13ff0 and its atexit
// destructor 0x142b91cd0.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetGoalCount("iCombatFlankingAngleOffsetGoalCount", 2);
}   // namespace f4m_142a13ff0
