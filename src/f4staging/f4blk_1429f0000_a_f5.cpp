// src/f4staging/f4blk_1429f0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429fa310
namespace f4m_1429fa310 {
// src: PC_PDB_2019 0x1429fa310: fCombatCoverSearchTargetNearDelayChance. One definition, two functions: its dynamic initializer 0x1429fa310 and its atexit
// destructor 0x142b83090.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayChance("fCombatCoverSearchTargetNearDelayChance", 0.5f);
}   // namespace f4m_1429fa310

// @f4 0x1429fa380
namespace f4m_1429fa380 {
// src: PC_PDB_2019 0x1429fa380: fCombatCoverSearchTargetNearDelayDistance. One definition, two functions: its dynamic initializer 0x1429fa380 and its atexit
// destructor 0x142b830d0.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayDistance("fCombatCoverSearchTargetNearDelayDistance", 384.0f);
}   // namespace f4m_1429fa380

// @f4 0x1429fa4d0
namespace f4m_1429fa4d0 {
// src: PC_PDB_2019 0x1429fa4d0: fCombatCoverShuffleDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa4d0 and its atexit
// destructor 0x142b83190.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMax("fCombatCoverShuffleDistanceMax", 16.0f);
}   // namespace f4m_1429fa4d0

// @f4 0x1429fa5b0
namespace f4m_1429fa5b0 {
// src: PC_PDB_2019 0x1429fa5b0: fCombatCoverSuppressiveFireAttackTime. One definition, two functions: its dynamic initializer 0x1429fa5b0 and its atexit
// destructor 0x142b83210.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireAttackTime("fCombatCoverSuppressiveFireAttackTime", 1.0f);
}   // namespace f4m_1429fa5b0

// @f4 0x1429fa620
namespace f4m_1429fa620 {
// src: PC_PDB_2019 0x1429fa620: fCombatCoverSuppressiveFireMinTravelDistance. One definition, two functions: its dynamic initializer 0x1429fa620 and its atexit
// destructor 0x142b83250.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireMinTravelDistance("fCombatCoverSuppressiveFireMinTravelDistance", 192.0f);
}   // namespace f4m_1429fa620

// @f4 0x1429fa690
namespace f4m_1429fa690 {
// src: PC_PDB_2019 0x1429fa690: fCombatCoverSuppressiveFireSuppressingScoreMult. One definition, two functions: its dynamic initializer 0x1429fa690 and its atexit
// destructor 0x142b83290.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressingScoreMult("fCombatCoverSuppressiveFireSuppressingScoreMult", 0.25f);
}   // namespace f4m_1429fa690

// @f4 0x1429fa700
namespace f4m_1429fa700 {
// src: PC_PDB_2019 0x1429fa700: fCombatCoverSuppressiveFireSuppressorAngle. One definition, two functions: its dynamic initializer 0x1429fa700 and its atexit
// destructor 0x142b832d0.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorAngle("fCombatCoverSuppressiveFireSuppressorAngle", 30.0f);
}   // namespace f4m_1429fa700

// @f4 0x1429fa770
namespace f4m_1429fa770 {
// src: PC_PDB_2019 0x1429fa770: fCombatCoverSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fa770 and its atexit
// destructor 0x142b83310.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorDistance("fCombatCoverSuppressiveFireSuppressorDistance", 2560.0f);
}   // namespace f4m_1429fa770

// @f4 0x1429fa850
namespace f4m_1429fa850 {
// src: PC_PDB_2019 0x1429fa850: fCombatCoverSuppressiveFireSuppressorWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fa850 and its atexit
// destructor 0x142b83390.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMin("fCombatCoverSuppressiveFireSuppressorWaitTimeMin", 0.5f);
}   // namespace f4m_1429fa850

// @f4 0x1429fa8c0
namespace f4m_1429fa8c0 {
// src: PC_PDB_2019 0x1429fa8c0: fCombatCoverTypeSortDistance. One definition, two functions: its dynamic initializer 0x1429fa8c0 and its atexit
// destructor 0x142b833d0.
SettingT<GameSettingCollection> fCombatCoverTypeSortDistance("fCombatCoverTypeSortDistance", 32.0f);
}   // namespace f4m_1429fa8c0

// @f4 0x1429fa930
namespace f4m_1429fa930 {
// src: PC_PDB_2019 0x1429fa930: fCombatCoverUpdateTime. One definition, two functions: its dynamic initializer 0x1429fa930 and its atexit
// destructor 0x142b83410.
SettingT<GameSettingCollection> fCombatCoverUpdateTime("fCombatCoverUpdateTime", 0.5f);
}   // namespace f4m_1429fa930

