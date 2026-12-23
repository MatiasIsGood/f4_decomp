// src/f4staging/f4blk_142b90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b93030
namespace f4m_142b93030 {
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);
}   // namespace f4m_142b93030

// @f4 0x142b93070
namespace f4m_142b93070 {
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b93070

// @f4 0x142b930b0
namespace f4m_142b930b0 {
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b930b0

// @f4 0x142b930f0
namespace f4m_142b930f0 {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b930f0

// @f4 0x142b93130
namespace f4m_142b93130 {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b93130

// @f4 0x142b93170
namespace f4m_142b93170 {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace f4m_142b93170

// @f4 0x142b931b0
namespace f4m_142b931b0 {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b931b0

// @f4 0x142b931f0
namespace f4m_142b931f0 {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b931f0

// @f4 0x142b93230
namespace f4m_142b93230 {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b93230

// @f4 0x142b93270
namespace f4m_142b93270 {
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b93270

// @f4 0x142b932b0
namespace f4m_142b932b0 {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142b932b0

// @f4 0x142b932f0
namespace f4m_142b932f0 {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142b932f0

// @f4 0x142b93330
namespace f4m_142b93330 {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace f4m_142b93330

// @f4 0x142b93370
namespace f4m_142b93370 {
// src: PC_PDB_2019 0x142a16a40: fAimStabilityCrouchedScopeMult. One definition, two functions: its dynamic initializer 0x142a16a40 and its atexit
// destructor 0x142b93370.
SettingT<GameSettingCollection> fAimStabilityCrouchedScopeMult("fAimStabilityCrouchedScopeMult", 1.0f);
}   // namespace f4m_142b93370

// @f4 0x142b933b0
namespace f4m_142b933b0 {
// src: PC_PDB_2019 0x142a16ab0: fAimStabilityHoldBreathSpeed. One definition, two functions: its dynamic initializer 0x142a16ab0 and its atexit
// destructor 0x142b933b0.
SettingT<GameSettingCollection> fAimStabilityHoldBreathSpeed("fAimStabilityHoldBreathSpeed", 1.33f);
}   // namespace f4m_142b933b0

// @f4 0x142b933f0
namespace f4m_142b933f0 {
// src: PC_PDB_2019 0x142a16b20: fArmorBaseFactor. One definition, two functions: its dynamic initializer 0x142a16b20 and its atexit
// destructor 0x142b933f0.
SettingT<GameSettingCollection> fArmorBaseFactor("fArmorBaseFactor", 0.02f);
}   // namespace f4m_142b933f0

// @f4 0x142b93430
namespace f4m_142b93430 {
// src: PC_PDB_2019 0x142a16b90: fArmorRatingBase. One definition, two functions: its dynamic initializer 0x142a16b90 and its atexit
// destructor 0x142b93430.
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 1.0f);
}   // namespace f4m_142b93430

// @f4 0x142b93470
namespace f4m_142b93470 {
// src: PC_PDB_2019 0x142a16c00: fArmorRatingMax. One definition, two functions: its dynamic initializer 0x142a16c00 and its atexit
// destructor 0x142b93470.
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 2.5f);
}   // namespace f4m_142b93470

// @f4 0x142b934b0
namespace f4m_142b934b0 {
// src: PC_PDB_2019 0x142a16c70: fArmorRatingPCBase. One definition, two functions: its dynamic initializer 0x142a16c70 and its atexit
// destructor 0x142b934b0.
SettingT<GameSettingCollection> fArmorRatingPCBase("fArmorRatingPCBase", 1.0f);
}   // namespace f4m_142b934b0

// @f4 0x142b934f0
namespace f4m_142b934f0 {
// src: PC_PDB_2019 0x142a16ce0: fArmorRatingPCMax. One definition, two functions: its dynamic initializer 0x142a16ce0 and its atexit
// destructor 0x142b934f0.
SettingT<GameSettingCollection> fArmorRatingPCMax("fArmorRatingPCMax", 2.5f);
}   // namespace f4m_142b934f0

// @f4 0x142b93530
namespace f4m_142b93530 {
// src: PC_PDB_2019 0x142a16d50: fArrowBounceBlockPercentage. One definition, two functions: its dynamic initializer 0x142a16d50 and its atexit
// destructor 0x142b93530.
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);
}   // namespace f4m_142b93530

// @f4 0x142b93570
namespace f4m_142b93570 {
// src: PC_PDB_2019 0x142a16dc0: fArrowBounceLinearSpeed. One definition, two functions: its dynamic initializer 0x142a16dc0 and its atexit
// destructor 0x142b93570.
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);
}   // namespace f4m_142b93570

// @f4 0x142b935b0
namespace f4m_142b935b0 {
// src: PC_PDB_2019 0x142a16e30: fArrowBounceRotateSpeed. One definition, two functions: its dynamic initializer 0x142a16e30 and its atexit
// destructor 0x142b935b0.
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);
}   // namespace f4m_142b935b0

// @f4 0x142b935f0
namespace f4m_142b935f0 {
// src: PC_PDB_2019 0x142a16ea0: fArrowBowFastMult. One definition, two functions: its dynamic initializer 0x142a16ea0 and its atexit
// destructor 0x142b935f0.
SettingT<GameSettingCollection> fArrowBowFastMult("fArrowBowFastMult", 1.0f);
}   // namespace f4m_142b935f0

// @f4 0x142b93630
namespace f4m_142b93630 {
// src: PC_PDB_2019 0x142a16f10: fArrowBowMinTime. One definition, two functions: its dynamic initializer 0x142a16f10 and its atexit
// destructor 0x142b93630.
SettingT<GameSettingCollection> fArrowBowMinTime("fArrowBowMinTime", 0.8f);
}   // namespace f4m_142b93630

// @f4 0x142b93670
namespace f4m_142b93670 {
// src: PC_PDB_2019 0x142a16f80: fArrowBowSlowMult. One definition, two functions: its dynamic initializer 0x142a16f80 and its atexit
// destructor 0x142b93670.
SettingT<GameSettingCollection> fArrowBowSlowMult("fArrowBowSlowMult", 0.5f);
}   // namespace f4m_142b93670

// @f4 0x142b936b0
namespace f4m_142b936b0 {
// src: PC_PDB_2019 0x142a16ff0: fArrowFakeMass. One definition, two functions: its dynamic initializer 0x142a16ff0 and its atexit
// destructor 0x142b936b0.
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);
}   // namespace f4m_142b936b0

// @f4 0x142b936f0
namespace f4m_142b936f0 {
// src: PC_PDB_2019 0x142a17060: fArrowGravityBase. One definition, two functions: its dynamic initializer 0x142a17060 and its atexit
// destructor 0x142b936f0.
SettingT<GameSettingCollection> fArrowGravityBase("fArrowGravityBase", 0.3f);
}   // namespace f4m_142b936f0

// @f4 0x142b93730
namespace f4m_142b93730 {
// src: PC_PDB_2019 0x142a170d0: fArrowGravityMin. One definition, two functions: its dynamic initializer 0x142a170d0 and its atexit
// destructor 0x142b93730.
SettingT<GameSettingCollection> fArrowGravityMin("fArrowGravityMin", 0.05f);
}   // namespace f4m_142b93730

// @f4 0x142b93770
namespace f4m_142b93770 {
// src: PC_PDB_2019 0x142a17140: fArrowGravityMult. One definition, two functions: its dynamic initializer 0x142a17140 and its atexit
// destructor 0x142b93770.
SettingT<GameSettingCollection> fArrowGravityMult("fArrowGravityMult", 0.002f);
}   // namespace f4m_142b93770

// @f4 0x142b937b0
namespace f4m_142b937b0 {
// src: PC_PDB_2019 0x142a171b0: fArrowMaxDistance. One definition, two functions: its dynamic initializer 0x142a171b0 and its atexit
// destructor 0x142b937b0.
SettingT<GameSettingCollection> fArrowMaxDistance("fArrowMaxDistance", 2000.0f);
}   // namespace f4m_142b937b0

// @f4 0x142b937f0
namespace f4m_142b937f0 {
// src: PC_PDB_2019 0x142a17220: fArrowMinBowVelocity. One definition, two functions: its dynamic initializer 0x142a17220 and its atexit
// destructor 0x142b937f0.
SettingT<GameSettingCollection> fArrowMinBowVelocity("fArrowMinBowVelocity", 0.7f);
}   // namespace f4m_142b937f0

// @f4 0x142b93830
namespace f4m_142b93830 {
// src: PC_PDB_2019 0x142a17290: fArrowMinDistanceForTrails. One definition, two functions: its dynamic initializer 0x142a17290 and its atexit
// destructor 0x142b93830.
SettingT<GameSettingCollection> fArrowMinDistanceForTrails("fArrowMinDistanceForTrails", 300.0f);
}   // namespace f4m_142b93830

// @f4 0x142b93870
namespace f4m_142b93870 {
// src: PC_PDB_2019 0x142a17300: fArrowMinPower. One definition, two functions: its dynamic initializer 0x142a17300 and its atexit
// destructor 0x142b93870.
SettingT<GameSettingCollection> fArrowMinPower("fArrowMinPower", 0.35f);
}   // namespace f4m_142b93870

// @f4 0x142b938b0
namespace f4m_142b938b0 {
// src: PC_PDB_2019 0x142a17370: fArrowMinSpeedForTrails. One definition, two functions: its dynamic initializer 0x142a17370 and its atexit
// destructor 0x142b938b0.
SettingT<GameSettingCollection> fArrowMinSpeedForTrails("fArrowMinSpeedForTrails", 1500.0f);
}   // namespace f4m_142b938b0

// @f4 0x142b938f0
namespace f4m_142b938f0 {
// src: PC_PDB_2019 0x142a173e0: fArrowMinVelocity. One definition, two functions: its dynamic initializer 0x142a173e0 and its atexit
// destructor 0x142b938f0.
SettingT<GameSettingCollection> fArrowMinVelocity("fArrowMinVelocity", 0.2f);
}   // namespace f4m_142b938f0

// @f4 0x142b93930
namespace f4m_142b93930 {
// src: PC_PDB_2019 0x142a17450: fArrowOptimalDistance. One definition, two functions: its dynamic initializer 0x142a17450 and its atexit
// destructor 0x142b93930.
SettingT<GameSettingCollection> fArrowOptimalDistance("fArrowOptimalDistance", 1000.0f);
}   // namespace f4m_142b93930

// @f4 0x142b93970
namespace f4m_142b93970 {
// src: PC_PDB_2019 0x142a174c0: fArrowSpeedMult. One definition, two functions: its dynamic initializer 0x142a174c0 and its atexit
// destructor 0x142b93970.
SettingT<GameSettingCollection> fArrowSpeedMult("fArrowSpeedMult", 1500.0f);
}   // namespace f4m_142b93970

// @f4 0x142b939b0
namespace f4m_142b939b0 {
// src: PC_PDB_2019 0x142a17530: fArrowWeakGravity. One definition, two functions: its dynamic initializer 0x142a17530 and its atexit
// destructor 0x142b939b0.
SettingT<GameSettingCollection> fArrowWeakGravity("fArrowWeakGravity", 1.75f);
}   // namespace f4m_142b939b0

// @f4 0x142b939f0
namespace f4m_142b939f0 {
// src: PC_PDB_2019 0x142a175a0: fAutoAimMaxDegrees3rdPerson. One definition, two functions: its dynamic initializer 0x142a175a0 and its atexit
// destructor 0x142b939f0.
SettingT<GameSettingCollection> fAutoAimMaxDegrees3rdPerson("fAutoAimMaxDegrees3rdPerson", 1.5f);
}   // namespace f4m_142b939f0

// @f4 0x142b93a30
namespace f4m_142b93a30 {
// src: PC_PDB_2019 0x142a17610: fAutoAimMaxDegrees. One definition, two functions: its dynamic initializer 0x142a17610 and its atexit
// destructor 0x142b93a30.
SettingT<GameSettingCollection> fAutoAimMaxDegrees("fAutoAimMaxDegrees", 1.2f);
}   // namespace f4m_142b93a30

// @f4 0x142b93a70
namespace f4m_142b93a70 {
// src: PC_PDB_2019 0x142a17680: fAutoAimMaxDegreesMelee. One definition, two functions: its dynamic initializer 0x142a17680 and its atexit
// destructor 0x142b93a70.
SettingT<GameSettingCollection> fAutoAimMaxDegreesMelee("fAutoAimMaxDegreesMelee", 90.0f);
}   // namespace f4m_142b93a70

// @f4 0x142b93ab0
namespace f4m_142b93ab0 {
// src: PC_PDB_2019 0x142a176f0: fAutoAimMaxDegreesVATS. One definition, two functions: its dynamic initializer 0x142a176f0 and its atexit
// destructor 0x142b93ab0.
SettingT<GameSettingCollection> fAutoAimMaxDegreesVATS("fAutoAimMaxDegreesVATS", 15.0f);
}   // namespace f4m_142b93ab0

// @f4 0x142b93af0
namespace f4m_142b93af0 {
// src: PC_PDB_2019 0x142a17760: fAutoAimMaxDistance. One definition, two functions: its dynamic initializer 0x142a17760 and its atexit
// destructor 0x142b93af0.
SettingT<GameSettingCollection> fAutoAimMaxDistance("fAutoAimMaxDistance", 2500.0f);
}   // namespace f4m_142b93af0

// @f4 0x142b93b30
namespace f4m_142b93b30 {
// src: PC_PDB_2019 0x142a177d0: fAutoAimScreenPercentage. One definition, two functions: its dynamic initializer 0x142a177d0 and its atexit
// destructor 0x142b93b30.
SettingT<GameSettingCollection> fAutoAimScreenPercentage("fAutoAimScreenPercentage", 7.0f);
}   // namespace f4m_142b93b30

// @f4 0x142b93b70
namespace f4m_142b93b70 {
// src: PC_PDB_2019 0x142a17840: fAutoAimScreenPercentageOverride. One definition, two functions: its dynamic initializer 0x142a17840 and its atexit
// destructor 0x142b93b70.
SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride("fAutoAimScreenPercentageOverride", 50.0f);
}   // namespace f4m_142b93b70

// @f4 0x142b93bb0
namespace f4m_142b93bb0 {
// src: PC_PDB_2019 0x142a178b0: fAutoAimSightedMaxDistance. One definition, two functions: its dynamic initializer 0x142a178b0 and its atexit
// destructor 0x142b93bb0.
SettingT<GameSettingCollection> fAutoAimSightedMaxDistance("fAutoAimSightedMaxDistance", 6000.0f);
}   // namespace f4m_142b93bb0

// @f4 0x142b93bf0
namespace f4m_142b93bf0 {
// src: PC_PDB_2019 0x142a17920: fAutomaticWeaponBurstCooldownTime. One definition, two functions: its dynamic initializer 0x142a17920 and its atexit
// destructor 0x142b93bf0.
SettingT<GameSettingCollection> fAutomaticWeaponBurstCooldownTime("fAutomaticWeaponBurstCooldownTime", 1.0f);
}   // namespace f4m_142b93bf0

// @f4 0x142b93c30
namespace f4m_142b93c30 {
// src: PC_PDB_2019 0x142a17990: fAutomaticWeaponBurstFireTime. One definition, two functions: its dynamic initializer 0x142a17990 and its atexit
// destructor 0x142b93c30.
SettingT<GameSettingCollection> fAutomaticWeaponBurstFireTime("fAutomaticWeaponBurstFireTime", 1.0f);
}   // namespace f4m_142b93c30

// @f4 0x142b93c70
namespace f4m_142b93c70 {
// src: PC_PDB_2019 0x142a17a20: fBeamWidthDefault. One definition, two functions: its dynamic initializer 0x142a17a20 and its atexit
// destructor 0x142b93c70.
SettingT<GameSettingCollection> fBeamWidthDefault("fBeamWidthDefault", 5.0f);
}   // namespace f4m_142b93c70

// @f4 0x142b93cb0
namespace f4m_142b93cb0 {
// src: PC_PDB_2019 0x142a17a90: fBlockAmountHandToHandMult. One definition, two functions: its dynamic initializer 0x142a17a90 and its atexit
// destructor 0x142b93cb0.
SettingT<GameSettingCollection> fBlockAmountHandToHandMult("fBlockAmountHandToHandMult", 0.25f);
}   // namespace f4m_142b93cb0

// @f4 0x142b93cf0
namespace f4m_142b93cf0 {
// src: PC_PDB_2019 0x142a17b00: fBlockAmountWeaponMult. One definition, two functions: its dynamic initializer 0x142a17b00 and its atexit
// destructor 0x142b93cf0.
SettingT<GameSettingCollection> fBlockAmountWeaponMult("fBlockAmountWeaponMult", 0.5f);
}   // namespace f4m_142b93cf0

// @f4 0x142b93d30
namespace f4m_142b93d30 {
// src: PC_PDB_2019 0x142a17b70: fBlockMax. One definition, two functions: its dynamic initializer 0x142a17b70 and its atexit
// destructor 0x142b93d30.
SettingT<GameSettingCollection> fBlockMax("fBlockMax", 0.75f);
}   // namespace f4m_142b93d30

// @f4 0x142b93d70
namespace f4m_142b93d70 {
// src: PC_PDB_2019 0x142a17be0: fBlockPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a17be0 and its atexit
// destructor 0x142b93d70.
SettingT<GameSettingCollection> fBlockPowerAttackMult("fBlockPowerAttackMult", 0.75f);
}   // namespace f4m_142b93d70

// @f4 0x142b93db0
namespace f4m_142b93db0 {
// src: PC_PDB_2019 0x142a17c50: fBlockScoreNoShieldMult. One definition, two functions: its dynamic initializer 0x142a17c50 and its atexit
// destructor 0x142b93db0.
SettingT<GameSettingCollection> fBlockScoreNoShieldMult("fBlockScoreNoShieldMult", 0.5f);
}   // namespace f4m_142b93db0

// @f4 0x142b93df0
namespace f4m_142b93df0 {
// src: PC_PDB_2019 0x142a17cc0: fBlockSkillBase. One definition, two functions: its dynamic initializer 0x142a17cc0 and its atexit
// destructor 0x142b93df0.
SettingT<GameSettingCollection> fBlockSkillBase("fBlockSkillBase", 0.0f);
}   // namespace f4m_142b93df0

// @f4 0x142b93e30
namespace f4m_142b93e30 {
// src: PC_PDB_2019 0x142a17d30: fBlockSkillMult. One definition, two functions: its dynamic initializer 0x142a17d30 and its atexit
// destructor 0x142b93e30.
SettingT<GameSettingCollection> fBlockSkillMult("fBlockSkillMult", 1.0f);
}   // namespace f4m_142b93e30

// @f4 0x142b93e70
namespace f4m_142b93e70 {
// src: PC_PDB_2019 0x142a17da0: fBlockWeaponBase. One definition, two functions: its dynamic initializer 0x142a17da0 and its atexit
// destructor 0x142b93e70.
SettingT<GameSettingCollection> fBlockWeaponBase("fBlockWeaponBase", 0.05f);
}   // namespace f4m_142b93e70

// @f4 0x142b93eb0
namespace f4m_142b93eb0 {
// src: PC_PDB_2019 0x142a17e10: fBlockWeaponScaling. One definition, two functions: its dynamic initializer 0x142a17e10 and its atexit
// destructor 0x142b93eb0.
SettingT<GameSettingCollection> fBlockWeaponScaling("fBlockWeaponScaling", 0.05f);
}   // namespace f4m_142b93eb0

// @f4 0x142b93ef0
namespace f4m_142b93ef0 {
// src: PC_PDB_2019 0x142a17e80: fBloodSplatterCountBase. One definition, two functions: its dynamic initializer 0x142a17e80 and its atexit
// destructor 0x142b93ef0.
SettingT<GameSettingCollection> fBloodSplatterCountBase("fBloodSplatterCountBase", 2.0f);
}   // namespace f4m_142b93ef0

// @f4 0x142b93f30
namespace f4m_142b93f30 {
// src: PC_PDB_2019 0x142a17ef0: fBloodSplatterCountDamageBase. One definition, two functions: its dynamic initializer 0x142a17ef0 and its atexit
// destructor 0x142b93f30.
SettingT<GameSettingCollection> fBloodSplatterCountDamageBase("fBloodSplatterCountDamageBase", 0.0f);
}   // namespace f4m_142b93f30

// @f4 0x142b93f70
namespace f4m_142b93f70 {
// src: PC_PDB_2019 0x142a17f60: fBloodSplatterCountDamageMult. One definition, two functions: its dynamic initializer 0x142a17f60 and its atexit
// destructor 0x142b93f70.
SettingT<GameSettingCollection> fBloodSplatterCountDamageMult("fBloodSplatterCountDamageMult", 0.1f);
}   // namespace f4m_142b93f70

// @f4 0x142b93fb0
namespace f4m_142b93fb0 {
// src: PC_PDB_2019 0x142a17fd0: fBloodSplatterCountRandomMargin. One definition, two functions: its dynamic initializer 0x142a17fd0 and its atexit
// destructor 0x142b93fb0.
SettingT<GameSettingCollection> fBloodSplatterCountRandomMargin("fBloodSplatterCountRandomMargin", 1.0f);
}   // namespace f4m_142b93fb0

// @f4 0x142b93ff0
namespace f4m_142b93ff0 {
// src: PC_PDB_2019 0x142a18040: fBloodSplatterDuration. One definition, two functions: its dynamic initializer 0x142a18040 and its atexit
// destructor 0x142b93ff0.
SettingT<GameSettingCollection> fBloodSplatterDuration("fBloodSplatterDuration", 5.0f);
}   // namespace f4m_142b93ff0
