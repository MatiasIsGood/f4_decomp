// src/f4staging/f4blk_1429f0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fc060
namespace f4m_1429fc060 {
// src: PC_PDB_2019 0x1429fc060: fCombatCrouchDelayTime. One definition, two functions: its dynamic initializer 0x1429fc060 and its atexit
// destructor 0x142b84150.
SettingT<GameSettingCollection> fCombatCrouchDelayTime("fCombatCrouchDelayTime", 5.0f);
}   // namespace f4m_1429fc060

// @f4 0x1429fc0d0
namespace f4m_1429fc0d0 {
// src: PC_PDB_2019 0x1429fc0d0: fCombatCrouchMinTargetDistance. One definition, two functions: its dynamic initializer 0x1429fc0d0 and its atexit
// destructor 0x142b84190.
SettingT<GameSettingCollection> fCombatCrouchMinTargetDistance("fCombatCrouchMinTargetDistance", 256.0f);
}   // namespace f4m_1429fc0d0

// @f4 0x1429fc140
namespace f4m_1429fc140 {
// src: PC_PDB_2019 0x1429fc140: fCombatCrouchSneakBonus. One definition, two functions: its dynamic initializer 0x1429fc140 and its atexit
// destructor 0x142b841d0.
SettingT<GameSettingCollection> fCombatCrouchSneakBonus("fCombatCrouchSneakBonus", 2.0f);
}   // namespace f4m_1429fc140

// @f4 0x1429fc1b0
namespace f4m_1429fc1b0 {
// src: PC_PDB_2019 0x1429fc1b0: fCombatCrouchTimeMax. One definition, two functions: its dynamic initializer 0x1429fc1b0 and its atexit
// destructor 0x142b84210.
SettingT<GameSettingCollection> fCombatCrouchTimeMax("fCombatCrouchTimeMax", 6.0f);
}   // namespace f4m_1429fc1b0

// @f4 0x1429fc290
namespace f4m_1429fc290 {
// src: PC_PDB_2019 0x1429fc290: fCombatDetectionAttackDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc290 and its atexit
// destructor 0x142b84290.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold("fCombatDetectionAttackDuplicateDistanceThreshold", 192.0f);
}   // namespace f4m_1429fc290

// @f4 0x1429fc370
namespace f4m_1429fc370 {
// src: PC_PDB_2019 0x1429fc370: fCombatDetectionAttackLocationConfirmedOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc370 and its atexit
// destructor 0x142b84310.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMax("fCombatDetectionAttackLocationConfirmedOffsetMax", 64.0f);
}   // namespace f4m_1429fc370

// @f4 0x1429fc3e0
namespace f4m_1429fc3e0 {
// src: PC_PDB_2019 0x1429fc3e0: fCombatDetectionAttackLocationConfirmedOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc3e0 and its atexit
// destructor 0x142b84350.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMin("fCombatDetectionAttackLocationConfirmedOffsetMin", 16.0f);
}   // namespace f4m_1429fc3e0

// @f4 0x1429fc450
namespace f4m_1429fc450 {
// src: PC_PDB_2019 0x1429fc450: fCombatDetectionAttackLocationSoundOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc450 and its atexit
// destructor 0x142b84390.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMax("fCombatDetectionAttackLocationSoundOffsetMax", 192.0f);
}   // namespace f4m_1429fc450

// @f4 0x1429fc4c0
namespace f4m_1429fc4c0 {
// src: PC_PDB_2019 0x1429fc4c0: fCombatDetectionAttackLocationSoundOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc4c0 and its atexit
// destructor 0x142b843d0.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMin("fCombatDetectionAttackLocationSoundOffsetMin", 96.0f);
}   // namespace f4m_1429fc4c0

// @f4 0x1429fc530
namespace f4m_1429fc530 {
// src: PC_PDB_2019 0x1429fc530: fCombatDetectionAttackLocationVisualOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc530 and its atexit
// destructor 0x142b84410.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMax("fCombatDetectionAttackLocationVisualOffsetMax", 128.0f);
}   // namespace f4m_1429fc530

// @f4 0x1429fc5a0
namespace f4m_1429fc5a0 {
// src: PC_PDB_2019 0x1429fc5a0: fCombatDetectionAttackLocationVisualOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc5a0 and its atexit
// destructor 0x142b84450.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMin("fCombatDetectionAttackLocationVisualOffsetMin", 64.0f);
}   // namespace f4m_1429fc5a0

