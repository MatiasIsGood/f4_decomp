// src/f4staging/f4blk_142ba0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba6030
namespace f4m_142ba6030 {
// src: PC_PDB_2019 0x142a371a0: iPersuasionOuter. One definition, two functions: its dynamic initializer 0x142a371a0 and its atexit
// destructor 0x142ba6030.
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);
}   // namespace f4m_142ba6030

// @f4 0x142ba6070
namespace f4m_142ba6070 {
// src: PC_PDB_2019 0x142a37200: iPersuasionPower1. One definition, two functions: its dynamic initializer 0x142a37200 and its atexit
// destructor 0x142ba6070.
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);
}   // namespace f4m_142ba6070

// @f4 0x142ba60b0
namespace f4m_142ba60b0 {
// src: PC_PDB_2019 0x142a37260: iPersuasionPower2. One definition, two functions: its dynamic initializer 0x142a37260 and its atexit
// destructor 0x142ba60b0.
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);
}   // namespace f4m_142ba60b0

// @f4 0x142ba60f0
namespace f4m_142ba60f0 {
// src: PC_PDB_2019 0x142a372c0: iPersuasionPower3. One definition, two functions: its dynamic initializer 0x142a372c0 and its atexit
// destructor 0x142ba60f0.
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);
}   // namespace f4m_142ba60f0

// @f4 0x142ba6130
namespace f4m_142ba6130 {
// src: PC_PDB_2019 0x142a37320: iPlayerCustomClass. One definition, two functions: its dynamic initializer 0x142a37320 and its atexit
// destructor 0x142ba6130.
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);
}   // namespace f4m_142ba6130

// @f4 0x142ba6170
namespace f4m_142ba6170 {
// src: PC_PDB_2019 0x142a37380: iPlayerHealthHeartbeatFadeMS. One definition, two functions: its dynamic initializer 0x142a37380 and its atexit
// destructor 0x142ba6170.
SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS("iPlayerHealthHeartbeatFadeMS", 1000);
}   // namespace f4m_142ba6170

// @f4 0x142ba61b0
namespace f4m_142ba61b0 {
// src: PC_PDB_2019 0x142a373e0: iRemoveExcessDeadComplexCount. One definition, two functions: its dynamic initializer 0x142a373e0 and its atexit
// destructor 0x142ba61b0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);
}   // namespace f4m_142ba61b0

// @f4 0x142ba61f0
namespace f4m_142ba61f0 {
// src: PC_PDB_2019 0x142a37440: iRemoveExcessDeadComplexTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37440 and its atexit
// destructor 0x142ba61f0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);
}   // namespace f4m_142ba61f0

// @f4 0x142ba6230
namespace f4m_142ba6230 {
// src: PC_PDB_2019 0x142a374a0: iRemoveExcessDeadCount. One definition, two functions: its dynamic initializer 0x142a374a0 and its atexit
// destructor 0x142ba6230.
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);
}   // namespace f4m_142ba6230

// @f4 0x142ba6270
namespace f4m_142ba6270 {
// src: PC_PDB_2019 0x142a37500: iRemoveExcessDeadTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37500 and its atexit
// destructor 0x142ba6270.
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);
}   // namespace f4m_142ba6270

// @f4 0x142ba62b0
namespace f4m_142ba62b0 {
// src: PC_PDB_2019 0x142a37560: iSkillUsageSneakFullDetection. One definition, two functions: its dynamic initializer 0x142a37560 and its atexit
// destructor 0x142ba62b0.
SettingT<GameSettingCollection> iSkillUsageSneakFullDetection("iSkillUsageSneakFullDetection", 100);
}   // namespace f4m_142ba62b0

// @f4 0x142ba62f0
namespace f4m_142ba62f0 {
// src: PC_PDB_2019 0x142a375c0: iSkillUsageSneakMinDetection. One definition, two functions: its dynamic initializer 0x142a375c0 and its atexit
// destructor 0x142ba62f0.
SettingT<GameSettingCollection> iSkillUsageSneakMinDetection("iSkillUsageSneakMinDetection", -18);
}   // namespace f4m_142ba62f0

