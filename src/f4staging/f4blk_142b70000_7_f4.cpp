// src/f4staging/f4blk_142b70000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b77010
namespace f4m_142b77010 {
// src: PC_PDB_2019 0x1429e5660: fLightLevelMuzzleFlashRadiusMax. One definition, two functions: its dynamic initializer 0x1429e5660 and its atexit
// destructor 0x142b77010.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMax("fLightLevelMuzzleFlashRadiusMax", 512.0f);
}   // namespace f4m_142b77010

// @f4 0x142b77050
namespace f4m_142b77050 {
// src: PC_PDB_2019 0x1429e56d0: fLightLevelMuzzleFlashRadiusMin. One definition, two functions: its dynamic initializer 0x1429e56d0 and its atexit
// destructor 0x142b77050.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMin("fLightLevelMuzzleFlashRadiusMin", 0.0f);
}   // namespace f4m_142b77050

// @f4 0x142b77090
namespace f4m_142b77090 {
// src: PC_PDB_2019 0x1429e5740: fLightLevelMuzzleFlashRadiusMultMax. One definition, two functions: its dynamic initializer 0x1429e5740 and its atexit
// destructor 0x142b77090.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMax("fLightLevelMuzzleFlashRadiusMultMax", 1.0f);
}   // namespace f4m_142b77090

// @f4 0x142b770d0
namespace f4m_142b770d0 {
// src: PC_PDB_2019 0x1429e57b0: fLightLevelMuzzleFlashRadiusMultMin. One definition, two functions: its dynamic initializer 0x1429e57b0 and its atexit
// destructor 0x142b770d0.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMin("fLightLevelMuzzleFlashRadiusMultMin", 0.0f);
}   // namespace f4m_142b770d0

// @f4 0x142b77110
namespace f4m_142b77110 {
// src: PC_PDB_2019 0x1429e5820: fLightLevelMuzzleFlashTimeThreshold. One definition, two functions: its dynamic initializer 0x1429e5820 and its atexit
// destructor 0x142b77110.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashTimeThreshold("fLightLevelMuzzleFlashTimeThreshold", 1.5f);
}   // namespace f4m_142b77110

// @f4 0x142b77150
namespace f4m_142b77150 {
// src: PC_PDB_2019 0x1429e5890: fLightRecalcTimer. One definition, two functions: its dynamic initializer 0x1429e5890 and its atexit
// destructor 0x142b77150.
SettingT<GameSettingCollection> fLightRecalcTimer("fLightRecalcTimer", 2.0f);
}   // namespace f4m_142b77150

// @f4 0x142b77190
namespace f4m_142b77190 {
// src: PC_PDB_2019 0x1429e5900: fLightRecalcTimerPlayer. One definition, two functions: its dynamic initializer 0x1429e5900 and its atexit
// destructor 0x142b77190.
SettingT<GameSettingCollection> fLightRecalcTimerPlayer("fLightRecalcTimerPlayer", 0.5f);
}   // namespace f4m_142b77190

// @f4 0x142b771d0
namespace f4m_142b771d0 {
// src: PC_PDB_2019 0x1429e5970: fLockLevelBase. One definition, two functions: its dynamic initializer 0x1429e5970 and its atexit
// destructor 0x142b771d0.
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);
}   // namespace f4m_142b771d0

// @f4 0x142b77210
namespace f4m_142b77210 {
// src: PC_PDB_2019 0x1429e59e0: fLockLevelMult. One definition, two functions: its dynamic initializer 0x1429e59e0 and its atexit
// destructor 0x142b77210.
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);
}   // namespace f4m_142b77210

// @f4 0x142b77250
namespace f4m_142b77250 {
// src: PC_PDB_2019 0x1429e5a50: fLockPickBreakBase. One definition, two functions: its dynamic initializer 0x1429e5a50 and its atexit
// destructor 0x142b77250.
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);
}   // namespace f4m_142b77250

