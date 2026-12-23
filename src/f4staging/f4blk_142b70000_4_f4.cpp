// src/f4staging/f4blk_142b70000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b74010
namespace f4m_142b74010 {
// src: PC_PDB_2019 0x1429e0230: fAVDHealthStartEndMult. One definition, two functions: its dynamic initializer 0x1429e0230 and its atexit
// destructor 0x142b74010.
SettingT<GameSettingCollection> fAVDHealthStartEndMult("fAVDHealthStartEndMult", 10.0f);
}   // namespace f4m_142b74010

// @f4 0x142b74050
namespace f4m_142b74050 {
// src: PC_PDB_2019 0x1429e02a0: fAVDMeleeDamageMult. One definition, two functions: its dynamic initializer 0x1429e02a0 and its atexit
// destructor 0x142b74050.
SettingT<GameSettingCollection> fAVDMeleeDamageMult("fAVDMeleeDamageMult", 0.01f);
}   // namespace f4m_142b74050

// @f4 0x142b74090
namespace f4m_142b74090 {
// src: PC_PDB_2019 0x1429e0310: fAVDUnarmedDamageMult. One definition, two functions: its dynamic initializer 0x1429e0310 and its atexit
// destructor 0x142b74090.
SettingT<GameSettingCollection> fAVDUnarmedDamageMult("fAVDUnarmedDamageMult", 0.5f);
}   // namespace f4m_142b74090

// @f4 0x142b740d0
namespace f4m_142b740d0 {
// src: PC_PDB_2019 0x1429e0380: fActionPointsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e0380 and its atexit
// destructor 0x142b740d0.
SettingT<GameSettingCollection> fActionPointsRegenDelayMax("fActionPointsRegenDelayMax", 5.0f);
}   // namespace f4m_142b740d0

// @f4 0x142b74110
namespace f4m_142b74110 {
// src: PC_PDB_2019 0x1429e03f0: fActorAlertSoundTimer. One definition, two functions: its dynamic initializer 0x1429e03f0 and its atexit
// destructor 0x142b74110.
SettingT<GameSettingCollection> fActorAlertSoundTimer("fActorAlertSoundTimer", 2.0f);
}   // namespace f4m_142b74110

// @f4 0x142b74150
namespace f4m_142b74150 {
// src: PC_PDB_2019 0x1429e0460: fActorAlphaFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e0460 and its atexit
// destructor 0x142b74150.
SettingT<GameSettingCollection> fActorAlphaFadeSeconds("fActorAlphaFadeSeconds", 1.0f);
}   // namespace f4m_142b74150

// @f4 0x142b74190
namespace f4m_142b74190 {
// src: PC_PDB_2019 0x1429e04d0: fActorDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x1429e04d0 and its atexit
// destructor 0x142b74190.
SettingT<GameSettingCollection> fActorDefaultTurningSpeed("fActorDefaultTurningSpeed", 6.2831855f);
}   // namespace f4m_142b74190

// @f4 0x142b741d0
namespace f4m_142b741d0 {
// src: PC_PDB_2019 0x1429e0540: fActorLookingHeightMult. One definition, two functions: its dynamic initializer 0x1429e0540 and its atexit
// destructor 0x142b741d0.
SettingT<GameSettingCollection> fActorLookingHeightMult("fActorLookingHeightMult", 0.75f);
}   // namespace f4m_142b741d0

// @f4 0x142b74210
namespace f4m_142b74210 {
// src: PC_PDB_2019 0x1429e05b0: fActorTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e05b0 and its atexit
// destructor 0x142b74210.
SettingT<GameSettingCollection> fActorTeleportFadeSeconds("fActorTeleportFadeSeconds", 0.5f);
}   // namespace f4m_142b74210

// @f4 0x142b74250
namespace f4m_142b74250 {
// src: PC_PDB_2019 0x1429e0620: fAggroRadiusViolatedAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0620 and its atexit
// destructor 0x142b74250.
SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult("fAggroRadiusViolatedAttackRadiusMult", 0.67f);
}   // namespace f4m_142b74250

// @f4 0x142b74290
namespace f4m_142b74290 {
// src: PC_PDB_2019 0x1429e0690: fAggroRadiusViolatedCheckProjectileDistance. One definition, two functions: its dynamic initializer 0x1429e0690 and its atexit
// destructor 0x142b74290.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileDistance("fAggroRadiusViolatedCheckProjectileDistance", 384.0f);
}   // namespace f4m_142b74290

