// src/f4staging/f4blk_142b90000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b97030
namespace f4m_142b97030 {
// src: PC_PDB_2019 0x142a1d4b0: fDeathForceMassMult. One definition, two functions: its dynamic initializer 0x142a1d4b0 and its atexit
// destructor 0x142b97030.
SettingT<GameSettingCollection> fDeathForceMassMult("fDeathForceMassMult", 0.15f);
}   // namespace f4m_142b97030

// @f4 0x142b97070
namespace f4m_142b97070 {
// src: PC_PDB_2019 0x142a1d520: fDeathForceRangedDamageMax. One definition, two functions: its dynamic initializer 0x142a1d520 and its atexit
// destructor 0x142b97070.
SettingT<GameSettingCollection> fDeathForceRangedDamageMax("fDeathForceRangedDamageMax", 10.0f);
}   // namespace f4m_142b97070

// @f4 0x142b970b0
namespace f4m_142b970b0 {
// src: PC_PDB_2019 0x142a1d590: fDeathForceRangedDamageMin. One definition, two functions: its dynamic initializer 0x142a1d590 and its atexit
// destructor 0x142b970b0.
SettingT<GameSettingCollection> fDeathForceRangedDamageMin("fDeathForceRangedDamageMin", 0.1f);
}   // namespace f4m_142b970b0

// @f4 0x142b970f0
namespace f4m_142b970f0 {
// src: PC_PDB_2019 0x142a1d600: fDeathForceRangedForceMax. One definition, two functions: its dynamic initializer 0x142a1d600 and its atexit
// destructor 0x142b970f0.
SettingT<GameSettingCollection> fDeathForceRangedForceMax("fDeathForceRangedForceMax", 40.0f);
}   // namespace f4m_142b970f0

// @f4 0x142b97130
namespace f4m_142b97130 {
// src: PC_PDB_2019 0x142a1d670: fDeathForceRangedForceMin. One definition, two functions: its dynamic initializer 0x142a1d670 and its atexit
// destructor 0x142b97130.
SettingT<GameSettingCollection> fDeathForceRangedForceMin("fDeathForceRangedForceMin", 20.0f);
}   // namespace f4m_142b97130

// @f4 0x142b97170
namespace f4m_142b97170 {
// src: PC_PDB_2019 0x142a1d6e0: fDeathForceSpellImpactMult. One definition, two functions: its dynamic initializer 0x142a1d6e0 and its atexit
// destructor 0x142b97170.
SettingT<GameSettingCollection> fDeathForceSpellImpactMult("fDeathForceSpellImpactMult", 2.0f);
}   // namespace f4m_142b97170

// @f4 0x142b971b0
namespace f4m_142b971b0 {
// src: PC_PDB_2019 0x142a1d750: fDebrisFadeTime. One definition, two functions: its dynamic initializer 0x142a1d750 and its atexit
// destructor 0x142b971b0.
SettingT<GameSettingCollection> fDebrisFadeTime("fDebrisFadeTime", 1.0f);
}   // namespace f4m_142b971b0

// @f4 0x142b971f0
namespace f4m_142b971f0 {
// src: PC_PDB_2019 0x142a1d7c0: fDecapitateBloodTime. One definition, two functions: its dynamic initializer 0x142a1d7c0 and its atexit
// destructor 0x142b971f0.
SettingT<GameSettingCollection> fDecapitateBloodTime("fDecapitateBloodTime", 5.0f);
}   // namespace f4m_142b971f0

// @f4 0x142b97230
namespace f4m_142b97230 {
// src: PC_PDB_2019 0x142a1d830: fDetectionEventExpireTime. One definition, two functions: its dynamic initializer 0x142a1d830 and its atexit
// destructor 0x142b97230.
SettingT<GameSettingCollection> fDetectionEventExpireTime("fDetectionEventExpireTime", 2.5f);
}   // namespace f4m_142b97230

// @f4 0x142b97270
namespace f4m_142b97270 {
// src: PC_PDB_2019 0x142a1d8a0: fDispMeleeRoFHitsPerFile. One definition, two functions: its dynamic initializer 0x142a1d8a0 and its atexit
// destructor 0x142b97270.
SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile("fDispMeleeRoFHitsPerFile", 5.0f);
}   // namespace f4m_142b97270

