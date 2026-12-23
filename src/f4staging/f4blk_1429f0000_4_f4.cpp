// src/f4staging/f4blk_1429f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f4030
namespace f4m_1429f4030 {
// src: PC_PDB_2019 0x1429f4030: fCombatChargingSideswipePosAngleSpread. One definition, two functions: its dynamic initializer 0x1429f4030 and its atexit
// destructor 0x142b7f810.
SettingT<GameSettingCollection> fCombatChargingSideswipePosAngleSpread("fCombatChargingSideswipePosAngleSpread", 15.0f);
}   // namespace f4m_1429f4030

// @f4 0x1429f40a0
namespace f4m_1429f40a0 {
// src: PC_PDB_2019 0x1429f40a0: fCombatChargingSideswipeRechargeRadius. One definition, two functions: its dynamic initializer 0x1429f40a0 and its atexit
// destructor 0x142b7f850.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeRadius("fCombatChargingSideswipeRechargeRadius", 280.0f);
}   // namespace f4m_1429f40a0

// @f4 0x1429f4110
namespace f4m_1429f4110 {
// src: PC_PDB_2019 0x1429f4110: fCombatChargingSideswipeRechargeTime. One definition, two functions: its dynamic initializer 0x1429f4110 and its atexit
// destructor 0x142b7f890.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeTime("fCombatChargingSideswipeRechargeTime", 1.5f);
}   // namespace f4m_1429f4110

// @f4 0x1429f4180
namespace f4m_1429f4180 {
// src: PC_PDB_2019 0x1429f4180: fCombatChargingSideswipeRelentTime. One definition, two functions: its dynamic initializer 0x1429f4180 and its atexit
// destructor 0x142b7f8d0.
SettingT<GameSettingCollection> fCombatChargingSideswipeRelentTime("fCombatChargingSideswipeRelentTime", 2.0f);
}   // namespace f4m_1429f4180

// @f4 0x1429f41f0
namespace f4m_1429f41f0 {
// src: PC_PDB_2019 0x1429f41f0: fCombatChargingSprintAlwaysRange. One definition, two functions: its dynamic initializer 0x1429f41f0 and its atexit
// destructor 0x142b7f910.
SettingT<GameSettingCollection> fCombatChargingSprintAlwaysRange("fCombatChargingSprintAlwaysRange", 1200.0f);
}   // namespace f4m_1429f41f0

// @f4 0x1429f42d0
namespace f4m_1429f42d0 {
// src: PC_PDB_2019 0x1429f42d0: fCombatChargingSprintGoalRadiusMult. One definition, two functions: its dynamic initializer 0x1429f42d0 and its atexit
// destructor 0x142b7f990.
SettingT<GameSettingCollection> fCombatChargingSprintGoalRadiusMult("fCombatChargingSprintGoalRadiusMult", 2.0f);
}   // namespace f4m_1429f42d0

// @f4 0x1429f43b0
namespace f4m_1429f43b0 {
// src: PC_PDB_2019 0x1429f43b0: fCombatChargingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429f43b0 and its atexit
// destructor 0x142b7fa10.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMax("fCombatChargingStepDistanceMax", 384.0f);
}   // namespace f4m_1429f43b0

// @f4 0x1429f4420
namespace f4m_1429f4420 {
// src: PC_PDB_2019 0x1429f4420: fCombatChargingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4420 and its atexit
// destructor 0x142b7fa50.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMin("fCombatChargingStepDistanceMin", 96.0f);
}   // namespace f4m_1429f4420

// @f4 0x1429f4500
namespace f4m_1429f4500 {
// src: PC_PDB_2019 0x1429f4500: fCombatChargingTargetMovedRepathScale. One definition, two functions: its dynamic initializer 0x1429f4500 and its atexit
// destructor 0x142b7fad0.
SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale("fCombatChargingTargetMovedRepathScale", 1.0f);
}   // namespace f4m_1429f4500

// @f4 0x1429f46c0
namespace f4m_1429f46c0 {
// src: PC_PDB_2019 0x1429f46c0: fCombatCheckRangedTargetInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f46c0 and its atexit
// destructor 0x142b7fbd0.
SettingT<GameSettingCollection> fCombatCheckRangedTargetInitialUpdateTime("fCombatCheckRangedTargetInitialUpdateTime", 0.25f);
}   // namespace f4m_1429f46c0

// @f4 0x1429f4810
namespace f4m_1429f4810 {
// src: PC_PDB_2019 0x1429f4810: fCombatCheckRangedTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429f4810 and its atexit
// destructor 0x142b7fc90.
SettingT<GameSettingCollection> fCombatCheckRangedTargetUpdateTime("fCombatCheckRangedTargetUpdateTime", 0.25f);
}   // namespace f4m_1429f4810

// @f4 0x1429f48f0
namespace f4m_1429f48f0 {
// src: PC_PDB_2019 0x1429f48f0: fCombatCircleAngleMin. One definition, two functions: its dynamic initializer 0x1429f48f0 and its atexit
// destructor 0x142b7fd10.
SettingT<GameSettingCollection> fCombatCircleAngleMin("fCombatCircleAngleMin", 30.0f);
}   // namespace f4m_1429f48f0

// @f4 0x1429f4960
namespace f4m_1429f4960 {
// src: PC_PDB_2019 0x1429f4960: fCombatCircleAnglePlayerMult. One definition, two functions: its dynamic initializer 0x1429f4960 and its atexit
// destructor 0x142b7fd50.
SettingT<GameSettingCollection> fCombatCircleAnglePlayerMult("fCombatCircleAnglePlayerMult", 0.75f);
}   // namespace f4m_1429f4960

// @f4 0x1429f4f10
namespace f4m_1429f4f10 {
// src: PC_PDB_2019 0x1429f4f10: fCombatClusterChooseDirectionThreshold. One definition, two functions: its dynamic initializer 0x1429f4f10 and its atexit
// destructor 0x142b80090.
SettingT<GameSettingCollection> fCombatClusterChooseDirectionThreshold("fCombatClusterChooseDirectionThreshold", 0.5f);
}   // namespace f4m_1429f4f10
