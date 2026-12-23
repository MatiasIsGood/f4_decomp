// src/f4staging/f4blk_142b80000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b88010
namespace f4m_142b88010 {
// src: PC_PDB_2019 0x142a02e30: fCombatInventoryRangedScoreMult. One definition, two functions: its dynamic initializer 0x142a02e30 and its atexit
// destructor 0x142b88010.
SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult("fCombatInventoryRangedScoreMult", 2.0f);
}   // namespace f4m_142b88010

// @f4 0x142b88050
namespace f4m_142b88050 {
// src: PC_PDB_2019 0x142a02ea0: fCombatInventoryResourceCurrentRequiredMult. One definition, two functions: its dynamic initializer 0x142a02ea0 and its atexit
// destructor 0x142b88050.
SettingT<GameSettingCollection> fCombatInventoryResourceCurrentRequiredMult("fCombatInventoryResourceCurrentRequiredMult", 1.0f);
}   // namespace f4m_142b88050

// @f4 0x142b88090
namespace f4m_142b88090 {
// src: PC_PDB_2019 0x142a02f10: fCombatInventoryResourceDesiredRequiredMult. One definition, two functions: its dynamic initializer 0x142a02f10 and its atexit
// destructor 0x142b88090.
SettingT<GameSettingCollection> fCombatInventoryResourceDesiredRequiredMult("fCombatInventoryResourceDesiredRequiredMult", 2.0f);
}   // namespace f4m_142b88090

// @f4 0x142b880d0
namespace f4m_142b880d0 {
// src: PC_PDB_2019 0x142a02f80: fCombatInventoryResourceRegenTime. One definition, two functions: its dynamic initializer 0x142a02f80 and its atexit
// destructor 0x142b880d0.
SettingT<GameSettingCollection> fCombatInventoryResourceRegenTime("fCombatInventoryResourceRegenTime", 3.0f);
}   // namespace f4m_142b880d0

// @f4 0x142b88110
namespace f4m_142b88110 {
// src: PC_PDB_2019 0x142a02ff0: fCombatInventoryShieldEquipRange. One definition, two functions: its dynamic initializer 0x142a02ff0 and its atexit
// destructor 0x142b88110.
SettingT<GameSettingCollection> fCombatInventoryShieldEquipRange("fCombatInventoryShieldEquipRange", 256.0f);
}   // namespace f4m_142b88110

// @f4 0x142b88150
namespace f4m_142b88150 {
// src: PC_PDB_2019 0x142a03060: fCombatInventoryThrownEquipRange. One definition, two functions: its dynamic initializer 0x142a03060 and its atexit
// destructor 0x142b88150.
SettingT<GameSettingCollection> fCombatInventoryThrownEquipRange("fCombatInventoryThrownEquipRange", 512.0f);
}   // namespace f4m_142b88150

// @f4 0x142b88190
namespace f4m_142b88190 {
// src: PC_PDB_2019 0x142a030d0: fCombatInventoryTorchEquipRange. One definition, two functions: its dynamic initializer 0x142a030d0 and its atexit
// destructor 0x142b88190.
SettingT<GameSettingCollection> fCombatInventoryTorchEquipRange("fCombatInventoryTorchEquipRange", 256.0f);
}   // namespace f4m_142b88190

// @f4 0x142b881d0
namespace f4m_142b881d0 {
// src: PC_PDB_2019 0x142a03140: fCombatLandingAvoidActorRadius. One definition, two functions: its dynamic initializer 0x142a03140 and its atexit
// destructor 0x142b881d0.
SettingT<GameSettingCollection> fCombatLandingAvoidActorRadius("fCombatLandingAvoidActorRadius", 64.0f);
}   // namespace f4m_142b881d0

// @f4 0x142b88210
namespace f4m_142b88210 {
// src: PC_PDB_2019 0x142a031b0: fCombatLandingSearchDistance. One definition, two functions: its dynamic initializer 0x142a031b0 and its atexit
// destructor 0x142b88210.
SettingT<GameSettingCollection> fCombatLandingSearchDistance("fCombatLandingSearchDistance", 6000.0f);
}   // namespace f4m_142b88210

