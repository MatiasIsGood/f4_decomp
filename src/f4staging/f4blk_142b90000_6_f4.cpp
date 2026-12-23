// src/f4staging/f4blk_142b90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b96030
namespace f4m_142b96030 {
// src: PC_PDB_2019 0x142a1b8b0: fCombatMusicStopTime. One definition, two functions: its dynamic initializer 0x142a1b8b0 and its atexit
// destructor 0x142b96030.
SettingT<GameSettingCollection> fCombatMusicStopTime("fCombatMusicStopTime", 5.0f);
}   // namespace f4m_142b96030

// @f4 0x142b96070
namespace f4m_142b96070 {
// src: PC_PDB_2019 0x142a1b920: fCombatMusicUpdateTime. One definition, two functions: its dynamic initializer 0x142a1b920 and its atexit
// destructor 0x142b96070.
SettingT<GameSettingCollection> fCombatMusicUpdateTime("fCombatMusicUpdateTime", 1.0f);
}   // namespace f4m_142b96070

// @f4 0x142b960b0
namespace f4m_142b960b0 {
// src: PC_PDB_2019 0x142a1b990: fCombatPathingLookAheadDelta. One definition, two functions: its dynamic initializer 0x142a1b990 and its atexit
// destructor 0x142b960b0.
SettingT<GameSettingCollection> fCombatPathingLookAheadDelta("fCombatPathingLookAheadDelta", 0.5f);
}   // namespace f4m_142b960b0

// @f4 0x142b960f0
namespace f4m_142b960f0 {
// src: PC_PDB_2019 0x142a1ba00: fCombatPlayerBleedoutHealthDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba00 and its atexit
// destructor 0x142b960f0.
SettingT<GameSettingCollection> fCombatPlayerBleedoutHealthDamageMult("fCombatPlayerBleedoutHealthDamageMult", 1.0f);
}   // namespace f4m_142b960f0

// @f4 0x142b96130
namespace f4m_142b96130 {
// src: PC_PDB_2019 0x142a1ba70: fCombatPlayerBodyPartDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba70 and its atexit
// destructor 0x142b96130.
SettingT<GameSettingCollection> fCombatPlayerBodyPartDamageMult("fCombatPlayerBodyPartDamageMult", 1.0f);
}   // namespace f4m_142b96130

// @f4 0x142b96170
namespace f4m_142b96170 {
// src: PC_PDB_2019 0x142a1bae0: fCombatPlayerLimbDamageMult. One definition, two functions: its dynamic initializer 0x142a1bae0 and its atexit
// destructor 0x142b96170.
SettingT<GameSettingCollection> fCombatPlayerLimbDamageMult("fCombatPlayerLimbDamageMult", 1.0f);
}   // namespace f4m_142b96170

// @f4 0x142b961b0
namespace f4m_142b961b0 {
// src: PC_PDB_2019 0x142a1bb50: fCombatPredictDamageExplosionAltDistance. One definition, two functions: its dynamic initializer 0x142a1bb50 and its atexit
// destructor 0x142b961b0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionAltDistance("fCombatPredictDamageExplosionAltDistance", 192.0f);
}   // namespace f4m_142b961b0

// @f4 0x142b961f0
namespace f4m_142b961f0 {
// src: PC_PDB_2019 0x142a1bbc0: fCombatPredictDamageExplosionDistance. One definition, two functions: its dynamic initializer 0x142a1bbc0 and its atexit
// destructor 0x142b961f0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionDistance("fCombatPredictDamageExplosionDistance", 64.0f);
}   // namespace f4m_142b961f0

// @f4 0x142b96230
namespace f4m_142b96230 {
// src: PC_PDB_2019 0x142a1bc30: fCombatProjectileMaxRangeOptimalMult. One definition, two functions: its dynamic initializer 0x142a1bc30 and its atexit
// destructor 0x142b96230.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeOptimalMult("fCombatProjectileMaxRangeOptimalMult", 0.85f);
}   // namespace f4m_142b96230

// @f4 0x142b96270
namespace f4m_142b96270 {
// src: PC_PDB_2019 0x142a1bca0: fCombatRadiusMinMult. One definition, two functions: its dynamic initializer 0x142a1bca0 and its atexit
// destructor 0x142b96270.
SettingT<GameSettingCollection> fCombatRadiusMinMult("fCombatRadiusMinMult", 0.9f);
}   // namespace f4m_142b96270