// @f4 0x1429fc610
namespace f4m_1429fc610 {
// src: PC_PDB_2019 0x1429fc610: fCombatDetectionConfirmedAttackTime. One definition, two functions: its dynamic initializer 0x1429fc610 and its atexit
// destructor 0x142b84490.
SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime("fCombatDetectionConfirmedAttackTime", 3.0f);
}   // namespace f4m_1429fc610

// @f4 0x1429fc680
namespace f4m_1429fc680 {
// src: PC_PDB_2019 0x1429fc680: fCombatDetectionEventDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc680 and its atexit
// destructor 0x142b844d0.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold("fCombatDetectionEventDuplicateDistanceThreshold", 64.0f);
}   // namespace f4m_1429fc680

// @f4 0x1429fc6f0
namespace f4m_1429fc6f0 {
// src: PC_PDB_2019 0x1429fc6f0: fCombatDetectionEventDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc6f0 and its atexit
// destructor 0x142b84510.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold("fCombatDetectionEventDuplicateTimeThreshold", 3.0f);
}   // namespace f4m_1429fc6f0

// @f4 0x1429fc760
namespace f4m_1429fc760 {
// src: PC_PDB_2019 0x1429fc760: fCombatDetectionFleeingLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fc760 and its atexit
// destructor 0x142b84550.
SettingT<GameSettingCollection> fCombatDetectionFleeingLostRemoveTime("fCombatDetectionFleeingLostRemoveTime", 30.0f);
}   // namespace f4m_1429fc760

// @f4 0x1429fc7d0
namespace f4m_1429fc7d0 {
// src: PC_PDB_2019 0x1429fc7d0: fCombatDetectionKnownDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fc7d0 and its atexit
// destructor 0x142b84590.
SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit("fCombatDetectionKnownDistanceLimit", 768.0f);
}   // namespace f4m_1429fc7d0

// @f4 0x1429fc840
namespace f4m_1429fc840 {
// src: PC_PDB_2019 0x1429fc840: fCombatDetectionKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fc840 and its atexit
// destructor 0x142b845d0.
SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit("fCombatDetectionKnownTimeLimit", 10.0f);
}   // namespace f4m_1429fc840

// @f4 0x1429fc8b0
namespace f4m_1429fc8b0 {
// src: PC_PDB_2019 0x1429fc8b0: fCombatDetectionLostCheckKnownDistance. One definition, two functions: its dynamic initializer 0x1429fc8b0 and its atexit
// destructor 0x142b84610.
SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance("fCombatDetectionLostCheckKnownDistance", 256.0f);
}   // namespace f4m_1429fc8b0

// @f4 0x1429fc920
namespace f4m_1429fc920 {
// src: PC_PDB_2019 0x1429fc920: fCombatDetectionLostRemoveDistance. One definition, two functions: its dynamic initializer 0x1429fc920 and its atexit
// destructor 0x142b84650.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistance("fCombatDetectionLostRemoveDistance", 4096.0f);
}   // namespace f4m_1429fc920

// @f4 0x1429fc990
namespace f4m_1429fc990 {
// src: PC_PDB_2019 0x1429fc990: fCombatDetectionLostRemoveDistanceTime. One definition, two functions: its dynamic initializer 0x1429fc990 and its atexit
// destructor 0x142b84690.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistanceTime("fCombatDetectionLostRemoveDistanceTime", 60.0f);
}   // namespace f4m_1429fc990

// @f4 0x1429fca00
namespace f4m_1429fca00 {
// src: PC_PDB_2019 0x1429fca00: fCombatDetectionLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fca00 and its atexit
// destructor 0x142b846d0.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveTime("fCombatDetectionLostRemoveTime", 30.0f);
}   // namespace f4m_1429fca00

// @f4 0x1429fca70
namespace f4m_1429fca70 {
// src: PC_PDB_2019 0x1429fca70: fCombatDetectionLostTimeLimit. One definition, two functions: its dynamic initializer 0x1429fca70 and its atexit
// destructor 0x142b84710.
SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit("fCombatDetectionLostTimeLimit", 10.0f);
}   // namespace f4m_1429fca70

// @f4 0x1429fcae0
namespace f4m_1429fcae0 {
// src: PC_PDB_2019 0x1429fcae0: fCombatDetectionLowDetectionDistance. One definition, two functions: its dynamic initializer 0x1429fcae0 and its atexit
// destructor 0x142b84750.
SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance("fCombatDetectionLowDetectionDistance", 4096.0f);
}   // namespace f4m_1429fcae0

