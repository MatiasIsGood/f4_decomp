// src/f4staging/f4blk_142b80000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b84010
namespace f4m_142b84010 {
// src: PC_PDB_2019 0x1429fbe30: fCombatCoveredPathUpdateStartDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbe30 and its atexit
// destructor 0x142b84010.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateStartDistanceThreshold("fCombatCoveredPathUpdateStartDistanceThreshold", 32.0f);
}   // namespace f4m_142b84010

// @f4 0x142b84050
namespace f4m_142b84050 {
// src: PC_PDB_2019 0x1429fbea0: fCombatCoveredPathUpdateTime. One definition, two functions: its dynamic initializer 0x1429fbea0 and its atexit
// destructor 0x142b84050.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateTime("fCombatCoveredPathUpdateTime", 0.25f);
}   // namespace f4m_142b84050

// @f4 0x142b84090
namespace f4m_142b84090 {
// src: PC_PDB_2019 0x1429fbf10: fCombatCoveredPathWaitTime. One definition, two functions: its dynamic initializer 0x1429fbf10 and its atexit
// destructor 0x142b84090.
SettingT<GameSettingCollection> fCombatCoveredPathWaitTime("fCombatCoveredPathWaitTime", 1.0f);
}   // namespace f4m_142b84090

// @f4 0x142b840d0
namespace f4m_142b840d0 {
// src: PC_PDB_2019 0x1429fbf80: fCombatCrouchChanceMax. One definition, two functions: its dynamic initializer 0x1429fbf80 and its atexit
// destructor 0x142b840d0.
SettingT<GameSettingCollection> fCombatCrouchChanceMax("fCombatCrouchChanceMax", 1.0f);
}   // namespace f4m_142b840d0

// @f4 0x142b84110
namespace f4m_142b84110 {
// src: PC_PDB_2019 0x1429fbff0: fCombatCrouchChanceMin. One definition, two functions: its dynamic initializer 0x1429fbff0 and its atexit
// destructor 0x142b84110.
SettingT<GameSettingCollection> fCombatCrouchChanceMin("fCombatCrouchChanceMin", 0.0f);
}   // namespace f4m_142b84110

// @f4 0x142b84150
namespace f4m_142b84150 {
// src: PC_PDB_2019 0x1429fc060: fCombatCrouchDelayTime. One definition, two functions: its dynamic initializer 0x1429fc060 and its atexit
// destructor 0x142b84150.
SettingT<GameSettingCollection> fCombatCrouchDelayTime("fCombatCrouchDelayTime", 5.0f);
}   // namespace f4m_142b84150

// @f4 0x142b84190
namespace f4m_142b84190 {
// src: PC_PDB_2019 0x1429fc0d0: fCombatCrouchMinTargetDistance. One definition, two functions: its dynamic initializer 0x1429fc0d0 and its atexit
// destructor 0x142b84190.
SettingT<GameSettingCollection> fCombatCrouchMinTargetDistance("fCombatCrouchMinTargetDistance", 256.0f);
}   // namespace f4m_142b84190

// @f4 0x142b841d0
namespace f4m_142b841d0 {
// src: PC_PDB_2019 0x1429fc140: fCombatCrouchSneakBonus. One definition, two functions: its dynamic initializer 0x1429fc140 and its atexit
// destructor 0x142b841d0.
SettingT<GameSettingCollection> fCombatCrouchSneakBonus("fCombatCrouchSneakBonus", 2.0f);
}   // namespace f4m_142b841d0

// @f4 0x142b84210
namespace f4m_142b84210 {
// src: PC_PDB_2019 0x1429fc1b0: fCombatCrouchTimeMax. One definition, two functions: its dynamic initializer 0x1429fc1b0 and its atexit
// destructor 0x142b84210.
SettingT<GameSettingCollection> fCombatCrouchTimeMax("fCombatCrouchTimeMax", 6.0f);
}   // namespace f4m_142b84210

// @f4 0x142b84250
namespace f4m_142b84250 {
// src: PC_PDB_2019 0x1429fc220: fCombatCrouchTimeMin. One definition, two functions: its dynamic initializer 0x1429fc220 and its atexit
// destructor 0x142b84250.
SettingT<GameSettingCollection> fCombatCrouchTimeMin("fCombatCrouchTimeMin", 3.0f);
}   // namespace f4m_142b84250