// @f4 0x142b88250
namespace f4m_142b88250 {
// src: PC_PDB_2019 0x142a03220: fCombatLandingZoneDistance. One definition, two functions: its dynamic initializer 0x142a03220 and its atexit
// destructor 0x142b88250.
SettingT<GameSettingCollection> fCombatLandingZoneDistance("fCombatLandingZoneDistance", 6000.0f);
}   // namespace f4m_142b88250

// @f4 0x142b88290
namespace f4m_142b88290 {
// src: PC_PDB_2019 0x142a03290: fCombatLowCombatUpdateTime. One definition, two functions: its dynamic initializer 0x142a03290 and its atexit
// destructor 0x142b88290.
SettingT<GameSettingCollection> fCombatLowCombatUpdateTime("fCombatLowCombatUpdateTime", 1.0f);
}   // namespace f4m_142b88290

// @f4 0x142b882d0
namespace f4m_142b882d0 {
// src: PC_PDB_2019 0x142a03300: fCombatMagicArmorDistanceMax. One definition, two functions: its dynamic initializer 0x142a03300 and its atexit
// destructor 0x142b882d0.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMax("fCombatMagicArmorDistanceMax", 512.0f);
}   // namespace f4m_142b882d0

// @f4 0x142b88310
namespace f4m_142b88310 {
// src: PC_PDB_2019 0x142a03370: fCombatMagicArmorDistanceMin. One definition, two functions: its dynamic initializer 0x142a03370 and its atexit
// destructor 0x142b88310.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMin("fCombatMagicArmorDistanceMin", 256.0f);
}   // namespace f4m_142b88310

// @f4 0x142b88350
namespace f4m_142b88350 {
// src: PC_PDB_2019 0x142a033e0: fCombatMagicArmorMinCastTime. One definition, two functions: its dynamic initializer 0x142a033e0 and its atexit
// destructor 0x142b88350.
SettingT<GameSettingCollection> fCombatMagicArmorMinCastTime("fCombatMagicArmorMinCastTime", 15.0f);
}   // namespace f4m_142b88350

// @f4 0x142b88390
namespace f4m_142b88390 {
// src: PC_PDB_2019 0x142a03450: fCombatMagicBoundItemDistance. One definition, two functions: its dynamic initializer 0x142a03450 and its atexit
// destructor 0x142b88390.
SettingT<GameSettingCollection> fCombatMagicBoundItemDistance("fCombatMagicBoundItemDistance", 1024.0f);
}   // namespace f4m_142b88390

// @f4 0x142b883d0
namespace f4m_142b883d0 {
// src: PC_PDB_2019 0x142a034c0: fCombatMagicBuffDuration. One definition, two functions: its dynamic initializer 0x142a034c0 and its atexit
// destructor 0x142b883d0.
SettingT<GameSettingCollection> fCombatMagicBuffDuration("fCombatMagicBuffDuration", 30.0f);
}   // namespace f4m_142b883d0

// @f4 0x142b88410
namespace f4m_142b88410 {
// src: PC_PDB_2019 0x142a03530: fCombatMagicChameleonMinCastTime. One definition, two functions: its dynamic initializer 0x142a03530 and its atexit
// destructor 0x142b88410.
SettingT<GameSettingCollection> fCombatMagicChameleonMinCastTime("fCombatMagicChameleonMinCastTime", 10.0f);
}   // namespace f4m_142b88410

// @f4 0x142b88450
namespace f4m_142b88450 {
// src: PC_PDB_2019 0x142a035a0: fCombatMagicCloakDistanceMax. One definition, two functions: its dynamic initializer 0x142a035a0 and its atexit
// destructor 0x142b88450.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMax("fCombatMagicCloakDistanceMax", 384.0f);
}   // namespace f4m_142b88450

