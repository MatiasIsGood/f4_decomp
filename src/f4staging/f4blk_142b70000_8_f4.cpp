// src/f4staging/f4blk_142b70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b78010
namespace f4m_142b78010 {
// src: PC_PDB_2019 0x1429e7280: fRelationshipMult. One definition, two functions: its dynamic initializer 0x1429e7280 and its atexit
// destructor 0x142b78010.
SettingT<GameSettingCollection> fRelationshipMult("fRelationshipMult", 0.05f);
}   // namespace f4m_142b78010

// @f4 0x142b78050
namespace f4m_142b78050 {
// src: PC_PDB_2019 0x1429e72f0: fRemoteCombatMissedAttack. One definition, two functions: its dynamic initializer 0x1429e72f0 and its atexit
// destructor 0x142b78050.
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);
}   // namespace f4m_142b78050

// @f4 0x142b78090
namespace f4m_142b78090 {
// src: PC_PDB_2019 0x1429e7360: fReservationExpirationSeconds. One definition, two functions: its dynamic initializer 0x1429e7360 and its atexit
// destructor 0x142b78090.
SettingT<GameSettingCollection> fReservationExpirationSeconds("fReservationExpirationSeconds", 5.0f);
}   // namespace f4m_142b78090

// @f4 0x142b780d0
namespace f4m_142b780d0 {
// src: PC_PDB_2019 0x1429e73d0: fResistArrestTimer. One definition, two functions: its dynamic initializer 0x1429e73d0 and its atexit
// destructor 0x142b780d0.
SettingT<GameSettingCollection> fResistArrestTimer("fResistArrestTimer", 300.0f);
}   // namespace f4m_142b780d0

// @f4 0x142b78110
namespace f4m_142b78110 {
// src: PC_PDB_2019 0x1429e7440: fSandBoxDelayEvalSeconds. One definition, two functions: its dynamic initializer 0x1429e7440 and its atexit
// destructor 0x142b78110.
SettingT<GameSettingCollection> fSandBoxDelayEvalSeconds("fSandBoxDelayEvalSeconds", 5.0f);
}   // namespace f4m_142b78110

// @f4 0x142b78150
namespace f4m_142b78150 {
// src: PC_PDB_2019 0x1429e74b0: fSandBoxExtraDialogueRange. One definition, two functions: its dynamic initializer 0x1429e74b0 and its atexit
// destructor 0x142b78150.
SettingT<GameSettingCollection> fSandBoxExtraDialogueRange("fSandBoxExtraDialogueRange", 384.0f);
}   // namespace f4m_142b78150

// @f4 0x142b78190
namespace f4m_142b78190 {
// src: PC_PDB_2019 0x1429e7520: fSandBoxInterMarkerMinDist. One definition, two functions: its dynamic initializer 0x1429e7520 and its atexit
// destructor 0x142b78190.
SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist("fSandBoxInterMarkerMinDist", 100.0f);
}   // namespace f4m_142b78190

// @f4 0x142b781d0
namespace f4m_142b781d0 {
// src: PC_PDB_2019 0x1429e7590: fSandBoxRadiusHysteresis. One definition, two functions: its dynamic initializer 0x1429e7590 and its atexit
// destructor 0x142b781d0.
SettingT<GameSettingCollection> fSandBoxRadiusHysteresis("fSandBoxRadiusHysteresis", 250.0f);
}   // namespace f4m_142b781d0

// @f4 0x142b78210
namespace f4m_142b78210 {
// src: PC_PDB_2019 0x1429e7600: fSandBoxSearchRadius. One definition, two functions: its dynamic initializer 0x1429e7600 and its atexit
// destructor 0x142b78210.
SettingT<GameSettingCollection> fSandBoxSearchRadius("fSandBoxSearchRadius", 6000.0f);
}   // namespace f4m_142b78210

// @f4 0x142b78250
namespace f4m_142b78250 {
// src: PC_PDB_2019 0x1429e7670: fSandboxBreakfastMax. One definition, two functions: its dynamic initializer 0x1429e7670 and its atexit
// destructor 0x142b78250.
SettingT<GameSettingCollection> fSandboxBreakfastMax("fSandboxBreakfastMax", 9.0f);
}   // namespace f4m_142b78250

