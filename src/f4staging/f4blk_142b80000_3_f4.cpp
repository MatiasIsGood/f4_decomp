// src/f4staging/f4blk_142b80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b83010
namespace f4m_142b83010 {
// src: PC_PDB_2019 0x1429fa230: fCombatCoverSearchFailedDelayMin. One definition, two functions: its dynamic initializer 0x1429fa230 and its atexit
// destructor 0x142b83010.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMin("fCombatCoverSearchFailedDelayMin", 1.0f);
}   // namespace f4m_142b83010

// @f4 0x142b83050
namespace f4m_142b83050 {
// src: PC_PDB_2019 0x1429fa2a0: fCombatCoverSearchTargetNearDelay. One definition, two functions: its dynamic initializer 0x1429fa2a0 and its atexit
// destructor 0x142b83050.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelay("fCombatCoverSearchTargetNearDelay", 10.0f);
}   // namespace f4m_142b83050

// @f4 0x142b83090
namespace f4m_142b83090 {
// src: PC_PDB_2019 0x1429fa310: fCombatCoverSearchTargetNearDelayChance. One definition, two functions: its dynamic initializer 0x1429fa310 and its atexit
// destructor 0x142b83090.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayChance("fCombatCoverSearchTargetNearDelayChance", 0.5f);
}   // namespace f4m_142b83090

// @f4 0x142b830d0
namespace f4m_142b830d0 {
// src: PC_PDB_2019 0x1429fa380: fCombatCoverSearchTargetNearDelayDistance. One definition, two functions: its dynamic initializer 0x1429fa380 and its atexit
// destructor 0x142b830d0.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayDistance("fCombatCoverSearchTargetNearDelayDistance", 384.0f);
}   // namespace f4m_142b830d0

// @f4 0x142b83110
namespace f4m_142b83110 {
// src: PC_PDB_2019 0x1429fa3f0: fCombatCoverSecondaryThreatLastSeenTime. One definition, two functions: its dynamic initializer 0x1429fa3f0 and its atexit
// destructor 0x142b83110.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatLastSeenTime("fCombatCoverSecondaryThreatLastSeenTime", 5.0f);
}   // namespace f4m_142b83110

// @f4 0x142b83150
namespace f4m_142b83150 {
// src: PC_PDB_2019 0x1429fa460: fCombatCoverSecondaryThreatMinDistance. One definition, two functions: its dynamic initializer 0x1429fa460 and its atexit
// destructor 0x142b83150.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatMinDistance("fCombatCoverSecondaryThreatMinDistance", 512.0f);
}   // namespace f4m_142b83150

// @f4 0x142b83190
namespace f4m_142b83190 {
// src: PC_PDB_2019 0x1429fa4d0: fCombatCoverShuffleDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa4d0 and its atexit
// destructor 0x142b83190.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMax("fCombatCoverShuffleDistanceMax", 16.0f);
}   // namespace f4m_142b83190

// @f4 0x142b831d0
namespace f4m_142b831d0 {
// src: PC_PDB_2019 0x1429fa540: fCombatCoverShuffleDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa540 and its atexit
// destructor 0x142b831d0.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMin("fCombatCoverShuffleDistanceMin", 2.0f);
}   // namespace f4m_142b831d0

// @f4 0x142b83210
namespace f4m_142b83210 {
// src: PC_PDB_2019 0x1429fa5b0: fCombatCoverSuppressiveFireAttackTime. One definition, two functions: its dynamic initializer 0x1429fa5b0 and its atexit
// destructor 0x142b83210.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireAttackTime("fCombatCoverSuppressiveFireAttackTime", 1.0f);
}   // namespace f4m_142b83210

// @f4 0x142b83250
namespace f4m_142b83250 {
// src: PC_PDB_2019 0x1429fa620: fCombatCoverSuppressiveFireMinTravelDistance. One definition, two functions: its dynamic initializer 0x1429fa620 and its atexit
// destructor 0x142b83250.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireMinTravelDistance("fCombatCoverSuppressiveFireMinTravelDistance", 192.0f);
}   // namespace f4m_142b83250

// @f4 0x142b83290
namespace f4m_142b83290 {
// src: PC_PDB_2019 0x1429fa690: fCombatCoverSuppressiveFireSuppressingScoreMult. One definition, two functions: its dynamic initializer 0x1429fa690 and its atexit
// destructor 0x142b83290.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressingScoreMult("fCombatCoverSuppressiveFireSuppressingScoreMult", 0.25f);
}   // namespace f4m_142b83290