// @f4 0x142b962b0
namespace f4m_142b962b0 {
// src: PC_PDB_2019 0x142a1bd10: fCombatRangedStandoffTimer. One definition, two functions: its dynamic initializer 0x142a1bd10 and its atexit
// destructor 0x142b962b0.
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);
}   // namespace f4m_142b962b0

// @f4 0x142b962f0
namespace f4m_142b962f0 {
// src: PC_PDB_2019 0x142a1bd80: fCombatRelativeDamageMod. One definition, two functions: its dynamic initializer 0x142a1bd80 and its atexit
// destructor 0x142b962f0.
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 100.0f);
}   // namespace f4m_142b962f0

// @f4 0x142b96330
namespace f4m_142b96330 {
// src: PC_PDB_2019 0x142a1bdf0: fCombatSneakAttackBonusMult. One definition, two functions: its dynamic initializer 0x142a1bdf0 and its atexit
// destructor 0x142b96330.
SettingT<GameSettingCollection> fCombatSneakAttackBonusMult("fCombatSneakAttackBonusMult", 3.0f);
}   // namespace f4m_142b96330

// @f4 0x142b96370
namespace f4m_142b96370 {
// src: PC_PDB_2019 0x142a1be60: fCombatSneakAttackCombatTimeThreshold. One definition, two functions: its dynamic initializer 0x142a1be60 and its atexit
// destructor 0x142b96370.
SettingT<GameSettingCollection> fCombatSneakAttackCombatTimeThreshold("fCombatSneakAttackCombatTimeThreshold", 0.25f);
}   // namespace f4m_142b96370

// @f4 0x142b963b0
namespace f4m_142b963b0 {
// src: PC_PDB_2019 0x142a1bed0: fCombatSpeakAttackChance. One definition, two functions: its dynamic initializer 0x142a1bed0 and its atexit
// destructor 0x142b963b0.
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);
}   // namespace f4m_142b963b0

// @f4 0x142b963f0
namespace f4m_142b963f0 {
// src: PC_PDB_2019 0x142a1bf40: fCombatSpeakHitChance. One definition, two functions: its dynamic initializer 0x142a1bf40 and its atexit
// destructor 0x142b963f0.
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);
}   // namespace f4m_142b963f0

// @f4 0x142b96430
namespace f4m_142b96430 {
// src: PC_PDB_2019 0x142a1bfb0: fCombatSpeakHitThreshold. One definition, two functions: its dynamic initializer 0x142a1bfb0 and its atexit
// destructor 0x142b96430.
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);
}   // namespace f4m_142b96430

// @f4 0x142b96470
namespace f4m_142b96470 {
// src: PC_PDB_2019 0x142a1c020: fCombatSpeakPowerAttackChance. One definition, two functions: its dynamic initializer 0x142a1c020 and its atexit
// destructor 0x142b96470.
SettingT<GameSettingCollection> fCombatSpeakPowerAttackChance("fCombatSpeakPowerAttackChance", 0.5f);
}   // namespace f4m_142b96470

// @f4 0x142b964b0
namespace f4m_142b964b0 {
// src: PC_PDB_2019 0x142a1c090: fCombatSpeakTauntChance. One definition, two functions: its dynamic initializer 0x142a1c090 and its atexit
// destructor 0x142b964b0.
SettingT<GameSettingCollection> fCombatSpeakTauntChance("fCombatSpeakTauntChance", 0.01f);
}   // namespace f4m_142b964b0

// @f4 0x142b964f0
namespace f4m_142b964f0 {
// src: PC_PDB_2019 0x142a1c100: fCombatSplashDamageMaxSpeed. One definition, two functions: its dynamic initializer 0x142a1c100 and its atexit
// destructor 0x142b964f0.
SettingT<GameSettingCollection> fCombatSplashDamageMaxSpeed("fCombatSplashDamageMaxSpeed", 3000.0f);
}   // namespace f4m_142b964f0

// @f4 0x142b96530
namespace f4m_142b96530 {
// src: PC_PDB_2019 0x142a1c170: fCombatSplashDamageMinDamage. One definition, two functions: its dynamic initializer 0x142a1c170 and its atexit
// destructor 0x142b96530.
SettingT<GameSettingCollection> fCombatSplashDamageMinDamage("fCombatSplashDamageMinDamage", 20.0f);
}   // namespace f4m_142b96530

