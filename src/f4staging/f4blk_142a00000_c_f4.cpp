// src/f4staging/f4blk_142a00000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0c050
namespace f4m_142a0c050 {
// src: PC_PDB_2019 0x142a0c050: fCombatRangedTargetCloseDistanceMax. One definition, two functions: its dynamic initializer 0x142a0c050 and its atexit
// destructor 0x142b8d390.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMax("fCombatRangedTargetCloseDistanceMax", 512.0f);
}   // namespace f4m_142a0c050

// @f4 0x142a0c0c0
namespace f4m_142a0c0c0 {
// src: PC_PDB_2019 0x142a0c0c0: fCombatRangedTargetCloseDistanceMin. One definition, two functions: its dynamic initializer 0x142a0c0c0 and its atexit
// destructor 0x142b8d3d0.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMin("fCombatRangedTargetCloseDistanceMin", 256.0f);
}   // namespace f4m_142a0c0c0

// @f4 0x142a0c130
namespace f4m_142a0c130 {
// src: PC_PDB_2019 0x142a0c130: fCombatRangedTargetCloseOffsensiveMult. One definition, two functions: its dynamic initializer 0x142a0c130 and its atexit
// destructor 0x142b8d410.
SettingT<GameSettingCollection> fCombatRangedTargetCloseOffsensiveMult("fCombatRangedTargetCloseOffsensiveMult", 1.0f);
}   // namespace f4m_142a0c130

// @f4 0x142a0c210
namespace f4m_142a0c210 {
// src: PC_PDB_2019 0x142a0c210: fCombatRangedThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a0c210 and its atexit
// destructor 0x142b8d490.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMin("fCombatRangedThrowChanceMin", 0.0f);
}   // namespace f4m_142a0c210

// @f4 0x142a0c280
namespace f4m_142a0c280 {
// src: PC_PDB_2019 0x142a0c280: fCombatRangedThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a0c280 and its atexit
// destructor 0x142b8d4d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultInitial("fCombatRangedThrowChanceMultInitial", 8.0f);
}   // namespace f4m_142a0c280

// @f4 0x142a0c2f0
namespace f4m_142a0c2f0 {
// src: PC_PDB_2019 0x142a0c2f0: fCombatRangedThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a0c2f0 and its atexit
// destructor 0x142b8d510.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultLimited("fCombatRangedThrowChanceMultLimited", 0.5f);
}   // namespace f4m_142a0c2f0

// @f4 0x142a0c360
namespace f4m_142a0c360 {
// src: PC_PDB_2019 0x142a0c360: fCombatRangedThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a0c360 and its atexit
// destructor 0x142b8d550.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMax("fCombatRangedThrowChanceMultMax", 10.0f);
}   // namespace f4m_142a0c360

// @f4 0x142a0c3d0
namespace f4m_142a0c3d0 {
// src: PC_PDB_2019 0x142a0c3d0: fCombatRangedThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a0c3d0 and its atexit
// destructor 0x142b8d590.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMin("fCombatRangedThrowChanceMultMin", 1.0f);
}   // namespace f4m_142a0c3d0

// @f4 0x142a0c440
namespace f4m_142a0c440 {
// src: PC_PDB_2019 0x142a0c440: fCombatRangedThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a0c440 and its atexit
// destructor 0x142b8d5d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMax("fCombatRangedThrowChanceMultTimeMax", 15.0f);
}   // namespace f4m_142a0c440

// @f4 0x142a0c4b0
namespace f4m_142a0c4b0 {
// src: PC_PDB_2019 0x142a0c4b0: fCombatRangedThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a0c4b0 and its atexit
// destructor 0x142b8d610.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMin("fCombatRangedThrowChanceMultTimeMin", 2.5f);
}   // namespace f4m_142a0c4b0

// @f4 0x142a0c520
namespace f4m_142a0c520 {
// src: PC_PDB_2019 0x142a0c520: fCombatRangedThrowDelay. One definition, two functions: its dynamic initializer 0x142a0c520 and its atexit
// destructor 0x142b8d650.
SettingT<GameSettingCollection> fCombatRangedThrowDelay("fCombatRangedThrowDelay", 5.0f);
}   // namespace f4m_142a0c520