// @f4 0x142b84290
namespace f4m_142b84290 {
// src: PC_PDB_2019 0x1429fc290: fCombatDetectionAttackDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc290 and its atexit
// destructor 0x142b84290.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold("fCombatDetectionAttackDuplicateDistanceThreshold", 192.0f);
}   // namespace f4m_142b84290

// @f4 0x142b842d0
namespace f4m_142b842d0 {
// src: PC_PDB_2019 0x1429fc300: fCombatDetectionAttackDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc300 and its atexit
// destructor 0x142b842d0.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateTimeThreshold("fCombatDetectionAttackDuplicateTimeThreshold", 1.0f);
}   // namespace f4m_142b842d0

// @f4 0x142b84310
namespace f4m_142b84310 {
// src: PC_PDB_2019 0x1429fc370: fCombatDetectionAttackLocationConfirmedOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc370 and its atexit
// destructor 0x142b84310.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMax("fCombatDetectionAttackLocationConfirmedOffsetMax", 64.0f);
}   // namespace f4m_142b84310

// @f4 0x142b84350
namespace f4m_142b84350 {
// src: PC_PDB_2019 0x1429fc3e0: fCombatDetectionAttackLocationConfirmedOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc3e0 and its atexit
// destructor 0x142b84350.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMin("fCombatDetectionAttackLocationConfirmedOffsetMin", 16.0f);
}   // namespace f4m_142b84350

// @f4 0x142b84390
namespace f4m_142b84390 {
// src: PC_PDB_2019 0x1429fc450: fCombatDetectionAttackLocationSoundOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc450 and its atexit
// destructor 0x142b84390.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMax("fCombatDetectionAttackLocationSoundOffsetMax", 192.0f);
}   // namespace f4m_142b84390

// @f4 0x142b843d0
namespace f4m_142b843d0 {
// src: PC_PDB_2019 0x1429fc4c0: fCombatDetectionAttackLocationSoundOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc4c0 and its atexit
// destructor 0x142b843d0.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMin("fCombatDetectionAttackLocationSoundOffsetMin", 96.0f);
}   // namespace f4m_142b843d0

// @f4 0x142b84410
namespace f4m_142b84410 {
// src: PC_PDB_2019 0x1429fc530: fCombatDetectionAttackLocationVisualOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc530 and its atexit
// destructor 0x142b84410.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMax("fCombatDetectionAttackLocationVisualOffsetMax", 128.0f);
}   // namespace f4m_142b84410

// @f4 0x142b84450
namespace f4m_142b84450 {
// src: PC_PDB_2019 0x1429fc5a0: fCombatDetectionAttackLocationVisualOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc5a0 and its atexit
// destructor 0x142b84450.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMin("fCombatDetectionAttackLocationVisualOffsetMin", 64.0f);
}   // namespace f4m_142b84450

// @f4 0x142b84490
namespace f4m_142b84490 {
// src: PC_PDB_2019 0x1429fc610: fCombatDetectionConfirmedAttackTime. One definition, two functions: its dynamic initializer 0x1429fc610 and its atexit
// destructor 0x142b84490.
SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime("fCombatDetectionConfirmedAttackTime", 3.0f);
}   // namespace f4m_142b84490

// @f4 0x142b844d0
namespace f4m_142b844d0 {
// src: PC_PDB_2019 0x1429fc680: fCombatDetectionEventDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc680 and its atexit
// destructor 0x142b844d0.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold("fCombatDetectionEventDuplicateDistanceThreshold", 64.0f);
}   // namespace f4m_142b844d0

// @f4 0x142b84510
namespace f4m_142b84510 {
// src: PC_PDB_2019 0x1429fc6f0: fCombatDetectionEventDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc6f0 and its atexit
// destructor 0x142b84510.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold("fCombatDetectionEventDuplicateTimeThreshold", 3.0f);
}   // namespace f4m_142b84510

// @f4 0x142b84550
namespace f4m_142b84550 {
// src: PC_PDB_2019 0x1429fc760: fCombatDetectionFleeingLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fc760 and its atexit
// destructor 0x142b84550.
SettingT<GameSettingCollection> fCombatDetectionFleeingLostRemoveTime("fCombatDetectionFleeingLostRemoveTime", 30.0f);
}   // namespace f4m_142b84550