// @f4 0x142b742d0
namespace f4m_142b742d0 {
// src: PC_PDB_2019 0x1429e0700: fAggroRadiusViolatedCheckProjectileTime. One definition, two functions: its dynamic initializer 0x1429e0700 and its atexit
// destructor 0x142b742d0.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileTime("fAggroRadiusViolatedCheckProjectileTime", 0.1f);
}   // namespace f4m_142b742d0

// @f4 0x142b74310
namespace f4m_142b74310 {
// src: PC_PDB_2019 0x1429e0770: fAggroRadiusViolatedWarnAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0770 and its atexit
// destructor 0x142b74310.
SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult("fAggroRadiusViolatedWarnAttackRadiusMult", 0.33f);
}   // namespace f4m_142b74310

// @f4 0x142b74350
namespace f4m_142b74350 {
// src: PC_PDB_2019 0x1429e07e0: fAiAcquireKillBase. One definition, two functions: its dynamic initializer 0x1429e07e0 and its atexit
// destructor 0x142b74350.
SettingT<GameSettingCollection> fAiAcquireKillBase("fAiAcquireKillBase", 50.0f);
}   // namespace f4m_142b74350

// @f4 0x142b74390
namespace f4m_142b74390 {
// src: PC_PDB_2019 0x1429e0850: fAiAcquireKillMult. One definition, two functions: its dynamic initializer 0x1429e0850 and its atexit
// destructor 0x142b74390.
SettingT<GameSettingCollection> fAiAcquireKillMult("fAiAcquireKillMult", -1.0f);
}   // namespace f4m_142b74390

// @f4 0x142b743d0
namespace f4m_142b743d0 {
// src: PC_PDB_2019 0x1429e08c0: fAiAcquirePickBase. One definition, two functions: its dynamic initializer 0x1429e08c0 and its atexit
// destructor 0x142b743d0.
SettingT<GameSettingCollection> fAiAcquirePickBase("fAiAcquirePickBase", 0.0f);
}   // namespace f4m_142b743d0

// @f4 0x142b74410
namespace f4m_142b74410 {
// src: PC_PDB_2019 0x1429e0930: fAiAcquirePickMult. One definition, two functions: its dynamic initializer 0x1429e0930 and its atexit
// destructor 0x142b74410.
SettingT<GameSettingCollection> fAiAcquirePickMult("fAiAcquirePickMult", -1.0f);
}   // namespace f4m_142b74410

// @f4 0x142b74450
namespace f4m_142b74450 {
// src: PC_PDB_2019 0x1429e09a0: fAiAcquireStealBase. One definition, two functions: its dynamic initializer 0x1429e09a0 and its atexit
// destructor 0x142b74450.
SettingT<GameSettingCollection> fAiAcquireStealBase("fAiAcquireStealBase", 0.0f);
}   // namespace f4m_142b74450

// @f4 0x142b74490
namespace f4m_142b74490 {
// src: PC_PDB_2019 0x1429e0a10: fAiAcquireStealMult. One definition, two functions: its dynamic initializer 0x1429e0a10 and its atexit
// destructor 0x142b74490.
SettingT<GameSettingCollection> fAiAcquireStealMult("fAiAcquireStealMult", -1.0f);
}   // namespace f4m_142b74490

// @f4 0x142b744d0
namespace f4m_142b744d0 {
// src: PC_PDB_2019 0x1429e0a80: fAmbushOverRideRadiusforPlayerDetection. One definition, two functions: its dynamic initializer 0x1429e0a80 and its atexit
// destructor 0x142b744d0.
SettingT<GameSettingCollection> fAmbushOverRideRadiusforPlayerDetection("fAmbushOverRideRadiusforPlayerDetection", 1000.0f);
}   // namespace f4m_142b744d0

// @f4 0x142b74510
namespace f4m_142b74510 {
// src: PC_PDB_2019 0x1429e0af0: fAttractionObjectRememberOccluded. One definition, two functions: its dynamic initializer 0x1429e0af0 and its atexit
// destructor 0x142b74510.
SettingT<GameSettingCollection> fAttractionObjectRememberOccluded("fAttractionObjectRememberOccluded", 1.0f);
}   // namespace f4m_142b74510

