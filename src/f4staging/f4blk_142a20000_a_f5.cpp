// src/f4staging/f4blk_142a20000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a2a040
namespace f4m_142a2a040 {
// src: PC_PDB_2019 0x142a2a040: fBowZoomActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2a040 and its atexit
// destructor 0x142b9e670.
SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay("fBowZoomActionPointsRegenDelay", 0.0f);
}   // namespace f4m_142a2a040

// @f4 0x142a2a0b0
namespace f4m_142a2a0b0 {
// src: PC_PDB_2019 0x142a2a0b0: fBribeBase. One definition, two functions: its dynamic initializer 0x142a2a0b0 and its atexit
// destructor 0x142b9e6b0.
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 10.0f);
}   // namespace f4m_142a2a0b0

// @f4 0x142a2a120
namespace f4m_142a2a120 {
// src: PC_PDB_2019 0x142a2a120: fBribeMult. One definition, two functions: its dynamic initializer 0x142a2a120 and its atexit
// destructor 0x142b9e6f0.
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);
}   // namespace f4m_142a2a120

// @f4 0x142a2a190
namespace f4m_142a2a190 {
// src: PC_PDB_2019 0x142a2a190: fBuildableScrapCountMultBase. One definition, two functions: its dynamic initializer 0x142a2a190 and its atexit
// destructor 0x142b9e730.
SettingT<GameSettingCollection> fBuildableScrapCountMultBase("fBuildableScrapCountMultBase", 0.5f);
}   // namespace f4m_142a2a190

// @f4 0x142a2a200
namespace f4m_142a2a200 {
// src: PC_PDB_2019 0x142a2a200: fBuoyancyMultBody. One definition, two functions: its dynamic initializer 0x142a2a200 and its atexit
// destructor 0x142b9e770.
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);
}   // namespace f4m_142a2a200

// @f4 0x142a2a270
namespace f4m_142a2a270 {
// src: PC_PDB_2019 0x142a2a270: fBuoyancyMultExtremity. One definition, two functions: its dynamic initializer 0x142a2a270 and its atexit
// destructor 0x142b9e7b0.
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);
}   // namespace f4m_142a2a270

// @f4 0x142a2a2e0
namespace f4m_142a2a2e0 {
// src: PC_PDB_2019 0x142a2a2e0: fCameraShakeDistFadeDelta. One definition, two functions: its dynamic initializer 0x142a2a2e0 and its atexit
// destructor 0x142b9e7f0.
SettingT<GameSettingCollection> fCameraShakeDistFadeDelta("fCameraShakeDistFadeDelta", 2500.0f);
}   // namespace f4m_142a2a2e0

// @f4 0x142a2a350
namespace f4m_142a2a350 {
// src: PC_PDB_2019 0x142a2a350: fCameraShakeDistFadeStart. One definition, two functions: its dynamic initializer 0x142a2a350 and its atexit
// destructor 0x142b9e830.
SettingT<GameSettingCollection> fCameraShakeDistFadeStart("fCameraShakeDistFadeStart", 2000.0f);
}   // namespace f4m_142a2a350

// @f4 0x142a2a3c0
namespace f4m_142a2a3c0 {
// src: PC_PDB_2019 0x142a2a3c0: fCameraShakeDistMin. One definition, two functions: its dynamic initializer 0x142a2a3c0 and its atexit
// destructor 0x142b9e870.
SettingT<GameSettingCollection> fCameraShakeDistMin("fCameraShakeDistMin", 300.0f);
}   // namespace f4m_142a2a3c0

// @f4 0x142a2a430
namespace f4m_142a2a430 {
// src: PC_PDB_2019 0x142a2a430: fCameraShakeExplosionDistMult. One definition, two functions: its dynamic initializer 0x142a2a430 and its atexit
// destructor 0x142b9e8b0.
SettingT<GameSettingCollection> fCameraShakeExplosionDistMult("fCameraShakeExplosionDistMult", 0.001f);
}   // namespace f4m_142a2a430

// @f4 0x142a2a4a0
namespace f4m_142a2a4a0 {
// src: PC_PDB_2019 0x142a2a4a0: fCameraShakeFadeTime. One definition, two functions: its dynamic initializer 0x142a2a4a0 and its atexit
// destructor 0x142b9e8f0.
SettingT<GameSettingCollection> fCameraShakeFadeTime("fCameraShakeFadeTime", 0.25f);
}   // namespace f4m_142a2a4a0

