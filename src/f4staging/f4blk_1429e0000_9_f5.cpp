// src/f4staging/f4blk_1429e0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e9010
namespace f4m_1429e9010 {
// src: PC_PDB_2019 0x1429e9010: fSneakLightRunMult. One definition, two functions: its dynamic initializer 0x1429e9010 and its atexit
// destructor 0x142b790d0.
SettingT<GameSettingCollection> fSneakLightRunMult("fSneakLightRunMult", 0.4f);
}   // namespace f4m_1429e9010

// @f4 0x1429e9080
namespace f4m_1429e9080 {
// src: PC_PDB_2019 0x1429e9080: fSneakMaxDistance. One definition, two functions: its dynamic initializer 0x1429e9080 and its atexit
// destructor 0x142b79110.
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 4096.0f);
}   // namespace f4m_1429e9080

// @f4 0x1429e90f0
namespace f4m_1429e90f0 {
// src: PC_PDB_2019 0x1429e90f0: fSneakNoticedMin. One definition, two functions: its dynamic initializer 0x1429e90f0 and its atexit
// destructor 0x142b79150.
SettingT<GameSettingCollection> fSneakNoticedMin("fSneakNoticedMin", 0.0f);
}   // namespace f4m_1429e90f0

// @f4 0x1429e9160
namespace f4m_1429e9160 {
// src: PC_PDB_2019 0x1429e9160: fSneakPerceptionSkillMax. One definition, two functions: its dynamic initializer 0x1429e9160 and its atexit
// destructor 0x142b79190.
SettingT<GameSettingCollection> fSneakPerceptionSkillMax("fSneakPerceptionSkillMax", 90.0f);
}   // namespace f4m_1429e9160

// @f4 0x1429e91d0
namespace f4m_1429e91d0 {
// src: PC_PDB_2019 0x1429e91d0: fSneakPerceptionSkillMin. One definition, two functions: its dynamic initializer 0x1429e91d0 and its atexit
// destructor 0x142b791d0.
SettingT<GameSettingCollection> fSneakPerceptionSkillMin("fSneakPerceptionSkillMin", 10.0f);
}   // namespace f4m_1429e91d0

// @f4 0x1429e9240
namespace f4m_1429e9240 {
// src: PC_PDB_2019 0x1429e9240: fSneakRunningMult. One definition, two functions: its dynamic initializer 0x1429e9240 and its atexit
// destructor 0x142b79210.
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 2.0f);
}   // namespace f4m_1429e9240

// @f4 0x1429e92b0
namespace f4m_1429e92b0 {
// src: PC_PDB_2019 0x1429e92b0: fSneakSizeBase. One definition, two functions: its dynamic initializer 0x1429e92b0 and its atexit
// destructor 0x142b79250.
SettingT<GameSettingCollection> fSneakSizeBase("fSneakSizeBase", 20.0f);
}   // namespace f4m_1429e92b0

// @f4 0x1429e9320
namespace f4m_1429e9320 {
// src: PC_PDB_2019 0x1429e9320: fSneakSkillMovementMult. One definition, two functions: its dynamic initializer 0x1429e9320 and its atexit
// destructor 0x142b79290.
SettingT<GameSettingCollection> fSneakSkillMovementMult("fSneakSkillMovementMult", 0.25f);
}   // namespace f4m_1429e9320

// @f4 0x1429e9390
namespace f4m_1429e9390 {
// src: PC_PDB_2019 0x1429e9390: fSneakSkillMult. One definition, two functions: its dynamic initializer 0x1429e9390 and its atexit
// destructor 0x142b792d0.
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.5f);
}   // namespace f4m_1429e9390

// @f4 0x1429e9400
namespace f4m_1429e9400 {
// src: PC_PDB_2019 0x1429e9400: fSneakSleepBonus. One definition, two functions: its dynamic initializer 0x1429e9400 and its atexit
// destructor 0x142b79310.
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", 0.0f);
}   // namespace f4m_1429e9400

// @f4 0x1429e9470
namespace f4m_1429e9470 {
// src: PC_PDB_2019 0x1429e9470: fSneakSleepMod. One definition, two functions: its dynamic initializer 0x1429e9470 and its atexit
// destructor 0x142b79350.
SettingT<GameSettingCollection> fSneakSleepMod("fSneakSleepMod", 0.0f);
}   // namespace f4m_1429e9470

// @f4 0x1429e94e0
namespace f4m_1429e94e0 {
// src: PC_PDB_2019 0x1429e94e0: fSneakSoundBaseValue. One definition, two functions: its dynamic initializer 0x1429e94e0 and its atexit
// destructor 0x142b79390.
SettingT<GameSettingCollection> fSneakSoundBaseValue("fSneakSoundBaseValue", -20.0f);
}   // namespace f4m_1429e94e0

