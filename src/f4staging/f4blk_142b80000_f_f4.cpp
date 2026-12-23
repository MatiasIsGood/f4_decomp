// src/f4staging/f4blk_142b80000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b8f010
namespace f4m_142b8f010 {
// src: PC_PDB_2019 0x142a0f230: fCombatStealthPointDrainSoundMult. One definition, two functions: its dynamic initializer 0x142a0f230 and its atexit
// destructor 0x142b8f010.
SettingT<GameSettingCollection> fCombatStealthPointDrainSoundMult("fCombatStealthPointDrainSoundMult", 1.5f);
}   // namespace f4m_142b8f010

// @f4 0x142b8f050
namespace f4m_142b8f050 {
// src: PC_PDB_2019 0x142a0f2a0: fCombatStealthPointDrainVisualMult. One definition, two functions: its dynamic initializer 0x142a0f2a0 and its atexit
// destructor 0x142b8f050.
SettingT<GameSettingCollection> fCombatStealthPointDrainVisualMult("fCombatStealthPointDrainVisualMult", 3.0f);
}   // namespace f4m_142b8f050

// @f4 0x142b8f090
namespace f4m_142b8f090 {
// src: PC_PDB_2019 0x142a0f310: fCombatStealthPointKilledMaxValue. One definition, two functions: its dynamic initializer 0x142a0f310 and its atexit
// destructor 0x142b8f090.
SettingT<GameSettingCollection> fCombatStealthPointKilledMaxValue("fCombatStealthPointKilledMaxValue", 50.0f);
}   // namespace f4m_142b8f090

// @f4 0x142b8f0d0
namespace f4m_142b8f0d0 {
// src: PC_PDB_2019 0x142a0f380: fCombatStealthPointLOSSoundValueThreshold. One definition, two functions: its dynamic initializer 0x142a0f380 and its atexit
// destructor 0x142b8f0d0.
SettingT<GameSettingCollection> fCombatStealthPointLOSSoundValueThreshold("fCombatStealthPointLOSSoundValueThreshold", 50.0f);
}   // namespace f4m_142b8f0d0

// @f4 0x142b8f110
namespace f4m_142b8f110 {
// src: PC_PDB_2019 0x142a0f3f0: fCombatStealthPointMax. One definition, two functions: its dynamic initializer 0x142a0f3f0 and its atexit
// destructor 0x142b8f110.
SettingT<GameSettingCollection> fCombatStealthPointMax("fCombatStealthPointMax", 100.0f);
}   // namespace f4m_142b8f110

// @f4 0x142b8f150
namespace f4m_142b8f150 {
// src: PC_PDB_2019 0x142a0f460: fCombatStealthPointRegenAlertDelayTime. One definition, two functions: its dynamic initializer 0x142a0f460 and its atexit
// destructor 0x142b8f150.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertDelayTime("fCombatStealthPointRegenAlertDelayTime", 10.0f);
}   // namespace f4m_142b8f150

// @f4 0x142b8f190
namespace f4m_142b8f190 {
// src: PC_PDB_2019 0x142a0f4d0: fCombatStealthPointRegenAlertMult. One definition, two functions: its dynamic initializer 0x142a0f4d0 and its atexit
// destructor 0x142b8f190.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertMult("fCombatStealthPointRegenAlertMult", 20.0f);
}   // namespace f4m_142b8f190

// @f4 0x142b8f1d0
namespace f4m_142b8f1d0 {
// src: PC_PDB_2019 0x142a0f540: fCombatStealthPointRegenAttackedDelayTime. One definition, two functions: its dynamic initializer 0x142a0f540 and its atexit
// destructor 0x142b8f1d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenAttackedDelayTime("fCombatStealthPointRegenAttackedDelayTime", 20.0f);
}   // namespace f4m_142b8f1d0

