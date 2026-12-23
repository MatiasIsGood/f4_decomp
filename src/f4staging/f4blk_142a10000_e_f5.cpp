// src/f4staging/f4blk_142a10000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1e010
namespace f4m_142a1e010 {
// src: PC_PDB_2019 0x142a1e010: fExplodeLimbRemovalDelayVATS. One definition, two functions: its dynamic initializer 0x142a1e010 and its atexit
// destructor 0x142b976b0.
SettingT<GameSettingCollection> fExplodeLimbRemovalDelayVATS("fExplodeLimbRemovalDelayVATS", 0.25f);
}   // namespace f4m_142a1e010

// @f4 0x142a1e080
namespace f4m_142a1e080 {
// src: PC_PDB_2019 0x142a1e080: fExplosiveProjectileBlockedResetTime. One definition, two functions: its dynamic initializer 0x142a1e080 and its atexit
// destructor 0x142b976f0.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedResetTime("fExplosiveProjectileBlockedResetTime", 5.0f);
}   // namespace f4m_142a1e080

// @f4 0x142a1e0f0
namespace f4m_142a1e0f0 {
// src: PC_PDB_2019 0x142a1e0f0: fExplosiveProjectileBlockedWaitTime. One definition, two functions: its dynamic initializer 0x142a1e0f0 and its atexit
// destructor 0x142b97730.
SettingT<GameSettingCollection> fExplosiveProjectileBlockedWaitTime("fExplosiveProjectileBlockedWaitTime", 2.5f);
}   // namespace f4m_142a1e0f0

// @f4 0x142a1e160
namespace f4m_142a1e160 {
// src: PC_PDB_2019 0x142a1e160: fFireArmorBase. One definition, two functions: its dynamic initializer 0x142a1e160 and its atexit
// destructor 0x142b97770.
SettingT<GameSettingCollection> fFireArmorBase("fFireArmorBase", 0.0f);
}   // namespace f4m_142a1e160