// @f4 0x142b832d0
namespace f4m_142b832d0 {
// src: PC_PDB_2019 0x1429fa700: fCombatCoverSuppressiveFireSuppressorAngle. One definition, two functions: its dynamic initializer 0x1429fa700 and its atexit
// destructor 0x142b832d0.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorAngle("fCombatCoverSuppressiveFireSuppressorAngle", 30.0f);
}   // namespace f4m_142b832d0

// @f4 0x142b83310
namespace f4m_142b83310 {
// src: PC_PDB_2019 0x1429fa770: fCombatCoverSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fa770 and its atexit
// destructor 0x142b83310.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorDistance("fCombatCoverSuppressiveFireSuppressorDistance", 2560.0f);
}   // namespace f4m_142b83310

// @f4 0x142b83350
namespace f4m_142b83350 {
// src: PC_PDB_2019 0x1429fa7e0: fCombatCoverSuppressiveFireSuppressorWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fa7e0 and its atexit
// destructor 0x142b83350.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMax("fCombatCoverSuppressiveFireSuppressorWaitTimeMax", 1.0f);
}   // namespace f4m_142b83350

// @f4 0x142b83390
namespace f4m_142b83390 {
// src: PC_PDB_2019 0x1429fa850: fCombatCoverSuppressiveFireSuppressorWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fa850 and its atexit
// destructor 0x142b83390.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMin("fCombatCoverSuppressiveFireSuppressorWaitTimeMin", 0.5f);
}   // namespace f4m_142b83390

// @f4 0x142b833d0
namespace f4m_142b833d0 {
// src: PC_PDB_2019 0x1429fa8c0: fCombatCoverTypeSortDistance. One definition, two functions: its dynamic initializer 0x1429fa8c0 and its atexit
// destructor 0x142b833d0.
SettingT<GameSettingCollection> fCombatCoverTypeSortDistance("fCombatCoverTypeSortDistance", 32.0f);
}   // namespace f4m_142b833d0

// @f4 0x142b83410
namespace f4m_142b83410 {
// src: PC_PDB_2019 0x1429fa930: fCombatCoverUpdateTime. One definition, two functions: its dynamic initializer 0x1429fa930 and its atexit
// destructor 0x142b83410.
SettingT<GameSettingCollection> fCombatCoverUpdateTime("fCombatCoverUpdateTime", 0.5f);
}   // namespace f4m_142b83410

// @f4 0x142b83450
namespace f4m_142b83450 {
// src: PC_PDB_2019 0x1429fa9a0: fCombatCoverWaitCheckLOSTime. One definition, two functions: its dynamic initializer 0x1429fa9a0 and its atexit
// destructor 0x142b83450.
SettingT<GameSettingCollection> fCombatCoverWaitCheckLOSTime("fCombatCoverWaitCheckLOSTime", 2.0f);
}   // namespace f4m_142b83450

// @f4 0x142b83490
namespace f4m_142b83490 {
// src: PC_PDB_2019 0x1429faa10: fCombatCoverWaitLookOffsetDistance. One definition, two functions: its dynamic initializer 0x1429faa10 and its atexit
// destructor 0x142b83490.
SettingT<GameSettingCollection> fCombatCoverWaitLookOffsetDistance("fCombatCoverWaitLookOffsetDistance", 32.0f);
}   // namespace f4m_142b83490

// @f4 0x142b834d0
namespace f4m_142b834d0 {
// src: PC_PDB_2019 0x1429faa80: fCombatCoverWaitReloadClipPercentage. One definition, two functions: its dynamic initializer 0x1429faa80 and its atexit
// destructor 0x142b834d0.
SettingT<GameSettingCollection> fCombatCoverWaitReloadClipPercentage("fCombatCoverWaitReloadClipPercentage", 0.75f);
}   // namespace f4m_142b834d0

// @f4 0x142b83510
namespace f4m_142b83510 {
// src: PC_PDB_2019 0x1429faaf0: fCombatCoverWaitReloadTimeThreshold. One definition, two functions: its dynamic initializer 0x1429faaf0 and its atexit
// destructor 0x142b83510.
SettingT<GameSettingCollection> fCombatCoverWaitReloadTimeThreshold("fCombatCoverWaitReloadTimeThreshold", 2.5f);
}   // namespace f4m_142b83510

