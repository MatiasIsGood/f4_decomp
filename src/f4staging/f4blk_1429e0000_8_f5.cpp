// src/f4staging/f4blk_1429e0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e8010
namespace f4m_1429e8010 {
// src: PC_PDB_2019 0x1429e8010: fSandboxEnergyMultWandering. One definition, two functions: its dynamic initializer 0x1429e8010 and its atexit
// destructor 0x142b787d0.
SettingT<GameSettingCollection> fSandboxEnergyMultWandering("fSandboxEnergyMultWandering", 0.2f);
}   // namespace f4m_1429e8010

// @f4 0x1429e8080
namespace f4m_1429e8080 {
// src: PC_PDB_2019 0x1429e8080: fSandboxGoalTooCloseToPlayer. One definition, two functions: its dynamic initializer 0x1429e8080 and its atexit
// destructor 0x142b78810.
SettingT<GameSettingCollection> fSandboxGoalTooCloseToPlayer("fSandboxGoalTooCloseToPlayer", 50.0f);
}   // namespace f4m_1429e8080

// @f4 0x1429e80f0
namespace f4m_1429e80f0 {
// src: PC_PDB_2019 0x1429e80f0: fSandboxLunchMax. One definition, two functions: its dynamic initializer 0x1429e80f0 and its atexit
// destructor 0x142b78850.
SettingT<GameSettingCollection> fSandboxLunchMax("fSandboxLunchMax", 12.5f);
}   // namespace f4m_1429e80f0

// @f4 0x1429e8160
namespace f4m_1429e8160 {
// src: PC_PDB_2019 0x1429e8160: fSandboxLunchMin. One definition, two functions: its dynamic initializer 0x1429e8160 and its atexit
// destructor 0x142b78890.
SettingT<GameSettingCollection> fSandboxLunchMin("fSandboxLunchMin", 11.5f);
}   // namespace f4m_1429e8160

// @f4 0x1429e81d0
namespace f4m_1429e81d0 {
// src: PC_PDB_2019 0x1429e81d0: fSandboxMealDurationMax. One definition, two functions: its dynamic initializer 0x1429e81d0 and its atexit
// destructor 0x142b788d0.
SettingT<GameSettingCollection> fSandboxMealDurationMax("fSandboxMealDurationMax", 0.25f);
}   // namespace f4m_1429e81d0

// @f4 0x1429e8240
namespace f4m_1429e8240 {
// src: PC_PDB_2019 0x1429e8240: fSandboxMealDurationMin. One definition, two functions: its dynamic initializer 0x1429e8240 and its atexit
// destructor 0x142b78910.
SettingT<GameSettingCollection> fSandboxMealDurationMin("fSandboxMealDurationMin", 0.1f);
}   // namespace f4m_1429e8240

// @f4 0x1429e82b0
namespace f4m_1429e82b0 {
// src: PC_PDB_2019 0x1429e82b0: fSandboxSleepDurationMax. One definition, two functions: its dynamic initializer 0x1429e82b0 and its atexit
// destructor 0x142b78950.
SettingT<GameSettingCollection> fSandboxSleepDurationMax("fSandboxSleepDurationMax", 10.0f);
}   // namespace f4m_1429e82b0

// @f4 0x1429e8320
namespace f4m_1429e8320 {
// src: PC_PDB_2019 0x1429e8320: fSandboxSleepDurationMin. One definition, two functions: its dynamic initializer 0x1429e8320 and its atexit
// destructor 0x142b78990.
SettingT<GameSettingCollection> fSandboxSleepDurationMin("fSandboxSleepDurationMin", 6.0f);
}   // namespace f4m_1429e8320

// @f4 0x1429e8390
namespace f4m_1429e8390 {
// src: PC_PDB_2019 0x1429e8390: fSandboxSleepStartMax. One definition, two functions: its dynamic initializer 0x1429e8390 and its atexit
// destructor 0x142b789d0.
SettingT<GameSettingCollection> fSandboxSleepStartMax("fSandboxSleepStartMax", 1.0f);
}   // namespace f4m_1429e8390

// @f4 0x1429e8400
namespace f4m_1429e8400 {
// src: PC_PDB_2019 0x1429e8400: fSandboxSleepStartMin. One definition, two functions: its dynamic initializer 0x1429e8400 and its atexit
// destructor 0x142b78a10.
SettingT<GameSettingCollection> fSandboxSleepStartMin("fSandboxSleepStartMin", 19.0f);
}   // namespace f4m_1429e8400

// @f4 0x1429e8470
namespace f4m_1429e8470 {
// src: PC_PDB_2019 0x1429e8470: fSceneFillerMaxDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e8470 and its atexit
// destructor 0x142b78a50.
SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer("fSceneFillerMaxDistFromPlayer", 1000.0f);
}   // namespace f4m_1429e8470

// @f4 0x1429e84e0
namespace f4m_1429e84e0 {
// src: PC_PDB_2019 0x1429e84e0: fSceneFillerMinDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e84e0 and its atexit
// destructor 0x142b78a90.
SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer("fSceneFillerMinDistFromPlayer", 100.0f);
}   // namespace f4m_1429e84e0

