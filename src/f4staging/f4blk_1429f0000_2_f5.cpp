// src/f4staging/f4blk_1429f0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f2040
namespace f4m_1429f2040 {
// src: PC_PDB_2019 0x1429f2040: fCombatBlockTimeMax. One definition, two functions: its dynamic initializer 0x1429f2040 and its atexit
// destructor 0x142b7e5d0.
SettingT<GameSettingCollection> fCombatBlockTimeMax("fCombatBlockTimeMax", 16.0f);
}   // namespace f4m_1429f2040

// @f4 0x1429f20b0
namespace f4m_1429f20b0 {
// src: PC_PDB_2019 0x1429f20b0: fCombatBlockTimeMid. One definition, two functions: its dynamic initializer 0x1429f20b0 and its atexit
// destructor 0x142b7e610.
SettingT<GameSettingCollection> fCombatBlockTimeMid("fCombatBlockTimeMid", 8.0f);
}   // namespace f4m_1429f20b0

// @f4 0x1429f2120
namespace f4m_1429f2120 {
// src: PC_PDB_2019 0x1429f2120: fCombatBlockTimeMin. One definition, two functions: its dynamic initializer 0x1429f2120 and its atexit
// destructor 0x142b7e650.
SettingT<GameSettingCollection> fCombatBlockTimeMin("fCombatBlockTimeMin", 4.0f);
}   // namespace f4m_1429f2120

// @f4 0x1429f2190
namespace f4m_1429f2190 {
// src: PC_PDB_2019 0x1429f2190: fCombatBlockWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f2190 and its atexit
// destructor 0x142b7e690.
SettingT<GameSettingCollection> fCombatBlockWhenIncapacitatedTimeLimit("fCombatBlockWhenIncapacitatedTimeLimit", 1.0f);
}   // namespace f4m_1429f2190

// @f4 0x1429f2200
namespace f4m_1429f2200 {
// src: PC_PDB_2019 0x1429f2200: fCombatCastConcentrationOffensiveMagicCastTimeMax. One definition, two functions: its dynamic initializer 0x1429f2200 and its atexit
// destructor 0x142b7e6d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMax("fCombatCastConcentrationOffensiveMagicCastTimeMax", 10.0f);
}   // namespace f4m_1429f2200

// @f4 0x1429f2270
namespace f4m_1429f2270 {
// src: PC_PDB_2019 0x1429f2270: fCombatCastConcentrationOffensiveMagicCastTimeMin. One definition, two functions: its dynamic initializer 0x1429f2270 and its atexit
// destructor 0x142b7e710.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMin("fCombatCastConcentrationOffensiveMagicCastTimeMin", 4.0f);
}   // namespace f4m_1429f2270

// @f4 0x1429f22e0
namespace f4m_1429f22e0 {
// src: PC_PDB_2019 0x1429f22e0: fCombatCastConcentrationOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f22e0 and its atexit
// destructor 0x142b7e750.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMax("fCombatCastConcentrationOffensiveMagicChanceMax", 1.0f);
}   // namespace f4m_1429f22e0

// @f4 0x1429f2350
namespace f4m_1429f2350 {
// src: PC_PDB_2019 0x1429f2350: fCombatCastConcentrationOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2350 and its atexit
// destructor 0x142b7e790.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMin("fCombatCastConcentrationOffensiveMagicChanceMin", 0.25f);
}   // namespace f4m_1429f2350

// @f4 0x1429f23c0
namespace f4m_1429f23c0 {
// src: PC_PDB_2019 0x1429f23c0: fCombatCastConcentrationOffensiveMagicWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429f23c0 and its atexit
// destructor 0x142b7e7d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMax("fCombatCastConcentrationOffensiveMagicWaitTimeMax", 2.5f);
}   // namespace f4m_1429f23c0

// @f4 0x1429f2430
namespace f4m_1429f2430 {
// src: PC_PDB_2019 0x1429f2430: fCombatCastConcentrationOffensiveMagicWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429f2430 and its atexit
// destructor 0x142b7e810.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMin("fCombatCastConcentrationOffensiveMagicWaitTimeMin", 0.5f);
}   // namespace f4m_1429f2430

// @f4 0x1429f24a0
namespace f4m_1429f24a0 {
// src: PC_PDB_2019 0x1429f24a0: fCombatCastImmediateOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f24a0 and its atexit
// destructor 0x142b7e850.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMax("fCombatCastImmediateOffensiveMagicChanceMax", 0.75f);
}   // namespace f4m_1429f24a0

// @f4 0x1429f2510
namespace f4m_1429f2510 {
// src: PC_PDB_2019 0x1429f2510: fCombatCastImmediateOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2510 and its atexit
// destructor 0x142b7e890.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMin("fCombatCastImmediateOffensiveMagicChanceMin", 0.05f);
}   // namespace f4m_1429f2510

// @f4 0x1429f2580
namespace f4m_1429f2580 {
// src: PC_PDB_2019 0x1429f2580: fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x1429f2580 and its atexit
// destructor 0x142b7e8d0.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin("fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin", 0.1f);
}   // namespace f4m_1429f2580