// @f4 0x142b83550
namespace f4m_142b83550 {
// src: PC_PDB_2019 0x1429fab60: fCombatCoverWaitRetryTime. One definition, two functions: its dynamic initializer 0x1429fab60 and its atexit
// destructor 0x142b83550.
SettingT<GameSettingCollection> fCombatCoverWaitRetryTime("fCombatCoverWaitRetryTime", 0.25f);
}   // namespace f4m_142b83550

// @f4 0x142b83590
namespace f4m_142b83590 {
// src: PC_PDB_2019 0x1429fabd0: fCombatCoverWaitTimeAttackFailed. One definition, two functions: its dynamic initializer 0x1429fabd0 and its atexit
// destructor 0x142b83590.
SettingT<GameSettingCollection> fCombatCoverWaitTimeAttackFailed("fCombatCoverWaitTimeAttackFailed", 2.0f);
}   // namespace f4m_142b83590

// @f4 0x142b835d0
namespace f4m_142b835d0 {
// src: PC_PDB_2019 0x1429fac40: fCombatCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fac40 and its atexit
// destructor 0x142b835d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMax("fCombatCoverWaitTimeMax", 6.0f);
}   // namespace f4m_142b835d0

// @f4 0x142b83610
namespace f4m_142b83610 {
// src: PC_PDB_2019 0x1429facb0: fCombatCoverWaitTimeMid. One definition, two functions: its dynamic initializer 0x1429facb0 and its atexit
// destructor 0x142b83610.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMid("fCombatCoverWaitTimeMid", 3.5f);
}   // namespace f4m_142b83610

// @f4 0x142b83650
namespace f4m_142b83650 {
// src: PC_PDB_2019 0x1429fad20: fCombatCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fad20 and its atexit
// destructor 0x142b83650.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMin("fCombatCoverWaitTimeMin", 2.5f);
}   // namespace f4m_142b83650

// @f4 0x142b83690
namespace f4m_142b83690 {
// src: PC_PDB_2019 0x1429fad90: fCombatCoverWaitTimeShort. One definition, two functions: its dynamic initializer 0x1429fad90 and its atexit
// destructor 0x142b83690.
SettingT<GameSettingCollection> fCombatCoverWaitTimeShort("fCombatCoverWaitTimeShort", 0.5f);
}   // namespace f4m_142b83690

// @f4 0x142b836d0
namespace f4m_142b836d0 {
// src: PC_PDB_2019 0x1429fae00: fCombatCoverWaitTimeVariance. One definition, two functions: its dynamic initializer 0x1429fae00 and its atexit
// destructor 0x142b836d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeVariance("fCombatCoverWaitTimeVariance", 0.5f);
}   // namespace f4m_142b836d0

// @f4 0x142b83710
namespace f4m_142b83710 {
// src: PC_PDB_2019 0x1429fae70: fCombatCoveredPathAdvanceCheckDistance. One definition, two functions: its dynamic initializer 0x1429fae70 and its atexit
// destructor 0x142b83710.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceCheckDistance("fCombatCoveredPathAdvanceCheckDistance", 128.0f);
}   // namespace f4m_142b83710

// @f4 0x142b83750
namespace f4m_142b83750 {
// src: PC_PDB_2019 0x1429faee0: fCombatCoveredPathAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429faee0 and its atexit
// destructor 0x142b83750.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceDistance("fCombatCoveredPathAdvanceDistance", 256.0f);
}   // namespace f4m_142b83750

// @f4 0x142b83790
namespace f4m_142b83790 {
// src: PC_PDB_2019 0x1429faf50: fCombatCoveredPathAdvancePathCheckDistance. One definition, two functions: its dynamic initializer 0x1429faf50 and its atexit
// destructor 0x142b83790.
SettingT<GameSettingCollection> fCombatCoveredPathAdvancePathCheckDistance("fCombatCoveredPathAdvancePathCheckDistance", 32.0f);
}   // namespace f4m_142b83790

// @f4 0x142b837d0
namespace f4m_142b837d0 {
// src: PC_PDB_2019 0x1429fafc0: fCombatCoveredPathAimDistance. One definition, two functions: its dynamic initializer 0x1429fafc0 and its atexit
// destructor 0x142b837d0.
SettingT<GameSettingCollection> fCombatCoveredPathAimDistance("fCombatCoveredPathAimDistance", 384.0f);
}   // namespace f4m_142b837d0

// @f4 0x142b83810
namespace f4m_142b83810 {
// src: PC_PDB_2019 0x1429fb030: fCombatCoveredPathBacktrackAngle. One definition, two functions: its dynamic initializer 0x1429fb030 and its atexit
// destructor 0x142b83810.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackAngle("fCombatCoveredPathBacktrackAngle", 120.0f);
}   // namespace f4m_142b83810