// @f4 0x142b88490
namespace f4m_142b88490 {
// src: PC_PDB_2019 0x142a03610: fCombatMagicCloakDistanceMin. One definition, two functions: its dynamic initializer 0x142a03610 and its atexit
// destructor 0x142b88490.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMin("fCombatMagicCloakDistanceMin", 128.0f);
}   // namespace f4m_142b88490

// @f4 0x142b884d0
namespace f4m_142b884d0 {
// src: PC_PDB_2019 0x142a03680: fCombatMagicCloakMinCastTime. One definition, two functions: its dynamic initializer 0x142a03680 and its atexit
// destructor 0x142b884d0.
SettingT<GameSettingCollection> fCombatMagicCloakMinCastTime("fCombatMagicCloakMinCastTime", 5.0f);
}   // namespace f4m_142b884d0

// @f4 0x142b88510
namespace f4m_142b88510 {
// src: PC_PDB_2019 0x142a036f0: fCombatMagicConcentrationAimVariance. One definition, two functions: its dynamic initializer 0x142a036f0 and its atexit
// destructor 0x142b88510.
SettingT<GameSettingCollection> fCombatMagicConcentrationAimVariance("fCombatMagicConcentrationAimVariance", 0.0f);
}   // namespace f4m_142b88510

// @f4 0x142b88550
namespace f4m_142b88550 {
// src: PC_PDB_2019 0x142a03760: fCombatMagicConcentrationFiringArcMult. One definition, two functions: its dynamic initializer 0x142a03760 and its atexit
// destructor 0x142b88550.
SettingT<GameSettingCollection> fCombatMagicConcentrationFiringArcMult("fCombatMagicConcentrationFiringArcMult", 1.5f);
}   // namespace f4m_142b88550

// @f4 0x142b88590
namespace f4m_142b88590 {
// src: PC_PDB_2019 0x142a037d0: fCombatMagicConcentrationMinCastTime. One definition, two functions: its dynamic initializer 0x142a037d0 and its atexit
// destructor 0x142b88590.
SettingT<GameSettingCollection> fCombatMagicConcentrationMinCastTime("fCombatMagicConcentrationMinCastTime", 2.0f);
}   // namespace f4m_142b88590

// @f4 0x142b885d0
namespace f4m_142b885d0 {
// src: PC_PDB_2019 0x142a03840: fCombatMagicConcentrationScoreDuration. One definition, two functions: its dynamic initializer 0x142a03840 and its atexit
// destructor 0x142b885d0.
SettingT<GameSettingCollection> fCombatMagicConcentrationScoreDuration("fCombatMagicConcentrationScoreDuration", 3.0f);
}   // namespace f4m_142b885d0

// @f4 0x142b88610
namespace f4m_142b88610 {
// src: PC_PDB_2019 0x142a038b0: fCombatMagicDefaultLongDuration. One definition, two functions: its dynamic initializer 0x142a038b0 and its atexit
// destructor 0x142b88610.
SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration("fCombatMagicDefaultLongDuration", 30.0f);
}   // namespace f4m_142b88610

// @f4 0x142b88650
namespace f4m_142b88650 {
// src: PC_PDB_2019 0x142a03920: fCombatMagicDefaultMinCastTime. One definition, two functions: its dynamic initializer 0x142a03920 and its atexit
// destructor 0x142b88650.
SettingT<GameSettingCollection> fCombatMagicDefaultMinCastTime("fCombatMagicDefaultMinCastTime", 1.0f);
}   // namespace f4m_142b88650

// @f4 0x142b88690
namespace f4m_142b88690 {
// src: PC_PDB_2019 0x142a03990: fCombatMagicDefaultShortDuration. One definition, two functions: its dynamic initializer 0x142a03990 and its atexit
// destructor 0x142b88690.
SettingT<GameSettingCollection> fCombatMagicDefaultShortDuration("fCombatMagicDefaultShortDuration", 15.0f);
}   // namespace f4m_142b88690

// @f4 0x142b886d0
namespace f4m_142b886d0 {
// src: PC_PDB_2019 0x142a03a00: fCombatMagicDisarmDistance. One definition, two functions: its dynamic initializer 0x142a03a00 and its atexit
// destructor 0x142b886d0.
SettingT<GameSettingCollection> fCombatMagicDisarmDistance("fCombatMagicDisarmDistance", 256.0f);
}   // namespace f4m_142b886d0