// @f4 0x142b8f210
namespace f4m_142b8f210 {
// src: PC_PDB_2019 0x142a0f5b0: fCombatStealthPointRegenDetectedEventDelayTime. One definition, two functions: its dynamic initializer 0x142a0f5b0 and its atexit
// destructor 0x142b8f210.
SettingT<GameSettingCollection> fCombatStealthPointRegenDetectedEventDelayTime("fCombatStealthPointRegenDetectedEventDelayTime", 12.5f);
}   // namespace f4m_142b8f210

// @f4 0x142b8f250
namespace f4m_142b8f250 {
// src: PC_PDB_2019 0x142a0f620: fCombatStealthPointRegenHostileMult. One definition, two functions: its dynamic initializer 0x142a0f620 and its atexit
// destructor 0x142b8f250.
SettingT<GameSettingCollection> fCombatStealthPointRegenHostileMult("fCombatStealthPointRegenHostileMult", 10.0f);
}   // namespace f4m_142b8f250

// @f4 0x142b8f290
namespace f4m_142b8f290 {
// src: PC_PDB_2019 0x142a0f690: fCombatStealthPointRegenLostDelayTime. One definition, two functions: its dynamic initializer 0x142a0f690 and its atexit
// destructor 0x142b8f290.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostDelayTime("fCombatStealthPointRegenLostDelayTime", 1.0f);
}   // namespace f4m_142b8f290

// @f4 0x142b8f2d0
namespace f4m_142b8f2d0 {
// src: PC_PDB_2019 0x142a0f700: fCombatStealthPointRegenLostMult. One definition, two functions: its dynamic initializer 0x142a0f700 and its atexit
// destructor 0x142b8f2d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostMult("fCombatStealthPointRegenLostMult", 10.0f);
}   // namespace f4m_142b8f2d0

// @f4 0x142b8f310
namespace f4m_142b8f310 {
// src: PC_PDB_2019 0x142a0f770: fCombatStealthPointRegenMin. One definition, two functions: its dynamic initializer 0x142a0f770 and its atexit
// destructor 0x142b8f310.
SettingT<GameSettingCollection> fCombatStealthPointRegenMin("fCombatStealthPointRegenMin", 1.0f);
}   // namespace f4m_142b8f310

// @f4 0x142b8f350
namespace f4m_142b8f350 {
// src: PC_PDB_2019 0x142a0f7e0: fCombatStealthPointRegenSearchLocationDelayTime. One definition, two functions: its dynamic initializer 0x142a0f7e0 and its atexit
// destructor 0x142b8f350.
SettingT<GameSettingCollection> fCombatStealthPointRegenSearchLocationDelayTime("fCombatStealthPointRegenSearchLocationDelayTime", 30.0f);
}   // namespace f4m_142b8f350

// @f4 0x142b8f390
namespace f4m_142b8f390 {
// src: PC_PDB_2019 0x142a0f850: fCombatStealthPointSoundThreshold. One definition, two functions: its dynamic initializer 0x142a0f850 and its atexit
// destructor 0x142b8f390.
SettingT<GameSettingCollection> fCombatStealthPointSoundThreshold("fCombatStealthPointSoundThreshold", 20.0f);
}   // namespace f4m_142b8f390

// @f4 0x142b8f3d0
namespace f4m_142b8f3d0 {
// src: PC_PDB_2019 0x142a0f8c0: fCombatStrafeChanceMax. One definition, two functions: its dynamic initializer 0x142a0f8c0 and its atexit
// destructor 0x142b8f3d0.
SettingT<GameSettingCollection> fCombatStrafeChanceMax("fCombatStrafeChanceMax", 1.0f);
}   // namespace f4m_142b8f3d0

// @f4 0x142b8f410
namespace f4m_142b8f410 {
// src: PC_PDB_2019 0x142a0f930: fCombatStrafeChanceMin. One definition, two functions: its dynamic initializer 0x142a0f930 and its atexit
// destructor 0x142b8f410.
SettingT<GameSettingCollection> fCombatStrafeChanceMin("fCombatStrafeChanceMin", 0.0f);
}   // namespace f4m_142b8f410