// @f4 0x142b83850
namespace f4m_142b83850 {
// src: PC_PDB_2019 0x1429fb0a0: fCombatCoveredPathBacktrackDistance. One definition, two functions: its dynamic initializer 0x1429fb0a0 and its atexit
// destructor 0x142b83850.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackDistance("fCombatCoveredPathBacktrackDistance", 64.0f);
}   // namespace f4m_142b83850

// @f4 0x142b83890
namespace f4m_142b83890 {
// src: PC_PDB_2019 0x1429fb110: fCombatCoveredPathCheckCoverLocationMinRange. One definition, two functions: its dynamic initializer 0x1429fb110 and its atexit
// destructor 0x142b83890.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationMinRange("fCombatCoveredPathCheckCoverLocationMinRange", 384.0f);
}   // namespace f4m_142b83890

// @f4 0x142b838d0
namespace f4m_142b838d0 {
// src: PC_PDB_2019 0x1429fb180: fCombatCoveredPathCheckCoverLocationTime. One definition, two functions: its dynamic initializer 0x1429fb180 and its atexit
// destructor 0x142b838d0.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationTime("fCombatCoveredPathCheckCoverLocationTime", 0.25f);
}   // namespace f4m_142b838d0

// @f4 0x142b83910
namespace f4m_142b83910 {
// src: PC_PDB_2019 0x1429fb1f0: fCombatCoveredPathCoverSearchRadius. One definition, two functions: its dynamic initializer 0x1429fb1f0 and its atexit
// destructor 0x142b83910.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadius("fCombatCoveredPathCoverSearchRadius", 512.0f);
}   // namespace f4m_142b83910

// @f4 0x142b83950
namespace f4m_142b83950 {
// src: PC_PDB_2019 0x1429fb260: fCombatCoveredPathCoverSearchRadiusEnd. One definition, two functions: its dynamic initializer 0x1429fb260 and its atexit
// destructor 0x142b83950.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusEnd("fCombatCoveredPathCoverSearchRadiusEnd", 128.0f);
}   // namespace f4m_142b83950

// @f4 0x142b83990
namespace f4m_142b83990 {
// src: PC_PDB_2019 0x1429fb2d0: fCombatCoveredPathCoverSearchRadiusStartMax. One definition, two functions: its dynamic initializer 0x1429fb2d0 and its atexit
// destructor 0x142b83990.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMax("fCombatCoveredPathCoverSearchRadiusStartMax", 128.0f);
}   // namespace f4m_142b83990

// @f4 0x142b839d0
namespace f4m_142b839d0 {
// src: PC_PDB_2019 0x1429fb340: fCombatCoveredPathCoverSearchRadiusStartMin. One definition, two functions: its dynamic initializer 0x1429fb340 and its atexit
// destructor 0x142b839d0.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMin("fCombatCoveredPathCoverSearchRadiusStartMin", 32.0f);
}   // namespace f4m_142b839d0

// @f4 0x142b83a10
namespace f4m_142b83a10 {
// src: PC_PDB_2019 0x1429fb3b0: fCombatCoveredPathCoverSearchRadiusTaperDistance. One definition, two functions: its dynamic initializer 0x1429fb3b0 and its atexit
// destructor 0x142b83a10.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusTaperDistance("fCombatCoveredPathCoverSearchRadiusTaperDistance", 768.0f);
}   // namespace f4m_142b83a10

// @f4 0x142b83a50
namespace f4m_142b83a50 {
// src: PC_PDB_2019 0x1429fb420: fCombatCoveredPathInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb420 and its atexit
// destructor 0x142b83a50.
SettingT<GameSettingCollection> fCombatCoveredPathInitialAdvanceDistance("fCombatCoveredPathInitialAdvanceDistance", 192.0f);
}   // namespace f4m_142b83a50

// @f4 0x142b83a90
namespace f4m_142b83a90 {
// src: PC_PDB_2019 0x1429fb490: fCombatCoveredPathInvestigateAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb490 and its atexit
// destructor 0x142b83a90.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateAdvanceDistance("fCombatCoveredPathInvestigateAdvanceDistance", 512.0f);
}   // namespace f4m_142b83a90

// @f4 0x142b83ad0
namespace f4m_142b83ad0 {
// src: PC_PDB_2019 0x1429fb500: fCombatCoveredPathInvestigateInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb500 and its atexit
// destructor 0x142b83ad0.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateInitialAdvanceDistance("fCombatCoveredPathInvestigateInitialAdvanceDistance", 384.0f);
}   // namespace f4m_142b83ad0

