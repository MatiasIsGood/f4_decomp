// src/f4staging/f4blk_1429e0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ed030
namespace f4m_1429ed030 {
// src: PC_PDB_2019 0x1429ed030: fCombatAcquireObjectUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ed030 and its atexit
// destructor 0x142b7b810.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMax("fCombatAcquireObjectUnarmedDistanceMax", 2048.0f);
}   // namespace f4m_1429ed030

// @f4 0x1429ed0a0
namespace f4m_1429ed0a0 {
// src: PC_PDB_2019 0x1429ed0a0: fCombatAcquireObjectUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ed0a0 and its atexit
// destructor 0x142b7b850.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMin("fCombatAcquireObjectUnarmedDistanceMin", 256.0f);
}   // namespace f4m_1429ed0a0

// @f4 0x1429ed110
namespace f4m_1429ed110 {
// src: PC_PDB_2019 0x1429ed110: fCombatAcquireOptimalRangeAvoidTargetDistance. One definition, two functions: its dynamic initializer 0x1429ed110 and its atexit
// destructor 0x142b7b890.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetDistance("fCombatAcquireOptimalRangeAvoidTargetDistance", 192.0f);
}   // namespace f4m_1429ed110

// @f4 0x1429ed180
namespace f4m_1429ed180 {
// src: PC_PDB_2019 0x1429ed180: fCombatAcquireOptimalRangeAvoidTargetOffset. One definition, two functions: its dynamic initializer 0x1429ed180 and its atexit
// destructor 0x142b7b8d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetOffset("fCombatAcquireOptimalRangeAvoidTargetOffset", 32.0f);
}   // namespace f4m_1429ed180

// @f4 0x1429ed1f0
namespace f4m_1429ed1f0 {
// src: PC_PDB_2019 0x1429ed1f0: fCombatAcquireOptimalRangeFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429ed1f0 and its atexit
// destructor 0x142b7b910.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeFindPartnerDistance("fCombatAcquireOptimalRangeFindPartnerDistance", 768.0f);
}   // namespace f4m_1429ed1f0

// @f4 0x1429ed260
namespace f4m_1429ed260 {
// src: PC_PDB_2019 0x1429ed260: fCombatAcquireOptimalRangeInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed260 and its atexit
// destructor 0x142b7b950.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeInitialUpdateTime("fCombatAcquireOptimalRangeInitialUpdateTime", 1.0f);
}   // namespace f4m_1429ed260

// @f4 0x1429ed2d0
namespace f4m_1429ed2d0 {
// src: PC_PDB_2019 0x1429ed2d0: fCombatAcquireOptimalRangeMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429ed2d0 and its atexit
// destructor 0x142b7b990.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeMinMovementDistance("fCombatAcquireOptimalRangeMinMovementDistance", 256.0f);
}   // namespace f4m_1429ed2d0

// @f4 0x1429ed340
namespace f4m_1429ed340 {
// src: PC_PDB_2019 0x1429ed340: fCombatAcquireOptimalRangeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed340 and its atexit
// destructor 0x142b7b9d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeUpdateTime("fCombatAcquireOptimalRangeUpdateTime", 0.5f);
}   // namespace f4m_1429ed340

// @f4 0x1429ed3b0
namespace f4m_1429ed3b0 {
// src: PC_PDB_2019 0x1429ed3b0: fCombatAcquireTargetRange. One definition, two functions: its dynamic initializer 0x1429ed3b0 and its atexit
// destructor 0x142b7ba10.
SettingT<GameSettingCollection> fCombatAcquireTargetRange("fCombatAcquireTargetRange", 128.0f);
}   // namespace f4m_1429ed3b0

// @f4 0x1429ed420
namespace f4m_1429ed420 {
// src: PC_PDB_2019 0x1429ed420: fCombatAcquireTurretFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed420 and its atexit
// destructor 0x142b7ba50.
SettingT<GameSettingCollection> fCombatAcquireTurretFindAmmoDistance("fCombatAcquireTurretFindAmmoDistance", 384.0f);
}   // namespace f4m_1429ed420

// @f4 0x1429ed490
namespace f4m_1429ed490 {
// src: PC_PDB_2019 0x1429ed490: fCombatAcquireTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x1429ed490 and its atexit
// destructor 0x142b7ba90.
SettingT<GameSettingCollection> fCombatAcquireTurretTargetAngleThreshold("fCombatAcquireTurretTargetAngleThreshold", 40.0f);
}   // namespace f4m_1429ed490

// @f4 0x1429ed500
namespace f4m_1429ed500 {
// src: PC_PDB_2019 0x1429ed500: fCombatAcquireWeaponFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed500 and its atexit
// destructor 0x142b7bad0.
SettingT<GameSettingCollection> fCombatAcquireWeaponFindAmmoDistance("fCombatAcquireWeaponFindAmmoDistance", 384.0f);
}   // namespace f4m_1429ed500

