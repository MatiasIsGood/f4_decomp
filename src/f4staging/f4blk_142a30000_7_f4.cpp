// src/f4staging/f4blk_142a30000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a37020
namespace f4m_142a37020 {
// src: PC_PDB_2019 0x142a37020: iPersuasionDemandRefuse. One definition, two functions: its dynamic initializer 0x142a37020 and its atexit
// destructor 0x142ba5f30.
SettingT<GameSettingCollection> iPersuasionDemandRefuse("iPersuasionDemandRefuse", 75);
}   // namespace f4m_142a37020

// @f4 0x142a37080
namespace f4m_142a37080 {
// src: PC_PDB_2019 0x142a37080: iPersuasionDemandScale. One definition, two functions: its dynamic initializer 0x142a37080 and its atexit
// destructor 0x142ba5f70.
SettingT<GameSettingCollection> iPersuasionDemandScale("iPersuasionDemandScale", 5);
}   // namespace f4m_142a37080

// @f4 0x142a370e0
namespace f4m_142a370e0 {
// src: PC_PDB_2019 0x142a370e0: iPersuasionInner. One definition, two functions: its dynamic initializer 0x142a370e0 and its atexit
// destructor 0x142ba5fb0.
SettingT<GameSettingCollection> iPersuasionInner("iPersuasionInner", 15);
}   // namespace f4m_142a370e0

// @f4 0x142a37140
namespace f4m_142a37140 {
// src: PC_PDB_2019 0x142a37140: iPersuasionMiddle. One definition, two functions: its dynamic initializer 0x142a37140 and its atexit
// destructor 0x142ba5ff0.
SettingT<GameSettingCollection> iPersuasionMiddle("iPersuasionMiddle", 25);
}   // namespace f4m_142a37140

// @f4 0x142a371a0
namespace f4m_142a371a0 {
// src: PC_PDB_2019 0x142a371a0: iPersuasionOuter. One definition, two functions: its dynamic initializer 0x142a371a0 and its atexit
// destructor 0x142ba6030.
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);
}   // namespace f4m_142a371a0

// @f4 0x142a37200
namespace f4m_142a37200 {
// src: PC_PDB_2019 0x142a37200: iPersuasionPower1. One definition, two functions: its dynamic initializer 0x142a37200 and its atexit
// destructor 0x142ba6070.
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);
}   // namespace f4m_142a37200

// @f4 0x142a37260
namespace f4m_142a37260 {
// src: PC_PDB_2019 0x142a37260: iPersuasionPower2. One definition, two functions: its dynamic initializer 0x142a37260 and its atexit
// destructor 0x142ba60b0.
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);
}   // namespace f4m_142a37260

// @f4 0x142a372c0
namespace f4m_142a372c0 {
// src: PC_PDB_2019 0x142a372c0: iPersuasionPower3. One definition, two functions: its dynamic initializer 0x142a372c0 and its atexit
// destructor 0x142ba60f0.
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);
}   // namespace f4m_142a372c0

// @f4 0x142a37320
namespace f4m_142a37320 {
// src: PC_PDB_2019 0x142a37320: iPlayerCustomClass. One definition, two functions: its dynamic initializer 0x142a37320 and its atexit
// destructor 0x142ba6130.
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);
}   // namespace f4m_142a37320

// @f4 0x142a37380
namespace f4m_142a37380 {
// src: PC_PDB_2019 0x142a37380: iPlayerHealthHeartbeatFadeMS. One definition, two functions: its dynamic initializer 0x142a37380 and its atexit
// destructor 0x142ba6170.
SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS("iPlayerHealthHeartbeatFadeMS", 1000);
}   // namespace f4m_142a37380

// @f4 0x142a373e0
namespace f4m_142a373e0 {
// src: PC_PDB_2019 0x142a373e0: iRemoveExcessDeadComplexCount. One definition, two functions: its dynamic initializer 0x142a373e0 and its atexit
// destructor 0x142ba61b0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);
}   // namespace f4m_142a373e0