// @f4 0x142b88710
namespace f4m_142b88710 {
// src: PC_PDB_2019 0x142a03a70: fCombatMagicDisarmRestrictTime. One definition, two functions: its dynamic initializer 0x142a03a70 and its atexit
// destructor 0x142b88710.
SettingT<GameSettingCollection> fCombatMagicDisarmRestrictTime("fCombatMagicDisarmRestrictTime", 30.0f);
}   // namespace f4m_142b88710

// @f4 0x142b88750
namespace f4m_142b88750 {
// src: PC_PDB_2019 0x142a03ae0: fCombatMagicDualCastChance. One definition, two functions: its dynamic initializer 0x142a03ae0 and its atexit
// destructor 0x142b88750.
SettingT<GameSettingCollection> fCombatMagicDualCastChance("fCombatMagicDualCastChance", 0.33f);
}   // namespace f4m_142b88750

// @f4 0x142b88790
namespace f4m_142b88790 {
// src: PC_PDB_2019 0x142a03b50: fCombatMagicDualCastInterruptTime. One definition, two functions: its dynamic initializer 0x142a03b50 and its atexit
// destructor 0x142b88790.
SettingT<GameSettingCollection> fCombatMagicDualCastInterruptTime("fCombatMagicDualCastInterruptTime", 2.5f);
}   // namespace f4m_142b88790

// @f4 0x142b887d0
namespace f4m_142b887d0 {
// src: PC_PDB_2019 0x142a03bc0: fCombatMagicImmediateAimVariance. One definition, two functions: its dynamic initializer 0x142a03bc0 and its atexit
// destructor 0x142b887d0.
SettingT<GameSettingCollection> fCombatMagicImmediateAimVariance("fCombatMagicImmediateAimVariance", 0.5f);
}   // namespace f4m_142b887d0

// @f4 0x142b88810
namespace f4m_142b88810 {
// src: PC_PDB_2019 0x142a03c30: fCombatMagicInvisibilityDistance. One definition, two functions: its dynamic initializer 0x142a03c30 and its atexit
// destructor 0x142b88810.
SettingT<GameSettingCollection> fCombatMagicInvisibilityDistance("fCombatMagicInvisibilityDistance", 1024.0f);
}   // namespace f4m_142b88810

// @f4 0x142b88850
namespace f4m_142b88850 {
// src: PC_PDB_2019 0x142a03ca0: fCombatMagicInvisibilityMinCastTime. One definition, two functions: its dynamic initializer 0x142a03ca0 and its atexit
// destructor 0x142b88850.
SettingT<GameSettingCollection> fCombatMagicInvisibilityMinCastTime("fCombatMagicInvisibilityMinCastTime", 15.0f);
}   // namespace f4m_142b88850

// @f4 0x142b88890
namespace f4m_142b88890 {
// src: PC_PDB_2019 0x142a03d10: fCombatMagicLightMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d10 and its atexit
// destructor 0x142b88890.
SettingT<GameSettingCollection> fCombatMagicLightMinCastTime("fCombatMagicLightMinCastTime", 10.0f);
}   // namespace f4m_142b88890

// @f4 0x142b888d0
namespace f4m_142b888d0 {
// src: PC_PDB_2019 0x142a03d80: fCombatMagicOffensiveMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d80 and its atexit
// destructor 0x142b888d0.
SettingT<GameSettingCollection> fCombatMagicOffensiveMinCastTime("fCombatMagicOffensiveMinCastTime", 3.0f);
}   // namespace f4m_142b888d0

// @f4 0x142b88910
namespace f4m_142b88910 {
// src: PC_PDB_2019 0x142a03df0: fCombatMagicParalyzeDistance. One definition, two functions: its dynamic initializer 0x142a03df0 and its atexit
// destructor 0x142b88910.
SettingT<GameSettingCollection> fCombatMagicParalyzeDistance("fCombatMagicParalyzeDistance", 384.0f);
}   // namespace f4m_142b88910