// @f4 0x142b84590
namespace f4m_142b84590 {
// src: PC_PDB_2019 0x1429fc7d0: fCombatDetectionKnownDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fc7d0 and its atexit
// destructor 0x142b84590.
SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit("fCombatDetectionKnownDistanceLimit", 768.0f);
}   // namespace f4m_142b84590

// @f4 0x142b845d0
namespace f4m_142b845d0 {
// src: PC_PDB_2019 0x1429fc840: fCombatDetectionKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fc840 and its atexit
// destructor 0x142b845d0.
SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit("fCombatDetectionKnownTimeLimit", 10.0f);
}   // namespace f4m_142b845d0

// @f4 0x142b84610
namespace f4m_142b84610 {
// src: PC_PDB_2019 0x1429fc8b0: fCombatDetectionLostCheckKnownDistance. One definition, two functions: its dynamic initializer 0x1429fc8b0 and its atexit
// destructor 0x142b84610.
SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance("fCombatDetectionLostCheckKnownDistance", 256.0f);
}   // namespace f4m_142b84610

// @f4 0x142b84650
namespace f4m_142b84650 {
// src: PC_PDB_2019 0x1429fc920: fCombatDetectionLostRemoveDistance. One definition, two functions: its dynamic initializer 0x1429fc920 and its atexit
// destructor 0x142b84650.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistance("fCombatDetectionLostRemoveDistance", 4096.0f);
}   // namespace f4m_142b84650

// @f4 0x142b84690
namespace f4m_142b84690 {
// src: PC_PDB_2019 0x1429fc990: fCombatDetectionLostRemoveDistanceTime. One definition, two functions: its dynamic initializer 0x1429fc990 and its atexit
// destructor 0x142b84690.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistanceTime("fCombatDetectionLostRemoveDistanceTime", 60.0f);
}   // namespace f4m_142b84690

// @f4 0x142b846d0
namespace f4m_142b846d0 {
// src: PC_PDB_2019 0x1429fca00: fCombatDetectionLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fca00 and its atexit
// destructor 0x142b846d0.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveTime("fCombatDetectionLostRemoveTime", 30.0f);
}   // namespace f4m_142b846d0

// @f4 0x142b84710
namespace f4m_142b84710 {
// src: PC_PDB_2019 0x1429fca70: fCombatDetectionLostTimeLimit. One definition, two functions: its dynamic initializer 0x1429fca70 and its atexit
// destructor 0x142b84710.
SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit("fCombatDetectionLostTimeLimit", 10.0f);
}   // namespace f4m_142b84710

// @f4 0x142b84750
namespace f4m_142b84750 {
// src: PC_PDB_2019 0x1429fcae0: fCombatDetectionLowDetectionDistance. One definition, two functions: its dynamic initializer 0x1429fcae0 and its atexit
// destructor 0x142b84750.
SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance("fCombatDetectionLowDetectionDistance", 4096.0f);
}   // namespace f4m_142b84750

// @f4 0x142b84790
namespace f4m_142b84790 {
// src: PC_PDB_2019 0x1429fcb50: fCombatDetectionLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcb50 and its atexit
// destructor 0x142b84790.
SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance("fCombatDetectionLowPriorityDistance", 2048.0f);
}   // namespace f4m_142b84790

// @f4 0x142b847d0
namespace f4m_142b847d0 {
// src: PC_PDB_2019 0x1429fcbc0: fCombatDetectionRangeMax. One definition, two functions: its dynamic initializer 0x1429fcbc0 and its atexit
// destructor 0x142b847d0.
SettingT<GameSettingCollection> fCombatDetectionRangeMax("fCombatDetectionRangeMax", 8192.0f);
}   // namespace f4m_142b847d0

// @f4 0x142b84810
namespace f4m_142b84810 {
// src: PC_PDB_2019 0x1429fcc30: fCombatDetectionRangeOffset. One definition, two functions: its dynamic initializer 0x1429fcc30 and its atexit
// destructor 0x142b84810.
SettingT<GameSettingCollection> fCombatDetectionRangeOffset("fCombatDetectionRangeOffset", 96.0f);
}   // namespace f4m_142b84810