// @f4 0x142b77290
namespace f4m_142b77290 {
// src: PC_PDB_2019 0x1429e5ac0: fLockPickBreakMult. One definition, two functions: its dynamic initializer 0x1429e5ac0 and its atexit
// destructor 0x142b77290.
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);
}   // namespace f4m_142b77290

// @f4 0x142b772d0
namespace f4m_142b772d0 {
// src: PC_PDB_2019 0x1429e5b30: fLockPickQualityBase. One definition, two functions: its dynamic initializer 0x1429e5b30 and its atexit
// destructor 0x142b772d0.
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);
}   // namespace f4m_142b772d0

// @f4 0x142b77310
namespace f4m_142b77310 {
// src: PC_PDB_2019 0x1429e5ba0: fLockPickQualityMult. One definition, two functions: its dynamic initializer 0x1429e5ba0 and its atexit
// destructor 0x142b77310.
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);
}   // namespace f4m_142b77310

// @f4 0x142b77350
namespace f4m_142b77350 {
// src: PC_PDB_2019 0x1429e5c10: fLockTrapGoOffBase. One definition, two functions: its dynamic initializer 0x1429e5c10 and its atexit
// destructor 0x142b77350.
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);
}   // namespace f4m_142b77350

// @f4 0x142b77390
namespace f4m_142b77390 {
// src: PC_PDB_2019 0x1429e5c80: fLockTrapGoOffMult. One definition, two functions: its dynamic initializer 0x1429e5c80 and its atexit
// destructor 0x142b77390.
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);
}   // namespace f4m_142b77390

// @f4 0x142b773d0
namespace f4m_142b773d0 {
// src: PC_PDB_2019 0x1429e5d10: fMaxFurnitureApproachAngleToMaintainSpeed. One definition, two functions: its dynamic initializer 0x1429e5d10 and its atexit
// destructor 0x142b773d0.
SettingT<GameSettingCollection> fMaxFurnitureApproachAngleToMaintainSpeed("fMaxFurnitureApproachAngleToMaintainSpeed", 0.18f);
}   // namespace f4m_142b773d0

// @f4 0x142b77410
namespace f4m_142b77410 {
// src: PC_PDB_2019 0x1429e5d80: fMaxFurnitureExitAngleToConsiderSmooth. One definition, two functions: its dynamic initializer 0x1429e5d80 and its atexit
// destructor 0x142b77410.
SettingT<GameSettingCollection> fMaxFurnitureExitAngleToConsiderSmooth("fMaxFurnitureExitAngleToConsiderSmooth", 0.7f);
}   // namespace f4m_142b77410

// @f4 0x142b77450
namespace f4m_142b77450 {
// src: PC_PDB_2019 0x1429e5df0: fMaxSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5df0 and its atexit
// destructor 0x142b77450.
SettingT<GameSettingCollection> fMaxSandboxRescanSeconds("fMaxSandboxRescanSeconds", 6.0f);
}   // namespace f4m_142b77450

// @f4 0x142b77490
namespace f4m_142b77490 {
// src: PC_PDB_2019 0x1429e5e60: fMinSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5e60 and its atexit
// destructor 0x142b77490.
SettingT<GameSettingCollection> fMinSandboxRescanSeconds("fMinSandboxRescanSeconds", 3.0f);
}   // namespace f4m_142b77490

// @f4 0x142b774d0
namespace f4m_142b774d0 {
// src: PC_PDB_2019 0x1429e5ed0: fMotionBlurIntensity. One definition, two functions: its dynamic initializer 0x1429e5ed0 and its atexit
// destructor 0x142b774d0.
SettingT<GameSettingCollection> fMotionBlurIntensity("fMotionBlurIntensity", 50.0f);
}   // namespace f4m_142b774d0

// @f4 0x142b77510
namespace f4m_142b77510 {
// src: PC_PDB_2019 0x1429e5f40: fMotionBlurMaxBlur. One definition, two functions: its dynamic initializer 0x1429e5f40 and its atexit
// destructor 0x142b77510.
SettingT<GameSettingCollection> fMotionBlurMaxBlur("fMotionBlurMaxBlur", 0.01f);
}   // namespace f4m_142b77510