// @f4 0x142b88950
namespace f4m_142b88950 {
// src: PC_PDB_2019 0x142a03e60: fCombatMagicParalyzeMinCastTime. One definition, two functions: its dynamic initializer 0x142a03e60 and its atexit
// destructor 0x142b88950.
SettingT<GameSettingCollection> fCombatMagicParalyzeMinCastTime("fCombatMagicParalyzeMinCastTime", 2.0f);
}   // namespace f4m_142b88950

// @f4 0x142b88990
namespace f4m_142b88990 {
// src: PC_PDB_2019 0x142a03ed0: fCombatMagicParalyzeRestrictTime. One definition, two functions: its dynamic initializer 0x142a03ed0 and its atexit
// destructor 0x142b88990.
SettingT<GameSettingCollection> fCombatMagicParalyzeRestrictTime("fCombatMagicParalyzeRestrictTime", 30.0f);
}   // namespace f4m_142b88990

// @f4 0x142b889d0
namespace f4m_142b889d0 {
// src: PC_PDB_2019 0x142a03f40: fCombatMagicProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a03f40 and its atexit
// destructor 0x142b889d0.
SettingT<GameSettingCollection> fCombatMagicProjectileFiringArc("fCombatMagicProjectileFiringArc", 30.0f);
}   // namespace f4m_142b889d0

// @f4 0x142b88a10
namespace f4m_142b88a10 {
// src: PC_PDB_2019 0x142a03fb0: fCombatMagicReanimateDistance. One definition, two functions: its dynamic initializer 0x142a03fb0 and its atexit
// destructor 0x142b88a10.
SettingT<GameSettingCollection> fCombatMagicReanimateDistance("fCombatMagicReanimateDistance", 1024.0f);
}   // namespace f4m_142b88a10

// @f4 0x142b88a50
namespace f4m_142b88a50 {
// src: PC_PDB_2019 0x142a04020: fCombatMagicReanimateMinCastTime. One definition, two functions: its dynamic initializer 0x142a04020 and its atexit
// destructor 0x142b88a50.
SettingT<GameSettingCollection> fCombatMagicReanimateMinCastTime("fCombatMagicReanimateMinCastTime", 15.0f);
}   // namespace f4m_142b88a50

// @f4 0x142b88a90
namespace f4m_142b88a90 {
// src: PC_PDB_2019 0x142a04090: fCombatMagicReanimateRestrictTime. One definition, two functions: its dynamic initializer 0x142a04090 and its atexit
// destructor 0x142b88a90.
SettingT<GameSettingCollection> fCombatMagicReanimateRestrictTime("fCombatMagicReanimateRestrictTime", 30.0f);
}   // namespace f4m_142b88a90

// @f4 0x142b88ad0
namespace f4m_142b88ad0 {
// src: PC_PDB_2019 0x142a04100: fCombatMagicStaggerDistance. One definition, two functions: its dynamic initializer 0x142a04100 and its atexit
// destructor 0x142b88ad0.
SettingT<GameSettingCollection> fCombatMagicStaggerDistance("fCombatMagicStaggerDistance", 256.0f);
}   // namespace f4m_142b88ad0

// @f4 0x142b88b10
namespace f4m_142b88b10 {
// src: PC_PDB_2019 0x142a04170: fCombatMagicStaggerRestrictTimeMax. One definition, two functions: its dynamic initializer 0x142a04170 and its atexit
// destructor 0x142b88b10.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMax("fCombatMagicStaggerRestrictTimeMax", 15.0f);
}   // namespace f4m_142b88b10

// @f4 0x142b88b50
namespace f4m_142b88b50 {
// src: PC_PDB_2019 0x142a041e0: fCombatMagicStaggerRestrictTimeMin. One definition, two functions: its dynamic initializer 0x142a041e0 and its atexit
// destructor 0x142b88b50.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMin("fCombatMagicStaggerRestrictTimeMin", 7.5f);
}   // namespace f4m_142b88b50