// @f4 0x142b74550
namespace f4m_142b74550 {
// src: PC_PDB_2019 0x1429e0b60: fAttractionObjectRememberVisible. One definition, two functions: its dynamic initializer 0x1429e0b60 and its atexit
// destructor 0x142b74550.
SettingT<GameSettingCollection> fAttractionObjectRememberVisible("fAttractionObjectRememberVisible", 10.0f);
}   // namespace f4m_142b74550

// @f4 0x142b74590
namespace f4m_142b74590 {
// src: PC_PDB_2019 0x1429e0bd0: fAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e0bd0 and its atexit
// destructor 0x142b74590.
SettingT<GameSettingCollection> fAvoidPlayerDistance("fAvoidPlayerDistance", 100.0f);
}   // namespace f4m_142b74590

// @f4 0x142b745d0
namespace f4m_142b745d0 {
// src: PC_PDB_2019 0x1429e0c60: fBarterBuyMax. One definition, two functions: its dynamic initializer 0x1429e0c60 and its atexit
// destructor 0x142b745d0.
SettingT<GameSettingCollection> fBarterBuyMax("fBarterBuyMax", 1.05f);
}   // namespace f4m_142b745d0

// @f4 0x142b74610
namespace f4m_142b74610 {
// src: PC_PDB_2019 0x1429e0cd0: fBarterMax. One definition, two functions: its dynamic initializer 0x1429e0cd0 and its atexit
// destructor 0x142b74610.
SettingT<GameSettingCollection> fBarterMax("fBarterMax", 2.5f);
}   // namespace f4m_142b74610

// @f4 0x142b74650
namespace f4m_142b74650 {
// src: PC_PDB_2019 0x1429e0d40: fBarterMin. One definition, two functions: its dynamic initializer 0x1429e0d40 and its atexit
// destructor 0x142b74650.
SettingT<GameSettingCollection> fBarterMin("fBarterMin", 1.5f);
}   // namespace f4m_142b74650

// @f4 0x142b74690
namespace f4m_142b74690 {
// src: PC_PDB_2019 0x1429e0db0: fBarterSellMax. One definition, two functions: its dynamic initializer 0x1429e0db0 and its atexit
// destructor 0x142b74690.
SettingT<GameSettingCollection> fBarterSellMax("fBarterSellMax", 0.95f);
}   // namespace f4m_142b74690

// @f4 0x142b746d0
namespace f4m_142b746d0 {
// src: PC_PDB_2019 0x1429e0e20: fBigBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e0e20 and its atexit
// destructor 0x142b746d0.
SettingT<GameSettingCollection> fBigBumpSpeed("fBigBumpSpeed", 600.0f);
}   // namespace f4m_142b746d0

// @f4 0x142b74710
namespace f4m_142b74710 {
// src: PC_PDB_2019 0x1429e0e90: fBleedoutCheck. One definition, two functions: its dynamic initializer 0x1429e0e90 and its atexit
// destructor 0x142b74710.
SettingT<GameSettingCollection> fBleedoutCheck("fBleedoutCheck", 1.0f);
}   // namespace f4m_142b74710

// @f4 0x142b74750
namespace f4m_142b74750 {
// src: PC_PDB_2019 0x1429e0f00: fBleedoutDefault. One definition, two functions: its dynamic initializer 0x1429e0f00 and its atexit
// destructor 0x142b74750.
SettingT<GameSettingCollection> fBleedoutDefault("fBleedoutDefault", 0.2f);
}   // namespace f4m_142b74750

// @f4 0x142b74790
namespace f4m_142b74790 {
// src: PC_PDB_2019 0x1429e0f70: fBleedoutMin. One definition, two functions: its dynamic initializer 0x1429e0f70 and its atexit
// destructor 0x142b74790.
SettingT<GameSettingCollection> fBleedoutMin("fBleedoutMin", 5.0f);
}   // namespace f4m_142b74790

// @f4 0x142b747d0
namespace f4m_142b747d0 {
// src: PC_PDB_2019 0x1429e0fe0: fBleedoutRate. One definition, two functions: its dynamic initializer 0x1429e0fe0 and its atexit
// destructor 0x142b747d0.
SettingT<GameSettingCollection> fBleedoutRate("fBleedoutRate", 15.0f);
}   // namespace f4m_142b747d0