// @f4 0x142b972b0
namespace f4m_142b972b0 {
// src: PC_PDB_2019 0x142a1d910: fDispRangeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a1d910 and its atexit
// destructor 0x142b972b0.
SettingT<GameSettingCollection> fDispRangeMaxRangeMult("fDispRangeMaxRangeMult", 0.0f);
}   // namespace f4m_142b972b0

// @f4 0x142b972f0
namespace f4m_142b972f0 {
// src: PC_PDB_2019 0x142a1d980: fDispRangeMinRangeMult. One definition, two functions: its dynamic initializer 0x142a1d980 and its atexit
// destructor 0x142b972f0.
SettingT<GameSettingCollection> fDispRangeMinRangeMult("fDispRangeMinRangeMult", 0.0468f);
}   // namespace f4m_142b972f0

// @f4 0x142b97330
namespace f4m_142b97330 {
// src: PC_PDB_2019 0x142a1d9f0: fDispRoFMaxShotsPerSecond. One definition, two functions: its dynamic initializer 0x142a1d9f0 and its atexit
// destructor 0x142b97330.
SettingT<GameSettingCollection> fDispRoFMaxShotsPerSecond("fDispRoFMaxShotsPerSecond", 10.0f);
}   // namespace f4m_142b97330

// @f4 0x142b97370
namespace f4m_142b97370 {
// src: PC_PDB_2019 0x142a1da60: fDispRoFMult. One definition, two functions: its dynamic initializer 0x142a1da60 and its atexit
// destructor 0x142b97370.
SettingT<GameSettingCollection> fDispRoFMult("fDispRoFMult", 10.0f);
}   // namespace f4m_142b97370

// @f4 0x142b973b0
namespace f4m_142b973b0 {
// src: PC_PDB_2019 0x142a1dad0: fDispRoFShotsPerFile. One definition, two functions: its dynamic initializer 0x142a1dad0 and its atexit
// destructor 0x142b973b0.
SettingT<GameSettingCollection> fDispRoFShotsPerFile("fDispRoFShotsPerFile", 20.0f);
}   // namespace f4m_142b973b0

// @f4 0x142b973f0
namespace f4m_142b973f0 {
// src: PC_PDB_2019 0x142a1db40: fEmbeddedWeaponSwitchChance. One definition, two functions: its dynamic initializer 0x142a1db40 and its atexit
// destructor 0x142b973f0.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchChance("fEmbeddedWeaponSwitchChance", 0.5f);
}   // namespace f4m_142b973f0

// @f4 0x142b97430
namespace f4m_142b97430 {
// src: PC_PDB_2019 0x142a1dbb0: fEmbeddedWeaponSwitchTime. One definition, two functions: its dynamic initializer 0x142a1dbb0 and its atexit
// destructor 0x142b97430.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchTime("fEmbeddedWeaponSwitchTime", 5.0f);
}   // namespace f4m_142b97430

// @f4 0x142b97470
namespace f4m_142b97470 {
// src: PC_PDB_2019 0x142a1dc20: fEnemyHealthBarTimer. One definition, two functions: its dynamic initializer 0x142a1dc20 and its atexit
// destructor 0x142b97470.
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 5.5f);
}   // namespace f4m_142b97470

// @f4 0x142b974b0
namespace f4m_142b974b0 {
// src: PC_PDB_2019 0x142a1dc90: fEnergyArmorBase. One definition, two functions: its dynamic initializer 0x142a1dc90 and its atexit
// destructor 0x142b974b0.
SettingT<GameSettingCollection> fEnergyArmorBase("fEnergyArmorBase", 0.0f);
}   // namespace f4m_142b974b0