// @f4 0x142b8f450
namespace f4m_142b8f450 {
// src: PC_PDB_2019 0x142a0f9a0: fCombatStrafeChanceTargetAimBonus. One definition, two functions: its dynamic initializer 0x142a0f9a0 and its atexit
// destructor 0x142b8f450.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimBonus("fCombatStrafeChanceTargetAimBonus", 0.25f);
}   // namespace f4m_142b8f450

// @f4 0x142b8f490
namespace f4m_142b8f490 {
// src: PC_PDB_2019 0x142a0fa10: fCombatStrafeChanceTargetAimCone. One definition, two functions: its dynamic initializer 0x142a0fa10 and its atexit
// destructor 0x142b8f490.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimCone("fCombatStrafeChanceTargetAimCone", 2.5f);
}   // namespace f4m_142b8f490

// @f4 0x142b8f4d0
namespace f4m_142b8f4d0 {
// src: PC_PDB_2019 0x142a0fa80: fCombatStrafeCrouchChance. One definition, two functions: its dynamic initializer 0x142a0fa80 and its atexit
// destructor 0x142b8f4d0.
SettingT<GameSettingCollection> fCombatStrafeCrouchChance("fCombatStrafeCrouchChance", 0.75f);
}   // namespace f4m_142b8f4d0

// @f4 0x142b8f510
namespace f4m_142b8f510 {
// src: PC_PDB_2019 0x142a0faf0: fCombatStrafeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x142a0faf0 and its atexit
// destructor 0x142b8f510.
SettingT<GameSettingCollection> fCombatStrafeCrouchDistanceMax("fCombatStrafeCrouchDistanceMax", 192.0f);
}   // namespace f4m_142b8f510

// @f4 0x142b8f550
namespace f4m_142b8f550 {
// src: PC_PDB_2019 0x142a0fb60: fCombatStrafeDelayTimeMax. One definition, two functions: its dynamic initializer 0x142a0fb60 and its atexit
// destructor 0x142b8f550.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMax("fCombatStrafeDelayTimeMax", 5.0f);
}   // namespace f4m_142b8f550

// @f4 0x142b8f590
namespace f4m_142b8f590 {
// src: PC_PDB_2019 0x142a0fbd0: fCombatStrafeDelayTimeMin. One definition, two functions: its dynamic initializer 0x142a0fbd0 and its atexit
// destructor 0x142b8f590.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMin("fCombatStrafeDelayTimeMin", 0.5f);
}   // namespace f4m_142b8f590

// @f4 0x142b8f5d0
namespace f4m_142b8f5d0 {
// src: PC_PDB_2019 0x142a0fc40: fCombatStrafeDistanceMax. One definition, two functions: its dynamic initializer 0x142a0fc40 and its atexit
// destructor 0x142b8f5d0.
SettingT<GameSettingCollection> fCombatStrafeDistanceMax("fCombatStrafeDistanceMax", 384.0f);
}   // namespace f4m_142b8f5d0

// @f4 0x142b8f610
namespace f4m_142b8f610 {
// src: PC_PDB_2019 0x142a0fcb0: fCombatStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a0fcb0 and its atexit
// destructor 0x142b8f610.
SettingT<GameSettingCollection> fCombatStrafeDistanceMin("fCombatStrafeDistanceMin", 64.0f);
}   // namespace f4m_142b8f610

// @f4 0x142b8f650
namespace f4m_142b8f650 {
// src: PC_PDB_2019 0x142a0fd20: fCombatStrafeMaxAngle. One definition, two functions: its dynamic initializer 0x142a0fd20 and its atexit
// destructor 0x142b8f650.
SettingT<GameSettingCollection> fCombatStrafeMaxAngle("fCombatStrafeMaxAngle", 45.0f);
}   // namespace f4m_142b8f650

// @f4 0x142b8f690
namespace f4m_142b8f690 {
// src: PC_PDB_2019 0x142a0fd90: fCombatStrafeMinDistanceRadiusMult. One definition, two functions: its dynamic initializer 0x142a0fd90 and its atexit
// destructor 0x142b8f690.
SettingT<GameSettingCollection> fCombatStrafeMinDistanceRadiusMult("fCombatStrafeMinDistanceRadiusMult", 3.0f);
}   // namespace f4m_142b8f690