// @f4 0x1429f25f0
namespace f4m_1429f25f0 {
// src: PC_PDB_2019 0x1429f25f0: fCombatCastImmediateOffensiveMagicHoldTimeMax. One definition, two functions: its dynamic initializer 0x1429f25f0 and its atexit
// destructor 0x142b7e910.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMax("fCombatCastImmediateOffensiveMagicHoldTimeMax", 1.5f);
}   // namespace f4m_1429f25f0

// @f4 0x1429f2660
namespace f4m_1429f2660 {
// src: PC_PDB_2019 0x1429f2660: fCombatCastImmediateOffensiveMagicHoldTimeMin. One definition, two functions: its dynamic initializer 0x1429f2660 and its atexit
// destructor 0x142b7e950.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMin("fCombatCastImmediateOffensiveMagicHoldTimeMin", 0.5f);
}   // namespace f4m_1429f2660

// @f4 0x1429f26d0
namespace f4m_1429f26d0 {
// src: PC_PDB_2019 0x1429f26d0: fCombatCastImmediateOffensiveMagicHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x1429f26d0 and its atexit
// destructor 0x142b7e990.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMinDistance("fCombatCastImmediateOffensiveMagicHoldTimeMinDistance", 256.0f);
}   // namespace f4m_1429f26d0

// @f4 0x1429f2740
namespace f4m_1429f2740 {
// src: PC_PDB_2019 0x1429f2740: fCombatChangeProcessFaceTargetDistance. One definition, two functions: its dynamic initializer 0x1429f2740 and its atexit
// destructor 0x142b7e9d0.
SettingT<GameSettingCollection> fCombatChangeProcessFaceTargetDistance("fCombatChangeProcessFaceTargetDistance", 256.0f);
}   // namespace f4m_1429f2740

// @f4 0x1429f27b0
namespace f4m_1429f27b0 {
// src: PC_PDB_2019 0x1429f27b0: fCombatChargeAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f27b0 and its atexit
// destructor 0x142b7ea10.
SettingT<GameSettingCollection> fCombatChargeAttackInitialUpdateTime("fCombatChargeAttackInitialUpdateTime", 0.5f);
}   // namespace f4m_1429f27b0

// @f4 0x1429f2820
namespace f4m_1429f2820 {
// src: PC_PDB_2019 0x1429f2820: fCombatChargeAttackMinDistance. One definition, two functions: its dynamic initializer 0x1429f2820 and its atexit
// destructor 0x142b7ea50.
SettingT<GameSettingCollection> fCombatChargeAttackMinDistance("fCombatChargeAttackMinDistance", 192.0f);
}   // namespace f4m_1429f2820

// @f4 0x1429f2890
namespace f4m_1429f2890 {
// src: PC_PDB_2019 0x1429f2890: fCombatChargeAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f2890 and its atexit
// destructor 0x142b7ea90.
SettingT<GameSettingCollection> fCombatChargeAttackUpdateTime("fCombatChargeAttackUpdateTime", 0.1f);
}   // namespace f4m_1429f2890

// @f4 0x1429f2900
namespace f4m_1429f2900 {
// src: PC_PDB_2019 0x1429f2900: fCombatChargingAOEAttackCloseEnoughRatio. One definition, two functions: its dynamic initializer 0x1429f2900 and its atexit
// destructor 0x142b7ead0.
SettingT<GameSettingCollection> fCombatChargingAOEAttackCloseEnoughRatio("fCombatChargingAOEAttackCloseEnoughRatio", 0.75f);
}   // namespace f4m_1429f2900

// @f4 0x1429f2970
namespace f4m_1429f2970 {
// src: PC_PDB_2019 0x1429f2970: fCombatChargingAOEAttackRange. One definition, two functions: its dynamic initializer 0x1429f2970 and its atexit
// destructor 0x142b7eb10.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRange("fCombatChargingAOEAttackRange", 300.0f);
}   // namespace f4m_1429f2970

// @f4 0x1429f29e0
namespace f4m_1429f29e0 {
// src: PC_PDB_2019 0x1429f29e0: fCombatChargingAOEAttackRechargeTime. One definition, two functions: its dynamic initializer 0x1429f29e0 and its atexit
// destructor 0x142b7eb50.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRechargeTime("fCombatChargingAOEAttackRechargeTime", 20.0f);
}   // namespace f4m_1429f29e0

// @f4 0x1429f2a50
namespace f4m_1429f2a50 {
// src: PC_PDB_2019 0x1429f2a50: fCombatChargingAOEAttackZRange. One definition, two functions: its dynamic initializer 0x1429f2a50 and its atexit
// destructor 0x142b7eb90.
SettingT<GameSettingCollection> fCombatChargingAOEAttackZRange("fCombatChargingAOEAttackZRange", 100.0f);
}   // namespace f4m_1429f2a50