// @f4 0x142b74810
namespace f4m_142b74810 {
// src: PC_PDB_2019 0x1429e1050: fBleedoutRecover. One definition, two functions: its dynamic initializer 0x1429e1050 and its atexit
// destructor 0x142b74810.
SettingT<GameSettingCollection> fBleedoutRecover("fBleedoutRecover", 0.0f);
}   // namespace f4m_142b74810

// @f4 0x142b74850
namespace f4m_142b74850 {
// src: PC_PDB_2019 0x1429e10c0: fBowHoldTimer. One definition, two functions: its dynamic initializer 0x1429e10c0 and its atexit
// destructor 0x142b74850.
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);
}   // namespace f4m_142b74850

// @f4 0x142b74890
namespace f4m_142b74890 {
// src: PC_PDB_2019 0x1429e1130: fBribeCostCurve. One definition, two functions: its dynamic initializer 0x1429e1130 and its atexit
// destructor 0x142b74890.
SettingT<GameSettingCollection> fBribeCostCurve("fBribeCostCurve", 1.5f);
}   // namespace f4m_142b74890

// @f4 0x142b748d0
namespace f4m_142b748d0 {
// src: PC_PDB_2019 0x1429e11a0: fBribeMoralityMult. One definition, two functions: its dynamic initializer 0x1429e11a0 and its atexit
// destructor 0x142b748d0.
SettingT<GameSettingCollection> fBribeMoralityMult("fBribeMoralityMult", 1.0f);
}   // namespace f4m_142b748d0

// @f4 0x142b74910
namespace f4m_142b74910 {
// src: PC_PDB_2019 0x1429e1210: fBribeNPCLevelMult. One definition, two functions: its dynamic initializer 0x1429e1210 and its atexit
// destructor 0x142b74910.
SettingT<GameSettingCollection> fBribeNPCLevelMult("fBribeNPCLevelMult", 0.1f);
}   // namespace f4m_142b74910

// @f4 0x142b74950
namespace f4m_142b74950 {
// src: PC_PDB_2019 0x1429e1280: fBribeScale. One definition, two functions: its dynamic initializer 0x1429e1280 and its atexit
// destructor 0x142b74950.
SettingT<GameSettingCollection> fBribeScale("fBribeScale", 1.0f);
}   // namespace f4m_142b74950

// @f4 0x142b74990
namespace f4m_142b74990 {
// src: PC_PDB_2019 0x1429e12f0: fBribeSpeechcraftMult. One definition, two functions: its dynamic initializer 0x1429e12f0 and its atexit
// destructor 0x142b74990.
SettingT<GameSettingCollection> fBribeSpeechcraftMult("fBribeSpeechcraftMult", 0.03f);
}   // namespace f4m_142b74990

// @f4 0x142b749d0
namespace f4m_142b749d0 {
// src: PC_PDB_2019 0x1429e1360: fBumpReactionIdealMoveDist. One definition, two functions: its dynamic initializer 0x1429e1360 and its atexit
// destructor 0x142b749d0.
SettingT<GameSettingCollection> fBumpReactionIdealMoveDist("fBumpReactionIdealMoveDist", 150.0f);
}   // namespace f4m_142b749d0

// @f4 0x142b74a10
namespace f4m_142b74a10 {
// src: PC_PDB_2019 0x1429e13d0: fBumpReactionMaxMoveDist. One definition, two functions: its dynamic initializer 0x1429e13d0 and its atexit
// destructor 0x142b74a10.
SettingT<GameSettingCollection> fBumpReactionMaxMoveDist("fBumpReactionMaxMoveDist", 500.0f);
}   // namespace f4m_142b74a10

// @f4 0x142b74a50
namespace f4m_142b74a50 {
// src: PC_PDB_2019 0x1429e1440: fBumpReactionMinMoveDist. One definition, two functions: its dynamic initializer 0x1429e1440 and its atexit
// destructor 0x142b74a50.
SettingT<GameSettingCollection> fBumpReactionMinMoveDist("fBumpReactionMinMoveDist", 50.0f);
}   // namespace f4m_142b74a50

