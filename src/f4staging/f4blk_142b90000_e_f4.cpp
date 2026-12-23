// src/f4staging/f4blk_142b90000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b9e030
namespace f4m_142b9e030 {
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");
}   // namespace f4m_142b9e030

// @f4 0x142b9e070
namespace f4m_142b9e070 {
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");
}   // namespace f4m_142b9e070

// @f4 0x142b9e0b0
namespace f4m_142b9e0b0 {
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");
}   // namespace f4m_142b9e0b0

// @f4 0x142b9e0f0
namespace f4m_142b9e0f0 {
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");
}   // namespace f4m_142b9e0f0

// @f4 0x142b9e130
namespace f4m_142b9e130 {
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");
}   // namespace f4m_142b9e130

// @f4 0x142b9e170
namespace f4m_142b9e170 {
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
}   // namespace f4m_142b9e170

// @f4 0x142b9e270
namespace f4m_142b9e270 {
// src: PC_PDB_2019 0x142a29920: fAPRestoredOnPowerArmorExit. One definition, two functions: its dynamic initializer 0x142a29920 and its atexit
// destructor 0x142b9e270.
SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit("fAPRestoredOnPowerArmorExit", 30.0f);
}   // namespace f4m_142b9e270

// @f4 0x142b9e2b0
namespace f4m_142b9e2b0 {
// src: PC_PDB_2019 0x142a29990: fActorAnimZAdjust. One definition, two functions: its dynamic initializer 0x142a29990 and its atexit
// destructor 0x142b9e2b0.
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
}   // namespace f4m_142b9e2b0

// @f4 0x142b9e2f0
namespace f4m_142b9e2f0 {
// src: PC_PDB_2019 0x142a29a00: fActorArmorDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29a00 and its atexit
// destructor 0x142b9e2f0.
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142b9e2f0

// @f4 0x142b9e330
namespace f4m_142b9e330 {
// src: PC_PDB_2019 0x142a29a70: fActorArmorDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29a70 and its atexit
// destructor 0x142b9e330.
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142b9e330

// @f4 0x142b9e370
namespace f4m_142b9e370 {
// src: PC_PDB_2019 0x142a29ae0: fActorLeaveWaterBreathTimer. One definition, two functions: its dynamic initializer 0x142a29ae0 and its atexit
// destructor 0x142b9e370.
SettingT<GameSettingCollection> fActorLeaveWaterBreathTimer("fActorLeaveWaterBreathTimer", 4.0f);
}   // namespace f4m_142b9e370

// @f4 0x142b9e3b0
namespace f4m_142b9e3b0 {
// src: PC_PDB_2019 0x142a29b50: fActorLuckSkillMult. One definition, two functions: its dynamic initializer 0x142a29b50 and its atexit
// destructor 0x142b9e3b0.
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);
}   // namespace f4m_142b9e3b0

// @f4 0x142b9e3f0
namespace f4m_142b9e3f0 {
// src: PC_PDB_2019 0x142a29bc0: fActorStrengthEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a29bc0 and its atexit
// destructor 0x142b9e3f0.
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
}   // namespace f4m_142b9e3f0

// @f4 0x142b9e430
namespace f4m_142b9e430 {
// src: PC_PDB_2019 0x142a29c30: fActorSwimBreathDamage. One definition, two functions: its dynamic initializer 0x142a29c30 and its atexit
// destructor 0x142b9e430.
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);
}   // namespace f4m_142b9e430

// @f4 0x142b9e470
namespace f4m_142b9e470 {
// src: PC_PDB_2019 0x142a29ca0: fActorSwimBreathTime. One definition, two functions: its dynamic initializer 0x142a29ca0 and its atexit
// destructor 0x142b9e470.
SettingT<GameSettingCollection> fActorSwimBreathTime("fActorSwimBreathTime", 35.0f);
}   // namespace f4m_142b9e470

// @f4 0x142b9e4b0
namespace f4m_142b9e4b0 {
// src: PC_PDB_2019 0x142a29d10: fActorWeaponDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29d10 and its atexit
// destructor 0x142b9e4b0.
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142b9e4b0

// @f4 0x142b9e4f0
namespace f4m_142b9e4f0 {
// src: PC_PDB_2019 0x142a29d80: fActorWeaponDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29d80 and its atexit
// destructor 0x142b9e4f0.
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 10.0f);
}   // namespace f4m_142b9e4f0