// @f4 0x142ba6330
namespace f4m_142ba6330 {
// src: PC_PDB_2019 0x142a37620: iTrainingExpertCost. One definition, two functions: its dynamic initializer 0x142a37620 and its atexit
// destructor 0x142ba6330.
SettingT<GameSettingCollection> iTrainingExpertCost("iTrainingExpertCost", 3);
}   // namespace f4m_142ba6330

// @f4 0x142ba6370
namespace f4m_142ba6370 {
// src: PC_PDB_2019 0x142a37680: iTrainingExpertSkill. One definition, two functions: its dynamic initializer 0x142a37680 and its atexit
// destructor 0x142ba6370.
SettingT<GameSettingCollection> iTrainingExpertSkill("iTrainingExpertSkill", 75);
}   // namespace f4m_142ba6370

// @f4 0x142ba63b0
namespace f4m_142ba63b0 {
// src: PC_PDB_2019 0x142a376e0: iTrainingJourneymanCost. One definition, two functions: its dynamic initializer 0x142a376e0 and its atexit
// destructor 0x142ba63b0.
SettingT<GameSettingCollection> iTrainingJourneymanCost("iTrainingJourneymanCost", 1);
}   // namespace f4m_142ba63b0

// @f4 0x142ba63f0
namespace f4m_142ba63f0 {
// src: PC_PDB_2019 0x142a37740: iTrainingJourneymanSkill. One definition, two functions: its dynamic initializer 0x142a37740 and its atexit
// destructor 0x142ba63f0.
SettingT<GameSettingCollection> iTrainingJourneymanSkill("iTrainingJourneymanSkill", 50);
}   // namespace f4m_142ba63f0

// @f4 0x142ba6430
namespace f4m_142ba6430 {
// src: PC_PDB_2019 0x142a377a0: iTrainingMasterCost. One definition, two functions: its dynamic initializer 0x142a377a0 and its atexit
// destructor 0x142ba6430.
SettingT<GameSettingCollection> iTrainingMasterCost("iTrainingMasterCost", 5);
}   // namespace f4m_142ba6430

// @f4 0x142ba6470
namespace f4m_142ba6470 {
// src: PC_PDB_2019 0x142a37800: iTrainingMasterSkill. One definition, two functions: its dynamic initializer 0x142a37800 and its atexit
// destructor 0x142ba6470.
SettingT<GameSettingCollection> iTrainingMasterSkill("iTrainingMasterSkill", 90);
}   // namespace f4m_142ba6470

// @f4 0x142ba64b0
namespace f4m_142ba64b0 {
// src: PC_PDB_2019 0x142a37860: iTrainingNumAllowedPerLevel. One definition, two functions: its dynamic initializer 0x142a37860 and its atexit
// destructor 0x142ba64b0.
SettingT<GameSettingCollection> iTrainingNumAllowedPerLevel("iTrainingNumAllowedPerLevel", 5);
}   // namespace f4m_142ba64b0

// @f4 0x142ba64f0
namespace f4m_142ba64f0 {
// src: PC_PDB_2019 0x142a378c0: iTryTalkAnimationAmount. One definition, two functions: its dynamic initializer 0x142a378c0 and its atexit
// destructor 0x142ba64f0.
SettingT<GameSettingCollection> iTryTalkAnimationAmount("iTryTalkAnimationAmount", 5);
}   // namespace f4m_142ba64f0

// @f4 0x142ba6530
namespace f4m_142ba6530 {
// src: PC_PDB_2019 0x142a37920: iXPBase. One definition, two functions: its dynamic initializer 0x142a37920 and its atexit
// destructor 0x142ba6530.
SettingT<GameSettingCollection> iXPBase("iXPBase", 1000);
}   // namespace f4m_142ba6530

// @f4 0x142ba6570
namespace f4m_142ba6570 {
// src: PC_PDB_2019 0x142a37980: iXPBumpBase. One definition, two functions: its dynamic initializer 0x142a37980 and its atexit
// destructor 0x142ba6570.
SettingT<GameSettingCollection> iXPBumpBase("iXPBumpBase", 100);
}   // namespace f4m_142ba6570

