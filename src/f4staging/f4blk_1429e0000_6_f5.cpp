// src/f4staging/f4blk_1429e0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e6020
namespace f4m_1429e6020 {
// src: PC_PDB_2019 0x1429e6020: fNormalizedSpeedForPlayerToPathToFurnitureS. One definition, two functions: its dynamic initializer 0x1429e6020 and its atexit
// destructor 0x142b77590.
SettingT<GameSettingCollection> fNormalizedSpeedForPlayerToPathToFurnitureS("fNormalizedSpeedForPlayerToPathToFurniture", 1.5f);
}   // namespace f4m_1429e6020

// @f4 0x1429e6090
namespace f4m_1429e6090 {
// src: PC_PDB_2019 0x1429e6090: fObjectVisibilityExtentsOffset. One definition, two functions: its dynamic initializer 0x1429e6090 and its atexit
// destructor 0x142b775d0.
SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset("fObjectVisibilityExtentsOffset", 16.0f);
}   // namespace f4m_1429e6090

// @f4 0x1429e6100
namespace f4m_1429e6100 {
// src: PC_PDB_2019 0x1429e6100: fObjectWeightPickupDetectionMult. One definition, two functions: its dynamic initializer 0x1429e6100 and its atexit
// destructor 0x142b77610.
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);
}   // namespace f4m_1429e6100

// @f4 0x1429e6170
namespace f4m_1429e6170 {
// src: PC_PDB_2019 0x1429e6170: fPerceptionMult. One definition, two functions: its dynamic initializer 0x1429e6170 and its atexit
// destructor 0x142b77650.
SettingT<GameSettingCollection> fPerceptionMult("fPerceptionMult", 400.0f);
}   // namespace f4m_1429e6170

// @f4 0x1429e61e0
namespace f4m_1429e61e0 {
// src: PC_PDB_2019 0x1429e61e0: fPickLevelBase. One definition, two functions: its dynamic initializer 0x1429e61e0 and its atexit
// destructor 0x142b77690.
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);
}   // namespace f4m_1429e61e0

// @f4 0x1429e6250
namespace f4m_1429e6250 {
// src: PC_PDB_2019 0x1429e6250: fPickLevelMult. One definition, two functions: its dynamic initializer 0x1429e6250 and its atexit
// destructor 0x142b776d0.
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);
}   // namespace f4m_1429e6250

// @f4 0x1429e62c0
namespace f4m_1429e62c0 {
// src: PC_PDB_2019 0x1429e62c0: fPickNumBase. One definition, two functions: its dynamic initializer 0x1429e62c0 and its atexit
// destructor 0x142b77710.
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);
}   // namespace f4m_1429e62c0

// @f4 0x1429e6330
namespace f4m_1429e6330 {
// src: PC_PDB_2019 0x1429e6330: fPickNumMult. One definition, two functions: its dynamic initializer 0x1429e6330 and its atexit
// destructor 0x142b77750.
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);
}   // namespace f4m_1429e6330

// @f4 0x1429e63a0
namespace f4m_1429e63a0 {
// src: PC_PDB_2019 0x1429e63a0: fPickPocketActorSkillBase. One definition, two functions: its dynamic initializer 0x1429e63a0 and its atexit
// destructor 0x142b77790.
SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 50.0f);
}   // namespace f4m_1429e63a0

// @f4 0x1429e6410
namespace f4m_1429e6410 {
// src: PC_PDB_2019 0x1429e6410: fPickPocketActorSkillMult. One definition, two functions: its dynamic initializer 0x1429e6410 and its atexit
// destructor 0x142b777d0.
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 5.0f);
}   // namespace f4m_1429e6410

// @f4 0x1429e6480
namespace f4m_1429e6480 {
// src: PC_PDB_2019 0x1429e6480: fPickPocketAmountBase. One definition, two functions: its dynamic initializer 0x1429e6480 and its atexit
// destructor 0x142b77810.
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);
}   // namespace f4m_1429e6480

// @f4 0x1429e64f0
namespace f4m_1429e64f0 {
// src: PC_PDB_2019 0x1429e64f0: fPickPocketAmountMult. One definition, two functions: its dynamic initializer 0x1429e64f0 and its atexit
// destructor 0x142b77850.
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -0.25f);
}   // namespace f4m_1429e64f0

// @f4 0x1429e6560
namespace f4m_1429e6560 {
// src: PC_PDB_2019 0x1429e6560: fPickPocketDetected. One definition, two functions: its dynamic initializer 0x1429e6560 and its atexit
// destructor 0x142b77890.
SettingT<GameSettingCollection> fPickPocketDetected("fPickPocketDetected", 25.0f);
}   // namespace f4m_1429e6560