// @f4 0x142b88b90
namespace f4m_142b88b90 {
// src: PC_PDB_2019 0x142a04250: fCombatMagicSummonMinCastTime. One definition, two functions: its dynamic initializer 0x142a04250 and its atexit
// destructor 0x142b88b90.
SettingT<GameSettingCollection> fCombatMagicSummonMinCastTime("fCombatMagicSummonMinCastTime", 15.0f);
}   // namespace f4m_142b88b90

// @f4 0x142b88bd0
namespace f4m_142b88bd0 {
// src: PC_PDB_2019 0x142a042c0: fCombatMagicSummonRestrictTime. One definition, two functions: its dynamic initializer 0x142a042c0 and its atexit
// destructor 0x142b88bd0.
SettingT<GameSettingCollection> fCombatMagicSummonRestrictTime("fCombatMagicSummonRestrictTime", 30.0f);
}   // namespace f4m_142b88bd0

// @f4 0x142b88c10
namespace f4m_142b88c10 {
// src: PC_PDB_2019 0x142a04330: fCombatMagicTacticalDuration. One definition, two functions: its dynamic initializer 0x142a04330 and its atexit
// destructor 0x142b88c10.
SettingT<GameSettingCollection> fCombatMagicTacticalDuration("fCombatMagicTacticalDuration", 30.0f);
}   // namespace f4m_142b88c10

// @f4 0x142b88c50
namespace f4m_142b88c50 {
// src: PC_PDB_2019 0x142a043a0: fCombatMagicTargetEffectMinCastTime. One definition, two functions: its dynamic initializer 0x142a043a0 and its atexit
// destructor 0x142b88c50.
SettingT<GameSettingCollection> fCombatMagicTargetEffectMinCastTime("fCombatMagicTargetEffectMinCastTime", 10.0f);
}   // namespace f4m_142b88c50

// @f4 0x142b88c90
namespace f4m_142b88c90 {
// src: PC_PDB_2019 0x142a04410: fCombatMagicUsePotionWaitTime. One definition, two functions: its dynamic initializer 0x142a04410 and its atexit
// destructor 0x142b88c90.
SettingT<GameSettingCollection> fCombatMagicUsePotionWaitTime("fCombatMagicUsePotionWaitTime", 3.0f);
}   // namespace f4m_142b88c90

// @f4 0x142b88cd0
namespace f4m_142b88cd0 {
// src: PC_PDB_2019 0x142a04480: fCombatMagicWardAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a04480 and its atexit
// destructor 0x142b88cd0.
SettingT<GameSettingCollection> fCombatMagicWardAttackRangeDistance("fCombatMagicWardAttackRangeDistance", 384.0f);
}   // namespace f4m_142b88cd0

// @f4 0x142b88d10
namespace f4m_142b88d10 {
// src: PC_PDB_2019 0x142a044f0: fCombatMagicWardAttackReachMult. One definition, two functions: its dynamic initializer 0x142a044f0 and its atexit
// destructor 0x142b88d10.
SettingT<GameSettingCollection> fCombatMagicWardAttackReachMult("fCombatMagicWardAttackReachMult", 1.5f);
}   // namespace f4m_142b88d10

// @f4 0x142b88d50
namespace f4m_142b88d50 {
// src: PC_PDB_2019 0x142a04560: fCombatMagicWardCooldownTime. One definition, two functions: its dynamic initializer 0x142a04560 and its atexit
// destructor 0x142b88d50.
SettingT<GameSettingCollection> fCombatMagicWardCooldownTime("fCombatMagicWardCooldownTime", 1.0f);
}   // namespace f4m_142b88d50

// @f4 0x142b88d90
namespace f4m_142b88d90 {
// src: PC_PDB_2019 0x142a045d0: fCombatMagicWardMagickaCastLimit. One definition, two functions: its dynamic initializer 0x142a045d0 and its atexit
// destructor 0x142b88d90.
SettingT<GameSettingCollection> fCombatMagicWardMagickaCastLimit("fCombatMagicWardMagickaCastLimit", 0.25f);
}   // namespace f4m_142b88d90