// @f4 0x1429e9550
namespace f4m_1429e9550 {
// src: PC_PDB_2019 0x1429e9550: fSneakSoundLosMult. One definition, two functions: its dynamic initializer 0x1429e9550 and its atexit
// destructor 0x142b793d0.
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.3f);
}   // namespace f4m_1429e9550

// @f4 0x1429e95c0
namespace f4m_1429e95c0 {
// src: PC_PDB_2019 0x1429e95c0: fSneakSoundRatingMult. One definition, two functions: its dynamic initializer 0x1429e95c0 and its atexit
// destructor 0x142b79410.
SettingT<GameSettingCollection> fSneakSoundRatingMult("fSneakSoundRatingMult", 0.025f);
}   // namespace f4m_1429e95c0

// @f4 0x1429e9630
namespace f4m_1429e9630 {
// src: PC_PDB_2019 0x1429e9630: fSneakSoundsMult. One definition, two functions: its dynamic initializer 0x1429e9630 and its atexit
// destructor 0x142b79450.
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.0f);
}   // namespace f4m_1429e9630

// @f4 0x1429e96a0
namespace f4m_1429e96a0 {
// src: PC_PDB_2019 0x1429e96a0: fSneakStealthBoyMult. One definition, two functions: its dynamic initializer 0x1429e96a0 and its atexit
// destructor 0x142b79490.
SettingT<GameSettingCollection> fSneakStealthBoyMult("fSneakStealthBoyMult", 0.0f);
}   // namespace f4m_1429e96a0

// @f4 0x1429e9710
namespace f4m_1429e9710 {
// src: PC_PDB_2019 0x1429e9710: fSneakTargetObservedDistanceMult. One definition, two functions: its dynamic initializer 0x1429e9710 and its atexit
// destructor 0x142b794d0.
SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult("fSneakTargetObservedDistanceMult", 1.25f);
}   // namespace f4m_1429e9710

// @f4 0x1429e9780
namespace f4m_1429e9780 {
// src: PC_PDB_2019 0x1429e9780: fSneakVisualBaseValue. One definition, two functions: its dynamic initializer 0x1429e9780 and its atexit
// destructor 0x142b79510.
SettingT<GameSettingCollection> fSneakVisualBaseValue("fSneakVisualBaseValue", -20.0f);
}   // namespace f4m_1429e9780

// @f4 0x1429e97f0
namespace f4m_1429e97f0 {
// src: PC_PDB_2019 0x1429e97f0: fSneakVisualCoverMod. One definition, two functions: its dynamic initializer 0x1429e97f0 and its atexit
// destructor 0x142b79550.
SettingT<GameSettingCollection> fSneakVisualCoverMod("fSneakVisualCoverMod", 0.5f);
}   // namespace f4m_1429e97f0

// @f4 0x1429e9860
namespace f4m_1429e9860 {
// src: PC_PDB_2019 0x1429e9860: fSneakVisualMinAngle. One definition, two functions: its dynamic initializer 0x1429e9860 and its atexit
// destructor 0x142b79590.
SettingT<GameSettingCollection> fSneakVisualMinAngle("fSneakVisualMinAngle", 45.0f);
}   // namespace f4m_1429e9860

// @f4 0x1429e98d0
namespace f4m_1429e98d0 {
// src: PC_PDB_2019 0x1429e98d0: fSneakVisualMinDistanceMax. One definition, two functions: its dynamic initializer 0x1429e98d0 and its atexit
// destructor 0x142b795d0.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMax("fSneakVisualMinDistanceMax", 300.0f);
}   // namespace f4m_1429e98d0

// @f4 0x1429e9940
namespace f4m_1429e9940 {
// src: PC_PDB_2019 0x1429e9940: fSneakVisualMinDistanceMin. One definition, two functions: its dynamic initializer 0x1429e9940 and its atexit
// destructor 0x142b79610.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMin("fSneakVisualMinDistanceMin", 150.0f);
}   // namespace f4m_1429e9940

// @f4 0x1429e99b0
namespace f4m_1429e99b0 {
// src: PC_PDB_2019 0x1429e99b0: fSneakVisualMinValue. One definition, two functions: its dynamic initializer 0x1429e99b0 and its atexit
// destructor 0x142b79650.
SettingT<GameSettingCollection> fSneakVisualMinValue("fSneakVisualMinValue", 25.0f);
}   // namespace f4m_1429e99b0

// @f4 0x1429e9a20
namespace f4m_1429e9a20 {
// src: PC_PDB_2019 0x1429e9a20: fSneakVisualRatingMult. One definition, two functions: its dynamic initializer 0x1429e9a20 and its atexit
// destructor 0x142b79690.
SettingT<GameSettingCollection> fSneakVisualRatingMult("fSneakVisualRatingMult", 0.025f);
}   // namespace f4m_1429e9a20

// @f4 0x1429e9a90
namespace f4m_1429e9a90 {
// src: PC_PDB_2019 0x1429e9a90: fSortActorDistanceListTimer. One definition, two functions: its dynamic initializer 0x1429e9a90 and its atexit
// destructor 0x142b796d0.
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);
}   // namespace f4m_1429e9a90