// @f4 0x142b78290
namespace f4m_142b78290 {
// src: PC_PDB_2019 0x1429e76e0: fSandboxBreakfastMin. One definition, two functions: its dynamic initializer 0x1429e76e0 and its atexit
// destructor 0x142b78290.
SettingT<GameSettingCollection> fSandboxBreakfastMin("fSandboxBreakfastMin", 6.0f);
}   // namespace f4m_142b78290

// @f4 0x142b782d0
namespace f4m_142b782d0 {
// src: PC_PDB_2019 0x1429e7750: fSandboxCylinderBottom. One definition, two functions: its dynamic initializer 0x1429e7750 and its atexit
// destructor 0x142b782d0.
SettingT<GameSettingCollection> fSandboxCylinderBottom("fSandboxCylinderBottom", -50.0f);
}   // namespace f4m_142b782d0

// @f4 0x142b78310
namespace f4m_142b78310 {
// src: PC_PDB_2019 0x1429e77c0: fSandboxCylinderTop. One definition, two functions: its dynamic initializer 0x1429e77c0 and its atexit
// destructor 0x142b78310.
SettingT<GameSettingCollection> fSandboxCylinderTop("fSandboxCylinderTop", 150.0f);
}   // namespace f4m_142b78310

// @f4 0x142b78350
namespace f4m_142b78350 {
// src: PC_PDB_2019 0x1429e7830: fSandboxDinnerMax. One definition, two functions: its dynamic initializer 0x1429e7830 and its atexit
// destructor 0x142b78350.
SettingT<GameSettingCollection> fSandboxDinnerMax("fSandboxDinnerMax", 19.0f);
}   // namespace f4m_142b78350

// @f4 0x142b78390
namespace f4m_142b78390 {
// src: PC_PDB_2019 0x1429e78a0: fSandboxDinnerMin. One definition, two functions: its dynamic initializer 0x1429e78a0 and its atexit
// destructor 0x142b78390.
SettingT<GameSettingCollection> fSandboxDinnerMin("fSandboxDinnerMin", 18.0f);
}   // namespace f4m_142b78390

// @f4 0x142b783d0
namespace f4m_142b783d0 {
// src: PC_PDB_2019 0x1429e7910: fSandboxDurationBase. One definition, two functions: its dynamic initializer 0x1429e7910 and its atexit
// destructor 0x142b783d0.
SettingT<GameSettingCollection> fSandboxDurationBase("fSandboxDurationBase", 0.02f);
}   // namespace f4m_142b783d0

// @f4 0x142b78410
namespace f4m_142b78410 {
// src: PC_PDB_2019 0x1429e7980: fSandboxDurationMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7980 and its atexit
// destructor 0x142b78410.
SettingT<GameSettingCollection> fSandboxDurationMultEatSitting("fSandboxDurationMultEatSitting", 0.75f);
}   // namespace f4m_142b78410

// @f4 0x142b78450
namespace f4m_142b78450 {
// src: PC_PDB_2019 0x1429e79f0: fSandboxDurationMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e79f0 and its atexit
// destructor 0x142b78450.
SettingT<GameSettingCollection> fSandboxDurationMultEatStanding("fSandboxDurationMultEatStanding", 0.75f);
}   // namespace f4m_142b78450

// @f4 0x142b78490
namespace f4m_142b78490 {
// src: PC_PDB_2019 0x1429e7a60: fSandboxDurationMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7a60 and its atexit
// destructor 0x142b78490.
SettingT<GameSettingCollection> fSandboxDurationMultFurniture("fSandboxDurationMultFurniture", 2.0f);
}   // namespace f4m_142b78490

// @f4 0x142b784d0
namespace f4m_142b784d0 {
// src: PC_PDB_2019 0x1429e7ad0: fSandboxDurationMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ad0 and its atexit
// destructor 0x142b784d0.
SettingT<GameSettingCollection> fSandboxDurationMultIdleMarker("fSandboxDurationMultIdleMarker", 1.0f);
}   // namespace f4m_142b784d0

// @f4 0x142b78510
namespace f4m_142b78510 {
// src: PC_PDB_2019 0x1429e7b40: fSandboxDurationMultSitting. One definition, two functions: its dynamic initializer 0x1429e7b40 and its atexit
// destructor 0x142b78510.
SettingT<GameSettingCollection> fSandboxDurationMultSitting("fSandboxDurationMultSitting", 2.0f);
}   // namespace f4m_142b78510