// @f4 0x142b8f6d0
namespace f4m_142b8f6d0 {
// src: PC_PDB_2019 0x142a0fe00: fCombatStrafeOffsetMult. One definition, two functions: its dynamic initializer 0x142a0fe00 and its atexit
// destructor 0x142b8f6d0.
SettingT<GameSettingCollection> fCombatStrafeOffsetMult("fCombatStrafeOffsetMult", 0.25f);
}   // namespace f4m_142b8f6d0

// @f4 0x142b8f710
namespace f4m_142b8f710 {
// src: PC_PDB_2019 0x142a0fe70: fCombatStrafeShuffleChance. One definition, two functions: its dynamic initializer 0x142a0fe70 and its atexit
// destructor 0x142b8f710.
SettingT<GameSettingCollection> fCombatStrafeShuffleChance("fCombatStrafeShuffleChance", 1.0f);
}   // namespace f4m_142b8f710

// @f4 0x142b8f750
namespace f4m_142b8f750 {
// src: PC_PDB_2019 0x142a0fee0: fCombatStrafeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x142a0fee0 and its atexit
// destructor 0x142b8f750.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceMult("fCombatStrafeShuffleDistanceMult", 0.67f);
}   // namespace f4m_142b8f750

// @f4 0x142b8f790
namespace f4m_142b8f790 {
// src: PC_PDB_2019 0x142a0ff50: fCombatStrafeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x142a0ff50 and its atexit
// destructor 0x142b8f790.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceOffset("fCombatStrafeShuffleDistanceOffset", 192.0f);
}   // namespace f4m_142b8f790

// @f4 0x142b8f7d0
namespace f4m_142b8f7d0 {
// src: PC_PDB_2019 0x142a0ffc0: fCombatSuppressiveFireAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a0ffc0 and its atexit
// destructor 0x142b8f7d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireAdvanceDistance("fCombatSuppressiveFireAdvanceDistance", 128.0f);
}   // namespace f4m_142b8f7d0

// @f4 0x142b8f810
namespace f4m_142b8f810 {
// src: PC_PDB_2019 0x142a10030: fCombatSuppressiveFireFallbackDistance. One definition, two functions: its dynamic initializer 0x142a10030 and its atexit
// destructor 0x142b8f810.
SettingT<GameSettingCollection> fCombatSuppressiveFireFallbackDistance("fCombatSuppressiveFireFallbackDistance", 384.0f);
}   // namespace f4m_142b8f810

// @f4 0x142b8f850
namespace f4m_142b8f850 {
// src: PC_PDB_2019 0x142a100a0: fCombatSuppressiveFireOrderChance. One definition, two functions: its dynamic initializer 0x142a100a0 and its atexit
// destructor 0x142b8f850.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChance("fCombatSuppressiveFireOrderChance", 0.5f);
}   // namespace f4m_142b8f850

// @f4 0x142b8f890
namespace f4m_142b8f890 {
// src: PC_PDB_2019 0x142a10110: fCombatSuppressiveFireOrderChanceFallback. One definition, two functions: its dynamic initializer 0x142a10110 and its atexit
// destructor 0x142b8f890.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChanceFallback("fCombatSuppressiveFireOrderChanceFallback", 1.0f);
}   // namespace f4m_142b8f890

// @f4 0x142b8f8d0
namespace f4m_142b8f8d0 {
// src: PC_PDB_2019 0x142a10180: fCombatSuppressiveFirePathingWaitTime. One definition, two functions: its dynamic initializer 0x142a10180 and its atexit
// destructor 0x142b8f8d0.
SettingT<GameSettingCollection> fCombatSuppressiveFirePathingWaitTime("fCombatSuppressiveFirePathingWaitTime", 0.5f);
}   // namespace f4m_142b8f8d0