// @f4 0x1429e8550
namespace f4m_1429e8550 {
// src: PC_PDB_2019 0x1429e8550: fSceneFillerSecondsAfterRepositionBeforeNextReposition. One definition, two functions: its dynamic initializer 0x1429e8550 and its atexit
// destructor 0x142b78ad0.
SettingT<GameSettingCollection> fSceneFillerSecondsAfterRepositionBeforeNextReposition("fSceneFillerSecondsAfterRepositionBeforeNextReposition", 2.0f);
}   // namespace f4m_1429e8550

// @f4 0x1429e85c0
namespace f4m_1429e85c0 {
// src: PC_PDB_2019 0x1429e85c0: fSceneFillerSecondsOffscreenBeforeReposition. One definition, two functions: its dynamic initializer 0x1429e85c0 and its atexit
// destructor 0x142b78b10.
SettingT<GameSettingCollection> fSceneFillerSecondsOffscreenBeforeReposition("fSceneFillerTimeOffscreenBeforeReposition", 4.0f);
}   // namespace f4m_1429e85c0

// @f4 0x1429e8630
namespace f4m_1429e8630 {
// src: PC_PDB_2019 0x1429e8630: fSittingMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e8630 and its atexit
// destructor 0x142b78b50.
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 40.0f);
}   // namespace f4m_1429e8630

// @f4 0x1429e86e0
namespace f4m_1429e86e0 {
// src: PC_PDB_2019 0x1429e86e0: fSmallBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e86e0 and its atexit
// destructor 0x142b78b90.
SettingT<GameSettingCollection> fSmallBumpSpeed("fSmallBumpSpeed", 300.0f);
}   // namespace f4m_1429e86e0

// @f4 0x1429e8750
namespace f4m_1429e8750 {
// src: PC_PDB_2019 0x1429e8750: fSneakActionMult. One definition, two functions: its dynamic initializer 0x1429e8750 and its atexit
// destructor 0x142b78bd0.
SettingT<GameSettingCollection> fSneakActionMult("fSneakActionMult", 1.0f);
}   // namespace f4m_1429e8750

// @f4 0x1429e87c0
namespace f4m_1429e87c0 {
// src: PC_PDB_2019 0x1429e87c0: fSneakAgilitySkillMax. One definition, two functions: its dynamic initializer 0x1429e87c0 and its atexit
// destructor 0x142b78c10.
SettingT<GameSettingCollection> fSneakAgilitySkillMax("fSneakAgilitySkillMax", 50.0f);
}   // namespace f4m_1429e87c0

// @f4 0x1429e8830
namespace f4m_1429e8830 {
// src: PC_PDB_2019 0x1429e8830: fSneakAgilitySkillMin. One definition, two functions: its dynamic initializer 0x1429e8830 and its atexit
// destructor 0x142b78c50.
SettingT<GameSettingCollection> fSneakAgilitySkillMin("fSneakAgilitySkillMin", 0.0f);
}   // namespace f4m_1429e8830

// @f4 0x1429e88a0
namespace f4m_1429e88a0 {
// src: PC_PDB_2019 0x1429e88a0: fSneakAlertMod. One definition, two functions: its dynamic initializer 0x1429e88a0 and its atexit
// destructor 0x142b78c90.
SettingT<GameSettingCollection> fSneakAlertMod("fSneakAlertMod", 0.0f);
}   // namespace f4m_1429e88a0

// @f4 0x1429e8910
namespace f4m_1429e8910 {
// src: PC_PDB_2019 0x1429e8910: fSneakAmbushNonTargetMod. One definition, two functions: its dynamic initializer 0x1429e8910 and its atexit
// destructor 0x142b78cd0.
SettingT<GameSettingCollection> fSneakAmbushNonTargetMod("fSneakAmbushNonTargetMod", -0.25f);
}   // namespace f4m_1429e8910

// @f4 0x1429e8980
namespace f4m_1429e8980 {
// src: PC_PDB_2019 0x1429e8980: fSneakAmbushTargetMod. One definition, two functions: its dynamic initializer 0x1429e8980 and its atexit
// destructor 0x142b78d10.
SettingT<GameSettingCollection> fSneakAmbushTargetMod("fSneakAmbushTargetMod", 0.5f);
}   // namespace f4m_1429e8980

// @f4 0x1429e89f0
namespace f4m_1429e89f0 {
// src: PC_PDB_2019 0x1429e89f0: fSneakCombatMod. One definition, two functions: its dynamic initializer 0x1429e89f0 and its atexit
// destructor 0x142b78d50.
SettingT<GameSettingCollection> fSneakCombatMod("fSneakCombatMod", -0.4f);
}   // namespace f4m_1429e89f0

// @f4 0x1429e8a60
namespace f4m_1429e8a60 {
// src: PC_PDB_2019 0x1429e8a60: fSneakDetectionSizeLarge. One definition, two functions: its dynamic initializer 0x1429e8a60 and its atexit
// destructor 0x142b78d90.
SettingT<GameSettingCollection> fSneakDetectionSizeLarge("fSneakDetectionSizeLarge", 1.5f);
}   // namespace f4m_1429e8a60