// @f4 0x142ba65b0
namespace f4m_142ba65b0 {
// src: PC_PDB_2019 0x142a379e0: iXPRewardDiscoverMapMarker. One definition, two functions: its dynamic initializer 0x142a379e0 and its atexit
// destructor 0x142ba65b0.
SettingT<GameSettingCollection> iXPRewardDiscoverMapMarker("iXPRewardDiscoverMapMarker", 10);
}   // namespace f4m_142ba65b0

// @f4 0x142ba65f0
namespace f4m_142ba65f0 {
// src: PC_PDB_2019 0x142a37a40: iXPRewardDiscoverSecretArea. One definition, two functions: its dynamic initializer 0x142a37a40 and its atexit
// destructor 0x142ba65f0.
SettingT<GameSettingCollection> iXPRewardDiscoverSecretArea("iXPRewardDiscoverSecretArea", 10);
}   // namespace f4m_142ba65f0

// @f4 0x142ba6630
namespace f4m_142ba6630 {
// src: PC_PDB_2019 0x142a37aa0: iXPRewardKillOpponent. One definition, two functions: its dynamic initializer 0x142a37aa0 and its atexit
// destructor 0x142ba6630.
SettingT<GameSettingCollection> iXPRewardKillOpponent("iXPRewardKillOpponent", 20);
}   // namespace f4m_142ba6630

// @f4 0x142ba6670
namespace f4m_142ba6670 {
// src: PC_PDB_2019 0x142a37b00: sExplosionSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b00 and its atexit
// destructor 0x142ba6670.
SettingT<GameSettingCollection> sExplosionSplashParticles("sExplosionSplashParticles", "Effects\\ExplosionSplash.NIF");
}   // namespace f4m_142ba6670

// @f4 0x142ba66b0
namespace f4m_142ba66b0 {
// src: PC_PDB_2019 0x142a37b60: sSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b60 and its atexit
// destructor 0x142ba66b0.
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");
}   // namespace f4m_142ba66b0

// @f4 0x142ba67a0
namespace f4m_142ba67a0 {
// src: PC_PDB_2019 0x142a37d30: fActiveEffectConditionUpdateInterval. One definition, two functions: its dynamic initializer 0x142a37d30 and its atexit
// destructor 0x142ba67a0.
SettingT<GameSettingCollection> fActiveEffectConditionUpdateInterval("fActiveEffectConditionUpdateInterval", 1.0f);
}   // namespace f4m_142ba67a0

// @f4 0x142ba67e0
namespace f4m_142ba67e0 {
// src: PC_PDB_2019 0x142a37da0: fAddictionUsageMonitorThreshold. One definition, two functions: its dynamic initializer 0x142a37da0 and its atexit
// destructor 0x142ba67e0.
SettingT<GameSettingCollection> fAddictionUsageMonitorThreshold("fAddictionUsageMonitorThreshold", 25.0f);
}   // namespace f4m_142ba67e0

// @f4 0x142ba6820
namespace f4m_142ba6820 {
// src: PC_PDB_2019 0x142a37e10: fAlchemyGoldMult. One definition, two functions: its dynamic initializer 0x142a37e10 and its atexit
// destructor 0x142ba6820.
SettingT<GameSettingCollection> fAlchemyGoldMult("fAlchemyGoldMult", 1.0f);
}   // namespace f4m_142ba6820

// @f4 0x142ba6860
namespace f4m_142ba6860 {
// src: PC_PDB_2019 0x142a37ea0: fConcussionTimer. One definition, two functions: its dynamic initializer 0x142a37ea0 and its atexit
// destructor 0x142ba6860.
SettingT<GameSettingCollection> fConcussionTimer("fConcussionTimer", 15.0f);
}   // namespace f4m_142ba6860

// @f4 0x142ba68a0
namespace f4m_142ba68a0 {
// src: PC_PDB_2019 0x142a37f10: fEnchantmentGoldMult. One definition, two functions: its dynamic initializer 0x142a37f10 and its atexit
// destructor 0x142ba68a0.
SettingT<GameSettingCollection> fEnchantmentGoldMult("fEnchantmentGoldMult", 1.0f);
}   // namespace f4m_142ba68a0