// @f4 0x142a2a510
namespace f4m_142a2a510 {
// src: PC_PDB_2019 0x142a2a510: fCameraShakeMultMin. One definition, two functions: its dynamic initializer 0x142a2a510 and its atexit
// destructor 0x142b9e930.
SettingT<GameSettingCollection> fCameraShakeMultMin("fCameraShakeMultMin", 0.0f);
}   // namespace f4m_142a2a510

// @f4 0x142a2a580
namespace f4m_142a2a580 {
// src: PC_PDB_2019 0x142a2a580: fCameraShakeTime. One definition, two functions: its dynamic initializer 0x142a2a580 and its atexit
// destructor 0x142b9e970.
SettingT<GameSettingCollection> fCameraShakeTime("fCameraShakeTime", 1.25f);
}   // namespace f4m_142a2a580

// @f4 0x142a2a6d0
namespace f4m_142a2a6d0 {
// src: PC_PDB_2019 0x142a2a6d0: fClothingArmorScale. One definition, two functions: its dynamic initializer 0x142a2a6d0 and its atexit
// destructor 0x142b9ea30.
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);
}   // namespace f4m_142a2a6d0

// @f4 0x142a2a740
namespace f4m_142a2a740 {
// src: PC_PDB_2019 0x142a2a740: fClothingBase. One definition, two functions: its dynamic initializer 0x142a2a740 and its atexit
// destructor 0x142b9ea70.
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);
}   // namespace f4m_142a2a740

// @f4 0x142a2a7b0
namespace f4m_142a2a7b0 {
// src: PC_PDB_2019 0x142a2a7b0: fClothingClassScale. One definition, two functions: its dynamic initializer 0x142a2a7b0 and its atexit
// destructor 0x142b9eab0.
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);
}   // namespace f4m_142a2a7b0

// @f4 0x142a2a820
namespace f4m_142a2a820 {
// src: PC_PDB_2019 0x142a2a820: fClothingJewelryBase. One definition, two functions: its dynamic initializer 0x142a2a820 and its atexit
// destructor 0x142b9eaf0.
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);
}   // namespace f4m_142a2a820

// @f4 0x142a2a890
namespace f4m_142a2a890 {
// src: PC_PDB_2019 0x142a2a890: fClothingJewelryScale. One definition, two functions: its dynamic initializer 0x142a2a890 and its atexit
// destructor 0x142b9eb30.
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);
}   // namespace f4m_142a2a890

// @f4 0x142a2a900
namespace f4m_142a2a900 {
// src: PC_PDB_2019 0x142a2a900: fCommentOnPlayerActionsTimer. One definition, two functions: its dynamic initializer 0x142a2a900 and its atexit
// destructor 0x142b9eb70.
SettingT<GameSettingCollection> fCommentOnPlayerActionsTimer("fCommentOnPlayerActionsTimer", 10.0f);
}   // namespace f4m_142a2a900

// @f4 0x142a2a970
namespace f4m_142a2a970 {
// src: PC_PDB_2019 0x142a2a970: fCommentOnPlayerKnockingThings. One definition, two functions: its dynamic initializer 0x142a2a970 and its atexit
// destructor 0x142b9ebb0.
SettingT<GameSettingCollection> fCommentOnPlayerKnockingThings("fCommentOnPlayerKnockingThings", 20.0f);
}   // namespace f4m_142a2a970

// @f4 0x142a2a9e0
namespace f4m_142a2a9e0 {
// src: PC_PDB_2019 0x142a2a9e0: fConcussionIModInterval. One definition, two functions: its dynamic initializer 0x142a2a9e0 and its atexit
// destructor 0x142b9ebf0.
SettingT<GameSettingCollection> fConcussionIModInterval("fConcussionIModInterval", 40.0f);
}   // namespace f4m_142a2a9e0

// @f4 0x142a2aa50
namespace f4m_142a2aa50 {
// src: PC_PDB_2019 0x142a2aa50: fConeProjectileEnvironmentDistance. One definition, two functions: its dynamic initializer 0x142a2aa50 and its atexit
// destructor 0x142b9ec30.
SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance("fConeProjectileEnvironmentDistance", 500.0f);
}   // namespace f4m_142a2aa50