// @f4 0x1429fcb50
namespace f4m_1429fcb50 {
// src: PC_PDB_2019 0x1429fcb50: fCombatDetectionLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcb50 and its atexit
// destructor 0x142b84790.
SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance("fCombatDetectionLowPriorityDistance", 2048.0f);
}   // namespace f4m_1429fcb50

// @f4 0x1429fcbc0
namespace f4m_1429fcbc0 {
// src: PC_PDB_2019 0x1429fcbc0: fCombatDetectionRangeMax. One definition, two functions: its dynamic initializer 0x1429fcbc0 and its atexit
// destructor 0x142b847d0.
SettingT<GameSettingCollection> fCombatDetectionRangeMax("fCombatDetectionRangeMax", 8192.0f);
}   // namespace f4m_1429fcbc0

// @f4 0x1429fcc30
namespace f4m_1429fcc30 {
// src: PC_PDB_2019 0x1429fcc30: fCombatDetectionRangeOffset. One definition, two functions: its dynamic initializer 0x1429fcc30 and its atexit
// destructor 0x142b84810.
SettingT<GameSettingCollection> fCombatDetectionRangeOffset("fCombatDetectionRangeOffset", 96.0f);
}   // namespace f4m_1429fcc30

// @f4 0x1429fcca0
namespace f4m_1429fcca0 {
// src: PC_PDB_2019 0x1429fcca0: fCombatDetectionSuspectedAttackTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcca0 and its atexit
// destructor 0x142b84850.
SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit("fCombatDetectionSuspectedAttackTimeLimit", 15.0f);
}   // namespace f4m_1429fcca0

// @f4 0x1429fcd10
namespace f4m_1429fcd10 {
// src: PC_PDB_2019 0x1429fcd10: fCombatDetectionSuspectedDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fcd10 and its atexit
// destructor 0x142b84890.
SettingT<GameSettingCollection> fCombatDetectionSuspectedDistanceLimit("fCombatDetectionSuspectedDistanceLimit", 192.0f);
}   // namespace f4m_1429fcd10

// @f4 0x1429fcd80
namespace f4m_1429fcd80 {
// src: PC_PDB_2019 0x1429fcd80: fCombatDetectionSuspectedKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcd80 and its atexit
// destructor 0x142b848d0.
SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit("fCombatDetectionSuspectedKnownTimeLimit", 5.0f);
}   // namespace f4m_1429fcd80

// @f4 0x1429fcdf0
namespace f4m_1429fcdf0 {
// src: PC_PDB_2019 0x1429fcdf0: fCombatDetectionVeryLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcdf0 and its atexit
// destructor 0x142b84910.
SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance("fCombatDetectionVeryLowPriorityDistance", 4096.0f);
}   // namespace f4m_1429fcdf0

// @f4 0x1429fce60
namespace f4m_1429fce60 {
// src: PC_PDB_2019 0x1429fce60: fCombatDiveBombChanceMax. One definition, two functions: its dynamic initializer 0x1429fce60 and its atexit
// destructor 0x142b84950.
SettingT<GameSettingCollection> fCombatDiveBombChanceMax("fCombatDiveBombChanceMax", 1.0f);
}   // namespace f4m_1429fce60

// @f4 0x1429fced0
namespace f4m_1429fced0 {
// src: PC_PDB_2019 0x1429fced0: fCombatDiveBombChanceMin. One definition, two functions: its dynamic initializer 0x1429fced0 and its atexit
// destructor 0x142b84990.
SettingT<GameSettingCollection> fCombatDiveBombChanceMin("fCombatDiveBombChanceMin", 0.0f);
}   // namespace f4m_1429fced0

// @f4 0x1429fcf40
namespace f4m_1429fcf40 {
// src: PC_PDB_2019 0x1429fcf40: fCombatDiveBombOffsetPercent. One definition, two functions: its dynamic initializer 0x1429fcf40 and its atexit
// destructor 0x142b849d0.
SettingT<GameSettingCollection> fCombatDiveBombOffsetPercent("fCombatDiveBombOffsetPercent", 0.1f);
}   // namespace f4m_1429fcf40

// @f4 0x1429fcfb0
namespace f4m_1429fcfb0 {
// src: PC_PDB_2019 0x1429fcfb0: fCombatDiveBombSlowDownDistance. One definition, two functions: its dynamic initializer 0x1429fcfb0 and its atexit
// destructor 0x142b84a10.
SettingT<GameSettingCollection> fCombatDiveBombSlowDownDistance("fCombatDiveBombSlowDownDistance", 4096.0f);
}   // namespace f4m_1429fcfb0