// @f4 0x142b9e530
namespace f4m_142b9e530 {
// src: PC_PDB_2019 0x142a29df0: fAlchemyIngredientInitMult. One definition, two functions: its dynamic initializer 0x142a29df0 and its atexit
// destructor 0x142b9e530.
SettingT<GameSettingCollection> fAlchemyIngredientInitMult("fAlchemyIngredientInitMult", 4.0f);
}   // namespace f4m_142b9e530

// @f4 0x142b9e570
namespace f4m_142b9e570 {
// src: PC_PDB_2019 0x142a29e60: fAlchemySkillFactor. One definition, two functions: its dynamic initializer 0x142a29e60 and its atexit
// destructor 0x142b9e570.
SettingT<GameSettingCollection> fAlchemySkillFactor("fAlchemySkillFactor", 2.0f);
}   // namespace f4m_142b9e570

// @f4 0x142b9e5b0
namespace f4m_142b9e5b0 {
// src: PC_PDB_2019 0x142a29ed0: fArmorWeightLightMaxMod. One definition, two functions: its dynamic initializer 0x142a29ed0 and its atexit
// destructor 0x142b9e5b0.
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
}   // namespace f4m_142b9e5b0

// @f4 0x142b9e5f0
namespace f4m_142b9e5f0 {
// src: PC_PDB_2019 0x142a29f60: fBSUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a29f60 and its atexit
// destructor 0x142b9e5f0.
SettingT<GameSettingCollection> fBSUnitsPerFoot("fBSUnitsPerFoot", 22.0f);
}   // namespace f4m_142b9e5f0

// @f4 0x142b9e630
namespace f4m_142b9e630 {
// src: PC_PDB_2019 0x142a29fd0: fBowZoomActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a29fd0 and its atexit
// destructor 0x142b9e630.
SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult("fBowZoomActionPointsDrainMult", 15.0f);
}   // namespace f4m_142b9e630

// @f4 0x142b9e670
namespace f4m_142b9e670 {
// src: PC_PDB_2019 0x142a2a040: fBowZoomActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2a040 and its atexit
// destructor 0x142b9e670.
SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay("fBowZoomActionPointsRegenDelay", 0.0f);
}   // namespace f4m_142b9e670

// @f4 0x142b9e6b0
namespace f4m_142b9e6b0 {
// src: PC_PDB_2019 0x142a2a0b0: fBribeBase. One definition, two functions: its dynamic initializer 0x142a2a0b0 and its atexit
// destructor 0x142b9e6b0.
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 10.0f);
}   // namespace f4m_142b9e6b0

// @f4 0x142b9e6f0
namespace f4m_142b9e6f0 {
// src: PC_PDB_2019 0x142a2a120: fBribeMult. One definition, two functions: its dynamic initializer 0x142a2a120 and its atexit
// destructor 0x142b9e6f0.
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);
}   // namespace f4m_142b9e6f0

// @f4 0x142b9e730
namespace f4m_142b9e730 {
// src: PC_PDB_2019 0x142a2a190: fBuildableScrapCountMultBase. One definition, two functions: its dynamic initializer 0x142a2a190 and its atexit
// destructor 0x142b9e730.
SettingT<GameSettingCollection> fBuildableScrapCountMultBase("fBuildableScrapCountMultBase", 0.5f);
}   // namespace f4m_142b9e730

// @f4 0x142b9e770
namespace f4m_142b9e770 {
// src: PC_PDB_2019 0x142a2a200: fBuoyancyMultBody. One definition, two functions: its dynamic initializer 0x142a2a200 and its atexit
// destructor 0x142b9e770.
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);
}   // namespace f4m_142b9e770

// @f4 0x142b9e7b0
namespace f4m_142b9e7b0 {
// src: PC_PDB_2019 0x142a2a270: fBuoyancyMultExtremity. One definition, two functions: its dynamic initializer 0x142a2a270 and its atexit
// destructor 0x142b9e7b0.
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);
}   // namespace f4m_142b9e7b0

// @f4 0x142b9e7f0
namespace f4m_142b9e7f0 {
// src: PC_PDB_2019 0x142a2a2e0: fCameraShakeDistFadeDelta. One definition, two functions: its dynamic initializer 0x142a2a2e0 and its atexit
// destructor 0x142b9e7f0.
SettingT<GameSettingCollection> fCameraShakeDistFadeDelta("fCameraShakeDistFadeDelta", 2500.0f);
}   // namespace f4m_142b9e7f0