// @f4 0x142ba68e0
namespace f4m_142ba68e0 {
// src: PC_PDB_2019 0x142a37f80: fHazardMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a37f80 and its atexit
// destructor 0x142ba68e0.
SettingT<GameSettingCollection> fHazardMaxWaitTime("fHazardMaxWaitTime", 3.0f);
}   // namespace f4m_142ba68e0

// @f4 0x142ba6920
namespace f4m_142ba6920 {
// src: PC_PDB_2019 0x142a37ff0: fHazardSpacingMult. One definition, two functions: its dynamic initializer 0x142a37ff0 and its atexit
// destructor 0x142ba6920.
SettingT<GameSettingCollection> fHazardSpacingMult("fHazardSpacingMult", 0.8f);
}   // namespace f4m_142ba6920

// @f4 0x142ba6960
namespace f4m_142ba6960 {
// src: PC_PDB_2019 0x142a38060: fItemPointsMult. One definition, two functions: its dynamic initializer 0x142a38060 and its atexit
// destructor 0x142ba6960.
SettingT<GameSettingCollection> fItemPointsMult("fItemPointsMult", 1.0f);
}   // namespace f4m_142ba6960

// @f4 0x142ba69a0
namespace f4m_142ba69a0 {
// src: PC_PDB_2019 0x142a380d0: fMagicAbsorbDistanceReachMult. One definition, two functions: its dynamic initializer 0x142a380d0 and its atexit
// destructor 0x142ba69a0.
SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult("fMagicAbsorbDistanceReachMult", 3.0f);
}   // namespace f4m_142ba69a0

// @f4 0x142ba69e0
namespace f4m_142ba69e0 {
// src: PC_PDB_2019 0x142a38140: fMagicAbsorbVisualTimer. One definition, two functions: its dynamic initializer 0x142a38140 and its atexit
// destructor 0x142ba69e0.
SettingT<GameSettingCollection> fMagicAbsorbVisualTimer("fMagicAbsorbVisualTimer", 4.0f);
}   // namespace f4m_142ba69e0

// @f4 0x142ba6a20
namespace f4m_142ba6a20 {
// src: PC_PDB_2019 0x142a381b0: fMagicAccumulatingModifierEffectHoldDuration. One definition, two functions: its dynamic initializer 0x142a381b0 and its atexit
// destructor 0x142ba6a20.
SettingT<GameSettingCollection> fMagicAccumulatingModifierEffectHoldDuration("fMagicAccumulatingModifierEffectHoldDuration", 0.5f);
}   // namespace f4m_142ba6a20

// @f4 0x142ba6a60
namespace f4m_142ba6a60 {
// src: PC_PDB_2019 0x142a38220: fMagicAreaBaseCostMult. One definition, two functions: its dynamic initializer 0x142a38220 and its atexit
// destructor 0x142ba6a60.
SettingT<GameSettingCollection> fMagicAreaBaseCostMult("fMagicAreaBaseCostMult", 0.15f);
}   // namespace f4m_142ba6a60

// @f4 0x142ba6aa0
namespace f4m_142ba6aa0 {
// src: PC_PDB_2019 0x142a38290: fMagicAreaScale. One definition, two functions: its dynamic initializer 0x142a38290 and its atexit
// destructor 0x142ba6aa0.
SettingT<GameSettingCollection> fMagicAreaScale("fMagicAreaScale", 1.75f);
}   // namespace f4m_142ba6aa0

// @f4 0x142ba6ae0
namespace f4m_142ba6ae0 {
// src: PC_PDB_2019 0x142a38300: fMagicAreaScaleMax. One definition, two functions: its dynamic initializer 0x142a38300 and its atexit
// destructor 0x142ba6ae0.
SettingT<GameSettingCollection> fMagicAreaScaleMax("fMagicAreaScaleMax", 100.0f);
}   // namespace f4m_142ba6ae0

// @f4 0x142ba6b20
namespace f4m_142ba6b20 {
// src: PC_PDB_2019 0x142a38370: fMagicAreaScaleMin. One definition, two functions: its dynamic initializer 0x142a38370 and its atexit
// destructor 0x142ba6b20.
SettingT<GameSettingCollection> fMagicAreaScaleMin("fMagicAreaScaleMin", 2.5f);
}   // namespace f4m_142ba6b20