// @f4 0x1429ed570
namespace f4m_1429ed570 {
// src: PC_PDB_2019 0x1429ed570: fCombatAcquireWeaponMeleeScoreMult. One definition, two functions: its dynamic initializer 0x1429ed570 and its atexit
// destructor 0x142b7bb10.
SettingT<GameSettingCollection> fCombatAcquireWeaponMeleeScoreMult("fCombatAcquireWeaponMeleeScoreMult", 0.5f);
}   // namespace f4m_1429ed570

// @f4 0x1429ed5e0
namespace f4m_1429ed5e0 {
// src: PC_PDB_2019 0x1429ed5e0: fCombatActiveOptimalRangeMaxRangeOffset. One definition, two functions: its dynamic initializer 0x1429ed5e0 and its atexit
// destructor 0x142b7bb50.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeMaxRangeOffset("fCombatActiveOptimalRangeMaxRangeOffset", 128.0f);
}   // namespace f4m_1429ed5e0

// @f4 0x1429ed650
namespace f4m_1429ed650 {
// src: PC_PDB_2019 0x1429ed650: fCombatActiveOptimalRangeTargetHeightMult. One definition, two functions: its dynamic initializer 0x1429ed650 and its atexit
// destructor 0x142b7bb90.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeTargetHeightMult("fCombatActiveOptimalRangeTargetHeightMult", 2.0f);
}   // namespace f4m_1429ed650

// @f4 0x1429ed6c0
namespace f4m_1429ed6c0 {
// src: PC_PDB_2019 0x1429ed6c0: fCombatAdjustRangeAngleChanceMax. One definition, two functions: its dynamic initializer 0x1429ed6c0 and its atexit
// destructor 0x142b7bbd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMax("fCombatAdjustRangeAngleChanceMax", 0.75f);
}   // namespace f4m_1429ed6c0

// @f4 0x1429ed730
namespace f4m_1429ed730 {
// src: PC_PDB_2019 0x1429ed730: fCombatAdjustRangeAngleChanceMin. One definition, two functions: its dynamic initializer 0x1429ed730 and its atexit
// destructor 0x142b7bc10.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMin("fCombatAdjustRangeAngleChanceMin", 0.5f);
}   // namespace f4m_1429ed730

// @f4 0x1429ed7a0
namespace f4m_1429ed7a0 {
// src: PC_PDB_2019 0x1429ed7a0: fCombatAdjustRangeAngleMax. One definition, two functions: its dynamic initializer 0x1429ed7a0 and its atexit
// destructor 0x142b7bc50.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMax("fCombatAdjustRangeAngleMax", 45.0f);
}   // namespace f4m_1429ed7a0

// @f4 0x1429ed810
namespace f4m_1429ed810 {
// src: PC_PDB_2019 0x1429ed810: fCombatAdjustRangeAngleMin. One definition, two functions: its dynamic initializer 0x1429ed810 and its atexit
// destructor 0x142b7bc90.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMin("fCombatAdjustRangeAngleMin", 30.0f);
}   // namespace f4m_1429ed810

// @f4 0x1429ed880
namespace f4m_1429ed880 {
// src: PC_PDB_2019 0x1429ed880: fCombatAdjustRangeAngleTargetAimCone. One definition, two functions: its dynamic initializer 0x1429ed880 and its atexit
// destructor 0x142b7bcd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleTargetAimCone("fCombatAdjustRangeAngleTargetAimCone", 2.5f);
}   // namespace f4m_1429ed880

// @f4 0x1429ed8f0
namespace f4m_1429ed8f0 {
// src: PC_PDB_2019 0x1429ed8f0: fCombatAdjustRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429ed8f0 and its atexit
// destructor 0x142b7bd10.
SettingT<GameSettingCollection> fCombatAdjustRangeBufferDistance("fCombatAdjustRangeBufferDistance", 64.0f);
}   // namespace f4m_1429ed8f0

// @f4 0x1429ed960
namespace f4m_1429ed960 {
// src: PC_PDB_2019 0x1429ed960: fCombatAdjustRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429ed960 and its atexit
// destructor 0x142b7bd50.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMax("fCombatAdjustRangeChanceMax", 1.0f);
}   // namespace f4m_1429ed960

// @f4 0x1429ed9d0
namespace f4m_1429ed9d0 {
// src: PC_PDB_2019 0x1429ed9d0: fCombatAdjustRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429ed9d0 and its atexit
// destructor 0x142b7bd90.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMin("fCombatAdjustRangeChanceMin", 0.0f);
}   // namespace f4m_1429ed9d0

// @f4 0x1429eda40
namespace f4m_1429eda40 {
// src: PC_PDB_2019 0x1429eda40: fCombatAdjustRangeCrouchChance. One definition, two functions: its dynamic initializer 0x1429eda40 and its atexit
// destructor 0x142b7bdd0.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchChance("fCombatAdjustRangeCrouchChance", 0.75f);
}   // namespace f4m_1429eda40