// @f4 0x142b74a90
namespace f4m_142b74a90 {
// src: PC_PDB_2019 0x1429e14b0: fBumpReactionSmallDelayTime. One definition, two functions: its dynamic initializer 0x1429e14b0 and its atexit
// destructor 0x142b74a90.
SettingT<GameSettingCollection> fBumpReactionSmallDelayTime("fBumpReactionSmallDelayTime", 5.0f);
}   // namespace f4m_142b74a90

// @f4 0x142b74ad0
namespace f4m_142b74ad0 {
// src: PC_PDB_2019 0x1429e1520: fBumpReactionSmallWaitTimer. One definition, two functions: its dynamic initializer 0x1429e1520 and its atexit
// destructor 0x142b74ad0.
SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer("fBumpReactionSmallWaitTimer", 5.0f);
}   // namespace f4m_142b74ad0

// @f4 0x142b74b10
namespace f4m_142b74b10 {
// src: PC_PDB_2019 0x1429e1590: fCheckDeadBodyTimer. One definition, two functions: its dynamic initializer 0x1429e1590 and its atexit
// destructor 0x142b74b10.
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 20.0f);
}   // namespace f4m_142b74b10

// @f4 0x142b74b50
namespace f4m_142b74b50 {
// src: PC_PDB_2019 0x1429e1600: fClosetoPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e1600 and its atexit
// destructor 0x142b74b50.
SettingT<GameSettingCollection> fClosetoPlayerDistance("fClosetoPlayerDistance", 800.0f);
}   // namespace f4m_142b74b50

// @f4 0x142b74b90
namespace f4m_142b74b90 {
// src: PC_PDB_2019 0x1429e1670: fCombatActionPointsRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1670 and its atexit
// destructor 0x142b74b90.
SettingT<GameSettingCollection> fCombatActionPointsRegenRateMult("fCombatActionPointsRegenRateMult", 0.75f);
}   // namespace f4m_142b74b90

// @f4 0x142b74bd0
namespace f4m_142b74bd0 {
// src: PC_PDB_2019 0x1429e16e0: fCombatAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e16e0 and its atexit
// destructor 0x142b74bd0.
SettingT<GameSettingCollection> fCombatAngleTolerance("fCombatAngleTolerance", 1.0f);
}   // namespace f4m_142b74bd0

// @f4 0x142b74c10
namespace f4m_142b74c10 {
// src: PC_PDB_2019 0x1429e1750: fCombatConditionRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1750 and its atexit
// destructor 0x142b74c10.
SettingT<GameSettingCollection> fCombatConditionRegenRateMult("fCombatConditionRegenRateMult", 0.2f);
}   // namespace f4m_142b74c10

// @f4 0x142b74c50
namespace f4m_142b74c50 {
// src: PC_PDB_2019 0x1429e17c0: fCombatHealthRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e17c0 and its atexit
// destructor 0x142b74c50.
SettingT<GameSettingCollection> fCombatHealthRegenRateMult("fCombatHealthRegenRateMult", 0.75f);
}   // namespace f4m_142b74c50

// @f4 0x142b74c90
namespace f4m_142b74c90 {
// src: PC_PDB_2019 0x1429e1830: fCombatRoundAmount. One definition, two functions: its dynamic initializer 0x1429e1830 and its atexit
// destructor 0x142b74c90.
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);
}   // namespace f4m_142b74c90

// @f4 0x142b74cd0
namespace f4m_142b74cd0 {
// src: PC_PDB_2019 0x1429e18a0: fCommandRequestPickDistance. One definition, two functions: its dynamic initializer 0x1429e18a0 and its atexit
// destructor 0x142b74cd0.
SettingT<GameSettingCollection> fCommandRequestPickDistance("fCommandRequestPickDistance", 2000.0f);
}   // namespace f4m_142b74cd0

// @f4 0x142b74d10
namespace f4m_142b74d10 {
// src: PC_PDB_2019 0x1429e1910: fCommandRunDistance. One definition, two functions: its dynamic initializer 0x1429e1910 and its atexit
// destructor 0x142b74d10.
SettingT<GameSettingCollection> fCommandRunDistance("fCommandRunDistance", 500.0f);
}   // namespace f4m_142b74d10