// @f4 0x142ba6b60
namespace f4m_142ba6b60 {
// src: PC_PDB_2019 0x142a383e0: fMagicBarrierDepth. One definition, two functions: its dynamic initializer 0x142a383e0 and its atexit
// destructor 0x142ba6b60.
SettingT<GameSettingCollection> fMagicBarrierDepth("fMagicBarrierDepth", 30.0f);
}   // namespace f4m_142ba6b60

// @f4 0x142ba6ba0
namespace f4m_142ba6ba0 {
// src: PC_PDB_2019 0x142a38450: fMagicBarrierHeight. One definition, two functions: its dynamic initializer 0x142a38450 and its atexit
// destructor 0x142ba6ba0.
SettingT<GameSettingCollection> fMagicBarrierHeight("fMagicBarrierHeight", 500.0f);
}   // namespace f4m_142ba6ba0

// @f4 0x142ba6be0
namespace f4m_142ba6be0 {
// src: PC_PDB_2019 0x142a384c0: fMagicBarrierSpacing. One definition, two functions: its dynamic initializer 0x142a384c0 and its atexit
// destructor 0x142ba6be0.
SettingT<GameSettingCollection> fMagicBarrierSpacing("fMagicBarrierSpacing", 25.0f);
}   // namespace f4m_142ba6be0

// @f4 0x142ba6c20
namespace f4m_142ba6c20 {
// src: PC_PDB_2019 0x142a38530: fMagicBoltDuration. One definition, two functions: its dynamic initializer 0x142a38530 and its atexit
// destructor 0x142ba6c20.
SettingT<GameSettingCollection> fMagicBoltDuration("fMagicBoltDuration", 1.5f);
}   // namespace f4m_142ba6c20

// @f4 0x142ba6c60
namespace f4m_142ba6c60 {
// src: PC_PDB_2019 0x142a385a0: fMagicBoltSegmentLength. One definition, two functions: its dynamic initializer 0x142a385a0 and its atexit
// destructor 0x142ba6c60.
SettingT<GameSettingCollection> fMagicBoltSegmentLength("fMagicBoltSegmentLength", 300.0f);
}   // namespace f4m_142ba6c60

// @f4 0x142ba6ca0
namespace f4m_142ba6ca0 {
// src: PC_PDB_2019 0x142a38610: fMagicCEEnchantMagOffset. One definition, two functions: its dynamic initializer 0x142a38610 and its atexit
// destructor 0x142ba6ca0.
SettingT<GameSettingCollection> fMagicCEEnchantMagOffset("fMagicCEEnchantMagOffset", 5.0f);
}   // namespace f4m_142ba6ca0

// @f4 0x142ba6ce0
namespace f4m_142ba6ce0 {
// src: PC_PDB_2019 0x142a38680: fMagicCasterPCSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38680 and its atexit
// destructor 0x142ba6ce0.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostBase("fMagicCasterPCSkillCostBase", 0.005f);
}   // namespace f4m_142ba6ce0

// @f4 0x142ba6d20
namespace f4m_142ba6d20 {
// src: PC_PDB_2019 0x142a386f0: fMagicCasterPCSkillCostMult. One definition, two functions: its dynamic initializer 0x142a386f0 and its atexit
// destructor 0x142ba6d20.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostMult("fMagicCasterPCSkillCostMult", 1.0f);
}   // namespace f4m_142ba6d20

// @f4 0x142ba6d60
namespace f4m_142ba6d60 {
// src: PC_PDB_2019 0x142a38760: fMagicCasterSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38760 and its atexit
// destructor 0x142ba6d60.
SettingT<GameSettingCollection> fMagicCasterSkillCostBase("fMagicCasterSkillCostBase", 0.005f);
}   // namespace f4m_142ba6d60

// @f4 0x142ba6da0
namespace f4m_142ba6da0 {
// src: PC_PDB_2019 0x142a387d0: fMagicCasterSkillCostMult. One definition, two functions: its dynamic initializer 0x142a387d0 and its atexit
// destructor 0x142ba6da0.
SettingT<GameSettingCollection> fMagicCasterSkillCostMult("fMagicCasterSkillCostMult", 1.0f);
}   // namespace f4m_142ba6da0