// @f4 0x1429edab0
namespace f4m_1429edab0 {
// src: PC_PDB_2019 0x1429edab0: fCombatAdjustRangeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x1429edab0 and its atexit
// destructor 0x142b7be10.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchDistanceMax("fCombatAdjustRangeCrouchDistanceMax", 192.0f);
}   // namespace f4m_1429edab0

// @f4 0x1429edb20
namespace f4m_1429edb20 {
// src: PC_PDB_2019 0x1429edb20: fCombatAdjustRangeDelayTimeMax. One definition, two functions: its dynamic initializer 0x1429edb20 and its atexit
// destructor 0x142b7be50.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMax("fCombatAdjustRangeDelayTimeMax", 5.0f);
}   // namespace f4m_1429edb20

// @f4 0x1429edb90
namespace f4m_1429edb90 {
// src: PC_PDB_2019 0x1429edb90: fCombatAdjustRangeDelayTimeMin. One definition, two functions: its dynamic initializer 0x1429edb90 and its atexit
// destructor 0x142b7be90.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMin("fCombatAdjustRangeDelayTimeMin", 0.5f);
}   // namespace f4m_1429edb90

// @f4 0x1429edc00
namespace f4m_1429edc00 {
// src: PC_PDB_2019 0x1429edc00: fCombatAdjustRangeDirectionChanceMax. One definition, two functions: its dynamic initializer 0x1429edc00 and its atexit
// destructor 0x142b7bed0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMax("fCombatAdjustRangeDirectionChanceMax", 0.9f);
}   // namespace f4m_1429edc00

// @f4 0x1429edc70
namespace f4m_1429edc70 {
// src: PC_PDB_2019 0x1429edc70: fCombatAdjustRangeDirectionChanceMid. One definition, two functions: its dynamic initializer 0x1429edc70 and its atexit
// destructor 0x142b7bf10.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMid("fCombatAdjustRangeDirectionChanceMid", 0.5f);
}   // namespace f4m_1429edc70

// @f4 0x1429edce0
namespace f4m_1429edce0 {
// src: PC_PDB_2019 0x1429edce0: fCombatAdjustRangeDirectionChanceMin. One definition, two functions: its dynamic initializer 0x1429edce0 and its atexit
// destructor 0x142b7bf50.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMin("fCombatAdjustRangeDirectionChanceMin", 0.1f);
}   // namespace f4m_1429edce0

// @f4 0x1429edd50
namespace f4m_1429edd50 {
// src: PC_PDB_2019 0x1429edd50: fCombatAdjustRangeDirectionDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429edd50 and its atexit
// destructor 0x142b7bf90.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMax("fCombatAdjustRangeDirectionDistanceMultMax", 0.75f);
}   // namespace f4m_1429edd50

// @f4 0x1429eddc0
namespace f4m_1429eddc0 {
// src: PC_PDB_2019 0x1429eddc0: fCombatAdjustRangeDirectionDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429eddc0 and its atexit
// destructor 0x142b7bfd0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMin("fCombatAdjustRangeDirectionDistanceMultMin", 0.25f);
}   // namespace f4m_1429eddc0

// @f4 0x1429ede30
namespace f4m_1429ede30 {
// src: PC_PDB_2019 0x1429ede30: fCombatAdjustRangeDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429ede30 and its atexit
// destructor 0x142b7c010.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMax("fCombatAdjustRangeDistanceMultMax", 8.0f);
}   // namespace f4m_1429ede30

// @f4 0x1429edea0
namespace f4m_1429edea0 {
// src: PC_PDB_2019 0x1429edea0: fCombatAdjustRangeDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429edea0 and its atexit
// destructor 0x142b7c050.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMin("fCombatAdjustRangeDistanceMultMin", 4.0f);
}   // namespace f4m_1429edea0

// @f4 0x1429edf10
namespace f4m_1429edf10 {
// src: PC_PDB_2019 0x1429edf10: fCombatAdjustRangeShuffleChance. One definition, two functions: its dynamic initializer 0x1429edf10 and its atexit
// destructor 0x142b7c090.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleChance("fCombatAdjustRangeShuffleChance", 1.0f);
}   // namespace f4m_1429edf10

// @f4 0x1429edf80
namespace f4m_1429edf80 {
// src: PC_PDB_2019 0x1429edf80: fCombatAdjustRangeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x1429edf80 and its atexit
// destructor 0x142b7c0d0.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceMult("fCombatAdjustRangeShuffleDistanceMult", 0.67f);
}   // namespace f4m_1429edf80

// @f4 0x1429edff0
namespace f4m_1429edff0 {
// src: PC_PDB_2019 0x1429edff0: fCombatAdjustRangeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x1429edff0 and its atexit
// destructor 0x142b7c110.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceOffset("fCombatAdjustRangeShuffleDistanceOffset", 192.0f);
}   // namespace f4m_1429edff0