// @f4 0x142b8f910
namespace f4m_142b8f910 {
// src: PC_PDB_2019 0x142a101f0: fCombatSuppressiveFireReloadCheckCoverTime. One definition, two functions: its dynamic initializer 0x142a101f0 and its atexit
// destructor 0x142b8f910.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckCoverTime("fCombatSuppressiveFireReloadCheckCoverTime", 1.0f);
}   // namespace f4m_142b8f910

// @f4 0x142b8f950
namespace f4m_142b8f950 {
// src: PC_PDB_2019 0x142a10260: fCombatSuppressiveFireReloadCheckTime. One definition, two functions: its dynamic initializer 0x142a10260 and its atexit
// destructor 0x142b8f950.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckTime("fCombatSuppressiveFireReloadCheckTime", 1.5f);
}   // namespace f4m_142b8f950

// @f4 0x142b8f990
namespace f4m_142b8f990 {
// src: PC_PDB_2019 0x142a102d0: fCombatSuppressiveFireReloadImmediateScoreMult. One definition, two functions: its dynamic initializer 0x142a102d0 and its atexit
// destructor 0x142b8f990.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadImmediateScoreMult("fCombatSuppressiveFireReloadImmediateScoreMult", 0.1f);
}   // namespace f4m_142b8f990

// @f4 0x142b8f9d0
namespace f4m_142b8f9d0 {
// src: PC_PDB_2019 0x142a10340: fCombatSuppressiveFireReloadScoreMult. One definition, two functions: its dynamic initializer 0x142a10340 and its atexit
// destructor 0x142b8f9d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadScoreMult("fCombatSuppressiveFireReloadScoreMult", 0.5f);
}   // namespace f4m_142b8f9d0

// @f4 0x142b8fa10
namespace f4m_142b8fa10 {
// src: PC_PDB_2019 0x142a103b0: fCombatSuppressiveFireScoreAngle. One definition, two functions: its dynamic initializer 0x142a103b0 and its atexit
// destructor 0x142b8fa10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngle("fCombatSuppressiveFireScoreAngle", 30.0f);
}   // namespace f4m_142b8fa10

// @f4 0x142b8fa50
namespace f4m_142b8fa50 {
// src: PC_PDB_2019 0x142a10420: fCombatSuppressiveFireScoreAngleMax. One definition, two functions: its dynamic initializer 0x142a10420 and its atexit
// destructor 0x142b8fa50.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngleMax("fCombatSuppressiveFireScoreAngleMax", 4.0f);
}   // namespace f4m_142b8fa50

// @f4 0x142b8fa90
namespace f4m_142b8fa90 {
// src: PC_PDB_2019 0x142a10490: fCombatSuppressiveFireScoreDistance. One definition, two functions: its dynamic initializer 0x142a10490 and its atexit
// destructor 0x142b8fa90.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistance("fCombatSuppressiveFireScoreDistance", 1024.0f);
}   // namespace f4m_142b8fa90

// @f4 0x142b8fad0
namespace f4m_142b8fad0 {
// src: PC_PDB_2019 0x142a10500: fCombatSuppressiveFireScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a10500 and its atexit
// destructor 0x142b8fad0.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistanceMax("fCombatSuppressiveFireScoreDistanceMax", 16.0f);
}   // namespace f4m_142b8fad0

// @f4 0x142b8fb10
namespace f4m_142b8fb10 {
// src: PC_PDB_2019 0x142a10570: fCombatSuppressiveFireScoreSelf. One definition, two functions: its dynamic initializer 0x142a10570 and its atexit
// destructor 0x142b8fb10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreSelf("fCombatSuppressiveFireScoreSelf", 0.05f);
}   // namespace f4m_142b8fb10

// @f4 0x142b8fb50
namespace f4m_142b8fb50 {
// src: PC_PDB_2019 0x142a105e0: fCombatSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x142a105e0 and its atexit
// destructor 0x142b8fb50.
SettingT<GameSettingCollection> fCombatSuppressiveFireThreatDistance("fCombatSuppressiveFireThreatDistance", 256.0f);
}   // namespace f4m_142b8fb50