// @f4 0x142b78550
namespace f4m_142b78550 {
// src: PC_PDB_2019 0x1429e7bb0: fSandboxDurationMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7bb0 and its atexit
// destructor 0x142b78550.
SettingT<GameSettingCollection> fSandboxDurationMultSleeping("fSandboxDurationMultSleeping", 2.0f);
}   // namespace f4m_142b78550

// @f4 0x142b78590
namespace f4m_142b78590 {
// src: PC_PDB_2019 0x1429e7c20: fSandboxDurationMultWandering. One definition, two functions: its dynamic initializer 0x1429e7c20 and its atexit
// destructor 0x142b78590.
SettingT<GameSettingCollection> fSandboxDurationMultWandering("fSandboxDurationMultWandering", 0.5f);
}   // namespace f4m_142b78590

// @f4 0x142b785d0
namespace f4m_142b785d0 {
// src: PC_PDB_2019 0x1429e7c90: fSandboxDurationRangeMult. One definition, two functions: its dynamic initializer 0x1429e7c90 and its atexit
// destructor 0x142b785d0.
SettingT<GameSettingCollection> fSandboxDurationRangeMult("fSandboxDurationRangeMult", 0.25f);
}   // namespace f4m_142b785d0

// @f4 0x142b78610
namespace f4m_142b78610 {
// src: PC_PDB_2019 0x1429e7d00: fSandboxEnergyMult. One definition, two functions: its dynamic initializer 0x1429e7d00 and its atexit
// destructor 0x142b78610.
SettingT<GameSettingCollection> fSandboxEnergyMult("fSandboxEnergyMult", 0.05f);
}   // namespace f4m_142b78610

// @f4 0x142b78650
namespace f4m_142b78650 {
// src: PC_PDB_2019 0x1429e7d70: fSandboxEnergyMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7d70 and its atexit
// destructor 0x142b78650.
SettingT<GameSettingCollection> fSandboxEnergyMultEatSitting("fSandboxEnergyMultEatSitting", -0.05f);
}   // namespace f4m_142b78650

// @f4 0x142b78690
namespace f4m_142b78690 {
// src: PC_PDB_2019 0x1429e7de0: fSandboxEnergyMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e7de0 and its atexit
// destructor 0x142b78690.
SettingT<GameSettingCollection> fSandboxEnergyMultEatStanding("fSandboxEnergyMultEatStanding", -0.05f);
}   // namespace f4m_142b78690

// @f4 0x142b786d0
namespace f4m_142b786d0 {
// src: PC_PDB_2019 0x1429e7e50: fSandboxEnergyMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7e50 and its atexit
// destructor 0x142b786d0.
SettingT<GameSettingCollection> fSandboxEnergyMultFurniture("fSandboxEnergyMultFurniture", -0.1f);
}   // namespace f4m_142b786d0

// @f4 0x142b78710
namespace f4m_142b78710 {
// src: PC_PDB_2019 0x1429e7ec0: fSandboxEnergyMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ec0 and its atexit
// destructor 0x142b78710.
SettingT<GameSettingCollection> fSandboxEnergyMultIdleMarker("fSandboxEnergyMultIdleMarker", 0.05f);
}   // namespace f4m_142b78710

// @f4 0x142b78750
namespace f4m_142b78750 {
// src: PC_PDB_2019 0x1429e7f30: fSandboxEnergyMultSitting. One definition, two functions: its dynamic initializer 0x1429e7f30 and its atexit
// destructor 0x142b78750.
SettingT<GameSettingCollection> fSandboxEnergyMultSitting("fSandboxEnergyMultSitting", -0.1f);
}   // namespace f4m_142b78750

// @f4 0x142b78790
namespace f4m_142b78790 {
// src: PC_PDB_2019 0x1429e7fa0: fSandboxEnergyMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7fa0 and its atexit
// destructor 0x142b78790.
SettingT<GameSettingCollection> fSandboxEnergyMultSleeping("fSandboxEnergyMultSleeping", -0.1f);
}   // namespace f4m_142b78790

// @f4 0x142b787d0
namespace f4m_142b787d0 {
// src: PC_PDB_2019 0x1429e8010: fSandboxEnergyMultWandering. One definition, two functions: its dynamic initializer 0x1429e8010 and its atexit
// destructor 0x142b787d0.
SettingT<GameSettingCollection> fSandboxEnergyMultWandering("fSandboxEnergyMultWandering", 0.2f);
}   // namespace f4m_142b787d0