// @f4 0x142b974f0
namespace f4m_142b974f0 {
// src: PC_PDB_2019 0x142a1dd00: fEnergyArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1dd00 and its atexit
// destructor 0x142b974f0.
SettingT<GameSettingCollection> fEnergyArmorDmgReductionExp("fEnergyArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b974f0

// @f4 0x142b97530
namespace f4m_142b97530 {
// src: PC_PDB_2019 0x142a1dd70: fEnergyArmorFactor. One definition, two functions: its dynamic initializer 0x142a1dd70 and its atexit
// destructor 0x142b97530.
SettingT<GameSettingCollection> fEnergyArmorFactor("fEnergyArmorFactor", 1.0f);
}   // namespace f4m_142b97530

// @f4 0x142b97570
namespace f4m_142b97570 {
// src: PC_PDB_2019 0x142a1dde0: fEnergyDamageBase. One definition, two functions: its dynamic initializer 0x142a1dde0 and its atexit
// destructor 0x142b97570.
SettingT<GameSettingCollection> fEnergyDamageBase("fEnergyDamageBase", 0.0f);
}   // namespace f4m_142b97570

// @f4 0x142b975b0
namespace f4m_142b975b0 {
// src: PC_PDB_2019 0x142a1de50: fEnergyDamageFactor. One definition, two functions: its dynamic initializer 0x142a1de50 and its atexit
// destructor 0x142b975b0.
SettingT<GameSettingCollection> fEnergyDamageFactor("fEnergyDamageFactor", 1.0f);
}   // namespace f4m_142b975b0

// @f4 0x142b975f0
namespace f4m_142b975f0 {
// src: PC_PDB_2019 0x142a1dec0: fEnergyMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1dec0 and its atexit
// destructor 0x142b975f0.
SettingT<GameSettingCollection> fEnergyMaxDamageReduction("fEnergyMaxDamageReduction", 0.85f);
}   // namespace f4m_142b975f0

// @f4 0x142b97630
namespace f4m_142b97630 {
// src: PC_PDB_2019 0x142a1df30: fEnergyMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1df30 and its atexit
// destructor 0x142b97630.
SettingT<GameSettingCollection> fEnergyMinDamageReduction("fEnergyMinDamageReduction", 0.01f);
}   // namespace f4m_142b97630

// @f4 0x142b97670
namespace f4m_142b97670 {
// src: PC_PDB_2019 0x142a1dfa0: fExplodeLimbRemovalDelay. One definition, two functions: its dynamic initializer 0x142a1dfa0 and its atexit
// destructor 0x142b97670.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelay("fExplodeLimbRemovalDelay", 0.25f);
}   // namespace f4m_142b97670

// @f4 0x142b976b0
namespace f4m_142b976b0 {
// src: PC_PDB_2019 0x142a1e010: fExplodeLimbRemovalDelayVATS. One definition, two functions: its dynamic initializer 0x142a1e010 and its atexit
// destructor 0x142b976b0.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelayVATS("fExplodeLimbRemovalDelayVATS", 0.25f);
}   // namespace f4m_142b976b0

// @f4 0x142b976f0
namespace f4m_142b976f0 {
// src: PC_PDB_2019 0x142a1e080: fExplosiveProjectileBlockedResetTime. One definition, two functions: its dynamic initializer 0x142a1e080 and its atexit
// destructor 0x142b976f0.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedResetTime("fExplosiveProjectileBlockedResetTime", 5.0f);
}   // namespace f4m_142b976f0

// @f4 0x142b97730
namespace f4m_142b97730 {
// src: PC_PDB_2019 0x142a1e0f0: fExplosiveProjectileBlockedWaitTime. One definition, two functions: its dynamic initializer 0x142a1e0f0 and its atexit
// destructor 0x142b97730.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedWaitTime("fExplosiveProjectileBlockedWaitTime", 2.5f);
}   // namespace f4m_142b97730

// @f4 0x142b97770
namespace f4m_142b97770 {
// src: PC_PDB_2019 0x142a1e160: fFireArmorBase. One definition, two functions: its dynamic initializer 0x142a1e160 and its atexit
// destructor 0x142b97770.
SettingT<GameSettingCollection> fFireArmorBase("fFireArmorBase", 0.0f);
}   // namespace f4m_142b97770

// @f4 0x142b977b0
namespace f4m_142b977b0 {
// src: PC_PDB_2019 0x142a1e1d0: fFireArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e1d0 and its atexit
// destructor 0x142b977b0.
SettingT<GameSettingCollection> fFireArmorDmgReductionExp("fFireArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b977b0

// @f4 0x142b977f0
namespace f4m_142b977f0 {
// src: PC_PDB_2019 0x142a1e240: fFireArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e240 and its atexit
// destructor 0x142b977f0.
SettingT<GameSettingCollection> fFireArmorFactor("fFireArmorFactor", 1.0f);
}   // namespace f4m_142b977f0

// @f4 0x142b97830
namespace f4m_142b97830 {
// src: PC_PDB_2019 0x142a1e2b0: fFireDamageBase. One definition, two functions: its dynamic initializer 0x142a1e2b0 and its atexit
// destructor 0x142b97830.
SettingT<GameSettingCollection> fFireDamageBase("fFireDamageBase", 0.0f);
}   // namespace f4m_142b97830

// @f4 0x142b97870
namespace f4m_142b97870 {
// src: PC_PDB_2019 0x142a1e320: fFireDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e320 and its atexit
// destructor 0x142b97870.
SettingT<GameSettingCollection> fFireDamageFactor("fFireDamageFactor", 1.0f);
}   // namespace f4m_142b97870

// @f4 0x142b978b0
namespace f4m_142b978b0 {
// src: PC_PDB_2019 0x142a1e390: fFireMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e390 and its atexit
// destructor 0x142b978b0.
SettingT<GameSettingCollection> fFireMaxDamageReduction("fFireMaxDamageReduction", 0.85f);
}   // namespace f4m_142b978b0

// @f4 0x142b978f0
namespace f4m_142b978f0 {
// src: PC_PDB_2019 0x142a1e400: fFireMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e400 and its atexit
// destructor 0x142b978f0.
SettingT<GameSettingCollection> fFireMinDamageReduction("fFireMinDamageReduction", 0.01f);
}   // namespace f4m_142b978f0

// @f4 0x142b97930
namespace f4m_142b97930 {
// src: PC_PDB_2019 0x142a1e470: fFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e470 and its atexit
// destructor 0x142b97930.
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2000.0f);
}   // namespace f4m_142b97930

// @f4 0x142b97970
namespace f4m_142b97970 {
// src: PC_PDB_2019 0x142a1e4e0: fFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e4e0 and its atexit
// destructor 0x142b97970.
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 300.0f);
}   // namespace f4m_142b97970

// @f4 0x142b979b0
namespace f4m_142b979b0 {
// src: PC_PDB_2019 0x142a1e550: fFleeDoneDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e550 and its atexit
// destructor 0x142b979b0.
SettingT<GameSettingCollection> fFleeDoneDistanceExterior("fFleeDoneDistanceExterior", 2500.0f);
}   // namespace f4m_142b979b0

// @f4 0x142b979f0
namespace f4m_142b979f0 {
// src: PC_PDB_2019 0x142a1e5c0: fFleeDoneDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e5c0 and its atexit
// destructor 0x142b979f0.
SettingT<GameSettingCollection> fFleeDoneDistanceInterior("fFleeDoneDistanceInterior", 600.0f);
}   // namespace f4m_142b979f0

// @f4 0x142b97a30
namespace f4m_142b97a30 {
// src: PC_PDB_2019 0x142a1e630: fFrostArmorBase. One definition, two functions: its dynamic initializer 0x142a1e630 and its atexit
// destructor 0x142b97a30.
SettingT<GameSettingCollection> fFrostArmorBase("fFrostArmorBase", 0.0f);
}   // namespace f4m_142b97a30

// @f4 0x142b97a70
namespace f4m_142b97a70 {
// src: PC_PDB_2019 0x142a1e6a0: fFrostArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e6a0 and its atexit
// destructor 0x142b97a70.
SettingT<GameSettingCollection> fFrostArmorDmgReductionExp("fFrostArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142b97a70

// @f4 0x142b97ab0
namespace f4m_142b97ab0 {
// src: PC_PDB_2019 0x142a1e710: fFrostArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e710 and its atexit
// destructor 0x142b97ab0.
SettingT<GameSettingCollection> fFrostArmorFactor("fFrostArmorFactor", 1.0f);
}   // namespace f4m_142b97ab0

// @f4 0x142b97af0
namespace f4m_142b97af0 {
// src: PC_PDB_2019 0x142a1e780: fFrostDamageBase. One definition, two functions: its dynamic initializer 0x142a1e780 and its atexit
// destructor 0x142b97af0.
SettingT<GameSettingCollection> fFrostDamageBase("fFrostDamageBase", 0.0f);
}   // namespace f4m_142b97af0

// @f4 0x142b97b30
namespace f4m_142b97b30 {
// src: PC_PDB_2019 0x142a1e7f0: fFrostDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e7f0 and its atexit
// destructor 0x142b97b30.
SettingT<GameSettingCollection> fFrostDamageFactor("fFrostDamageFactor", 1.0f);
}   // namespace f4m_142b97b30

// @f4 0x142b97b70
namespace f4m_142b97b70 {
// src: PC_PDB_2019 0x142a1e860: fFrostMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e860 and its atexit
// destructor 0x142b97b70.
SettingT<GameSettingCollection> fFrostMaxDamageReduction("fFrostMaxDamageReduction", 0.85f);
}   // namespace f4m_142b97b70

// @f4 0x142b97bb0
namespace f4m_142b97bb0 {
// src: PC_PDB_2019 0x142a1e8d0: fFrostMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e8d0 and its atexit
// destructor 0x142b97bb0.
SettingT<GameSettingCollection> fFrostMinDamageReduction("fFrostMinDamageReduction", 0.01f);
}   // namespace f4m_142b97bb0

// @f4 0x142b97bf0
namespace f4m_142b97bf0 {
// src: PC_PDB_2019 0x142a1e940: fGetHitPainMult. One definition, two functions: its dynamic initializer 0x142a1e940 and its atexit
// destructor 0x142b97bf0.
SettingT<GameSettingCollection> fGetHitPainMult("fGetHitPainMult", 1.5f);
}   // namespace f4m_142b97bf0

// @f4 0x142b97c30
namespace f4m_142b97c30 {
// src: PC_PDB_2019 0x142a1e9b0: fGrenadeAgeMax. One definition, two functions: its dynamic initializer 0x142a1e9b0 and its atexit
// destructor 0x142b97c30.
SettingT<GameSettingCollection> fGrenadeAgeMax("fGrenadeAgeMax", 90.0f);
}   // namespace f4m_142b97c30

// @f4 0x142b97c70
namespace f4m_142b97c70 {
// src: PC_PDB_2019 0x142a1ea20: fGrenadeAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ea20 and its atexit
// destructor 0x142b97c70.
SettingT<GameSettingCollection> fGrenadeAngularDamping("fGrenadeAngularDamping", 3.0f);
}   // namespace f4m_142b97c70

// @f4 0x142b97cb0
namespace f4m_142b97cb0 {
// src: PC_PDB_2019 0x142a1ea90: fGrenadeAngularVelocityMax. One definition, two functions: its dynamic initializer 0x142a1ea90 and its atexit
// destructor 0x142b97cb0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMax("fGrenadeAngularVelocityMax", 1024.0f);
}   // namespace f4m_142b97cb0

// @f4 0x142b97cf0
namespace f4m_142b97cf0 {
// src: PC_PDB_2019 0x142a1eb00: fGrenadeAngularVelocityMin. One definition, two functions: its dynamic initializer 0x142a1eb00 and its atexit
// destructor 0x142b97cf0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMin("fGrenadeAngularVelocityMin", 256.0f);
}   // namespace f4m_142b97cf0

// @f4 0x142b97d30
namespace f4m_142b97d30 {
// src: PC_PDB_2019 0x142a1eb70: fGrenadeFriction. One definition, two functions: its dynamic initializer 0x142a1eb70 and its atexit
// destructor 0x142b97d30.
SettingT<GameSettingCollection> fGrenadeFriction("fGrenadeFriction", 0.0f);
}   // namespace f4m_142b97d30

// @f4 0x142b97d70
namespace f4m_142b97d70 {
// src: PC_PDB_2019 0x142a1ebe0: fGrenadeHighArcSpeedMult. One definition, two functions: its dynamic initializer 0x142a1ebe0 and its atexit
// destructor 0x142b97d70.
SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult("fGrenadeHighArcSpeedPercentage", 0.67f);
}   // namespace f4m_142b97d70

// @f4 0x142b97db0
namespace f4m_142b97db0 {
// src: PC_PDB_2019 0x142a1ec50: fGrenadeInitialAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ec50 and its atexit
// destructor 0x142b97db0.
SettingT<GameSettingCollection> fGrenadeInitialAngularDamping("fGrenadeInitialAngularDamping", -1.0f);
}   // namespace f4m_142b97db0

// @f4 0x142b97df0
namespace f4m_142b97df0 {
// src: PC_PDB_2019 0x142a1ecc0: fGrenadeInitialLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ecc0 and its atexit
// destructor 0x142b97df0.
SettingT<GameSettingCollection> fGrenadeInitialLinearDamping("fGrenadeInitialLinearDamping", 0.0f);
}   // namespace f4m_142b97df0

// @f4 0x142b97e30
namespace f4m_142b97e30 {
// src: PC_PDB_2019 0x142a1ed30: fGrenadeLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ed30 and its atexit
// destructor 0x142b97e30.
SettingT<GameSettingCollection> fGrenadeLinearDamping("fGrenadeLinearDamping", 2.0f);
}   // namespace f4m_142b97e30

// @f4 0x142b97e70
namespace f4m_142b97e70 {
// src: PC_PDB_2019 0x142a1eda0: fGrenadeRestitution. One definition, two functions: its dynamic initializer 0x142a1eda0 and its atexit
// destructor 0x142b97e70.
SettingT<GameSettingCollection> fGrenadeRestitution("fGrenadeRestitution", 0.0f);
}   // namespace f4m_142b97e70

// @f4 0x142b97eb0
namespace f4m_142b97eb0 {
// src: PC_PDB_2019 0x142a1ee10: fGrenadeThrowHitFractionThreshold. One definition, two functions: its dynamic initializer 0x142a1ee10 and its atexit
// destructor 0x142b97eb0.
SettingT<GameSettingCollection> fGrenadeThrowHitFractionThreshold("fGrenadeThrowHitFractionThreshold", 0.8f);
}   // namespace f4m_142b97eb0

// @f4 0x142b97ef0
namespace f4m_142b97ef0 {
// src: PC_PDB_2019 0x142a1ee80: fGunDecalCameraDistance. One definition, two functions: its dynamic initializer 0x142a1ee80 and its atexit
// destructor 0x142b97ef0.
SettingT<GameSettingCollection> fGunDecalCameraDistance("fGunDecalCameraDistance", 2048.0f);
}   // namespace f4m_142b97ef0

// @f4 0x142b97f30
namespace f4m_142b97f30 {
// src: PC_PDB_2019 0x142a1eef0: fGunDownCollisionRadiusDown. One definition, two functions: its dynamic initializer 0x142a1eef0 and its atexit
// destructor 0x142b97f30.
SettingT<GameSettingCollection> fGunDownCollisionRadiusDown("fGunDownCollisionRadiusDown", 10.0f);
}   // namespace f4m_142b97f30

// @f4 0x142b97f70
namespace f4m_142b97f70 {
// src: PC_PDB_2019 0x142a1ef60: fGunDownCollisionRadiusUp. One definition, two functions: its dynamic initializer 0x142a1ef60 and its atexit
// destructor 0x142b97f70.
SettingT<GameSettingCollection> fGunDownCollisionRadiusUp("fGunDownCollisionRadiusUp", 2.0f);
}   // namespace f4m_142b97f70

// @f4 0x142b97fb0
namespace f4m_142b97fb0 {
// src: PC_PDB_2019 0x142a1efd0: fGunDownCollisionVerticalOffset. One definition, two functions: its dynamic initializer 0x142a1efd0 and its atexit
// destructor 0x142b97fb0.
SettingT<GameSettingCollection> fGunDownCollisionVerticalOffset("fGunDownCollisionVerticalOffset", 4.0f);
}   // namespace f4m_142b97fb0

// @f4 0x142b97ff0
namespace f4m_142b97ff0 {
// src: PC_PDB_2019 0x142a1f040: fGunDownCombatUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f040 and its atexit
// destructor 0x142b97ff0.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeDown("fGunDownCombatUpdateTimeDown", 0.25f);
}   // namespace f4m_142b97ff0