// @f4 0x142b96570
namespace f4m_142b96570 {
// src: PC_PDB_2019 0x142a1c1e0: fCombatSplashDamageMinRadius. One definition, two functions: its dynamic initializer 0x142a1c1e0 and its atexit
// destructor 0x142b96570.
SettingT<GameSettingCollection> fCombatSplashDamageMinRadius("fCombatSplashDamageMinRadius", 128.0f);
}   // namespace f4m_142b96570

// @f4 0x142b965b0
namespace f4m_142b965b0 {
// src: PC_PDB_2019 0x142a1c250: fCombatStaffTimer. One definition, two functions: its dynamic initializer 0x142a1c250 and its atexit
// destructor 0x142b965b0.
SettingT<GameSettingCollection> fCombatStaffTimer("fCombatStaffTimer", 2.0f);
}   // namespace f4m_142b965b0

// @f4 0x142b965f0
namespace f4m_142b965f0 {
// src: PC_PDB_2019 0x142a1c2c0: fCombatStepAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a1c2c0 and its atexit
// destructor 0x142b965f0.
SettingT<GameSettingCollection> fCombatStepAdvanceDistance("fCombatStepAdvanceDistance", 128.0f);
}   // namespace f4m_142b965f0

// @f4 0x142b96630
namespace f4m_142b96630 {
// src: PC_PDB_2019 0x142a1c330: fCombatTeammateFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1c330 and its atexit
// destructor 0x142b96630.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusBase("fCombatTeammateFollowRadiusBase", 512.0f);
}   // namespace f4m_142b96630

// @f4 0x142b96670
namespace f4m_142b96670 {
// src: PC_PDB_2019 0x142a1c3a0: fCombatTeammateFollowRadiusMin. One definition, two functions: its dynamic initializer 0x142a1c3a0 and its atexit
// destructor 0x142b96670.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMin("fCombatTeammateFollowRadiusMin", 512.0f);
}   // namespace f4m_142b96670

// @f4 0x142b966b0
namespace f4m_142b966b0 {
// src: PC_PDB_2019 0x142a1c410: fCombatTeammateFollowRadiusMult. One definition, two functions: its dynamic initializer 0x142a1c410 and its atexit
// destructor 0x142b966b0.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusMult("fCombatTeammateFollowRadiusMult", 3.0f);
}   // namespace f4m_142b966b0

// @f4 0x142b966f0
namespace f4m_142b966f0 {
// src: PC_PDB_2019 0x142a1c480: fCombatThreatRatioUpdateTime. One definition, two functions: its dynamic initializer 0x142a1c480 and its atexit
// destructor 0x142b966f0.
SettingT<GameSettingCollection> fCombatThreatRatioUpdateTime("fCombatThreatRatioUpdateTime", 5.0f);
}   // namespace f4m_142b966f0

// @f4 0x142b96730
namespace f4m_142b96730 {
// src: PC_PDB_2019 0x142a1c4f0: fCombatVulnerabilityMod. One definition, two functions: its dynamic initializer 0x142a1c4f0 and its atexit
// destructor 0x142b96730.
SettingT<GameSettingCollection> fCombatVulnerabilityMod("fCombatVulnerabilityMod", 0.1f);
}   // namespace f4m_142b96730

// @f4 0x142b96770
namespace f4m_142b96770 {
// src: PC_PDB_2019 0x142a1c560: fCombatYieldRetryTime. One definition, two functions: its dynamic initializer 0x142a1c560 and its atexit
// destructor 0x142b96770.
SettingT<GameSettingCollection> fCombatYieldRetryTime("fCombatYieldRetryTime", 600.0f);
}   // namespace f4m_142b96770

// @f4 0x142b967b0
namespace f4m_142b967b0 {
// src: PC_PDB_2019 0x142a1c5d0: fCombatYieldTime. One definition, two functions: its dynamic initializer 0x142a1c5d0 and its atexit
// destructor 0x142b967b0.
SettingT<GameSettingCollection> fCombatYieldTime("fCombatYieldTime", 10.0f);
}   // namespace f4m_142b967b0

