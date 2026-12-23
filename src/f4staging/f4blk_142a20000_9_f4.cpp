// src/f4staging/f4blk_142a20000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a29000
namespace f4m_142a29000 {
// src: PC_PDB_2019 0x142a29000: iProjectileMineShooterCanTrigger. One definition, two functions: its dynamic initializer 0x142a29000 and its atexit
// destructor 0x142b9dcb0.
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);
}   // namespace f4m_142a29000

// @f4 0x142a29060
namespace f4m_142a29060 {
// src: PC_PDB_2019 0x142a29060: iStaggerAttackChance. One definition, two functions: its dynamic initializer 0x142a29060 and its atexit
// destructor 0x142b9dcf0.
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);
}   // namespace f4m_142a29060

// @f4 0x142a290c0
namespace f4m_142a290c0 {
// src: PC_PDB_2019 0x142a290c0: iStaggerBlockOffset. One definition, two functions: its dynamic initializer 0x142a290c0 and its atexit
// destructor 0x142b9dd30.
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);
}   // namespace f4m_142a290c0

// @f4 0x142a29120
namespace f4m_142a29120 {
// src: PC_PDB_2019 0x142a29120: iVATSCameraHitDist. One definition, two functions: its dynamic initializer 0x142a29120 and its atexit
// destructor 0x142b9dd70.
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);
}   // namespace f4m_142a29120

// @f4 0x142a29180
namespace f4m_142a29180 {
// src: PC_PDB_2019 0x142a29180: iVATSStrangerMaxHP. One definition, two functions: its dynamic initializer 0x142a29180 and its atexit
// destructor 0x142b9ddb0.
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);
}   // namespace f4m_142a29180

// @f4 0x142a291e0
namespace f4m_142a291e0 {
// src: PC_PDB_2019 0x142a291e0: iWeaponCriticalHitDropChance. One definition, two functions: its dynamic initializer 0x142a291e0 and its atexit
// destructor 0x142b9ddf0.
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);
}   // namespace f4m_142a291e0

// @f4 0x142a29240
namespace f4m_142a29240 {
// src: PC_PDB_2019 0x142a29240: sActivateCreatureCalmed. One definition, two functions: its dynamic initializer 0x142a29240 and its atexit
// destructor 0x142b9de30.
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");
}   // namespace f4m_142a29240

// @f4 0x142a292a0
namespace f4m_142a292a0 {
// src: PC_PDB_2019 0x142a292a0: sActivateNPCCalmed. One definition, two functions: its dynamic initializer 0x142a292a0 and its atexit
// destructor 0x142b9de70.
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");
}   // namespace f4m_142a292a0

// @f4 0x142a29300
namespace f4m_142a29300 {
// src: PC_PDB_2019 0x142a29300: sBloodParticleDefault. One definition, two functions: its dynamic initializer 0x142a29300 and its atexit
// destructor 0x142b9deb0.
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");
}   // namespace f4m_142a29300

// @f4 0x142a29360
namespace f4m_142a29360 {
// src: PC_PDB_2019 0x142a29360: sBloodParticleMeleeDefault. One definition, two functions: its dynamic initializer 0x142a29360 and its atexit
// destructor 0x142b9def0.
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");
}   // namespace f4m_142a29360

// @f4 0x142a293c0
namespace f4m_142a293c0 {
// src: PC_PDB_2019 0x142a293c0: sBloodSplatterAlpha01OPTFilename. One definition, two functions: its dynamic initializer 0x142a293c0 and its atexit
// destructor 0x142b9df30.
SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename", "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");
}   // namespace f4m_142a293c0

// @f4 0x142a29420
namespace f4m_142a29420 {
// src: PC_PDB_2019 0x142a29420: sBloodSplatterColor01OPTFilename. One definition, two functions: its dynamic initializer 0x142a29420 and its atexit
// destructor 0x142b9df70.
SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename", "Textures\\Gore\\ScreenBloodColor01OPT.dds");
}   // namespace f4m_142a29420

// @f4 0x142a29480
namespace f4m_142a29480 {
// src: PC_PDB_2019 0x142a29480: sBloodSplatterFlare01Filename. One definition, two functions: its dynamic initializer 0x142a29480 and its atexit
// destructor 0x142b9dfb0.
SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");
}   // namespace f4m_142a29480