// @f4 0x142a0c590
namespace f4m_142a0c590 {
// src: PC_PDB_2019 0x142a0c590: fCombatRangedThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a0c590 and its atexit
// destructor 0x142b8d690.
SettingT<GameSettingCollection> fCombatRangedThrowMinimumRange("fCombatRangedThrowMinimumRange", 384.0f);
}   // namespace f4m_142a0c590

// @f4 0x142a0c600
namespace f4m_142a0c600 {
// src: PC_PDB_2019 0x142a0c600: fCombatRangedThrowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0c600 and its atexit
// destructor 0x142b8d6d0.
SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc("fCombatRangedThrowProjectileFiringArc", 90.0f);
}   // namespace f4m_142a0c600

// @f4 0x142a0c670
namespace f4m_142a0c670 {
// src: PC_PDB_2019 0x142a0c670: fCombatRangedThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a0c670 and its atexit
// destructor 0x142b8d710.
SettingT<GameSettingCollection> fCombatRangedThrowUnreachableDelay("fCombatRangedThrowUnreachableDelay", 2.5f);
}   // namespace f4m_142a0c670

// @f4 0x142a0c6e0
namespace f4m_142a0c6e0 {
// src: PC_PDB_2019 0x142a0c6e0: fCombatRestoreHealthPercentMax. One definition, two functions: its dynamic initializer 0x142a0c6e0 and its atexit
// destructor 0x142b8d750.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMax("fCombatRestoreHealthPercentMax", 0.5f);
}   // namespace f4m_142a0c6e0

// @f4 0x142a0c750
namespace f4m_142a0c750 {
// src: PC_PDB_2019 0x142a0c750: fCombatRestoreHealthPercentMin. One definition, two functions: its dynamic initializer 0x142a0c750 and its atexit
// destructor 0x142b8d790.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMin("fCombatRestoreHealthPercentMin", 0.0f);
}   // namespace f4m_142a0c750

// @f4 0x142a0c7c0
namespace f4m_142a0c7c0 {
// src: PC_PDB_2019 0x142a0c7c0: fCombatRestoreHealthRestrictTime. One definition, two functions: its dynamic initializer 0x142a0c7c0 and its atexit
// destructor 0x142b8d7d0.
SettingT<GameSettingCollection> fCombatRestoreHealthRestrictTime("fCombatRestoreHealthRestrictTime", 15.0f);
}   // namespace f4m_142a0c7c0

// @f4 0x142a0c830
namespace f4m_142a0c830 {
// src: PC_PDB_2019 0x142a0c830: fCombatRestoreStopCastThreshold. One definition, two functions: its dynamic initializer 0x142a0c830 and its atexit
// destructor 0x142b8d810.
SettingT<GameSettingCollection> fCombatRestoreStopCastThreshold("fCombatRestoreStopCastThreshold", 0.25f);
}   // namespace f4m_142a0c830

// @f4 0x142a0c8a0
namespace f4m_142a0c8a0 {
// src: PC_PDB_2019 0x142a0c8a0: fCombatRetargetAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0c8a0 and its atexit
// destructor 0x142b8d850.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMax("fCombatRetargetAttackChanceMax", 1.0f);
}   // namespace f4m_142a0c8a0

// @f4 0x142a0c910
namespace f4m_142a0c910 {
// src: PC_PDB_2019 0x142a0c910: fCombatRetargetAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0c910 and its atexit
// destructor 0x142b8d890.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMin("fCombatRetargetAttackChanceMin", 0.025f);
}   // namespace f4m_142a0c910

// @f4 0x142a0c980
namespace f4m_142a0c980 {
// src: PC_PDB_2019 0x142a0c980: fCombatReturnToCombatAreaRetryTime. One definition, two functions: its dynamic initializer 0x142a0c980 and its atexit
// destructor 0x142b8d8d0.
SettingT<GameSettingCollection> fCombatReturnToCombatAreaRetryTime("fCombatReturnToCombatAreaRetryTime", 1.0f);
}   // namespace f4m_142a0c980