// @f4 0x142b77550
namespace f4m_142b77550 {
// src: PC_PDB_2019 0x1429e5fb0: fMountedMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e5fb0 and its atexit
// destructor 0x142b77550.
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 40.0f);
}   // namespace f4m_142b77550

// @f4 0x142b77590
namespace f4m_142b77590 {
// src: PC_PDB_2019 0x1429e6020: fNormalizedSpeedForPlayerToPathToFurnitureS. One definition, two functions: its dynamic initializer 0x1429e6020 and its atexit
// destructor 0x142b77590.
SettingT<GameSettingCollection> fNormalizedSpeedForPlayerToPathToFurnitureS("fNormalizedSpeedForPlayerToPathToFurniture", 1.5f);
}   // namespace f4m_142b77590

// @f4 0x142b775d0
namespace f4m_142b775d0 {
// src: PC_PDB_2019 0x1429e6090: fObjectVisibilityExtentsOffset. One definition, two functions: its dynamic initializer 0x1429e6090 and its atexit
// destructor 0x142b775d0.
SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset("fObjectVisibilityExtentsOffset", 16.0f);
}   // namespace f4m_142b775d0

// @f4 0x142b77610
namespace f4m_142b77610 {
// src: PC_PDB_2019 0x1429e6100: fObjectWeightPickupDetectionMult. One definition, two functions: its dynamic initializer 0x1429e6100 and its atexit
// destructor 0x142b77610.
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);
}   // namespace f4m_142b77610

// @f4 0x142b77650
namespace f4m_142b77650 {
// src: PC_PDB_2019 0x1429e6170: fPerceptionMult. One definition, two functions: its dynamic initializer 0x1429e6170 and its atexit
// destructor 0x142b77650.
SettingT<GameSettingCollection> fPerceptionMult("fPerceptionMult", 400.0f);
}   // namespace f4m_142b77650

// @f4 0x142b77690
namespace f4m_142b77690 {
// src: PC_PDB_2019 0x1429e61e0: fPickLevelBase. One definition, two functions: its dynamic initializer 0x1429e61e0 and its atexit
// destructor 0x142b77690.
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);
}   // namespace f4m_142b77690

// @f4 0x142b776d0
namespace f4m_142b776d0 {
// src: PC_PDB_2019 0x1429e6250: fPickLevelMult. One definition, two functions: its dynamic initializer 0x1429e6250 and its atexit
// destructor 0x142b776d0.
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);
}   // namespace f4m_142b776d0

// @f4 0x142b77710
namespace f4m_142b77710 {
// src: PC_PDB_2019 0x1429e62c0: fPickNumBase. One definition, two functions: its dynamic initializer 0x1429e62c0 and its atexit
// destructor 0x142b77710.
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);
}   // namespace f4m_142b77710

// @f4 0x142b77750
namespace f4m_142b77750 {
// src: PC_PDB_2019 0x1429e6330: fPickNumMult. One definition, two functions: its dynamic initializer 0x1429e6330 and its atexit
// destructor 0x142b77750.
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);
}   // namespace f4m_142b77750

// @f4 0x142b77790
namespace f4m_142b77790 {
// src: PC_PDB_2019 0x1429e63a0: fPickPocketActorSkillBase. One definition, two functions: its dynamic initializer 0x1429e63a0 and its atexit
// destructor 0x142b77790.
SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 50.0f);
}   // namespace f4m_142b77790

// @f4 0x142b777d0
namespace f4m_142b777d0 {
// src: PC_PDB_2019 0x1429e6410: fPickPocketActorSkillMult. One definition, two functions: its dynamic initializer 0x1429e6410 and its atexit
// destructor 0x142b777d0.
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 5.0f);
}   // namespace f4m_142b777d0