// @f4 0x142b88dd0
namespace f4m_142b88dd0 {
// src: PC_PDB_2019 0x142a04640: fCombatMagicWardMagickaEquipLimit. One definition, two functions: its dynamic initializer 0x142a04640 and its atexit
// destructor 0x142b88dd0.
SettingT<GameSettingCollection> fCombatMagicWardMagickaEquipLimit("fCombatMagicWardMagickaEquipLimit", 0.5f);
}   // namespace f4m_142b88dd0

// @f4 0x142b88e10
namespace f4m_142b88e10 {
// src: PC_PDB_2019 0x142a046b0: fCombatMagicWardMinCastTime. One definition, two functions: its dynamic initializer 0x142a046b0 and its atexit
// destructor 0x142b88e10.
SettingT<GameSettingCollection> fCombatMagicWardMinCastTime("fCombatMagicWardMinCastTime", 1.5f);
}   // namespace f4m_142b88e10

// @f4 0x142b88e50
namespace f4m_142b88e50 {
// src: PC_PDB_2019 0x142a04720: fCombatMaintainOptimalRangeCheckPathTime. One definition, two functions: its dynamic initializer 0x142a04720 and its atexit
// destructor 0x142b88e50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime("fCombatMaintainOptimalRangeCheckPathTime", 0.5f);
}   // namespace f4m_142b88e50

// @f4 0x142b88e90
namespace f4m_142b88e90 {
// src: PC_PDB_2019 0x142a04790: fCombatMaintainOptimalRangeDelayTime. One definition, two functions: its dynamic initializer 0x142a04790 and its atexit
// destructor 0x142b88e90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDelayTime("fCombatMaintainOptimalRangeDelayTime", 3.0f);
}   // namespace f4m_142b88e90

// @f4 0x142b88ed0
namespace f4m_142b88ed0 {
// src: PC_PDB_2019 0x142a04800: fCombatMaintainOptimalRangeDistanceMin. One definition, two functions: its dynamic initializer 0x142a04800 and its atexit
// destructor 0x142b88ed0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDistanceMin("fCombatMaintainOptimalRangeDistanceMin", 64.0f);
}   // namespace f4m_142b88ed0

// @f4 0x142b88f10
namespace f4m_142b88f10 {
// src: PC_PDB_2019 0x142a04870: fCombatMaintainOptimalRangeFullSpeedRadius. One definition, two functions: its dynamic initializer 0x142a04870 and its atexit
// destructor 0x142b88f10.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeFullSpeedRadius("fCombatMaintainOptimalRangeFullSpeedRadius", 1536.0f);
}   // namespace f4m_142b88f10

// @f4 0x142b88f50
namespace f4m_142b88f50 {
// src: PC_PDB_2019 0x142a048e0: fCombatMaintainOptimalRangeLateralAimAngleMax. One definition, two functions: its dynamic initializer 0x142a048e0 and its atexit
// destructor 0x142b88f50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMax("fCombatMaintainOptimalRangeLateralAimAngleMax", 12.0f);
}   // namespace f4m_142b88f50

// @f4 0x142b88f90
namespace f4m_142b88f90 {
// src: PC_PDB_2019 0x142a04950: fCombatMaintainOptimalRangeLateralAimAngleMin. One definition, two functions: its dynamic initializer 0x142a04950 and its atexit
// destructor 0x142b88f90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMin("fCombatMaintainOptimalRangeLateralAimAngleMin", 4.0f);
}   // namespace f4m_142b88f90

// @f4 0x142b88fd0
namespace f4m_142b88fd0 {
// src: PC_PDB_2019 0x142a049c0: fCombatMaintainOptimalRangeLateralHeadingAngle. One definition, two functions: its dynamic initializer 0x142a049c0 and its atexit
// destructor 0x142b88fd0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralHeadingAngle("fCombatMaintainOptimalRangeLateralHeadingAngle", 1.0f);
}   // namespace f4m_142b88fd0