// @f4 0x142b967f0
namespace f4m_142b967f0 {
// src: PC_PDB_2019 0x142a1c640: fCoverEvaluationLastSeenExpireTime. One definition, two functions: its dynamic initializer 0x142a1c640 and its atexit
// destructor 0x142b967f0.
SettingT<GameSettingCollection> fCoverEvaluationLastSeenExpireTime("fCoverEvaluationLastSeenExpireTime", 5.0f);
}   // namespace f4m_142b967f0

// @f4 0x142b96830
namespace f4m_142b96830 {
// src: PC_PDB_2019 0x142a1c6b0: fCoverFiredProjectileExpireTime. One definition, two functions: its dynamic initializer 0x142a1c6b0 and its atexit
// destructor 0x142b96830.
SettingT<GameSettingCollection> fCoverFiredProjectileExpireTime("fCoverFiredProjectileExpireTime", 5.0f);
}   // namespace f4m_142b96830

// @f4 0x142b96870
namespace f4m_142b96870 {
// src: PC_PDB_2019 0x142a1c720: fCoverFiringReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c720 and its atexit
// destructor 0x142b96870.
SettingT<GameSettingCollection> fCoverFiringReloadClipPercent("fCoverFiringReloadClipPercent", 0.25f);
}   // namespace f4m_142b96870

// @f4 0x142b968b0
namespace f4m_142b968b0 {
// src: PC_PDB_2019 0x142a1c790: fCoverWaitReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c790 and its atexit
// destructor 0x142b968b0.
SettingT<GameSettingCollection> fCoverWaitReloadClipPercent("fCoverWaitReloadClipPercent", 0.33f);
}   // namespace f4m_142b968b0

// @f4 0x142b968f0
namespace f4m_142b968f0 {
// src: PC_PDB_2019 0x142a1c800: fCoveredAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a1c800 and its atexit
// destructor 0x142b968f0.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMax("fCoveredAdvanceMinAdvanceDistanceMax", 512.0f);
}   // namespace f4m_142b968f0

// @f4 0x142b96930
namespace f4m_142b96930 {
// src: PC_PDB_2019 0x142a1c870: fCoveredAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a1c870 and its atexit
// destructor 0x142b96930.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMin("fCoveredAdvanceMinAdvanceDistanceMin", 256.0f);
}   // namespace f4m_142b96930

// @f4 0x142b96970
namespace f4m_142b96970 {
// src: PC_PDB_2019 0x142a1c8e0: fCreatureDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x142a1c8e0 and its atexit
// destructor 0x142b96970.
SettingT<GameSettingCollection> fCreatureDefaultTurningSpeed("fCreatureDefaultTurningSpeed", 45.0f);
}   // namespace f4m_142b96970

// @f4 0x142b969b0
namespace f4m_142b969b0 {
// src: PC_PDB_2019 0x142a1c950: fCritEffectOnDeathPercent. One definition, two functions: its dynamic initializer 0x142a1c950 and its atexit
// destructor 0x142b969b0.
SettingT<GameSettingCollection> fCritEffectOnDeathPercent("fCritEffectOnDeathPercent", 10.0f);
}   // namespace f4m_142b969b0

// @f4 0x142b969f0
namespace f4m_142b969f0 {
// src: PC_PDB_2019 0x142a1c9c0: fDamageArmConditionBase. One definition, two functions: its dynamic initializer 0x142a1c9c0 and its atexit
// destructor 0x142b969f0.
SettingT<GameSettingCollection> fDamageArmConditionBase("fDamageArmConditionBase", 0.2f);
}   // namespace f4m_142b969f0

// @f4 0x142b96a30
namespace f4m_142b96a30 {
// src: PC_PDB_2019 0x142a1ca30: fDamageArmConditionMult. One definition, two functions: its dynamic initializer 0x142a1ca30 and its atexit
// destructor 0x142b96a30.
SettingT<GameSettingCollection> fDamageArmConditionMult("fDamageArmConditionMult", 0.8f);
}   // namespace f4m_142b96a30

// @f4 0x142b96a70
namespace f4m_142b96a70 {
// src: PC_PDB_2019 0x142a1caa0: fDamageGunWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1caa0 and its atexit
// destructor 0x142b96a70.
SettingT<GameSettingCollection> fDamageGunWeapCondBase("fDamageGunWeapCondBase", 0.0f);
}   // namespace f4m_142b96a70