// @f4 0x142b77810
namespace f4m_142b77810 {
// src: PC_PDB_2019 0x1429e6480: fPickPocketAmountBase. One definition, two functions: its dynamic initializer 0x1429e6480 and its atexit
// destructor 0x142b77810.
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);
}   // namespace f4m_142b77810

// @f4 0x142b77850
namespace f4m_142b77850 {
// src: PC_PDB_2019 0x1429e64f0: fPickPocketAmountMult. One definition, two functions: its dynamic initializer 0x1429e64f0 and its atexit
// destructor 0x142b77850.
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -0.25f);
}   // namespace f4m_142b77850

// @f4 0x142b77890
namespace f4m_142b77890 {
// src: PC_PDB_2019 0x1429e6560: fPickPocketDetected. One definition, two functions: its dynamic initializer 0x1429e6560 and its atexit
// destructor 0x142b77890.
SettingT<GameSettingCollection> fPickPocketDetected("fPickPocketDetected", 25.0f);
}   // namespace f4m_142b77890

// @f4 0x142b778d0
namespace f4m_142b778d0 {
// src: PC_PDB_2019 0x1429e65d0: fPickPocketMaxChance. One definition, two functions: its dynamic initializer 0x1429e65d0 and its atexit
// destructor 0x142b778d0.
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 95.0f);
}   // namespace f4m_142b778d0

// @f4 0x142b77910
namespace f4m_142b77910 {
// src: PC_PDB_2019 0x1429e6640: fPickPocketMinChance. One definition, two functions: its dynamic initializer 0x1429e6640 and its atexit
// destructor 0x142b77910.
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);
}   // namespace f4m_142b77910

// @f4 0x142b77950
namespace f4m_142b77950 {
// src: PC_PDB_2019 0x1429e66b0: fPickPocketPlaceChanceMult. One definition, two functions: its dynamic initializer 0x1429e66b0 and its atexit
// destructor 0x142b77950.
SettingT<GameSettingCollection> fPickPocketPlaceChanceMult("fPickPocketPlantChanceMult", 1.0f);
}   // namespace f4m_142b77950

// @f4 0x142b77990
namespace f4m_142b77990 {
// src: PC_PDB_2019 0x1429e6720: fPickPocketTargetSkillBase. One definition, two functions: its dynamic initializer 0x1429e6720 and its atexit
// destructor 0x142b77990.
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);
}   // namespace f4m_142b77990

// @f4 0x142b779d0
namespace f4m_142b779d0 {
// src: PC_PDB_2019 0x1429e6790: fPickPocketTargetSkillMult. One definition, two functions: its dynamic initializer 0x1429e6790 and its atexit
// destructor 0x142b779d0.
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -5.0f);
}   // namespace f4m_142b779d0

// @f4 0x142b77a10
namespace f4m_142b77a10 {
// src: PC_PDB_2019 0x1429e6800: fPickPocketWeightBase. One definition, two functions: its dynamic initializer 0x1429e6800 and its atexit
// destructor 0x142b77a10.
SettingT<GameSettingCollection> fPickPocketWeightBase("fPickPocketWeightBase", 0.0f);
}   // namespace f4m_142b77a10

// @f4 0x142b77a50
namespace f4m_142b77a50 {
// src: PC_PDB_2019 0x1429e6870: fPickPocketWeightMult. One definition, two functions: its dynamic initializer 0x1429e6870 and its atexit
// destructor 0x142b77a50.
SettingT<GameSettingCollection> fPickPocketWeightMult("fPickPocketWeightMult", -0.5f);
}   // namespace f4m_142b77a50

// @f4 0x142b77a90
namespace f4m_142b77a90 {
// src: PC_PDB_2019 0x1429e68e0: fPickSpring1. One definition, two functions: its dynamic initializer 0x1429e68e0 and its atexit
// destructor 0x142b77a90.
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);
}   // namespace f4m_142b77a90

// @f4 0x142b77ad0
namespace f4m_142b77ad0 {
// src: PC_PDB_2019 0x1429e6950: fPickSpring2. One definition, two functions: its dynamic initializer 0x1429e6950 and its atexit
// destructor 0x142b77ad0.
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);
}   // namespace f4m_142b77ad0