// @f4 0x1429e9b00
namespace f4m_1429e9b00 {
// src: PC_PDB_2019 0x1429e9b00: fSpeechcraftFavorMax. One definition, two functions: its dynamic initializer 0x1429e9b00 and its atexit
// destructor 0x142b79710.
SettingT<GameSettingCollection> fSpeechcraftFavorMax("fSpeechcraftFavorMax", 1.0f);
}   // namespace f4m_1429e9b00

// @f4 0x1429e9b70
namespace f4m_1429e9b70 {
// src: PC_PDB_2019 0x1429e9b70: fSpeechcraftFavorMin. One definition, two functions: its dynamic initializer 0x1429e9b70 and its atexit
// destructor 0x142b79750.
SettingT<GameSettingCollection> fSpeechcraftFavorMin("fSpeechcraftFavorMin", 0.5f);
}   // namespace f4m_1429e9b70

// @f4 0x1429e9be0
namespace f4m_1429e9be0 {
// src: PC_PDB_2019 0x1429e9be0: fSpellCastingDetectionHitActorMod. One definition, two functions: its dynamic initializer 0x1429e9be0 and its atexit
// destructor 0x142b79790.
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 40.0f);
}   // namespace f4m_1429e9be0

// @f4 0x1429e9cc0
namespace f4m_1429e9cc0 {
// src: PC_PDB_2019 0x1429e9cc0: fStaminaRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e9cc0 and its atexit
// destructor 0x142b79810.
SettingT<GameSettingCollection> fStaminaRegenDelayMax("fStaminaRegenDelayMax", 5.0f);
}   // namespace f4m_1429e9cc0

// @f4 0x1429e9d30
namespace f4m_1429e9d30 {
// src: PC_PDB_2019 0x1429e9d30: fSummonedCreatureFadeOutSeconds. One definition, two functions: its dynamic initializer 0x1429e9d30 and its atexit
// destructor 0x142b79850.
SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds("fSummonedCreatureFadeOutSeconds", 3.0f);
}   // namespace f4m_1429e9d30

// @f4 0x1429e9da0
namespace f4m_1429e9da0 {
// src: PC_PDB_2019 0x1429e9da0: fSummonedCreatureMaxFollowDist. One definition, two functions: its dynamic initializer 0x1429e9da0 and its atexit
// destructor 0x142b79890.
SettingT<GameSettingCollection> fSummonedCreatureMaxFollowDist("fSummonedCreatureMaxFollowDist", 400.0f);
}   // namespace f4m_1429e9da0

// @f4 0x1429e9e10
namespace f4m_1429e9e10 {
// src: PC_PDB_2019 0x1429e9e10: fSummonedCreatureMinFollowDist. One definition, two functions: its dynamic initializer 0x1429e9e10 and its atexit
// destructor 0x142b798d0.
SettingT<GameSettingCollection> fSummonedCreatureMinFollowDist("fSummonedCreatureMinFollowDist", 200.0f);
}   // namespace f4m_1429e9e10

// @f4 0x1429e9e80
namespace f4m_1429e9e80 {
// src: PC_PDB_2019 0x1429e9e80: fTakeBackTimerSetting. One definition, two functions: its dynamic initializer 0x1429e9e80 and its atexit
// destructor 0x142b79910.
SettingT<GameSettingCollection> fTakeBackTimerSetting("fTakeBackTimerSetting", 20.0f);
}   // namespace f4m_1429e9e80

// @f4 0x1429e9ef0
namespace f4m_1429e9ef0 {
// src: PC_PDB_2019 0x1429e9ef0: fTeammateAggroOnDistancefromPlayer. One definition, two functions: its dynamic initializer 0x1429e9ef0 and its atexit
// destructor 0x142b79950.
SettingT<GameSettingCollection> fTeammateAggroOnDistancefromPlayer("fTeammateAggroOnDistancefromPlayer", 4000.0f);
}   // namespace f4m_1429e9ef0

// @f4 0x1429e9f60
namespace f4m_1429e9f60 {
// src: PC_PDB_2019 0x1429e9f60: fTeleportDoorActivateDelayTimer. One definition, two functions: its dynamic initializer 0x1429e9f60 and its atexit
// destructor 0x142b79990.
SettingT<GameSettingCollection> fTeleportDoorActivateDelayTimer("fTeleportDoorActivateDelayTimer", 0.0f);
}   // namespace f4m_1429e9f60

// @f4 0x1429e9fd0
namespace f4m_1429e9fd0 {
// src: PC_PDB_2019 0x1429e9fd0: fTeleportDoorActivatePlayerBusyTimer. One definition, two functions: its dynamic initializer 0x1429e9fd0 and its atexit
// destructor 0x142b799d0.
SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer("fTeleportDoorActivatePlayerBusyTimer", 7.0f);
}   // namespace f4m_1429e9fd0