// @f4 0x142b96ab0
namespace f4m_142b96ab0 {
// src: PC_PDB_2019 0x142a1cb10: fDamageGunWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cb10 and its atexit
// destructor 0x142b96ab0.
SettingT<GameSettingCollection> fDamageGunWeapCondMult("fDamageGunWeapCondMult", 1.0f);
}   // namespace f4m_142b96ab0

// @f4 0x142b96af0
namespace f4m_142b96af0 {
// src: PC_PDB_2019 0x142a1cb80: fDamageMeleeWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1cb80 and its atexit
// destructor 0x142b96af0.
SettingT<GameSettingCollection> fDamageMeleeWeapCondBase("fDamageMeleeWeapCondBase", 0.0f);
}   // namespace f4m_142b96af0

// @f4 0x142b96b30
namespace f4m_142b96b30 {
// src: PC_PDB_2019 0x142a1cbf0: fDamageMeleeWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cbf0 and its atexit
// destructor 0x142b96b30.
SettingT<GameSettingCollection> fDamageMeleeWeapCondMult("fDamageMeleeWeapCondMult", 1.0f);
}   // namespace f4m_142b96b30

// @f4 0x142b96b70
namespace f4m_142b96b70 {
// src: PC_PDB_2019 0x142a1cc60: fDamagePCSkillMax. One definition, two functions: its dynamic initializer 0x142a1cc60 and its atexit
// destructor 0x142b96b70.
SettingT<GameSettingCollection> fDamagePCSkillMax("fDamagePCSkillMax", 3.0f);
}   // namespace f4m_142b96b70

// @f4 0x142b96bb0
namespace f4m_142b96bb0 {
// src: PC_PDB_2019 0x142a1ccd0: fDamagePCSkillMin. One definition, two functions: its dynamic initializer 0x142a1ccd0 and its atexit
// destructor 0x142b96bb0.
SettingT<GameSettingCollection> fDamagePCSkillMin("fDamagePCSkillMin", 1.0f);
}   // namespace f4m_142b96bb0

// @f4 0x142b96bf0
namespace f4m_142b96bf0 {
// src: PC_PDB_2019 0x142a1cd40: fDamageSkillMax. One definition, two functions: its dynamic initializer 0x142a1cd40 and its atexit
// destructor 0x142b96bf0.
SettingT<GameSettingCollection> fDamageSkillMax("fDamageSkillMax", 3.0f);
}   // namespace f4m_142b96bf0

// @f4 0x142b96c30
namespace f4m_142b96c30 {
// src: PC_PDB_2019 0x142a1cdb0: fDamageSkillMin. One definition, two functions: its dynamic initializer 0x142a1cdb0 and its atexit
// destructor 0x142b96c30.
SettingT<GameSettingCollection> fDamageSkillMin("fDamageSkillMin", 1.0f);
}   // namespace f4m_142b96c30

// @f4 0x142b96c70
namespace f4m_142b96c70 {
// src: PC_PDB_2019 0x142a1ce20: fDamageSneakAttackMult. One definition, two functions: its dynamic initializer 0x142a1ce20 and its atexit
// destructor 0x142b96c70.
SettingT<GameSettingCollection> fDamageSneakAttackMult("fDamageSneakAttackMult", 4.0f);
}   // namespace f4m_142b96c70

// @f4 0x142b96cb0
namespace f4m_142b96cb0 {
// src: PC_PDB_2019 0x142a1ce90: fDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1ce90 and its atexit
// destructor 0x142b96cb0.
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 1.0f);
}   // namespace f4m_142b96cb0

// @f4 0x142b96cf0
namespace f4m_142b96cf0 {
// src: PC_PDB_2019 0x142a1cf00: fDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1cf00 and its atexit
// destructor 0x142b96cf0.
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);
}   // namespace f4m_142b96cf0

// @f4 0x142b96d30
namespace f4m_142b96d30 {
// src: PC_PDB_2019 0x142a1cf70: fDamageToArmorPercentage. One definition, two functions: its dynamic initializer 0x142a1cf70 and its atexit
// destructor 0x142b96d30.
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);
}   // namespace f4m_142b96d30