// @f4 0x142b9e830
namespace f4m_142b9e830 {
// src: PC_PDB_2019 0x142a2a350: fCameraShakeDistFadeStart. One definition, two functions: its dynamic initializer 0x142a2a350 and its atexit
// destructor 0x142b9e830.
SettingT<GameSettingCollection> fCameraShakeDistFadeStart("fCameraShakeDistFadeStart", 2000.0f);
}   // namespace f4m_142b9e830

// @f4 0x142b9e870
namespace f4m_142b9e870 {
// src: PC_PDB_2019 0x142a2a3c0: fCameraShakeDistMin. One definition, two functions: its dynamic initializer 0x142a2a3c0 and its atexit
// destructor 0x142b9e870.
SettingT<GameSettingCollection> fCameraShakeDistMin("fCameraShakeDistMin", 300.0f);
}   // namespace f4m_142b9e870

// @f4 0x142b9e8b0
namespace f4m_142b9e8b0 {
// src: PC_PDB_2019 0x142a2a430: fCameraShakeExplosionDistMult. One definition, two functions: its dynamic initializer 0x142a2a430 and its atexit
// destructor 0x142b9e8b0.
SettingT<GameSettingCollection> fCameraShakeExplosionDistMult("fCameraShakeExplosionDistMult", 0.001f);
}   // namespace f4m_142b9e8b0

// @f4 0x142b9e8f0
namespace f4m_142b9e8f0 {
// src: PC_PDB_2019 0x142a2a4a0: fCameraShakeFadeTime. One definition, two functions: its dynamic initializer 0x142a2a4a0 and its atexit
// destructor 0x142b9e8f0.
SettingT<GameSettingCollection> fCameraShakeFadeTime("fCameraShakeFadeTime", 0.25f);
}   // namespace f4m_142b9e8f0

// @f4 0x142b9e930
namespace f4m_142b9e930 {
// src: PC_PDB_2019 0x142a2a510: fCameraShakeMultMin. One definition, two functions: its dynamic initializer 0x142a2a510 and its atexit
// destructor 0x142b9e930.
SettingT<GameSettingCollection> fCameraShakeMultMin("fCameraShakeMultMin", 0.0f);
}   // namespace f4m_142b9e930

// @f4 0x142b9e970
namespace f4m_142b9e970 {
// src: PC_PDB_2019 0x142a2a580: fCameraShakeTime. One definition, two functions: its dynamic initializer 0x142a2a580 and its atexit
// destructor 0x142b9e970.
SettingT<GameSettingCollection> fCameraShakeTime("fCameraShakeTime", 1.25f);
}   // namespace f4m_142b9e970

// @f4 0x142b9e9b0
namespace f4m_142b9e9b0 {
// src: PC_PDB_2019 0x142a2a5f0: fChaseDetectionTimerSetting. One definition, two functions: its dynamic initializer 0x142a2a5f0 and its atexit
// destructor 0x142b9e9b0.
SettingT<GameSettingCollection> fChaseDetectionTimerSetting("fChaseDetectionTimerSetting", 3.0f);
}   // namespace f4m_142b9e9b0

// @f4 0x142b9e9f0
namespace f4m_142b9e9f0 {
// src: PC_PDB_2019 0x142a2a660: fClothingArmorBase. One definition, two functions: its dynamic initializer 0x142a2a660 and its atexit
// destructor 0x142b9e9f0.
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
}   // namespace f4m_142b9e9f0

// @f4 0x142b9ea30
namespace f4m_142b9ea30 {
// src: PC_PDB_2019 0x142a2a6d0: fClothingArmorScale. One definition, two functions: its dynamic initializer 0x142a2a6d0 and its atexit
// destructor 0x142b9ea30.
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);
}   // namespace f4m_142b9ea30

// @f4 0x142b9ea70
namespace f4m_142b9ea70 {
// src: PC_PDB_2019 0x142a2a740: fClothingBase. One definition, two functions: its dynamic initializer 0x142a2a740 and its atexit
// destructor 0x142b9ea70.
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);
}   // namespace f4m_142b9ea70