// @f4 0x142a37440
namespace f4m_142a37440 {
// src: PC_PDB_2019 0x142a37440: iRemoveExcessDeadComplexTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37440 and its atexit
// destructor 0x142ba61f0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);
}   // namespace f4m_142a37440

// @f4 0x142a374a0
namespace f4m_142a374a0 {
// src: PC_PDB_2019 0x142a374a0: iRemoveExcessDeadCount. One definition, two functions: its dynamic initializer 0x142a374a0 and its atexit
// destructor 0x142ba6230.
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);
}   // namespace f4m_142a374a0

// @f4 0x142a37500
namespace f4m_142a37500 {
// src: PC_PDB_2019 0x142a37500: iRemoveExcessDeadTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37500 and its atexit
// destructor 0x142ba6270.
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);
}   // namespace f4m_142a37500

// @f4 0x142a37560
namespace f4m_142a37560 {
// src: PC_PDB_2019 0x142a37560: iSkillUsageSneakFullDetection. One definition, two functions: its dynamic initializer 0x142a37560 and its atexit
// destructor 0x142ba62b0.
SettingT<GameSettingCollection> iSkillUsageSneakFullDetection("iSkillUsageSneakFullDetection", 100);
}   // namespace f4m_142a37560

// @f4 0x142a375c0
namespace f4m_142a375c0 {
// src: PC_PDB_2019 0x142a375c0: iSkillUsageSneakMinDetection. One definition, two functions: its dynamic initializer 0x142a375c0 and its atexit
// destructor 0x142ba62f0.
SettingT<GameSettingCollection> iSkillUsageSneakMinDetection("iSkillUsageSneakMinDetection", -18);
}   // namespace f4m_142a375c0

// @f4 0x142a37620
namespace f4m_142a37620 {
// src: PC_PDB_2019 0x142a37620: iTrainingExpertCost. One definition, two functions: its dynamic initializer 0x142a37620 and its atexit
// destructor 0x142ba6330.
SettingT<GameSettingCollection> iTrainingExpertCost("iTrainingExpertCost", 3);
}   // namespace f4m_142a37620

// @f4 0x142a37680
namespace f4m_142a37680 {
// src: PC_PDB_2019 0x142a37680: iTrainingExpertSkill. One definition, two functions: its dynamic initializer 0x142a37680 and its atexit
// destructor 0x142ba6370.
SettingT<GameSettingCollection> iTrainingExpertSkill("iTrainingExpertSkill", 75);
}   // namespace f4m_142a37680

// @f4 0x142a376e0
namespace f4m_142a376e0 {
// src: PC_PDB_2019 0x142a376e0: iTrainingJourneymanCost. One definition, two functions: its dynamic initializer 0x142a376e0 and its atexit
// destructor 0x142ba63b0.
SettingT<GameSettingCollection> iTrainingJourneymanCost("iTrainingJourneymanCost", 1);
}   // namespace f4m_142a376e0

// @f4 0x142a37740
namespace f4m_142a37740 {
// src: PC_PDB_2019 0x142a37740: iTrainingJourneymanSkill. One definition, two functions: its dynamic initializer 0x142a37740 and its atexit
// destructor 0x142ba63f0.
SettingT<GameSettingCollection> iTrainingJourneymanSkill("iTrainingJourneymanSkill", 50);
}   // namespace f4m_142a37740

// @f4 0x142a377a0
namespace f4m_142a377a0 {
// src: PC_PDB_2019 0x142a377a0: iTrainingMasterCost. One definition, two functions: its dynamic initializer 0x142a377a0 and its atexit
// destructor 0x142ba6430.
SettingT<GameSettingCollection> iTrainingMasterCost("iTrainingMasterCost", 5);
}   // namespace f4m_142a377a0