// @f4 0x142b83b10
namespace f4m_142b83b10 {
// src: PC_PDB_2019 0x1429fb570: fCombatCoveredPathInvestigateStopDistance. One definition, two functions: its dynamic initializer 0x1429fb570 and its atexit
// destructor 0x142b83b10.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateStopDistance("fCombatCoveredPathInvestigateStopDistance", 64.0f);
}   // namespace f4m_142b83b10

// @f4 0x142b83b50
namespace f4m_142b83b50 {
// src: PC_PDB_2019 0x1429fb5e0: fCombatCoveredPathMinRange. One definition, two functions: its dynamic initializer 0x1429fb5e0 and its atexit
// destructor 0x142b83b50.
SettingT<GameSettingCollection> fCombatCoveredPathMinRange("fCombatCoveredPathMinRange", 1024.0f);
}   // namespace f4m_142b83b50

// @f4 0x142b83b90
namespace f4m_142b83b90 {
// src: PC_PDB_2019 0x1429fb650: fCombatCoveredPathPathSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429fb650 and its atexit
// destructor 0x142b83b90.
SettingT<GameSettingCollection> fCombatCoveredPathPathSearchRadiusOffset("fCombatCoveredPathPathSearchRadiusOffset", 128.0f);
}   // namespace f4m_142b83b90

// @f4 0x142b83bd0
namespace f4m_142b83bd0 {
// src: PC_PDB_2019 0x1429fb6c0: fCombatCoveredPathPeekTime. One definition, two functions: its dynamic initializer 0x1429fb6c0 and its atexit
// destructor 0x142b83bd0.
SettingT<GameSettingCollection> fCombatCoveredPathPeekTime("fCombatCoveredPathPeekTime", 2.0f);
}   // namespace f4m_142b83bd0

// @f4 0x142b83c10
namespace f4m_142b83c10 {
// src: PC_PDB_2019 0x1429fb730: fCombatCoveredPathPeekWaitTime. One definition, two functions: its dynamic initializer 0x1429fb730 and its atexit
// destructor 0x142b83c10.
SettingT<GameSettingCollection> fCombatCoveredPathPeekWaitTime("fCombatCoveredPathPeekWaitTime", 0.0f);
}   // namespace f4m_142b83c10

// @f4 0x142b83c50
namespace f4m_142b83c50 {
// src: PC_PDB_2019 0x1429fb7a0: fCombatCoveredPathSearchEndDistance. One definition, two functions: its dynamic initializer 0x1429fb7a0 and its atexit
// destructor 0x142b83c50.
SettingT<GameSettingCollection> fCombatCoveredPathSearchEndDistance("fCombatCoveredPathSearchEndDistance", 64.0f);
}   // namespace f4m_142b83c50

// @f4 0x142b83c90
namespace f4m_142b83c90 {
// src: PC_PDB_2019 0x1429fb810: fCombatCoveredPathSearchMinDistance. One definition, two functions: its dynamic initializer 0x1429fb810 and its atexit
// destructor 0x142b83c90.
SettingT<GameSettingCollection> fCombatCoveredPathSearchMinDistance("fCombatCoveredPathSearchMinDistance", 32.0f);
}   // namespace f4m_142b83c90

// @f4 0x142b83cd0
namespace f4m_142b83cd0 {
// src: PC_PDB_2019 0x1429fb880: fCombatCoveredPathSearchStartDistance. One definition, two functions: its dynamic initializer 0x1429fb880 and its atexit
// destructor 0x142b83cd0.
SettingT<GameSettingCollection> fCombatCoveredPathSearchStartDistance("fCombatCoveredPathSearchStartDistance", 128.0f);
}   // namespace f4m_142b83cd0

// @f4 0x142b83d10
namespace f4m_142b83d10 {
// src: PC_PDB_2019 0x1429fb8f0: fCombatCoveredPathStopDistance. One definition, two functions: its dynamic initializer 0x1429fb8f0 and its atexit
// destructor 0x142b83d10.
SettingT<GameSettingCollection> fCombatCoveredPathStopDistance("fCombatCoveredPathStopDistance", 256.0f);
}   // namespace f4m_142b83d10