// @f4 0x1429f2ac0
namespace f4m_1429f2ac0 {
// src: PC_PDB_2019 0x1429f2ac0: fCombatChargingAllowDisengageDelay. One definition, two functions: its dynamic initializer 0x1429f2ac0 and its atexit
// destructor 0x142b7ebd0.
SettingT<GameSettingCollection> fCombatChargingAllowDisengageDelay("fCombatChargingAllowDisengageDelay", 5.0f);
}   // namespace f4m_1429f2ac0

// @f4 0x1429f2b30
namespace f4m_1429f2b30 {
// src: PC_PDB_2019 0x1429f2b30: fCombatChargingAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2b30 and its atexit
// destructor 0x142b7ec10.
SettingT<GameSettingCollection> fCombatChargingAngleOffset("fCombatChargingAngleOffset", 22.5f);
}   // namespace f4m_1429f2b30

// @f4 0x1429f2ba0
namespace f4m_1429f2ba0 {
// src: PC_PDB_2019 0x1429f2ba0: fCombatChargingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2ba0 and its atexit
// destructor 0x142b7ec50.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetCostMult("fCombatChargingAngleOffsetCostMult", 10.0f);
}   // namespace f4m_1429f2ba0

// @f4 0x1429f2c10
namespace f4m_1429f2c10 {
// src: PC_PDB_2019 0x1429f2c10: fCombatChargingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429f2c10 and its atexit
// destructor 0x142b7ec90.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetMax("fCombatChargingAngleOffsetMax", 30.0f);
}   // namespace f4m_1429f2c10

// @f4 0x1429f2c80
namespace f4m_1429f2c80 {
// src: PC_PDB_2019 0x1429f2c80: fCombatChargingChargePastRoarChance. One definition, two functions: its dynamic initializer 0x1429f2c80 and its atexit
// destructor 0x142b7ecd0.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarChance("fCombatChargingChargePastRoarChance", 0.25f);
}   // namespace f4m_1429f2c80

// @f4 0x1429f2cf0
namespace f4m_1429f2cf0 {
// src: PC_PDB_2019 0x1429f2cf0: fCombatChargingChargePastRoarDelay. One definition, two functions: its dynamic initializer 0x1429f2cf0 and its atexit
// destructor 0x142b7ed10.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarDelay("fCombatChargingChargePastRoarDelay", 15.0f);
}   // namespace f4m_1429f2cf0

// @f4 0x1429f2d60
namespace f4m_1429f2d60 {
// src: PC_PDB_2019 0x1429f2d60: fCombatChargingChargePastRunRangeMult. One definition, two functions: its dynamic initializer 0x1429f2d60 and its atexit
// destructor 0x142b7ed50.
SettingT<GameSettingCollection> fCombatChargingChargePastRunRangeMult("fCombatChargingChargePastRunRangeMult", 2.0f);
}   // namespace f4m_1429f2d60

// @f4 0x1429f2dd0
namespace f4m_1429f2dd0 {
// src: PC_PDB_2019 0x1429f2dd0: fCombatChargingChargePastSprintRangeMult. One definition, two functions: its dynamic initializer 0x1429f2dd0 and its atexit
// destructor 0x142b7ed90.
SettingT<GameSettingCollection> fCombatChargingChargePastSprintRangeMult("fCombatChargingChargePastSprintRangeMult", 3.0f);
}   // namespace f4m_1429f2dd0

// @f4 0x1429f2e40
namespace f4m_1429f2e40 {
// src: PC_PDB_2019 0x1429f2e40: fCombatChargingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429f2e40 and its atexit
// destructor 0x142b7edd0.
SettingT<GameSettingCollection> fCombatChargingDirectionDistanceMult("fCombatChargingDirectionDistanceMult", 0.2f);
}   // namespace f4m_1429f2e40

// @f4 0x1429f2eb0
namespace f4m_1429f2eb0 {
// src: PC_PDB_2019 0x1429f2eb0: fCombatChargingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2eb0 and its atexit
// destructor 0x142b7ee10.
SettingT<GameSettingCollection> fCombatChargingDirectionGoalAngleOffset("fCombatChargingDirectionGoalAngleOffset", 15.0f);
}   // namespace f4m_1429f2eb0

// @f4 0x1429f2f20
namespace f4m_1429f2f20 {
// src: PC_PDB_2019 0x1429f2f20: fCombatChargingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2f20 and its atexit
// destructor 0x142b7ee50.
SettingT<GameSettingCollection> fCombatChargingDirectionOffsetCostMult("fCombatChargingDirectionOffsetCostMult", 5.0f);
}   // namespace f4m_1429f2f20

// @f4 0x1429f2f90
namespace f4m_1429f2f90 {
// src: PC_PDB_2019 0x1429f2f90: fCombatChargingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2f90 and its atexit
// destructor 0x142b7ee90.
SettingT<GameSettingCollection> fCombatChargingDirectionRotateAngleOffset("fCombatChargingDirectionRotateAngleOffset", 15.0f);
}   // namespace f4m_1429f2f90