// @f4 0x142a0c9f0
namespace f4m_142a0c9f0 {
// src: PC_PDB_2019 0x142a0c9f0: fCombatSearchAreaUpdateTime. One definition, two functions: its dynamic initializer 0x142a0c9f0 and its atexit
// destructor 0x142b8d910.
SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime("fCombatSearchAreaUpdateTime", 5.0f);
}   // namespace f4m_142a0c9f0

// @f4 0x142a0ca60
namespace f4m_142a0ca60 {
// src: PC_PDB_2019 0x142a0ca60: fCombatSearchCenterRadius. One definition, two functions: its dynamic initializer 0x142a0ca60 and its atexit
// destructor 0x142b8d950.
SettingT<GameSettingCollection> fCombatSearchCenterRadius("fCombatSearchCenterRadius", 128.0f);
}   // namespace f4m_142a0ca60

// @f4 0x142a0cad0
namespace f4m_142a0cad0 {
// src: PC_PDB_2019 0x142a0cad0: fCombatSearchCheckDestinationCoverDistance. One definition, two functions: its dynamic initializer 0x142a0cad0 and its atexit
// destructor 0x142b8d990.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationCoverDistance("fCombatSearchCheckDestinationCoverDistance", 512.0f);
}   // namespace f4m_142a0cad0

// @f4 0x142a0cd00
namespace f4m_142a0cd00 {
// src: PC_PDB_2019 0x142a0cd00: fCombatSearchCheckInterruptDelayTime. One definition, two functions: its dynamic initializer 0x142a0cd00 and its atexit
// destructor 0x142b8dad0.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptDelayTime("fCombatSearchCheckInterruptDelayTime", 0.5f);
}   // namespace f4m_142a0cd00

// @f4 0x142a0cd70
namespace f4m_142a0cd70 {
// src: PC_PDB_2019 0x142a0cd70: fCombatSearchCheckInterruptInitialTime. One definition, two functions: its dynamic initializer 0x142a0cd70 and its atexit
// destructor 0x142b8db10.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptInitialTime("fCombatSearchCheckInterruptInitialTime", 1.5f);
}   // namespace f4m_142a0cd70

// @f4 0x142a0ce50
namespace f4m_142a0ce50 {
// src: PC_PDB_2019 0x142a0ce50: fCombatSearchDoorDistance. One definition, two functions: its dynamic initializer 0x142a0ce50 and its atexit
// destructor 0x142b8db90.
SettingT<GameSettingCollection> fCombatSearchDoorDistance("fCombatSearchDoorDistance", 384.0f);
}   // namespace f4m_142a0ce50

// @f4 0x142a0cec0
namespace f4m_142a0cec0 {
// src: PC_PDB_2019 0x142a0cec0: fCombatSearchDoorDistanceLow. One definition, two functions: its dynamic initializer 0x142a0cec0 and its atexit
// destructor 0x142b8dbd0.
SettingT<GameSettingCollection> fCombatSearchDoorDistanceLow("fCombatSearchDoorDistanceLow", 4096.0f);
}   // namespace f4m_142a0cec0

// @f4 0x142a0cf30
namespace f4m_142a0cf30 {
// src: PC_PDB_2019 0x142a0cf30: fCombatSearchDoorSearchDistance. One definition, two functions: its dynamic initializer 0x142a0cf30 and its atexit
// destructor 0x142b8dc10.
SettingT<GameSettingCollection> fCombatSearchDoorSearchDistance("fCombatSearchDoorSearchDistance", 1024.0f);
}   // namespace f4m_142a0cf30

// @f4 0x142a0cfa0
namespace f4m_142a0cfa0 {
// src: PC_PDB_2019 0x142a0cfa0: fCombatSearchDoorSearchRadius. One definition, two functions: its dynamic initializer 0x142a0cfa0 and its atexit
// destructor 0x142b8dc50.
SettingT<GameSettingCollection> fCombatSearchDoorSearchRadius("fCombatSearchDoorSearchRadius", 512.0f);
}   // namespace f4m_142a0cfa0