// @f4 0x142b84850
namespace f4m_142b84850 {
// src: PC_PDB_2019 0x1429fcca0: fCombatDetectionSuspectedAttackTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcca0 and its atexit
// destructor 0x142b84850.
SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit("fCombatDetectionSuspectedAttackTimeLimit", 15.0f);
}   // namespace f4m_142b84850

// @f4 0x142b84890
namespace f4m_142b84890 {
// src: PC_PDB_2019 0x1429fcd10: fCombatDetectionSuspectedDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fcd10 and its atexit
// destructor 0x142b84890.
SettingT<GameSettingCollection> fCombatDetectionSuspectedDistanceLimit("fCombatDetectionSuspectedDistanceLimit", 192.0f);
}   // namespace f4m_142b84890

// @f4 0x142b848d0
namespace f4m_142b848d0 {
// src: PC_PDB_2019 0x1429fcd80: fCombatDetectionSuspectedKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcd80 and its atexit
// destructor 0x142b848d0.
SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit("fCombatDetectionSuspectedKnownTimeLimit", 5.0f);
}   // namespace f4m_142b848d0

// @f4 0x142b84910
namespace f4m_142b84910 {
// src: PC_PDB_2019 0x1429fcdf0: fCombatDetectionVeryLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcdf0 and its atexit
// destructor 0x142b84910.
SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance("fCombatDetectionVeryLowPriorityDistance", 4096.0f);
}   // namespace f4m_142b84910

// @f4 0x142b84950
namespace f4m_142b84950 {
// src: PC_PDB_2019 0x1429fce60: fCombatDiveBombChanceMax. One definition, two functions: its dynamic initializer 0x1429fce60 and its atexit
// destructor 0x142b84950.
SettingT<GameSettingCollection> fCombatDiveBombChanceMax("fCombatDiveBombChanceMax", 1.0f);
}   // namespace f4m_142b84950

// @f4 0x142b84990
namespace f4m_142b84990 {
// src: PC_PDB_2019 0x1429fced0: fCombatDiveBombChanceMin. One definition, two functions: its dynamic initializer 0x1429fced0 and its atexit
// destructor 0x142b84990.
SettingT<GameSettingCollection> fCombatDiveBombChanceMin("fCombatDiveBombChanceMin", 0.0f);
}   // namespace f4m_142b84990

// @f4 0x142b849d0
namespace f4m_142b849d0 {
// src: PC_PDB_2019 0x1429fcf40: fCombatDiveBombOffsetPercent. One definition, two functions: its dynamic initializer 0x1429fcf40 and its atexit
// destructor 0x142b849d0.
SettingT<GameSettingCollection> fCombatDiveBombOffsetPercent("fCombatDiveBombOffsetPercent", 0.1f);
}   // namespace f4m_142b849d0

// @f4 0x142b84a10
namespace f4m_142b84a10 {
// src: PC_PDB_2019 0x1429fcfb0: fCombatDiveBombSlowDownDistance. One definition, two functions: its dynamic initializer 0x1429fcfb0 and its atexit
// destructor 0x142b84a10.
SettingT<GameSettingCollection> fCombatDiveBombSlowDownDistance("fCombatDiveBombSlowDownDistance", 4096.0f);
}   // namespace f4m_142b84a10

// @f4 0x142b84a50
namespace f4m_142b84a50 {
// src: PC_PDB_2019 0x1429fd020: fCombatDodgeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd020 and its atexit
// destructor 0x142b84a50.
SettingT<GameSettingCollection> fCombatDodgeAccelerationMult("fCombatDodgeAccelerationMult", 10.0f);
}   // namespace f4m_142b84a50

// @f4 0x142b84a90
namespace f4m_142b84a90 {
// src: PC_PDB_2019 0x1429fd090: fCombatDodgeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd090 and its atexit
// destructor 0x142b84a90.
SettingT<GameSettingCollection> fCombatDodgeAcceptableThreatScoreMult("fCombatDodgeAcceptableThreatScoreMult", 0.5f);
}   // namespace f4m_142b84a90