// @f4 0x142b83d50
namespace f4m_142b83d50 {
// src: PC_PDB_2019 0x1429fb960: fCombatCoveredPathStopUnknownDistance. One definition, two functions: its dynamic initializer 0x1429fb960 and its atexit
// destructor 0x142b83d50.
SettingT<GameSettingCollection> fCombatCoveredPathStopUnknownDistance("fCombatCoveredPathStopUnknownDistance", 128.0f);
}   // namespace f4m_142b83d50

// @f4 0x142b83d90
namespace f4m_142b83d90 {
// src: PC_PDB_2019 0x1429fb9d0: fCombatCoveredPathSuppressiveFireScoreThreatDistance. One definition, two functions: its dynamic initializer 0x1429fb9d0 and its atexit
// destructor 0x142b83d90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireScoreThreatDistance("fCombatCoveredPathSuppressiveFireScoreThreatDistance", 8192.0f);
}   // namespace f4m_142b83d90

// @f4 0x142b83dd0
namespace f4m_142b83dd0 {
// src: PC_PDB_2019 0x1429fba40: fCombatCoveredPathSuppressiveFireSuppressorAimAngle. One definition, two functions: its dynamic initializer 0x1429fba40 and its atexit
// destructor 0x142b83dd0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorAimAngle("fCombatCoveredPathSuppressiveFireSuppressorAimAngle", 30.0f);
}   // namespace f4m_142b83dd0

// @f4 0x142b83e10
namespace f4m_142b83e10 {
// src: PC_PDB_2019 0x1429fbab0: fCombatCoveredPathSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fbab0 and its atexit
// destructor 0x142b83e10.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorDistance("fCombatCoveredPathSuppressiveFireSuppressorDistance", 1024.0f);
}   // namespace f4m_142b83e10

// @f4 0x142b83e50
namespace f4m_142b83e50 {
// src: PC_PDB_2019 0x1429fbb20: fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle. One definition, two functions: its dynamic initializer 0x1429fbb20 and its atexit
// destructor 0x142b83e50.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle("fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle", 45.0f);
}   // namespace f4m_142b83e50

// @f4 0x142b83e90
namespace f4m_142b83e90 {
// src: PC_PDB_2019 0x1429fbb90: fCombatCoveredPathSuppressiveFireSuppressorTimeLimit. One definition, two functions: its dynamic initializer 0x1429fbb90 and its atexit
// destructor 0x142b83e90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorTimeLimit("fCombatCoveredPathSuppressiveFireSuppressorTimeLimit", 5.0f);
}   // namespace f4m_142b83e90

// @f4 0x142b83ed0
namespace f4m_142b83ed0 {
// src: PC_PDB_2019 0x1429fbc00: fCombatCoveredPathSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x1429fbc00 and its atexit
// destructor 0x142b83ed0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireThreatDistance("fCombatCoveredPathSuppressiveFireThreatDistance", 1024.0f);
}   // namespace f4m_142b83ed0

// @f4 0x142b83f10
namespace f4m_142b83f10 {
// src: PC_PDB_2019 0x1429fbc70: fCombatCoveredPathThreatLocationAngleThreshold. One definition, two functions: its dynamic initializer 0x1429fbc70 and its atexit
// destructor 0x142b83f10.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationAngleThreshold("fCombatCoveredPathThreatLocationAngleThreshold", 30.0f);
}   // namespace f4m_142b83f10

// @f4 0x142b83f50
namespace f4m_142b83f50 {
// src: PC_PDB_2019 0x1429fbce0: fCombatCoveredPathThreatLocationOffsetMax. One definition, two functions: its dynamic initializer 0x1429fbce0 and its atexit
// destructor 0x142b83f50.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMax("fCombatCoveredPathThreatLocationOffsetMax", 1024.0f);
}   // namespace f4m_142b83f50

// @f4 0x142b83f90
namespace f4m_142b83f90 {
// src: PC_PDB_2019 0x1429fbd50: fCombatCoveredPathThreatLocationOffsetMin. One definition, two functions: its dynamic initializer 0x1429fbd50 and its atexit
// destructor 0x142b83f90.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMin("fCombatCoveredPathThreatLocationOffsetMin", 64.0f);
}   // namespace f4m_142b83f90

// @f4 0x142b83fd0
namespace f4m_142b83fd0 {
// src: PC_PDB_2019 0x1429fbdc0: fCombatCoveredPathUpdatePathDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbdc0 and its atexit
// destructor 0x142b83fd0.
SettingT<GameSettingCollection> fCombatCoveredPathUpdatePathDistanceThreshold("fCombatCoveredPathUpdatePathDistanceThreshold", 1536.0f);
}   // namespace f4m_142b83fd0