// @f4 0x142b78810
namespace f4m_142b78810 {
// src: PC_PDB_2019 0x1429e8080: fSandboxGoalTooCloseToPlayer. One definition, two functions: its dynamic initializer 0x1429e8080 and its atexit
// destructor 0x142b78810.
SettingT<GameSettingCollection> fSandboxGoalTooCloseToPlayer("fSandboxGoalTooCloseToPlayer", 50.0f);
}   // namespace f4m_142b78810

// @f4 0x142b78850
namespace f4m_142b78850 {
// src: PC_PDB_2019 0x1429e80f0: fSandboxLunchMax. One definition, two functions: its dynamic initializer 0x1429e80f0 and its atexit
// destructor 0x142b78850.
SettingT<GameSettingCollection> fSandboxLunchMax("fSandboxLunchMax", 12.5f);
}   // namespace f4m_142b78850

// @f4 0x142b78890
namespace f4m_142b78890 {
// src: PC_PDB_2019 0x1429e8160: fSandboxLunchMin. One definition, two functions: its dynamic initializer 0x1429e8160 and its atexit
// destructor 0x142b78890.
SettingT<GameSettingCollection> fSandboxLunchMin("fSandboxLunchMin", 11.5f);
}   // namespace f4m_142b78890

// @f4 0x142b788d0
namespace f4m_142b788d0 {
// src: PC_PDB_2019 0x1429e81d0: fSandboxMealDurationMax. One definition, two functions: its dynamic initializer 0x1429e81d0 and its atexit
// destructor 0x142b788d0.
SettingT<GameSettingCollection> fSandboxMealDurationMax("fSandboxMealDurationMax", 0.25f);
}   // namespace f4m_142b788d0

// @f4 0x142b78910
namespace f4m_142b78910 {
// src: PC_PDB_2019 0x1429e8240: fSandboxMealDurationMin. One definition, two functions: its dynamic initializer 0x1429e8240 and its atexit
// destructor 0x142b78910.
SettingT<GameSettingCollection> fSandboxMealDurationMin("fSandboxMealDurationMin", 0.1f);
}   // namespace f4m_142b78910

// @f4 0x142b78950
namespace f4m_142b78950 {
// src: PC_PDB_2019 0x1429e82b0: fSandboxSleepDurationMax. One definition, two functions: its dynamic initializer 0x1429e82b0 and its atexit
// destructor 0x142b78950.
SettingT<GameSettingCollection> fSandboxSleepDurationMax("fSandboxSleepDurationMax", 10.0f);
}   // namespace f4m_142b78950

// @f4 0x142b78990
namespace f4m_142b78990 {
// src: PC_PDB_2019 0x1429e8320: fSandboxSleepDurationMin. One definition, two functions: its dynamic initializer 0x1429e8320 and its atexit
// destructor 0x142b78990.
SettingT<GameSettingCollection> fSandboxSleepDurationMin("fSandboxSleepDurationMin", 6.0f);
}   // namespace f4m_142b78990

// @f4 0x142b789d0
namespace f4m_142b789d0 {
// src: PC_PDB_2019 0x1429e8390: fSandboxSleepStartMax. One definition, two functions: its dynamic initializer 0x1429e8390 and its atexit
// destructor 0x142b789d0.
SettingT<GameSettingCollection> fSandboxSleepStartMax("fSandboxSleepStartMax", 1.0f);
}   // namespace f4m_142b789d0

// @f4 0x142b78a10
namespace f4m_142b78a10 {
// src: PC_PDB_2019 0x1429e8400: fSandboxSleepStartMin. One definition, two functions: its dynamic initializer 0x1429e8400 and its atexit
// destructor 0x142b78a10.
SettingT<GameSettingCollection> fSandboxSleepStartMin("fSandboxSleepStartMin", 19.0f);
}   // namespace f4m_142b78a10

// @f4 0x142b78a50
namespace f4m_142b78a50 {
// src: PC_PDB_2019 0x1429e8470: fSceneFillerMaxDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e8470 and its atexit
// destructor 0x142b78a50.
SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer("fSceneFillerMaxDistFromPlayer", 1000.0f);
}   // namespace f4m_142b78a50

// @f4 0x142b78a90
namespace f4m_142b78a90 {
// src: PC_PDB_2019 0x1429e84e0: fSceneFillerMinDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e84e0 and its atexit
// destructor 0x142b78a90.
SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer("fSceneFillerMinDistFromPlayer", 100.0f);
}   // namespace f4m_142b78a90