// @f4 0x142a2aac0
namespace f4m_142a2aac0 {
// src: PC_PDB_2019 0x142a2aac0: fConeProjectileEnvironmentTimer. One definition, two functions: its dynamic initializer 0x142a2aac0 and its atexit
// destructor 0x142b9ec70.
SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer("fConeProjectileEnvironmentTimer", 0.1f);
}   // namespace f4m_142a2aac0

// @f4 0x142a2ab30
namespace f4m_142a2ab30 {
// src: PC_PDB_2019 0x142a2ab30: fConeProjectileForceBase. One definition, two functions: its dynamic initializer 0x142a2ab30 and its atexit
// destructor 0x142b9ecb0.
SettingT<GameSettingCollection> fConeProjectileForceBase("fConeProjectileForceBase", 0.5f);
}   // namespace f4m_142a2ab30

// @f4 0x142a2aba0
namespace f4m_142a2aba0 {
// src: PC_PDB_2019 0x142a2aba0: fConeProjectileForceMult. One definition, two functions: its dynamic initializer 0x142a2aba0 and its atexit
// destructor 0x142b9ecf0.
SettingT<GameSettingCollection> fConeProjectileForceMult("fConeProjectileForceMult", 1.0f);
}   // namespace f4m_142a2aba0

// @f4 0x142a2ac10
namespace f4m_142a2ac10 {
// src: PC_PDB_2019 0x142a2ac10: fConeProjectileForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2ac10 and its atexit
// destructor 0x142b9ed30.
SettingT<GameSettingCollection> fConeProjectileForceMultAngular("fConeProjectileForceMultAngular", 0.5f);
}   // namespace f4m_142a2ac10

// @f4 0x142a2ac80
namespace f4m_142a2ac80 {
// src: PC_PDB_2019 0x142a2ac80: fConeProjectileForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2ac80 and its atexit
// destructor 0x142b9ed70.
SettingT<GameSettingCollection> fConeProjectileForceMultLinear("fConeProjectileForceMultLinear", 1.0f);
}   // namespace f4m_142a2ac80

// @f4 0x142a2acf0
namespace f4m_142a2acf0 {
// src: PC_PDB_2019 0x142a2acf0: fConeProjectileWaterScaleMult. One definition, two functions: its dynamic initializer 0x142a2acf0 and its atexit
// destructor 0x142b9edb0.
SettingT<GameSettingCollection> fConeProjectileWaterScaleMult("fConeProjectileWaterScaleMult", 100.0f);
}   // namespace f4m_142a2acf0

// @f4 0x142a2ad60
namespace f4m_142a2ad60 {
// src: PC_PDB_2019 0x142a2ad60: fCrimeDispAttack. One definition, two functions: its dynamic initializer 0x142a2ad60 and its atexit
// destructor 0x142b9edf0.
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -10.0f);
}   // namespace f4m_142a2ad60

// @f4 0x142a2add0
namespace f4m_142a2add0 {
// src: PC_PDB_2019 0x142a2add0: fCrimeDispMurder. One definition, two functions: its dynamic initializer 0x142a2add0 and its atexit
// destructor 0x142b9ee30.
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -50.0f);
}   // namespace f4m_142a2add0

// @f4 0x142a2ae40
namespace f4m_142a2ae40 {
// src: PC_PDB_2019 0x142a2ae40: fCrimeDispPersonal. One definition, two functions: its dynamic initializer 0x142a2ae40 and its atexit
// destructor 0x142b9ee70.
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);
}   // namespace f4m_142a2ae40

// @f4 0x142a2aeb0
namespace f4m_142a2aeb0 {
// src: PC_PDB_2019 0x142a2aeb0: fCrimeDispPickpocket. One definition, two functions: its dynamic initializer 0x142a2aeb0 and its atexit
// destructor 0x142b9eeb0.
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);
}   // namespace f4m_142a2aeb0

// @f4 0x142a2af20
namespace f4m_142a2af20 {
// src: PC_PDB_2019 0x142a2af20: fCrimeDispSteal. One definition, two functions: its dynamic initializer 0x142a2af20 and its atexit
// destructor 0x142b9eef0.
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);
}   // namespace f4m_142a2af20

// @f4 0x142a2af90
namespace f4m_142a2af90 {
// src: PC_PDB_2019 0x142a2af90: fCrimeDispTresspass. One definition, two functions: its dynamic initializer 0x142a2af90 and its atexit
// destructor 0x142b9ef30.
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -20.0f);
}   // namespace f4m_142a2af90