// @f4 0x1429e65d0
namespace f4m_1429e65d0 {
// src: PC_PDB_2019 0x1429e65d0: fPickPocketMaxChance. One definition, two functions: its dynamic initializer 0x1429e65d0 and its atexit
// destructor 0x142b778d0.
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 95.0f);
}   // namespace f4m_1429e65d0

// @f4 0x1429e6640
namespace f4m_1429e6640 {
// src: PC_PDB_2019 0x1429e6640: fPickPocketMinChance. One definition, two functions: its dynamic initializer 0x1429e6640 and its atexit
// destructor 0x142b77910.
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);
}   // namespace f4m_1429e6640

// @f4 0x1429e66b0
namespace f4m_1429e66b0 {
// src: PC_PDB_2019 0x1429e66b0: fPickPocketPlaceChanceMult. One definition, two functions: its dynamic initializer 0x1429e66b0 and its atexit
// destructor 0x142b77950.
SettingT<GameSettingCollection> fPickPocketPlaceChanceMult("fPickPocketPlantChanceMult", 1.0f);
}   // namespace f4m_1429e66b0

// @f4 0x1429e6720
namespace f4m_1429e6720 {
// src: PC_PDB_2019 0x1429e6720: fPickPocketTargetSkillBase. One definition, two functions: its dynamic initializer 0x1429e6720 and its atexit
// destructor 0x142b77990.
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);
}   // namespace f4m_1429e6720

// @f4 0x1429e6790
namespace f4m_1429e6790 {
// src: PC_PDB_2019 0x1429e6790: fPickPocketTargetSkillMult. One definition, two functions: its dynamic initializer 0x1429e6790 and its atexit
// destructor 0x142b779d0.
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -5.0f);
}   // namespace f4m_1429e6790

// @f4 0x1429e6800
namespace f4m_1429e6800 {
// src: PC_PDB_2019 0x1429e6800: fPickPocketWeightBase. One definition, two functions: its dynamic initializer 0x1429e6800 and its atexit
// destructor 0x142b77a10.
SettingT<GameSettingCollection> fPickPocketWeightBase("fPickPocketWeightBase", 0.0f);
}   // namespace f4m_1429e6800

// @f4 0x1429e6870
namespace f4m_1429e6870 {
// src: PC_PDB_2019 0x1429e6870: fPickPocketWeightMult. One definition, two functions: its dynamic initializer 0x1429e6870 and its atexit
// destructor 0x142b77a50.
SettingT<GameSettingCollection> fPickPocketWeightMult("fPickPocketWeightMult", -0.5f);
}   // namespace f4m_1429e6870

// @f4 0x1429e68e0
namespace f4m_1429e68e0 {
// src: PC_PDB_2019 0x1429e68e0: fPickSpring1. One definition, two functions: its dynamic initializer 0x1429e68e0 and its atexit
// destructor 0x142b77a90.
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);
}   // namespace f4m_1429e68e0

// @f4 0x1429e6950
namespace f4m_1429e6950 {
// src: PC_PDB_2019 0x1429e6950: fPickSpring2. One definition, two functions: its dynamic initializer 0x1429e6950 and its atexit
// destructor 0x142b77ad0.
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);
}   // namespace f4m_1429e6950

// @f4 0x1429e69c0
namespace f4m_1429e69c0 {
// src: PC_PDB_2019 0x1429e69c0: fPickSpring3. One definition, two functions: its dynamic initializer 0x1429e69c0 and its atexit
// destructor 0x142b77b10.
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);
}   // namespace f4m_1429e69c0

// @f4 0x1429e6a30
namespace f4m_1429e6a30 {
// src: PC_PDB_2019 0x1429e6a30: fPickSpring4. One definition, two functions: its dynamic initializer 0x1429e6a30 and its atexit
// destructor 0x142b77b50.
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);
}   // namespace f4m_1429e6a30

// @f4 0x1429e6aa0
namespace f4m_1429e6aa0 {
// src: PC_PDB_2019 0x1429e6aa0: fPickSpring5. One definition, two functions: its dynamic initializer 0x1429e6aa0 and its atexit
// destructor 0x142b77b90.
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);
}   // namespace f4m_1429e6aa0

// @f4 0x1429e6b10
namespace f4m_1429e6b10 {
// src: PC_PDB_2019 0x1429e6b10: fPickUpWeaponDelay. One definition, two functions: its dynamic initializer 0x1429e6b10 and its atexit
// destructor 0x142b77bd0.
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);
}   // namespace f4m_1429e6b10