// @f4 0x142b77b10
namespace f4m_142b77b10 {
// src: PC_PDB_2019 0x1429e69c0: fPickSpring3. One definition, two functions: its dynamic initializer 0x1429e69c0 and its atexit
// destructor 0x142b77b10.
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);
}   // namespace f4m_142b77b10

// @f4 0x142b77b50
namespace f4m_142b77b50 {
// src: PC_PDB_2019 0x1429e6a30: fPickSpring4. One definition, two functions: its dynamic initializer 0x1429e6a30 and its atexit
// destructor 0x142b77b50.
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);
}   // namespace f4m_142b77b50

// @f4 0x142b77b90
namespace f4m_142b77b90 {
// src: PC_PDB_2019 0x1429e6aa0: fPickSpring5. One definition, two functions: its dynamic initializer 0x1429e6aa0 and its atexit
// destructor 0x142b77b90.
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);
}   // namespace f4m_142b77b90

// @f4 0x142b77bd0
namespace f4m_142b77bd0 {
// src: PC_PDB_2019 0x1429e6b10: fPickUpWeaponDelay. One definition, two functions: its dynamic initializer 0x1429e6b10 and its atexit
// destructor 0x142b77bd0.
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);
}   // namespace f4m_142b77bd0

// @f4 0x142b77c10
namespace f4m_142b77c10 {
// src: PC_PDB_2019 0x1429e6b80: fPlayerBaseSneakPerkMult. One definition, two functions: its dynamic initializer 0x1429e6b80 and its atexit
// destructor 0x142b77c10.
SettingT<GameSettingCollection> fPlayerBaseSneakPerkMult("fPlayerBaseSneakPerkMult", 10.0f);
}   // namespace f4m_142b77c10

// @f4 0x142b77c50
namespace f4m_142b77c50 {
// src: PC_PDB_2019 0x1429e6bf0: fPlayerDeathReloadTime. One definition, two functions: its dynamic initializer 0x1429e6bf0 and its atexit
// destructor 0x142b77c50.
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 5.0f);
}   // namespace f4m_142b77c50

// @f4 0x142b77c90
namespace f4m_142b77c90 {
// src: PC_PDB_2019 0x1429e6c60: fPlayerDetectionSkillMult. One definition, two functions: its dynamic initializer 0x1429e6c60 and its atexit
// destructor 0x142b77c90.
SettingT<GameSettingCollection> fPlayerDetectionSkillMult("fPlayerDetectionSkillMult", 0.4f);
}   // namespace f4m_142b77c90

// @f4 0x142b77cd0
namespace f4m_142b77cd0 {
// src: PC_PDB_2019 0x1429e6cd0: fPlayerDetectionSneakBase. One definition, two functions: its dynamic initializer 0x1429e6cd0 and its atexit
// destructor 0x142b77cd0.
SettingT<GameSettingCollection> fPlayerDetectionSneakBase("fPlayerDetectionSneakBase", 0.0f);
}   // namespace f4m_142b77cd0

// @f4 0x142b77d10
namespace f4m_142b77d10 {
// src: PC_PDB_2019 0x1429e6d40: fPlayerDetectionSneakMult. One definition, two functions: its dynamic initializer 0x1429e6d40 and its atexit
// destructor 0x142b77d10.
SettingT<GameSettingCollection> fPlayerDetectionSneakMult("fPlayerDetectionSneakMult", 1.0f);
}   // namespace f4m_142b77d10

// @f4 0x142b77d50
namespace f4m_142b77d50 {
// src: PC_PDB_2019 0x1429e6db0: fPlayerGreetingSameActorTimer. One definition, two functions: its dynamic initializer 0x1429e6db0 and its atexit
// destructor 0x142b77d50.
SettingT<GameSettingCollection> fPlayerGreetingSameActorTimer("fPlayerGreetingSameActorTimer", 2.0f);
}   // namespace f4m_142b77d50