// @f4 0x142a1e1d0
namespace f4m_142a1e1d0 {
// src: PC_PDB_2019 0x142a1e1d0: fFireArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e1d0 and its atexit
// destructor 0x142b977b0.
SettingT<GameSettingCollection> fFireArmorDmgReductionExp("fFireArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a1e1d0

// @f4 0x142a1e240
namespace f4m_142a1e240 {
// src: PC_PDB_2019 0x142a1e240: fFireArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e240 and its atexit
// destructor 0x142b977f0.
SettingT<GameSettingCollection> fFireArmorFactor("fFireArmorFactor", 1.0f);
}   // namespace f4m_142a1e240

// @f4 0x142a1e2b0
namespace f4m_142a1e2b0 {
// src: PC_PDB_2019 0x142a1e2b0: fFireDamageBase. One definition, two functions: its dynamic initializer 0x142a1e2b0 and its atexit
// destructor 0x142b97830.
SettingT<GameSettingCollection> fFireDamageBase("fFireDamageBase", 0.0f);
}   // namespace f4m_142a1e2b0

// @f4 0x142a1e320
namespace f4m_142a1e320 {
// src: PC_PDB_2019 0x142a1e320: fFireDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e320 and its atexit
// destructor 0x142b97870.
SettingT<GameSettingCollection> fFireDamageFactor("fFireDamageFactor", 1.0f);
}   // namespace f4m_142a1e320

// @f4 0x142a1e390
namespace f4m_142a1e390 {
// src: PC_PDB_2019 0x142a1e390: fFireMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e390 and its atexit
// destructor 0x142b978b0.
SettingT<GameSettingCollection> fFireMaxDamageReduction("fFireMaxDamageReduction", 0.85f);
}   // namespace f4m_142a1e390

// @f4 0x142a1e400
namespace f4m_142a1e400 {
// src: PC_PDB_2019 0x142a1e400: fFireMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e400 and its atexit
// destructor 0x142b978f0.
SettingT<GameSettingCollection> fFireMinDamageReduction("fFireMinDamageReduction", 0.01f);
}   // namespace f4m_142a1e400

// @f4 0x142a1e470
namespace f4m_142a1e470 {
// src: PC_PDB_2019 0x142a1e470: fFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e470 and its atexit
// destructor 0x142b97930.
SettingT<GameSettingCollection> fFleeDistanceExterior("fFleeDistanceExterior", 2000.0f);
}   // namespace f4m_142a1e470

// @f4 0x142a1e4e0
namespace f4m_142a1e4e0 {
// src: PC_PDB_2019 0x142a1e4e0: fFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e4e0 and its atexit
// destructor 0x142b97970.
SettingT<GameSettingCollection> fFleeDistanceInterior("fFleeDistanceInterior", 300.0f);
}   // namespace f4m_142a1e4e0

// @f4 0x142a1e550
namespace f4m_142a1e550 {
// src: PC_PDB_2019 0x142a1e550: fFleeDoneDistanceExterior. One definition, two functions: its dynamic initializer 0x142a1e550 and its atexit
// destructor 0x142b979b0.
SettingT<GameSettingCollection> fFleeDoneDistanceExterior("fFleeDoneDistanceExterior", 2500.0f);
}   // namespace f4m_142a1e550

// @f4 0x142a1e5c0
namespace f4m_142a1e5c0 {
// src: PC_PDB_2019 0x142a1e5c0: fFleeDoneDistanceInterior. One definition, two functions: its dynamic initializer 0x142a1e5c0 and its atexit
// destructor 0x142b979f0.
SettingT<GameSettingCollection> fFleeDoneDistanceInterior("fFleeDoneDistanceInterior", 600.0f);
}   // namespace f4m_142a1e5c0

// @f4 0x142a1e630
namespace f4m_142a1e630 {
// src: PC_PDB_2019 0x142a1e630: fFrostArmorBase. One definition, two functions: its dynamic initializer 0x142a1e630 and its atexit
// destructor 0x142b97a30.
SettingT<GameSettingCollection> fFrostArmorBase("fFrostArmorBase", 0.0f);
}   // namespace f4m_142a1e630

// @f4 0x142a1e6a0
namespace f4m_142a1e6a0 {
// src: PC_PDB_2019 0x142a1e6a0: fFrostArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a1e6a0 and its atexit
// destructor 0x142b97a70.
SettingT<GameSettingCollection> fFrostArmorDmgReductionExp("fFrostArmorDmgReductionExp", 0.5f);
}   // namespace f4m_142a1e6a0

// @f4 0x142a1e710
namespace f4m_142a1e710 {
// src: PC_PDB_2019 0x142a1e710: fFrostArmorFactor. One definition, two functions: its dynamic initializer 0x142a1e710 and its atexit
// destructor 0x142b97ab0.
SettingT<GameSettingCollection> fFrostArmorFactor("fFrostArmorFactor", 1.0f);
}   // namespace f4m_142a1e710

// @f4 0x142a1e780
namespace f4m_142a1e780 {
// src: PC_PDB_2019 0x142a1e780: fFrostDamageBase. One definition, two functions: its dynamic initializer 0x142a1e780 and its atexit
// destructor 0x142b97af0.
SettingT<GameSettingCollection> fFrostDamageBase("fFrostDamageBase", 0.0f);
}   // namespace f4m_142a1e780

// @f4 0x142a1e7f0
namespace f4m_142a1e7f0 {
// src: PC_PDB_2019 0x142a1e7f0: fFrostDamageFactor. One definition, two functions: its dynamic initializer 0x142a1e7f0 and its atexit
// destructor 0x142b97b30.
SettingT<GameSettingCollection> fFrostDamageFactor("fFrostDamageFactor", 1.0f);
}   // namespace f4m_142a1e7f0

// @f4 0x142a1e860
namespace f4m_142a1e860 {
// src: PC_PDB_2019 0x142a1e860: fFrostMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e860 and its atexit
// destructor 0x142b97b70.
SettingT<GameSettingCollection> fFrostMaxDamageReduction("fFrostMaxDamageReduction", 0.85f);
}   // namespace f4m_142a1e860

// @f4 0x142a1e8d0
namespace f4m_142a1e8d0 {
// src: PC_PDB_2019 0x142a1e8d0: fFrostMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a1e8d0 and its atexit
// destructor 0x142b97bb0.
SettingT<GameSettingCollection> fFrostMinDamageReduction("fFrostMinDamageReduction", 0.01f);
}   // namespace f4m_142a1e8d0

// @f4 0x142a1e940
namespace f4m_142a1e940 {
// src: PC_PDB_2019 0x142a1e940: fGetHitPainMult. One definition, two functions: its dynamic initializer 0x142a1e940 and its atexit
// destructor 0x142b97bf0.
SettingT<GameSettingCollection> fGetHitPainMult("fGetHitPainMult", 1.5f);
}   // namespace f4m_142a1e940

// @f4 0x142a1e9b0
namespace f4m_142a1e9b0 {
// src: PC_PDB_2019 0x142a1e9b0: fGrenadeAgeMax. One definition, two functions: its dynamic initializer 0x142a1e9b0 and its atexit
// destructor 0x142b97c30.
SettingT<GameSettingCollection> fGrenadeAgeMax("fGrenadeAgeMax", 90.0f);
}   // namespace f4m_142a1e9b0

// @f4 0x142a1ea20
namespace f4m_142a1ea20 {
// src: PC_PDB_2019 0x142a1ea20: fGrenadeAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ea20 and its atexit
// destructor 0x142b97c70.
SettingT<GameSettingCollection> fGrenadeAngularDamping("fGrenadeAngularDamping", 3.0f);
}   // namespace f4m_142a1ea20

// @f4 0x142a1ea90
namespace f4m_142a1ea90 {
// src: PC_PDB_2019 0x142a1ea90: fGrenadeAngularVelocityMax. One definition, two functions: its dynamic initializer 0x142a1ea90 and its atexit
// destructor 0x142b97cb0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMax("fGrenadeAngularVelocityMax", 1024.0f);
}   // namespace f4m_142a1ea90

// @f4 0x142a1eb00
namespace f4m_142a1eb00 {
// src: PC_PDB_2019 0x142a1eb00: fGrenadeAngularVelocityMin. One definition, two functions: its dynamic initializer 0x142a1eb00 and its atexit
// destructor 0x142b97cf0.
SettingT<GameSettingCollection> fGrenadeAngularVelocityMin("fGrenadeAngularVelocityMin", 256.0f);
}   // namespace f4m_142a1eb00

// @f4 0x142a1eb70
namespace f4m_142a1eb70 {
// src: PC_PDB_2019 0x142a1eb70: fGrenadeFriction. One definition, two functions: its dynamic initializer 0x142a1eb70 and its atexit
// destructor 0x142b97d30.
SettingT<GameSettingCollection> fGrenadeFriction("fGrenadeFriction", 0.0f);
}   // namespace f4m_142a1eb70

// @f4 0x142a1ec50
namespace f4m_142a1ec50 {
// src: PC_PDB_2019 0x142a1ec50: fGrenadeInitialAngularDamping. One definition, two functions: its dynamic initializer 0x142a1ec50 and its atexit
// destructor 0x142b97db0.
SettingT<GameSettingCollection> fGrenadeInitialAngularDamping("fGrenadeInitialAngularDamping", -1.0f);
}   // namespace f4m_142a1ec50

// @f4 0x142a1eda0
namespace f4m_142a1eda0 {
// src: PC_PDB_2019 0x142a1eda0: fGrenadeRestitution. One definition, two functions: its dynamic initializer 0x142a1eda0 and its atexit
// destructor 0x142b97e70.
SettingT<GameSettingCollection> fGrenadeRestitution("fGrenadeRestitution", 0.0f);
}   // namespace f4m_142a1eda0

// @f4 0x142a1ee10
namespace f4m_142a1ee10 {
// src: PC_PDB_2019 0x142a1ee10: fGrenadeThrowHitFractionThreshold. One definition, two functions: its dynamic initializer 0x142a1ee10 and its atexit
// destructor 0x142b97eb0.
SettingT<GameSettingCollection> fGrenadeThrowHitFractionThreshold("fGrenadeThrowHitFractionThreshold", 0.8f);
}   // namespace f4m_142a1ee10

// @f4 0x142a1ef60
namespace f4m_142a1ef60 {
// src: PC_PDB_2019 0x142a1ef60: fGunDownCollisionRadiusUp. One definition, two functions: its dynamic initializer 0x142a1ef60 and its atexit
// destructor 0x142b97f70.
SettingT<GameSettingCollection> fGunDownCollisionRadiusUp("fGunDownCollisionRadiusUp", 2.0f);
}   // namespace f4m_142a1ef60