// @f4 0x142b84ad0
namespace f4m_142b84ad0 {
// src: PC_PDB_2019 0x1429fd100: fCombatDodgeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd100 and its atexit
// destructor 0x142b84ad0.
SettingT<GameSettingCollection> fCombatDodgeAnimationDistanceOffset("fCombatDodgeAnimationDistanceOffset", -16.0f);
}   // namespace f4m_142b84ad0

// @f4 0x142b84b10
namespace f4m_142b84b10 {
// src: PC_PDB_2019 0x1429fd170: fCombatDodgeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd170 and its atexit
// destructor 0x142b84b10.
SettingT<GameSettingCollection> fCombatDodgeAnticipateThreatTime("fCombatDodgeAnticipateThreatTime", 2.0f);
}   // namespace f4m_142b84b10

// @f4 0x142b84b50
namespace f4m_142b84b50 {
// src: PC_PDB_2019 0x1429fd1e0: fCombatDodgeBufferDistance. One definition, two functions: its dynamic initializer 0x1429fd1e0 and its atexit
// destructor 0x142b84b50.
SettingT<GameSettingCollection> fCombatDodgeBufferDistance("fCombatDodgeBufferDistance", 64.0f);
}   // namespace f4m_142b84b50

// @f4 0x142b84b90
namespace f4m_142b84b90 {
// src: PC_PDB_2019 0x1429fd250: fCombatDodgeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd250 and its atexit
// destructor 0x142b84b90.
SettingT<GameSettingCollection> fCombatDodgeChanceMax("fCombatDodgeChanceMax", 1.0f);
}   // namespace f4m_142b84b90

// @f4 0x142b84bd0
namespace f4m_142b84bd0 {
// src: PC_PDB_2019 0x1429fd2c0: fCombatDodgeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd2c0 and its atexit
// destructor 0x142b84bd0.
SettingT<GameSettingCollection> fCombatDodgeChanceMin("fCombatDodgeChanceMin", 0.0f);
}   // namespace f4m_142b84bd0

// @f4 0x142b84c10
namespace f4m_142b84c10 {
// src: PC_PDB_2019 0x1429fd330: fCombatDodgeCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429fd330 and its atexit
// destructor 0x142b84c10.
SettingT<GameSettingCollection> fCombatDodgeCheckThreatTime("fCombatDodgeCheckThreatTime", 0.1f);
}   // namespace f4m_142b84c10

// @f4 0x142b84c50
namespace f4m_142b84c50 {
// src: PC_PDB_2019 0x1429fd3a0: fCombatDodgeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd3a0 and its atexit
// destructor 0x142b84c50.
SettingT<GameSettingCollection> fCombatDodgeDecelerationMult("fCombatDodgeDecelerationMult", 10.0f);
}   // namespace f4m_142b84c50

// @f4 0x142b84c90
namespace f4m_142b84c90 {
// src: PC_PDB_2019 0x1429fd410: fCombatDodgeGlanceTime. One definition, two functions: its dynamic initializer 0x1429fd410 and its atexit
// destructor 0x142b84c90.
SettingT<GameSettingCollection> fCombatDodgeGlanceTime("fCombatDodgeGlanceTime", 0.5f);
}   // namespace f4m_142b84c90

// @f4 0x142b84cd0
namespace f4m_142b84cd0 {
// src: PC_PDB_2019 0x1429fd480: fCombatDodgeMovingReactionTime. One definition, two functions: its dynamic initializer 0x1429fd480 and its atexit
// destructor 0x142b84cd0.
SettingT<GameSettingCollection> fCombatDodgeMovingReactionTime("fCombatDodgeMovingReactionTime", 0.25f);
}   // namespace f4m_142b84cd0

// @f4 0x142b84d10
namespace f4m_142b84d10 {
// src: PC_PDB_2019 0x1429fd4f0: fCombatDodgeReactionTime. One definition, two functions: its dynamic initializer 0x1429fd4f0 and its atexit
// destructor 0x142b84d10.
SettingT<GameSettingCollection> fCombatDodgeReactionTime("fCombatDodgeReactionTime", 0.15f);
}   // namespace f4m_142b84d10

// @f4 0x142b84d50
namespace f4m_142b84d50 {
// src: PC_PDB_2019 0x1429fd560: fCombatDodgeWaitTime. One definition, two functions: its dynamic initializer 0x1429fd560 and its atexit
// destructor 0x142b84d50.
SettingT<GameSettingCollection> fCombatDodgeWaitTime("fCombatDodgeWaitTime", 1.0f);
}   // namespace f4m_142b84d50