// @f4 0x142b77d90
namespace f4m_142b77d90 {
// src: PC_PDB_2019 0x1429e6e20: fPlayerMobilityBothLegsCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e20 and its atexit
// destructor 0x142b77d90.
SettingT<GameSettingCollection> fPlayerMobilityBothLegsCrippledSpeedMult("fPlayerMobilityBothLegsCrippledSpeedMult", 0.4f);
}   // namespace f4m_142b77d90

// @f4 0x142b77dd0
namespace f4m_142b77dd0 {
// src: PC_PDB_2019 0x1429e6e90: fPlayerMobilityOneLegCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e90 and its atexit
// destructor 0x142b77dd0.
SettingT<GameSettingCollection> fPlayerMobilityOneLegCrippledSpeedMult("fPlayerMobilityOneLegCrippledSpeedMult", 0.5f);
}   // namespace f4m_142b77dd0

// @f4 0x142b77e10
namespace f4m_142b77e10 {
// src: PC_PDB_2019 0x1429e6f00: fPlayerTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e6f00 and its atexit
// destructor 0x142b77e10.
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);
}   // namespace f4m_142b77e10

// @f4 0x142b77e50
namespace f4m_142b77e50 {
// src: PC_PDB_2019 0x1429e6f70: fRadiationHealthCurve. One definition, two functions: its dynamic initializer 0x1429e6f70 and its atexit
// destructor 0x142b77e50.
SettingT<GameSettingCollection> fRadiationHealthCurve("fRadiationHealthCurve", 1.0f);
}   // namespace f4m_142b77e50

// @f4 0x142b77e90
namespace f4m_142b77e90 {
// src: PC_PDB_2019 0x1429e6fe0: fRadiationHealthMin. One definition, two functions: its dynamic initializer 0x1429e6fe0 and its atexit
// destructor 0x142b77e90.
SettingT<GameSettingCollection> fRadiationHealthMin("fRadiationHealthMin", 0.0f);
}   // namespace f4m_142b77e90

// @f4 0x142b77ed0
namespace f4m_142b77ed0 {
// src: PC_PDB_2019 0x1429e7050: fRadsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e7050 and its atexit
// destructor 0x142b77ed0.
SettingT<GameSettingCollection> fRadsRegenDelayMax("fRadsRegenDelayMax", 5.0f);
}   // namespace f4m_142b77ed0

// @f4 0x142b77f10
namespace f4m_142b77f10 {
// src: PC_PDB_2019 0x1429e70c0: fRandomSceneAgainMaxTime. One definition, two functions: its dynamic initializer 0x1429e70c0 and its atexit
// destructor 0x142b77f10.
SettingT<GameSettingCollection> fRandomSceneAgainMaxTime("fRandomSceneAgainMaxTime", 10.0f);
}   // namespace f4m_142b77f10

// @f4 0x142b77f50
namespace f4m_142b77f50 {
// src: PC_PDB_2019 0x1429e7130: fRandomSceneAgainMinTime. One definition, two functions: its dynamic initializer 0x1429e7130 and its atexit
// destructor 0x142b77f50.
SettingT<GameSettingCollection> fRandomSceneAgainMinTime("fRandomSceneAgainMinTime", 5.0f);
}   // namespace f4m_142b77f50

// @f4 0x142b77f90
namespace f4m_142b77f90 {
// src: PC_PDB_2019 0x1429e71a0: fReEquipArmorTime. One definition, two functions: its dynamic initializer 0x1429e71a0 and its atexit
// destructor 0x142b77f90.
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);
}   // namespace f4m_142b77f90

// @f4 0x142b77fd0
namespace f4m_142b77fd0 {
// src: PC_PDB_2019 0x1429e7210: fRelationshipBase. One definition, two functions: its dynamic initializer 0x1429e7210 and its atexit
// destructor 0x142b77fd0.
SettingT<GameSettingCollection> fRelationshipBase("fRelationshipBase", 15.0f);
}   // namespace f4m_142b77fd0