// @f4 0x142b9eab0
namespace f4m_142b9eab0 {
// src: PC_PDB_2019 0x142a2a7b0: fClothingClassScale. One definition, two functions: its dynamic initializer 0x142a2a7b0 and its atexit
// destructor 0x142b9eab0.
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);
}   // namespace f4m_142b9eab0

// @f4 0x142b9eaf0
namespace f4m_142b9eaf0 {
// src: PC_PDB_2019 0x142a2a820: fClothingJewelryBase. One definition, two functions: its dynamic initializer 0x142a2a820 and its atexit
// destructor 0x142b9eaf0.
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);
}   // namespace f4m_142b9eaf0

// @f4 0x142b9eb30
namespace f4m_142b9eb30 {
// src: PC_PDB_2019 0x142a2a890: fClothingJewelryScale. One definition, two functions: its dynamic initializer 0x142a2a890 and its atexit
// destructor 0x142b9eb30.
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);
}   // namespace f4m_142b9eb30

// @f4 0x142b9eb70
namespace f4m_142b9eb70 {
// src: PC_PDB_2019 0x142a2a900: fCommentOnPlayerActionsTimer. One definition, two functions: its dynamic initializer 0x142a2a900 and its atexit
// destructor 0x142b9eb70.
SettingT<GameSettingCollection> fCommentOnPlayerActionsTimer("fCommentOnPlayerActionsTimer", 10.0f);
}   // namespace f4m_142b9eb70

// @f4 0x142b9ebb0
namespace f4m_142b9ebb0 {
// src: PC_PDB_2019 0x142a2a970: fCommentOnPlayerKnockingThings. One definition, two functions: its dynamic initializer 0x142a2a970 and its atexit
// destructor 0x142b9ebb0.
SettingT<GameSettingCollection> fCommentOnPlayerKnockingThings("fCommentOnPlayerKnockingThings", 20.0f);
}   // namespace f4m_142b9ebb0

// @f4 0x142b9ebf0
namespace f4m_142b9ebf0 {
// src: PC_PDB_2019 0x142a2a9e0: fConcussionIModInterval. One definition, two functions: its dynamic initializer 0x142a2a9e0 and its atexit
// destructor 0x142b9ebf0.
SettingT<GameSettingCollection> fConcussionIModInterval("fConcussionIModInterval", 40.0f);
}   // namespace f4m_142b9ebf0

// @f4 0x142b9ec30
namespace f4m_142b9ec30 {
// src: PC_PDB_2019 0x142a2aa50: fConeProjectileEnvironmentDistance. One definition, two functions: its dynamic initializer 0x142a2aa50 and its atexit
// destructor 0x142b9ec30.
SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance("fConeProjectileEnvironmentDistance", 500.0f);
}   // namespace f4m_142b9ec30

// @f4 0x142b9ec70
namespace f4m_142b9ec70 {
// src: PC_PDB_2019 0x142a2aac0: fConeProjectileEnvironmentTimer. One definition, two functions: its dynamic initializer 0x142a2aac0 and its atexit
// destructor 0x142b9ec70.
SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer("fConeProjectileEnvironmentTimer", 0.1f);
}   // namespace f4m_142b9ec70

// @f4 0x142b9ecb0
namespace f4m_142b9ecb0 {
// src: PC_PDB_2019 0x142a2ab30: fConeProjectileForceBase. One definition, two functions: its dynamic initializer 0x142a2ab30 and its atexit
// destructor 0x142b9ecb0.
SettingT<GameSettingCollection> fConeProjectileForceBase("fConeProjectileForceBase", 0.5f);
}   // namespace f4m_142b9ecb0

// @f4 0x142b9ecf0
namespace f4m_142b9ecf0 {
// src: PC_PDB_2019 0x142a2aba0: fConeProjectileForceMult. One definition, two functions: its dynamic initializer 0x142a2aba0 and its atexit
// destructor 0x142b9ecf0.
SettingT<GameSettingCollection> fConeProjectileForceMult("fConeProjectileForceMult", 1.0f);
}   // namespace f4m_142b9ecf0

// @f4 0x142b9ed30
namespace f4m_142b9ed30 {
// src: PC_PDB_2019 0x142a2ac10: fConeProjectileForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2ac10 and its atexit
// destructor 0x142b9ed30.
SettingT<GameSettingCollection> fConeProjectileForceMultAngular("fConeProjectileForceMultAngular", 0.5f);
}   // namespace f4m_142b9ed30