// @f4 0x1429e6b80
namespace f4m_1429e6b80 {
// src: PC_PDB_2019 0x1429e6b80: fPlayerBaseSneakPerkMult. One definition, two functions: its dynamic initializer 0x1429e6b80 and its atexit
// destructor 0x142b77c10.
SettingT<GameSettingCollection> fPlayerBaseSneakPerkMult("fPlayerBaseSneakPerkMult", 10.0f);
}   // namespace f4m_1429e6b80

// @f4 0x1429e6bf0
namespace f4m_1429e6bf0 {
// src: PC_PDB_2019 0x1429e6bf0: fPlayerDeathReloadTime. One definition, two functions: its dynamic initializer 0x1429e6bf0 and its atexit
// destructor 0x142b77c50.
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 5.0f);
}   // namespace f4m_1429e6bf0

// @f4 0x1429e6c60
namespace f4m_1429e6c60 {
// src: PC_PDB_2019 0x1429e6c60: fPlayerDetectionSkillMult. One definition, two functions: its dynamic initializer 0x1429e6c60 and its atexit
// destructor 0x142b77c90.
SettingT<GameSettingCollection> fPlayerDetectionSkillMult("fPlayerDetectionSkillMult", 0.4f);
}   // namespace f4m_1429e6c60

// @f4 0x1429e6cd0
namespace f4m_1429e6cd0 {
// src: PC_PDB_2019 0x1429e6cd0: fPlayerDetectionSneakBase. One definition, two functions: its dynamic initializer 0x1429e6cd0 and its atexit
// destructor 0x142b77cd0.
SettingT<GameSettingCollection> fPlayerDetectionSneakBase("fPlayerDetectionSneakBase", 0.0f);
}   // namespace f4m_1429e6cd0

// @f4 0x1429e6d40
namespace f4m_1429e6d40 {
// src: PC_PDB_2019 0x1429e6d40: fPlayerDetectionSneakMult. One definition, two functions: its dynamic initializer 0x1429e6d40 and its atexit
// destructor 0x142b77d10.
SettingT<GameSettingCollection> fPlayerDetectionSneakMult("fPlayerDetectionSneakMult", 1.0f);
}   // namespace f4m_1429e6d40

// @f4 0x1429e6db0
namespace f4m_1429e6db0 {
// src: PC_PDB_2019 0x1429e6db0: fPlayerGreetingSameActorTimer. One definition, two functions: its dynamic initializer 0x1429e6db0 and its atexit
// destructor 0x142b77d50.
SettingT<GameSettingCollection> fPlayerGreetingSameActorTimer("fPlayerGreetingSameActorTimer", 2.0f);
}   // namespace f4m_1429e6db0

// @f4 0x1429e6e20
namespace f4m_1429e6e20 {
// src: PC_PDB_2019 0x1429e6e20: fPlayerMobilityBothLegsCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e20 and its atexit
// destructor 0x142b77d90.
SettingT<GameSettingCollection> fPlayerMobilityBothLegsCrippledSpeedMult("fPlayerMobilityBothLegsCrippledSpeedMult", 0.4f);
}   // namespace f4m_1429e6e20

// @f4 0x1429e6e90
namespace f4m_1429e6e90 {
// src: PC_PDB_2019 0x1429e6e90: fPlayerMobilityOneLegCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e90 and its atexit
// destructor 0x142b77dd0.
SettingT<GameSettingCollection> fPlayerMobilityOneLegCrippledSpeedMult("fPlayerMobilityOneLegCrippledSpeedMult", 0.5f);
}   // namespace f4m_1429e6e90

// @f4 0x1429e6f00
namespace f4m_1429e6f00 {
// src: PC_PDB_2019 0x1429e6f00: fPlayerTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e6f00 and its atexit
// destructor 0x142b77e10.
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);
}   // namespace f4m_1429e6f00

// @f4 0x1429e6f70
namespace f4m_1429e6f70 {
// src: PC_PDB_2019 0x1429e6f70: fRadiationHealthCurve. One definition, two functions: its dynamic initializer 0x1429e6f70 and its atexit
// destructor 0x142b77e50.
SettingT<GameSettingCollection> fRadiationHealthCurve("fRadiationHealthCurve", 1.0f);
}   // namespace f4m_1429e6f70

// @f4 0x1429e6fe0
namespace f4m_1429e6fe0 {
// src: PC_PDB_2019 0x1429e6fe0: fRadiationHealthMin. One definition, two functions: its dynamic initializer 0x1429e6fe0 and its atexit
// destructor 0x142b77e90.
SettingT<GameSettingCollection> fRadiationHealthMin("fRadiationHealthMin", 0.0f);
}   // namespace f4m_1429e6fe0