// @f4 0x1429e8ad0
namespace f4m_1429e8ad0 {
// src: PC_PDB_2019 0x1429e8ad0: fSneakDetectionSizeNormal. One definition, two functions: its dynamic initializer 0x1429e8ad0 and its atexit
// destructor 0x142b78dd0.
SettingT<GameSettingCollection> fSneakDetectionSizeNormal("fSneakDetectionSizeNormal", 1.0f);
}   // namespace f4m_1429e8ad0

// @f4 0x1429e8b40
namespace f4m_1429e8b40 {
// src: PC_PDB_2019 0x1429e8b40: fSneakDetectionSizeSmall. One definition, two functions: its dynamic initializer 0x1429e8b40 and its atexit
// destructor 0x142b78e10.
SettingT<GameSettingCollection> fSneakDetectionSizeSmall("fSneakDetectionSizeSmall", 0.5f);
}   // namespace f4m_1429e8b40

// @f4 0x1429e8bb0
namespace f4m_1429e8bb0 {
// src: PC_PDB_2019 0x1429e8bb0: fSneakDetectionSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429e8bb0 and its atexit
// destructor 0x142b78e50.
SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge("fSneakDetectionSizeVeryLarge", 2.0f);
}   // namespace f4m_1429e8bb0

// @f4 0x1429e8c20
namespace f4m_1429e8c20 {
// src: PC_PDB_2019 0x1429e8c20: fSneakDistanceAttenuationExponent. One definition, two functions: its dynamic initializer 0x1429e8c20 and its atexit
// destructor 0x142b78e90.
SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent("fSneakDistanceAttenuationExponent", 2.0f);
}   // namespace f4m_1429e8c20

// @f4 0x1429e8c90
namespace f4m_1429e8c90 {
// src: PC_PDB_2019 0x1429e8c90: fSneakEquippedWeightBase. One definition, two functions: its dynamic initializer 0x1429e8c90 and its atexit
// destructor 0x142b78ed0.
SettingT<GameSettingCollection> fSneakEquippedWeightBase("fSneakEquippedWeightBase", 12.0f);
}   // namespace f4m_1429e8c90

// @f4 0x1429e8d00
namespace f4m_1429e8d00 {
// src: PC_PDB_2019 0x1429e8d00: fSneakEquippedWeightMult. One definition, two functions: its dynamic initializer 0x1429e8d00 and its atexit
// destructor 0x142b78f10.
SettingT<GameSettingCollection> fSneakEquippedWeightMult("fSneakEquippedWeightMult", 0.5f);
}   // namespace f4m_1429e8d00

// @f4 0x1429e8d70
namespace f4m_1429e8d70 {
// src: PC_PDB_2019 0x1429e8d70: fSneakExteriorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8d70 and its atexit
// destructor 0x142b78f50.
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 1.25f);
}   // namespace f4m_1429e8d70

// @f4 0x1429e8de0
namespace f4m_1429e8de0 {
// src: PC_PDB_2019 0x1429e8de0: fSneakFlyingDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8de0 and its atexit
// destructor 0x142b78f90.
SettingT<GameSettingCollection> fSneakFlyingDistanceMult("fSneakFlyingDistanceMult", 3.0f);
}   // namespace f4m_1429e8de0

// @f4 0x1429e8e50
namespace f4m_1429e8e50 {
// src: PC_PDB_2019 0x1429e8e50: fSneakLargeActorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8e50 and its atexit
// destructor 0x142b78fd0.
SettingT<GameSettingCollection> fSneakLargeActorDistanceMult("fSneakLargeActorDistanceMult", 1.0f);
}   // namespace f4m_1429e8e50

// @f4 0x1429e8ec0
namespace f4m_1429e8ec0 {
// src: PC_PDB_2019 0x1429e8ec0: fSneakLightExteriorMult. One definition, two functions: its dynamic initializer 0x1429e8ec0 and its atexit
// destructor 0x142b79010.
SettingT<GameSettingCollection> fSneakLightExteriorMult("fSneakLightExteriorMult", 0.5f);
}   // namespace f4m_1429e8ec0

// @f4 0x1429e8f30
namespace f4m_1429e8f30 {
// src: PC_PDB_2019 0x1429e8f30: fSneakLightMoveMult. One definition, two functions: its dynamic initializer 0x1429e8f30 and its atexit
// destructor 0x142b79050.
SettingT<GameSettingCollection> fSneakLightMoveMult("fSneakLightMoveMult", 0.2f);
}   // namespace f4m_1429e8f30

// @f4 0x1429e8fa0
namespace f4m_1429e8fa0 {
// src: PC_PDB_2019 0x1429e8fa0: fSneakLightMult. One definition, two functions: its dynamic initializer 0x1429e8fa0 and its atexit
// destructor 0x142b79090.
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 0.33f);
}   // namespace f4m_1429e8fa0