// @f4 0x142ba6de0
namespace f4m_142ba6de0 {
// src: PC_PDB_2019 0x142a38840: fMagicChainExplosionEffectivenessDelta. One definition, two functions: its dynamic initializer 0x142a38840 and its atexit
// destructor 0x142ba6de0.
SettingT<GameSettingCollection> fMagicChainExplosionEffectivenessDelta("fMagicChainExplosionEffectivenessDelta", 0.35f);
}   // namespace f4m_142ba6de0

// @f4 0x142ba6e20
namespace f4m_142ba6e20 {
// src: PC_PDB_2019 0x142a388b0: fMagicCloudAreaMin. One definition, two functions: its dynamic initializer 0x142a388b0 and its atexit
// destructor 0x142ba6e20.
SettingT<GameSettingCollection> fMagicCloudAreaMin("fMagicCloudAreaMin", 1.0f);
}   // namespace f4m_142ba6e20

// @f4 0x142ba6e60
namespace f4m_142ba6e60 {
// src: PC_PDB_2019 0x142a38920: fMagicCloudDurationMin. One definition, two functions: its dynamic initializer 0x142a38920 and its atexit
// destructor 0x142ba6e60.
SettingT<GameSettingCollection> fMagicCloudDurationMin("fMagicCloudDurationMin", 5.0f);
}   // namespace f4m_142ba6e60

// @f4 0x142ba6ea0
namespace f4m_142ba6ea0 {
// src: PC_PDB_2019 0x142a38990: fMagicCloudFindTargetTime. One definition, two functions: its dynamic initializer 0x142a38990 and its atexit
// destructor 0x142ba6ea0.
SettingT<GameSettingCollection> fMagicCloudFindTargetTime("fMagicCloudFindTargetTime", 0.25f);
}   // namespace f4m_142ba6ea0

// @f4 0x142ba6ee0
namespace f4m_142ba6ee0 {
// src: PC_PDB_2019 0x142a38a00: fMagicCloudLifeScale. One definition, two functions: its dynamic initializer 0x142a38a00 and its atexit
// destructor 0x142ba6ee0.
SettingT<GameSettingCollection> fMagicCloudLifeScale("fMagicCloudLifeScale", 0.5f);
}   // namespace f4m_142ba6ee0

// @f4 0x142ba6f20
namespace f4m_142ba6f20 {
// src: PC_PDB_2019 0x142a38a70: fMagicCloudSizeScale. One definition, two functions: its dynamic initializer 0x142a38a70 and its atexit
// destructor 0x142ba6f20.
SettingT<GameSettingCollection> fMagicCloudSizeScale("fMagicCloudSizeScale", 2.0f);
}   // namespace f4m_142ba6f20

// @f4 0x142ba6f60
namespace f4m_142ba6f60 {
// src: PC_PDB_2019 0x142a38ae0: fMagicCloudSlowdownRate. One definition, two functions: its dynamic initializer 0x142a38ae0 and its atexit
// destructor 0x142ba6f60.
SettingT<GameSettingCollection> fMagicCloudSlowdownRate("fMagicCloudSlowdownRate", 0.2f);
}   // namespace f4m_142ba6f60

// @f4 0x142ba6fa0
namespace f4m_142ba6fa0 {
// src: PC_PDB_2019 0x142a38b50: fMagicCloudSpeedBase. One definition, two functions: its dynamic initializer 0x142a38b50 and its atexit
// destructor 0x142ba6fa0.
SettingT<GameSettingCollection> fMagicCloudSpeedBase("fMagicCloudSpeedBase", 750.0f);
}   // namespace f4m_142ba6fa0

// @f4 0x142ba6fe0
namespace f4m_142ba6fe0 {
// src: PC_PDB_2019 0x142a38bc0: fMagicCloudSpeedScale. One definition, two functions: its dynamic initializer 0x142a38bc0 and its atexit
// destructor 0x142ba6fe0.
SettingT<GameSettingCollection> fMagicCloudSpeedScale("fMagicCloudSpeedScale", 0.75f);
}   // namespace f4m_142ba6fe0