// @f4 0x142a294e0
namespace f4m_142a294e0 {
// src: PC_PDB_2019 0x142a294e0: sBloodTextureDefault. One definition, two functions: its dynamic initializer 0x142a294e0 and its atexit
// destructor 0x142b9dff0.
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");
}   // namespace f4m_142a294e0

// @f4 0x142a29540
namespace f4m_142a29540 {
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");
}   // namespace f4m_142a29540

// @f4 0x142a295a0
namespace f4m_142a295a0 {
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");
}   // namespace f4m_142a295a0

// @f4 0x142a29600
namespace f4m_142a29600 {
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");
}   // namespace f4m_142a29600

// @f4 0x142a29660
namespace f4m_142a29660 {
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");
}   // namespace f4m_142a29660

// @f4 0x142a296c0
namespace f4m_142a296c0 {
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");
}   // namespace f4m_142a296c0

// @f4 0x142a29720
namespace f4m_142a29720 {
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
}   // namespace f4m_142a29720

// @f4 0x142a29920
namespace f4m_142a29920 {
// src: PC_PDB_2019 0x142a29920: fAPRestoredOnPowerArmorExit. One definition, two functions: its dynamic initializer 0x142a29920 and its atexit
// destructor 0x142b9e270.
SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit("fAPRestoredOnPowerArmorExit", 30.0f);
}   // namespace f4m_142a29920

// @f4 0x142a29990
namespace f4m_142a29990 {
// src: PC_PDB_2019 0x142a29990: fActorAnimZAdjust. One definition, two functions: its dynamic initializer 0x142a29990 and its atexit
// destructor 0x142b9e2b0.
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
}   // namespace f4m_142a29990

// @f4 0x142a29a00
namespace f4m_142a29a00 {
// src: PC_PDB_2019 0x142a29a00: fActorArmorDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29a00 and its atexit
// destructor 0x142b9e2f0.
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
}   // namespace f4m_142a29a00

// @f4 0x142a29ae0
namespace f4m_142a29ae0 {
// src: PC_PDB_2019 0x142a29ae0: fActorLeaveWaterBreathTimer. One definition, two functions: its dynamic initializer 0x142a29ae0 and its atexit
// destructor 0x142b9e370.
SettingT<GameSettingCollection> fActorLeaveWaterBreathTimer("fActorLeaveWaterBreathTimer", 4.0f);
}   // namespace f4m_142a29ae0

// @f4 0x142a29bc0
namespace f4m_142a29bc0 {
// src: PC_PDB_2019 0x142a29bc0: fActorStrengthEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a29bc0 and its atexit
// destructor 0x142b9e3f0.
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
}   // namespace f4m_142a29bc0

// @f4 0x142a29ca0
namespace f4m_142a29ca0 {
// src: PC_PDB_2019 0x142a29ca0: fActorSwimBreathTime. One definition, two functions: its dynamic initializer 0x142a29ca0 and its atexit
// destructor 0x142b9e470.
SettingT<GameSettingCollection> fActorSwimBreathTime("fActorSwimBreathTime", 35.0f);
}   // namespace f4m_142a29ca0

// @f4 0x142a29df0
namespace f4m_142a29df0 {
// src: PC_PDB_2019 0x142a29df0: fAlchemyIngredientInitMult. One definition, two functions: its dynamic initializer 0x142a29df0 and its atexit
// destructor 0x142b9e530.
SettingT<GameSettingCollection> fAlchemyIngredientInitMult("fAlchemyIngredientInitMult", 4.0f);
}   // namespace f4m_142a29df0

// @f4 0x142a29ed0
namespace f4m_142a29ed0 {
// src: PC_PDB_2019 0x142a29ed0: fArmorWeightLightMaxMod. One definition, two functions: its dynamic initializer 0x142a29ed0 and its atexit
// destructor 0x142b9e5b0.
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
}   // namespace f4m_142a29ed0

// @f4 0x142a29f60
namespace f4m_142a29f60 {
// src: PC_PDB_2019 0x142a29f60: fBSUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a29f60 and its atexit
// destructor 0x142b9e5f0.
SettingT<GameSettingCollection> fBSUnitsPerFoot("fBSUnitsPerFoot", 22.0f);
}   // namespace f4m_142a29f60