// @f4 0x142b8fb90
namespace f4m_142b8fb90 {
// src: PC_PDB_2019 0x142a10650: fCombatSurroundDistanceMax. One definition, two functions: its dynamic initializer 0x142a10650 and its atexit
// destructor 0x142b8fb90.
SettingT<GameSettingCollection> fCombatSurroundDistanceMax("fCombatSurroundDistanceMax", 384.0f);
}   // namespace f4m_142b8fb90

// @f4 0x142b8fbd0
namespace f4m_142b8fbd0 {
// src: PC_PDB_2019 0x142a106c0: fCombatSurroundDistanceMin. One definition, two functions: its dynamic initializer 0x142a106c0 and its atexit
// destructor 0x142b8fbd0.
SettingT<GameSettingCollection> fCombatSurroundDistanceMin("fCombatSurroundDistanceMin", 128.0f);
}   // namespace f4m_142b8fbd0

// @f4 0x142b8fc10
namespace f4m_142b8fc10 {
// src: PC_PDB_2019 0x142a10730: fCombatTargetEngagedLastSeenDistance. One definition, two functions: its dynamic initializer 0x142a10730 and its atexit
// destructor 0x142b8fc10.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenDistance("fCombatTargetEngagedLastSeenDistance", 128.0f);
}   // namespace f4m_142b8fc10

// @f4 0x142b8fc50
namespace f4m_142b8fc50 {
// src: PC_PDB_2019 0x142a107a0: fCombatTargetEngagedLastSeenTimeMax. One definition, two functions: its dynamic initializer 0x142a107a0 and its atexit
// destructor 0x142b8fc50.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMax("fCombatTargetEngagedLastSeenTimeMax", 8.0f);
}   // namespace f4m_142b8fc50

// @f4 0x142b8fc90
namespace f4m_142b8fc90 {
// src: PC_PDB_2019 0x142a10810: fCombatTargetEngagedLastSeenTimeMin. One definition, two functions: its dynamic initializer 0x142a10810 and its atexit
// destructor 0x142b8fc90.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMin("fCombatTargetEngagedLastSeenTimeMin", 3.0f);
}   // namespace f4m_142b8fc90

// @f4 0x142b8fcd0
namespace f4m_142b8fcd0 {
// src: PC_PDB_2019 0x142a10880: fCombatTargetLocationAvoidNodeRadiusOffset. One definition, two functions: its dynamic initializer 0x142a10880 and its atexit
// destructor 0x142b8fcd0.
SettingT<GameSettingCollection> fCombatTargetLocationAvoidNodeRadiusOffset("fCombatTargetLocationAvoidNodeRadiusOffset", -16.0f);
}   // namespace f4m_142b8fcd0

// @f4 0x142b8fd10
namespace f4m_142b8fd10 {
// src: PC_PDB_2019 0x142a108f0: fCombatTargetLocationCurrentReservationDistanceMult. One definition, two functions: its dynamic initializer 0x142a108f0 and its atexit
// destructor 0x142b8fd10.
SettingT<GameSettingCollection> fCombatTargetLocationCurrentReservationDistanceMult("fCombatTargetLocationCurrentReservationDistanceMult", 0.75f);
}   // namespace f4m_142b8fd10

// @f4 0x142b8fd50
namespace f4m_142b8fd50 {
// src: PC_PDB_2019 0x142a10960: fCombatTargetLocationGoalDistanceOffsetAngle. One definition, two functions: its dynamic initializer 0x142a10960 and its atexit
// destructor 0x142b8fd50.
SettingT<GameSettingCollection> fCombatTargetLocationGoalDistanceOffsetAngle("fCombatTargetLocationGoalDistanceOffsetAngle", 120.0f);
}   // namespace f4m_142b8fd50

// @f4 0x142b8fd90
namespace f4m_142b8fd90 {
// src: PC_PDB_2019 0x142a109d0: fCombatTargetLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a109d0 and its atexit
// destructor 0x142b8fd90.
SettingT<GameSettingCollection> fCombatTargetLocationMaxDistance("fCombatTargetLocationMaxDistance", 2048.0f);
}   // namespace f4m_142b8fd90