// @f4 0x142b9ed70
namespace f4m_142b9ed70 {
// src: PC_PDB_2019 0x142a2ac80: fConeProjectileForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2ac80 and its atexit
// destructor 0x142b9ed70.
SettingT<GameSettingCollection> fConeProjectileForceMultLinear("fConeProjectileForceMultLinear", 1.0f);
}   // namespace f4m_142b9ed70

// @f4 0x142b9edb0
namespace f4m_142b9edb0 {
// src: PC_PDB_2019 0x142a2acf0: fConeProjectileWaterScaleMult. One definition, two functions: its dynamic initializer 0x142a2acf0 and its atexit
// destructor 0x142b9edb0.
SettingT<GameSettingCollection> fConeProjectileWaterScaleMult("fConeProjectileWaterScaleMult", 100.0f);
}   // namespace f4m_142b9edb0

// @f4 0x142b9edf0
namespace f4m_142b9edf0 {
// src: PC_PDB_2019 0x142a2ad60: fCrimeDispAttack. One definition, two functions: its dynamic initializer 0x142a2ad60 and its atexit
// destructor 0x142b9edf0.
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -10.0f);
}   // namespace f4m_142b9edf0

// @f4 0x142b9ee30
namespace f4m_142b9ee30 {
// src: PC_PDB_2019 0x142a2add0: fCrimeDispMurder. One definition, two functions: its dynamic initializer 0x142a2add0 and its atexit
// destructor 0x142b9ee30.
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -50.0f);
}   // namespace f4m_142b9ee30

// @f4 0x142b9ee70
namespace f4m_142b9ee70 {
// src: PC_PDB_2019 0x142a2ae40: fCrimeDispPersonal. One definition, two functions: its dynamic initializer 0x142a2ae40 and its atexit
// destructor 0x142b9ee70.
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);
}   // namespace f4m_142b9ee70

// @f4 0x142b9eeb0
namespace f4m_142b9eeb0 {
// src: PC_PDB_2019 0x142a2aeb0: fCrimeDispPickpocket. One definition, two functions: its dynamic initializer 0x142a2aeb0 and its atexit
// destructor 0x142b9eeb0.
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);
}   // namespace f4m_142b9eeb0

// @f4 0x142b9eef0
namespace f4m_142b9eef0 {
// src: PC_PDB_2019 0x142a2af20: fCrimeDispSteal. One definition, two functions: its dynamic initializer 0x142a2af20 and its atexit
// destructor 0x142b9eef0.
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);
}   // namespace f4m_142b9eef0

// @f4 0x142b9ef30
namespace f4m_142b9ef30 {
// src: PC_PDB_2019 0x142a2af90: fCrimeDispTresspass. One definition, two functions: its dynamic initializer 0x142a2af90 and its atexit
// destructor 0x142b9ef30.
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -20.0f);
}   // namespace f4m_142b9ef30

// @f4 0x142b9ef70
namespace f4m_142b9ef70 {
// src: PC_PDB_2019 0x142a2b000: fCrimeGoldSkillPenaltyMult. One definition, two functions: its dynamic initializer 0x142a2b000 and its atexit
// destructor 0x142b9ef70.
SettingT<GameSettingCollection> fCrimeGoldSkillPenaltyMult("fCrimeGoldSkillPenaltyMult", 0.1f);
}   // namespace f4m_142b9ef70

// @f4 0x142b9efb0
namespace f4m_142b9efb0 {
// src: PC_PDB_2019 0x142a2b070: fCrimeGoldSteal. One definition, two functions: its dynamic initializer 0x142a2b070 and its atexit
// destructor 0x142b9efb0.
SettingT<GameSettingCollection> fCrimeGoldSteal("fCrimeGoldSteal", 0.5f);
}   // namespace f4m_142b9efb0

// @f4 0x142b9eff0
namespace f4m_142b9eff0 {
// src: PC_PDB_2019 0x142a2b0e0: fDamagedAPRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b0e0 and its atexit
// destructor 0x142b9eff0.
SettingT<GameSettingCollection> fDamagedAPRegenDelay("fDamagedAPRegenDelay", 1.0f);
}   // namespace f4m_142b9eff0