// @f4 0x142b96d70
namespace f4m_142b96d70 {
// src: PC_PDB_2019 0x142a1cfe0: fDamageUnarmedPenalty. One definition, two functions: its dynamic initializer 0x142a1cfe0 and its atexit
// destructor 0x142b96d70.
SettingT<GameSettingCollection> fDamageUnarmedPenalty("fDamageUnarmedPenalty", 0.2f);
}   // namespace f4m_142b96d70

// @f4 0x142b96db0
namespace f4m_142b96db0 {
// src: PC_PDB_2019 0x142a1d050: fDamageWeaponMult. One definition, two functions: its dynamic initializer 0x142a1d050 and its atexit
// destructor 0x142b96db0.
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);
}   // namespace f4m_142b96db0

// @f4 0x142b96df0
namespace f4m_142b96df0 {
// src: PC_PDB_2019 0x142a1d0c0: fDangerousObjectExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d0c0 and its atexit
// destructor 0x142b96df0.
SettingT<GameSettingCollection> fDangerousObjectExplosionDamage("fDangerousObjectExplosionDamage", 25.0f);
}   // namespace f4m_142b96df0

// @f4 0x142b96e30
namespace f4m_142b96e30 {
// src: PC_PDB_2019 0x142a1d130: fDangerousObjectExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d130 and its atexit
// destructor 0x142b96e30.
SettingT<GameSettingCollection> fDangerousObjectExplosionRadius("fDangerousObjectExplosionRadius", 100.0f);
}   // namespace f4m_142b96e30

// @f4 0x142b96e70
namespace f4m_142b96e70 {
// src: PC_PDB_2019 0x142a1d1a0: fDangerousProjectileExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d1a0 and its atexit
// destructor 0x142b96e70.
SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage("fDangerousProjectileExplosionDamage", 5.0f);
}   // namespace f4m_142b96e70

// @f4 0x142b96eb0
namespace f4m_142b96eb0 {
// src: PC_PDB_2019 0x142a1d210: fDangerousProjectileExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d210 and its atexit
// destructor 0x142b96eb0.
SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius("fDangerousProjectileExplosionRadius", 30.0f);
}   // namespace f4m_142b96eb0

// @f4 0x142b96ef0
namespace f4m_142b96ef0 {
// src: PC_PDB_2019 0x142a1d280: fDeathForceDamageMax. One definition, two functions: its dynamic initializer 0x142a1d280 and its atexit
// destructor 0x142b96ef0.
SettingT<GameSettingCollection> fDeathForceDamageMax("fDeathForceDamageMax", 50.0f);
}   // namespace f4m_142b96ef0

// @f4 0x142b96f30
namespace f4m_142b96f30 {
// src: PC_PDB_2019 0x142a1d2f0: fDeathForceDamageMin. One definition, two functions: its dynamic initializer 0x142a1d2f0 and its atexit
// destructor 0x142b96f30.
SettingT<GameSettingCollection> fDeathForceDamageMin("fDeathForceDamageMin", 0.0f);
}   // namespace f4m_142b96f30

// @f4 0x142b96f70
namespace f4m_142b96f70 {
// src: PC_PDB_2019 0x142a1d360: fDeathForceForceMax. One definition, two functions: its dynamic initializer 0x142a1d360 and its atexit
// destructor 0x142b96f70.
SettingT<GameSettingCollection> fDeathForceForceMax("fDeathForceForceMax", 85.0f);
}   // namespace f4m_142b96f70

// @f4 0x142b96fb0
namespace f4m_142b96fb0 {
// src: PC_PDB_2019 0x142a1d3d0: fDeathForceForceMin. One definition, two functions: its dynamic initializer 0x142a1d3d0 and its atexit
// destructor 0x142b96fb0.
SettingT<GameSettingCollection> fDeathForceForceMin("fDeathForceForceMin", 35.0f);
}   // namespace f4m_142b96fb0

// @f4 0x142b96ff0
namespace f4m_142b96ff0 {
// src: PC_PDB_2019 0x142a1d440: fDeathForceMassBase. One definition, two functions: its dynamic initializer 0x142a1d440 and its atexit
// destructor 0x142b96ff0.
SettingT<GameSettingCollection> fDeathForceMassBase("fDeathForceMassBase", 3.0f);
}   // namespace f4m_142b96ff0