// @f4 0x142b8fdd0
namespace f4m_142b8fdd0 {
// src: PC_PDB_2019 0x142a10a40: fCombatTargetLocationMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a10a40 and its atexit
// destructor 0x142b8fdd0.
SettingT<GameSettingCollection> fCombatTargetLocationMinDistanceMult("fCombatTargetLocationMinDistanceMult", 0.67f);
}   // namespace f4m_142b8fdd0

// @f4 0x142b8fe10
namespace f4m_142b8fe10 {
// src: PC_PDB_2019 0x142a10ab0: fCombatTargetLocationRadiusSizeMult. One definition, two functions: its dynamic initializer 0x142a10ab0 and its atexit
// destructor 0x142b8fe10.
SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult("fCombatTargetLocationRadiusSizeMult", 1.25f);
}   // namespace f4m_142b8fe10

// @f4 0x142b8fe50
namespace f4m_142b8fe50 {
// src: PC_PDB_2019 0x142a10b20: fCombatTargetLocationRepositionAngleMult. One definition, two functions: its dynamic initializer 0x142a10b20 and its atexit
// destructor 0x142b8fe50.
SettingT<GameSettingCollection> fCombatTargetLocationRepositionAngleMult("fCombatTargetLocationRepositionAngleMult", 0.67f);
}   // namespace f4m_142b8fe50

// @f4 0x142b8fe90
namespace f4m_142b8fe90 {
// src: PC_PDB_2019 0x142a10b90: fCombatTargetLocationWidthMax. One definition, two functions: its dynamic initializer 0x142a10b90 and its atexit
// destructor 0x142b8fe90.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMax("fCombatTargetLocationWidthMax", 180.0f);
}   // namespace f4m_142b8fe90

// @f4 0x142b8fed0
namespace f4m_142b8fed0 {
// src: PC_PDB_2019 0x142a10c00: fCombatTargetLocationWidthMin. One definition, two functions: its dynamic initializer 0x142a10c00 and its atexit
// destructor 0x142b8fed0.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMin("fCombatTargetLocationWidthMin", 10.0f);
}   // namespace f4m_142b8fed0

// @f4 0x142b8ff10
namespace f4m_142b8ff10 {
// src: PC_PDB_2019 0x142a10c70: fCombatTargetLocationWidthSizeMult. One definition, two functions: its dynamic initializer 0x142a10c70 and its atexit
// destructor 0x142b8ff10.
SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult("fCombatTargetLocationWidthSizeMult", 2.0f);
}   // namespace f4m_142b8ff10

// @f4 0x142b8ff50
namespace f4m_142b8ff50 {
// src: PC_PDB_2019 0x142a10ce0: fCombatTargetRecentlySeenTime. One definition, two functions: its dynamic initializer 0x142a10ce0 and its atexit
// destructor 0x142b8ff50.
SettingT<GameSettingCollection> fCombatTargetRecentlySeenTime("fCombatTargetRecentlySeenTime", 15.0f);
}   // namespace f4m_142b8ff50

// @f4 0x142b8ff90
namespace f4m_142b8ff90 {
// src: PC_PDB_2019 0x142a10d50: fCombatTargetRefValidMinDistance. One definition, two functions: its dynamic initializer 0x142a10d50 and its atexit
// destructor 0x142b8ff90.
SettingT<GameSettingCollection> fCombatTargetRefValidMinDistance("fCombatTargetRefValidMinDistance", 256.0f);
}   // namespace f4m_142b8ff90

// @f4 0x142b8ffd0
namespace f4m_142b8ffd0 {
// src: PC_PDB_2019 0x142a10dc0: fCombatTargetSelectorAimConeOffset. One definition, two functions: its dynamic initializer 0x142a10dc0 and its atexit
// destructor 0x142b8ffd0.
SettingT<GameSettingCollection> fCombatTargetSelectorAimConeOffset("fCombatTargetSelectorAimConeOffset", 15.0f);
}   // namespace f4m_142b8ffd0