// @f4 0x1429fa9a0
namespace f4m_1429fa9a0 {
// src: PC_PDB_2019 0x1429fa9a0: fCombatCoverWaitCheckLOSTime. One definition, two functions: its dynamic initializer 0x1429fa9a0 and its atexit
// destructor 0x142b83450.
SettingT<GameSettingCollection> fCombatCoverWaitCheckLOSTime("fCombatCoverWaitCheckLOSTime", 2.0f);
}   // namespace f4m_1429fa9a0

// @f4 0x1429faa10
namespace f4m_1429faa10 {
// src: PC_PDB_2019 0x1429faa10: fCombatCoverWaitLookOffsetDistance. One definition, two functions: its dynamic initializer 0x1429faa10 and its atexit
// destructor 0x142b83490.
SettingT<GameSettingCollection> fCombatCoverWaitLookOffsetDistance("fCombatCoverWaitLookOffsetDistance", 32.0f);
}   // namespace f4m_1429faa10

// @f4 0x1429faa80
namespace f4m_1429faa80 {
// src: PC_PDB_2019 0x1429faa80: fCombatCoverWaitReloadClipPercentage. One definition, two functions: its dynamic initializer 0x1429faa80 and its atexit
// destructor 0x142b834d0.
SettingT<GameSettingCollection> fCombatCoverWaitReloadClipPercentage("fCombatCoverWaitReloadClipPercentage", 0.75f);
}   // namespace f4m_1429faa80

// @f4 0x1429faaf0
namespace f4m_1429faaf0 {
// src: PC_PDB_2019 0x1429faaf0: fCombatCoverWaitReloadTimeThreshold. One definition, two functions: its dynamic initializer 0x1429faaf0 and its atexit
// destructor 0x142b83510.
SettingT<GameSettingCollection> fCombatCoverWaitReloadTimeThreshold("fCombatCoverWaitReloadTimeThreshold", 2.5f);
}   // namespace f4m_1429faaf0

// @f4 0x1429fab60
namespace f4m_1429fab60 {
// src: PC_PDB_2019 0x1429fab60: fCombatCoverWaitRetryTime. One definition, two functions: its dynamic initializer 0x1429fab60 and its atexit
// destructor 0x142b83550.
SettingT<GameSettingCollection> fCombatCoverWaitRetryTime("fCombatCoverWaitRetryTime", 0.25f);
}   // namespace f4m_1429fab60

// @f4 0x1429fac40
namespace f4m_1429fac40 {
// src: PC_PDB_2019 0x1429fac40: fCombatCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fac40 and its atexit
// destructor 0x142b835d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMax("fCombatCoverWaitTimeMax", 6.0f);
}   // namespace f4m_1429fac40

// @f4 0x1429fad20
namespace f4m_1429fad20 {
// src: PC_PDB_2019 0x1429fad20: fCombatCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fad20 and its atexit
// destructor 0x142b83650.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMin("fCombatCoverWaitTimeMin", 2.5f);
}   // namespace f4m_1429fad20

// @f4 0x1429fae00
namespace f4m_1429fae00 {
// src: PC_PDB_2019 0x1429fae00: fCombatCoverWaitTimeVariance. One definition, two functions: its dynamic initializer 0x1429fae00 and its atexit
// destructor 0x142b836d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeVariance("fCombatCoverWaitTimeVariance", 0.5f);
}   // namespace f4m_1429fae00

// @f4 0x1429fae70
namespace f4m_1429fae70 {
// src: PC_PDB_2019 0x1429fae70: fCombatCoveredPathAdvanceCheckDistance. One definition, two functions: its dynamic initializer 0x1429fae70 and its atexit
// destructor 0x142b83710.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceCheckDistance("fCombatCoveredPathAdvanceCheckDistance", 128.0f);
}   // namespace f4m_1429fae70

// @f4 0x1429faee0
namespace f4m_1429faee0 {
// src: PC_PDB_2019 0x1429faee0: fCombatCoveredPathAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429faee0 and its atexit
// destructor 0x142b83750.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceDistance("fCombatCoveredPathAdvanceDistance", 256.0f);
}   // namespace f4m_1429faee0

// @f4 0x1429faf50
namespace f4m_1429faf50 {
// src: PC_PDB_2019 0x1429faf50: fCombatCoveredPathAdvancePathCheckDistance. One definition, two functions: its dynamic initializer 0x1429faf50 and its atexit
// destructor 0x142b83790.
SettingT<GameSettingCollection> fCombatCoveredPathAdvancePathCheckDistance("fCombatCoveredPathAdvancePathCheckDistance", 32.0f);
}   // namespace f4m_1429faf50

// @f4 0x1429fafc0
namespace f4m_1429fafc0 {
// src: PC_PDB_2019 0x1429fafc0: fCombatCoveredPathAimDistance. One definition, two functions: its dynamic initializer 0x1429fafc0 and its atexit
// destructor 0x142b837d0.
SettingT<GameSettingCollection> fCombatCoveredPathAimDistance("fCombatCoveredPathAimDistance", 384.0f);
}   // namespace f4m_1429fafc0