// @f4 0x142b84d90
namespace f4m_142b84d90 {
// src: PC_PDB_2019 0x1429fd5d0: fCombatEffectiveDistanceAnticipateTime. One definition, two functions: its dynamic initializer 0x1429fd5d0 and its atexit
// destructor 0x142b84d90.
SettingT<GameSettingCollection> fCombatEffectiveDistanceAnticipateTime("fCombatEffectiveDistanceAnticipateTime", 1.0f);
}   // namespace f4m_142b84d90

// @f4 0x142b84dd0
namespace f4m_142b84dd0 {
// src: PC_PDB_2019 0x1429fd640: fCombatEvadeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd640 and its atexit
// destructor 0x142b84dd0.
SettingT<GameSettingCollection> fCombatEvadeAccelerationMult("fCombatEvadeAccelerationMult", 10.0f);
}   // namespace f4m_142b84dd0

// @f4 0x142b84e10
namespace f4m_142b84e10 {
// src: PC_PDB_2019 0x1429fd6b0: fCombatEvadeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd6b0 and its atexit
// destructor 0x142b84e10.
SettingT<GameSettingCollection> fCombatEvadeAcceptableThreatScoreMult("fCombatEvadeAcceptableThreatScoreMult", 0.75f);
}   // namespace f4m_142b84e10

// @f4 0x142b84e50
namespace f4m_142b84e50 {
// src: PC_PDB_2019 0x1429fd720: fCombatEvadeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd720 and its atexit
// destructor 0x142b84e50.
SettingT<GameSettingCollection> fCombatEvadeAnimationDistanceOffset("fCombatEvadeAnimationDistanceOffset", -16.0f);
}   // namespace f4m_142b84e50

// @f4 0x142b84e90
namespace f4m_142b84e90 {
// src: PC_PDB_2019 0x1429fd790: fCombatEvadeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd790 and its atexit
// destructor 0x142b84e90.
SettingT<GameSettingCollection> fCombatEvadeAnticipateThreatTime("fCombatEvadeAnticipateThreatTime", 1.0f);
}   // namespace f4m_142b84e90

// @f4 0x142b84ed0
namespace f4m_142b84ed0 {
// src: PC_PDB_2019 0x1429fd800: fCombatEvadeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd800 and its atexit
// destructor 0x142b84ed0.
SettingT<GameSettingCollection> fCombatEvadeChanceMax("fCombatEvadeChanceMax", 1.0f);
}   // namespace f4m_142b84ed0

// @f4 0x142b84f10
namespace f4m_142b84f10 {
// src: PC_PDB_2019 0x1429fd870: fCombatEvadeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd870 and its atexit
// destructor 0x142b84f10.
SettingT<GameSettingCollection> fCombatEvadeChanceMin("fCombatEvadeChanceMin", 0.0f);
}   // namespace f4m_142b84f10

// @f4 0x142b84f50
namespace f4m_142b84f50 {
// src: PC_PDB_2019 0x1429fd8e0: fCombatEvadeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd8e0 and its atexit
// destructor 0x142b84f50.
SettingT<GameSettingCollection> fCombatEvadeDecelerationMult("fCombatEvadeDecelerationMult", 10.0f);
}   // namespace f4m_142b84f50

// @f4 0x142b84f90
namespace f4m_142b84f90 {
// src: PC_PDB_2019 0x1429fd950: fCombatEvadeDistance. One definition, two functions: its dynamic initializer 0x1429fd950 and its atexit
// destructor 0x142b84f90.
SettingT<GameSettingCollection> fCombatEvadeDistance("fCombatEvadeDistance", 256.0f);
}   // namespace f4m_142b84f90

// @f4 0x142b84fd0
namespace f4m_142b84fd0 {
// src: PC_PDB_2019 0x1429fd9c0: fCombatEvadeMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429fd9c0 and its atexit
// destructor 0x142b84fd0.
SettingT<GameSettingCollection> fCombatEvadeMinDistanceMult("fCombatEvadeMinDistanceMult", 0.5f);
}   // namespace f4m_142b84fd0