// @f4 0x142b78ad0
namespace f4m_142b78ad0 {
// src: PC_PDB_2019 0x1429e8550: fSceneFillerSecondsAfterRepositionBeforeNextReposition. One definition, two functions: its dynamic initializer 0x1429e8550 and its atexit
// destructor 0x142b78ad0.
SettingT<GameSettingCollection> fSceneFillerSecondsAfterRepositionBeforeNextReposition("fSceneFillerSecondsAfterRepositionBeforeNextReposition", 2.0f);
}   // namespace f4m_142b78ad0

// @f4 0x142b78b10
namespace f4m_142b78b10 {
// src: PC_PDB_2019 0x1429e85c0: fSceneFillerSecondsOffscreenBeforeReposition. One definition, two functions: its dynamic initializer 0x1429e85c0 and its atexit
// destructor 0x142b78b10.
SettingT<GameSettingCollection> fSceneFillerSecondsOffscreenBeforeReposition("fSceneFillerTimeOffscreenBeforeReposition", 4.0f);
}   // namespace f4m_142b78b10

// @f4 0x142b78b50
namespace f4m_142b78b50 {
// src: PC_PDB_2019 0x1429e8630: fSittingMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e8630 and its atexit
// destructor 0x142b78b50.
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 40.0f);
}   // namespace f4m_142b78b50

// @f4 0x142b78b90
namespace f4m_142b78b90 {
// src: PC_PDB_2019 0x1429e86e0: fSmallBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e86e0 and its atexit
// destructor 0x142b78b90.
SettingT<GameSettingCollection> fSmallBumpSpeed("fSmallBumpSpeed", 300.0f);
}   // namespace f4m_142b78b90

// @f4 0x142b78bd0
namespace f4m_142b78bd0 {
// src: PC_PDB_2019 0x1429e8750: fSneakActionMult. One definition, two functions: its dynamic initializer 0x1429e8750 and its atexit
// destructor 0x142b78bd0.
SettingT<GameSettingCollection> fSneakActionMult("fSneakActionMult", 1.0f);
}   // namespace f4m_142b78bd0

// @f4 0x142b78c10
namespace f4m_142b78c10 {
// src: PC_PDB_2019 0x1429e87c0: fSneakAgilitySkillMax. One definition, two functions: its dynamic initializer 0x1429e87c0 and its atexit
// destructor 0x142b78c10.
SettingT<GameSettingCollection> fSneakAgilitySkillMax("fSneakAgilitySkillMax", 50.0f);
}   // namespace f4m_142b78c10

// @f4 0x142b78c50
namespace f4m_142b78c50 {
// src: PC_PDB_2019 0x1429e8830: fSneakAgilitySkillMin. One definition, two functions: its dynamic initializer 0x1429e8830 and its atexit
// destructor 0x142b78c50.
SettingT<GameSettingCollection> fSneakAgilitySkillMin("fSneakAgilitySkillMin", 0.0f);
}   // namespace f4m_142b78c50

// @f4 0x142b78c90
namespace f4m_142b78c90 {
// src: PC_PDB_2019 0x1429e88a0: fSneakAlertMod. One definition, two functions: its dynamic initializer 0x1429e88a0 and its atexit
// destructor 0x142b78c90.
SettingT<GameSettingCollection> fSneakAlertMod("fSneakAlertMod", 0.0f);
}   // namespace f4m_142b78c90

// @f4 0x142b78cd0
namespace f4m_142b78cd0 {
// src: PC_PDB_2019 0x1429e8910: fSneakAmbushNonTargetMod. One definition, two functions: its dynamic initializer 0x1429e8910 and its atexit
// destructor 0x142b78cd0.
SettingT<GameSettingCollection> fSneakAmbushNonTargetMod("fSneakAmbushNonTargetMod", -0.25f);
}   // namespace f4m_142b78cd0

// @f4 0x142b78d10
namespace f4m_142b78d10 {
// src: PC_PDB_2019 0x1429e8980: fSneakAmbushTargetMod. One definition, two functions: its dynamic initializer 0x1429e8980 and its atexit
// destructor 0x142b78d10.
SettingT<GameSettingCollection> fSneakAmbushTargetMod("fSneakAmbushTargetMod", 0.5f);
}   // namespace f4m_142b78d10