// @f4 0x142b74d50
namespace f4m_142b74d50 {
// src: PC_PDB_2019 0x1429e1980: fConditionRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e1980 and its atexit
// destructor 0x142b74d50.
SettingT<GameSettingCollection> fConditionRegenDelayMax("fConditionRegenDelayMax", 15.0f);
}   // namespace f4m_142b74d50

// @f4 0x142b74d90
namespace f4m_142b74d90 {
// src: PC_PDB_2019 0x1429e19f0: fCrimeAlarmRespMult. One definition, two functions: its dynamic initializer 0x1429e19f0 and its atexit
// destructor 0x142b74d90.
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);
}   // namespace f4m_142b74d90

// @f4 0x142b74dd0
namespace f4m_142b74dd0 {
// src: PC_PDB_2019 0x1429e1a60: fCrimeFavorMult. One definition, two functions: its dynamic initializer 0x1429e1a60 and its atexit
// destructor 0x142b74dd0.
SettingT<GameSettingCollection> fCrimeFavorMult("fCrimeFavorMult", 1.0f);
}   // namespace f4m_142b74dd0

// @f4 0x142b74e10
namespace f4m_142b74e10 {
// src: PC_PDB_2019 0x1429e1ad0: fCrimePersonalRegardMult. One definition, two functions: its dynamic initializer 0x1429e1ad0 and its atexit
// destructor 0x142b74e10.
SettingT<GameSettingCollection> fCrimePersonalRegardMult("fCrimePersonalRegardMult", 1.0f);
}   // namespace f4m_142b74e10

// @f4 0x142b74e50
namespace f4m_142b74e50 {
// src: PC_PDB_2019 0x1429e1b40: fCrimeRegardMult. One definition, two functions: its dynamic initializer 0x1429e1b40 and its atexit
// destructor 0x142b74e50.
SettingT<GameSettingCollection> fCrimeRegardMult("fCrimeRegardMult", 0.25f);
}   // namespace f4m_142b74e50

// @f4 0x142b74e90
namespace f4m_142b74e90 {
// src: PC_PDB_2019 0x1429e1bb0: fCrimeSoundBase. One definition, two functions: its dynamic initializer 0x1429e1bb0 and its atexit
// destructor 0x142b74e90.
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);
}   // namespace f4m_142b74e90

// @f4 0x142b74ed0
namespace f4m_142b74ed0 {
// src: PC_PDB_2019 0x1429e1c20: fCrimeSoundMult. One definition, two functions: its dynamic initializer 0x1429e1c20 and its atexit
// destructor 0x142b74ed0.
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);
}   // namespace f4m_142b74ed0

// @f4 0x142b74f10
namespace f4m_142b74f10 {
// src: PC_PDB_2019 0x1429e1c90: fCrimeWitnessRegardMult. One definition, two functions: its dynamic initializer 0x1429e1c90 and its atexit
// destructor 0x142b74f10.
SettingT<GameSettingCollection> fCrimeWitnessRegardMult("fCrimeWitnessRegardMult", 0.25f);
}   // namespace f4m_142b74f10

// @f4 0x142b74f50
namespace f4m_142b74f50 {
// src: PC_PDB_2019 0x1429e1d00: fDeadReactionDistance. One definition, two functions: its dynamic initializer 0x1429e1d00 and its atexit
// destructor 0x142b74f50.
SettingT<GameSettingCollection> fDeadReactionDistance("fDeadReactionDistance", 400.0f);
}   // namespace f4m_142b74f50

// @f4 0x142b74f90
namespace f4m_142b74f90 {
// src: PC_PDB_2019 0x1429e1d70: fDefaultAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e1d70 and its atexit
// destructor 0x142b74f90.
SettingT<GameSettingCollection> fDefaultAngleTolerance("fDefaultAngleTolerance", 5.0f);
}   // namespace f4m_142b74f90

// @f4 0x142b74fd0
namespace f4m_142b74fd0 {
// src: PC_PDB_2019 0x1429e1de0: fDefaultBowSpeedBonus. One definition, two functions: its dynamic initializer 0x1429e1de0 and its atexit
// destructor 0x142b74fd0.
SettingT<GameSettingCollection> fDefaultBowSpeedBonus("fDefaultBowSpeedBonus", 0.5f);
}   // namespace f4m_142b74fd0