// @f4 0x142a37800
namespace f4m_142a37800 {
// src: PC_PDB_2019 0x142a37800: iTrainingMasterSkill. One definition, two functions: its dynamic initializer 0x142a37800 and its atexit
// destructor 0x142ba6470.
SettingT<GameSettingCollection> iTrainingMasterSkill("iTrainingMasterSkill", 90);
}   // namespace f4m_142a37800

// @f4 0x142a37860
namespace f4m_142a37860 {
// src: PC_PDB_2019 0x142a37860: iTrainingNumAllowedPerLevel. One definition, two functions: its dynamic initializer 0x142a37860 and its atexit
// destructor 0x142ba64b0.
SettingT<GameSettingCollection> iTrainingNumAllowedPerLevel("iTrainingNumAllowedPerLevel", 5);
}   // namespace f4m_142a37860

// @f4 0x142a378c0
namespace f4m_142a378c0 {
// src: PC_PDB_2019 0x142a378c0: iTryTalkAnimationAmount. One definition, two functions: its dynamic initializer 0x142a378c0 and its atexit
// destructor 0x142ba64f0.
SettingT<GameSettingCollection> iTryTalkAnimationAmount("iTryTalkAnimationAmount", 5);
}   // namespace f4m_142a378c0

// @f4 0x142a37920
namespace f4m_142a37920 {
// src: PC_PDB_2019 0x142a37920: iXPBase. One definition, two functions: its dynamic initializer 0x142a37920 and its atexit
// destructor 0x142ba6530.
SettingT<GameSettingCollection> iXPBase("iXPBase", 1000);
}   // namespace f4m_142a37920

// @f4 0x142a37980
namespace f4m_142a37980 {
// src: PC_PDB_2019 0x142a37980: iXPBumpBase. One definition, two functions: its dynamic initializer 0x142a37980 and its atexit
// destructor 0x142ba6570.
SettingT<GameSettingCollection> iXPBumpBase("iXPBumpBase", 100);
}   // namespace f4m_142a37980

// @f4 0x142a379e0
namespace f4m_142a379e0 {
// src: PC_PDB_2019 0x142a379e0: iXPRewardDiscoverMapMarker. One definition, two functions: its dynamic initializer 0x142a379e0 and its atexit
// destructor 0x142ba65b0.
SettingT<GameSettingCollection> iXPRewardDiscoverMapMarker("iXPRewardDiscoverMapMarker", 10);
}   // namespace f4m_142a379e0

// @f4 0x142a37a40
namespace f4m_142a37a40 {
// src: PC_PDB_2019 0x142a37a40: iXPRewardDiscoverSecretArea. One definition, two functions: its dynamic initializer 0x142a37a40 and its atexit
// destructor 0x142ba65f0.
SettingT<GameSettingCollection> iXPRewardDiscoverSecretArea("iXPRewardDiscoverSecretArea", 10);
}   // namespace f4m_142a37a40

// @f4 0x142a37aa0
namespace f4m_142a37aa0 {
// src: PC_PDB_2019 0x142a37aa0: iXPRewardKillOpponent. One definition, two functions: its dynamic initializer 0x142a37aa0 and its atexit
// destructor 0x142ba6630.
SettingT<GameSettingCollection> iXPRewardKillOpponent("iXPRewardKillOpponent", 20);
}   // namespace f4m_142a37aa0

// @f4 0x142a37b00
namespace f4m_142a37b00 {
// src: PC_PDB_2019 0x142a37b00: sExplosionSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b00 and its atexit
// destructor 0x142ba6670.
SettingT<GameSettingCollection> sExplosionSplashParticles("sExplosionSplashParticles", "Effects\\ExplosionSplash.NIF");
}   // namespace f4m_142a37b00

// @f4 0x142a37b60
namespace f4m_142a37b60 {
// src: PC_PDB_2019 0x142a37b60: sSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b60 and its atexit
// destructor 0x142ba66b0.
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");
}   // namespace f4m_142a37b60