// @f4 0x142b78d50
namespace f4m_142b78d50 {
// src: PC_PDB_2019 0x1429e89f0: fSneakCombatMod. One definition, two functions: its dynamic initializer 0x1429e89f0 and its atexit
// destructor 0x142b78d50.
SettingT<GameSettingCollection> fSneakCombatMod("fSneakCombatMod", -0.4f);
}   // namespace f4m_142b78d50

// @f4 0x142b78d90
namespace f4m_142b78d90 {
// src: PC_PDB_2019 0x1429e8a60: fSneakDetectionSizeLarge. One definition, two functions: its dynamic initializer 0x1429e8a60 and its atexit
// destructor 0x142b78d90.
SettingT<GameSettingCollection> fSneakDetectionSizeLarge("fSneakDetectionSizeLarge", 1.5f);
}   // namespace f4m_142b78d90

// @f4 0x142b78dd0
namespace f4m_142b78dd0 {
// src: PC_PDB_2019 0x1429e8ad0: fSneakDetectionSizeNormal. One definition, two functions: its dynamic initializer 0x1429e8ad0 and its atexit
// destructor 0x142b78dd0.
SettingT<GameSettingCollection> fSneakDetectionSizeNormal("fSneakDetectionSizeNormal", 1.0f);
}   // namespace f4m_142b78dd0

// @f4 0x142b78e10
namespace f4m_142b78e10 {
// src: PC_PDB_2019 0x1429e8b40: fSneakDetectionSizeSmall. One definition, two functions: its dynamic initializer 0x1429e8b40 and its atexit
// destructor 0x142b78e10.
SettingT<GameSettingCollection> fSneakDetectionSizeSmall("fSneakDetectionSizeSmall", 0.5f);
}   // namespace f4m_142b78e10

// @f4 0x142b78e50
namespace f4m_142b78e50 {
// src: PC_PDB_2019 0x1429e8bb0: fSneakDetectionSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429e8bb0 and its atexit
// destructor 0x142b78e50.
SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge("fSneakDetectionSizeVeryLarge", 2.0f);
}   // namespace f4m_142b78e50

// @f4 0x142b78e90
namespace f4m_142b78e90 {
// src: PC_PDB_2019 0x1429e8c20: fSneakDistanceAttenuationExponent. One definition, two functions: its dynamic initializer 0x1429e8c20 and its atexit
// destructor 0x142b78e90.
SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent("fSneakDistanceAttenuationExponent", 2.0f);
}   // namespace f4m_142b78e90

// @f4 0x142b78ed0
namespace f4m_142b78ed0 {
// src: PC_PDB_2019 0x1429e8c90: fSneakEquippedWeightBase. One definition, two functions: its dynamic initializer 0x1429e8c90 and its atexit
// destructor 0x142b78ed0.
SettingT<GameSettingCollection> fSneakEquippedWeightBase("fSneakEquippedWeightBase", 12.0f);
}   // namespace f4m_142b78ed0

// @f4 0x142b78f10
namespace f4m_142b78f10 {
// src: PC_PDB_2019 0x1429e8d00: fSneakEquippedWeightMult. One definition, two functions: its dynamic initializer 0x1429e8d00 and its atexit
// destructor 0x142b78f10.
SettingT<GameSettingCollection> fSneakEquippedWeightMult("fSneakEquippedWeightMult", 0.5f);
}   // namespace f4m_142b78f10

// @f4 0x142b78f50
namespace f4m_142b78f50 {
// src: PC_PDB_2019 0x1429e8d70: fSneakExteriorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8d70 and its atexit
// destructor 0x142b78f50.
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 1.25f);
}   // namespace f4m_142b78f50

// @f4 0x142b78f90
namespace f4m_142b78f90 {
// src: PC_PDB_2019 0x1429e8de0: fSneakFlyingDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8de0 and its atexit
// destructor 0x142b78f90.
SettingT<GameSettingCollection> fSneakFlyingDistanceMult("fSneakFlyingDistanceMult", 3.0f);
}   // namespace f4m_142b78f90

// @f4 0x142b78fd0
namespace f4m_142b78fd0 {
// src: PC_PDB_2019 0x1429e8e50: fSneakLargeActorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8e50 and its atexit
// destructor 0x142b78fd0.
SettingT<GameSettingCollection> fSneakLargeActorDistanceMult("fSneakLargeActorDistanceMult", 1.0f);
}   // namespace f4m_142b78fd0
