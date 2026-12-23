// src/f4staging/f4blk_142bf0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf3010
namespace f4m_142bf3010 {
// src: PC_PDB_2019 0x142acb060: fInventoryLightRadius. One definition, two functions: its dynamic initializer 0x142acb060 and its atexit
// destructor 0x142bf3010.
SettingT<INISettingCollection> fInventoryLightRadius("fInventoryLightRadius:Interface", 2400.0f);
}   // namespace f4m_142bf3010

// @f4 0x142bf3050
namespace f4m_142bf3050 {
// src: PC_PDB_2019 0x142acb0d0: fInventoryMenuLight2X. One definition, two functions: its dynamic initializer 0x142acb0d0 and its atexit
// destructor 0x142bf3050.
SettingT<INISettingCollection> fInventoryMenuLight2X("fInventoryMenuLight2X:Interface", 500.0f);
}   // namespace f4m_142bf3050

// @f4 0x142bf3090
namespace f4m_142bf3090 {
// src: PC_PDB_2019 0x142acb140: fInventoryMenuLight2Y. One definition, two functions: its dynamic initializer 0x142acb140 and its atexit
// destructor 0x142bf3090.
SettingT<INISettingCollection> fInventoryMenuLight2Y("fInventoryMenuLight2Y:Interface", -250.0f);
}   // namespace f4m_142bf3090

// @f4 0x142bf30d0
namespace f4m_142bf30d0 {
// src: PC_PDB_2019 0x142acb1b0: fInventoryMenuLight2Z. One definition, two functions: its dynamic initializer 0x142acb1b0 and its atexit
// destructor 0x142bf30d0.
SettingT<INISettingCollection> fInventoryMenuLight2Z("fInventoryMenuLight2Z:Interface", 400.0f);
}   // namespace f4m_142bf30d0

// @f4 0x142bf3110
namespace f4m_142bf3110 {
// src: PC_PDB_2019 0x142acb220: fInventoryMenuLight3X. One definition, two functions: its dynamic initializer 0x142acb220 and its atexit
// destructor 0x142bf3110.
SettingT<INISettingCollection> fInventoryMenuLight3X("fInventoryMenuLight3X:Interface", -650.0f);
}   // namespace f4m_142bf3110

// @f4 0x142bf3150
namespace f4m_142bf3150 {
// src: PC_PDB_2019 0x142acb290: fInventoryMenuLight3Y. One definition, two functions: its dynamic initializer 0x142acb290 and its atexit
// destructor 0x142bf3150.
SettingT<INISettingCollection> fInventoryMenuLight3Y("fInventoryMenuLight3Y:Interface", -512.0f);
}   // namespace f4m_142bf3150

// @f4 0x142bf3190
namespace f4m_142bf3190 {
// src: PC_PDB_2019 0x142acb300: fInventoryMenuLight3Z. One definition, two functions: its dynamic initializer 0x142acb300 and its atexit
// destructor 0x142bf3190.
SettingT<INISettingCollection> fInventoryMenuLight3Z("fInventoryMenuLight3Z:Interface", -300.0f);
}   // namespace f4m_142bf3190

// @f4 0x142bf31d0
namespace f4m_142bf31d0 {
// src: PC_PDB_2019 0x142acb370: fInventoryMenuLightX. One definition, two functions: its dynamic initializer 0x142acb370 and its atexit
// destructor 0x142bf31d0.
SettingT<INISettingCollection> fInventoryMenuLightX("fInventoryMenuLightX:Interface", -300.0f);
}   // namespace f4m_142bf31d0

// @f4 0x142bf3210
namespace f4m_142bf3210 {
// src: PC_PDB_2019 0x142acb3e0: fInventoryMenuLightY. One definition, two functions: its dynamic initializer 0x142acb3e0 and its atexit
// destructor 0x142bf3210.
SettingT<INISettingCollection> fInventoryMenuLightY("fInventoryMenuLightY:Interface", 600.0f);
}   // namespace f4m_142bf3210

// @f4 0x142bf3250
namespace f4m_142bf3250 {
// src: PC_PDB_2019 0x142acb450: fInventoryMenuLightZ. One definition, two functions: its dynamic initializer 0x142acb450 and its atexit
// destructor 0x142bf3250.
SettingT<INISettingCollection> fInventoryMenuLightZ("fInventoryMenuLightZ:Interface", 460.0f);
}   // namespace f4m_142bf3250

// @f4 0x142bf3290
namespace f4m_142bf3290 {
// src: PC_PDB_2019 0x142acb4e0: fModOffset. One definition, two functions: its dynamic initializer 0x142acb4e0 and its atexit
// destructor 0x142bf3290.
SettingT<INISettingCollection> fModOffset("fModOffset:Interface", 5.0f);
}   // namespace f4m_142bf3290

// @f4 0x142bf32d0
namespace f4m_142bf32d0 {
// src: PC_PDB_2019 0x142acb550: fModZoom. One definition, two functions: its dynamic initializer 0x142acb550 and its atexit
// destructor 0x142bf32d0.
SettingT<INISettingCollection> fModZoom("fModZoom:Interface", 0.8f);
}   // namespace f4m_142bf32d0

// @f4 0x142bf3400
namespace f4m_142bf3400 {
// src: PC_PDB_2019 0x142acb7d0: bDefRenderLoadingMenu. One definition, two functions: its dynamic initializer 0x142acb7d0 and its atexit
// destructor 0x142bf3400.
SettingT<INISettingCollection> bDefRenderLoadingMenu("bDefRenderLoadingMenu:Interface", true);
}   // namespace f4m_142bf3400

// @f4 0x142bf3440
namespace f4m_142bf3440 {
// src: PC_PDB_2019 0x142acb830: bLoadingModel_PlaySoundLoopDuringAutoSpin. One definition, two functions: its dynamic initializer 0x142acb830 and its atexit
// destructor 0x142bf3440.
SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin("bLoadingModel_PlaySoundLoopDuringAutoSpin:Interface", false);
}   // namespace f4m_142bf3440

// @f4 0x142bf3480
namespace f4m_142bf3480 {
// src: PC_PDB_2019 0x142acb890: bUseAllNonDefaultLoadScreensFirst. One definition, two functions: its dynamic initializer 0x142acb890 and its atexit
// destructor 0x142bf3480.
SettingT<INISettingCollection> bUseAllNonDefaultLoadScreensFirst("bUseAllNonDefaultLoadScreensFirst:Interface", false);
}   // namespace f4m_142bf3480

// @f4 0x142bf34c0
namespace f4m_142bf34c0 {
// src: PC_PDB_2019 0x142acb910: fLoadingMenuSceneLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acb910 and its atexit
// destructor 0x142bf34c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorB("fLoadingMenuSceneLight2DiffuseColorB:Interface", 0.74f);
}   // namespace f4m_142bf34c0

// @f4 0x142bf3500
namespace f4m_142bf3500 {
// src: PC_PDB_2019 0x142acb980: fLoadingMenuSceneLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acb980 and its atexit
// destructor 0x142bf3500.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorG("fLoadingMenuSceneLight2DiffuseColorG:Interface", 0.78f);
}   // namespace f4m_142bf3500

// @f4 0x142bf3540
namespace f4m_142bf3540 {
// src: PC_PDB_2019 0x142acb9f0: fLoadingMenuSceneLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acb9f0 and its atexit
// destructor 0x142bf3540.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorR("fLoadingMenuSceneLight2DiffuseColorR:Interface", 0.64f);
}   // namespace f4m_142bf3540

// @f4 0x142bf3580
namespace f4m_142bf3580 {
// src: PC_PDB_2019 0x142acba60: fLoadingMenuSceneLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acba60 and its atexit
// destructor 0x142bf3580.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DimmerValue("fLoadingMenuSceneLight2DimmerValue:Interface", 12.0f);
}   // namespace f4m_142bf3580

// @f4 0x142bf35c0
namespace f4m_142bf35c0 {
// src: PC_PDB_2019 0x142acbad0: fLoadingMenuSceneLight2Radius. One definition, two functions: its dynamic initializer 0x142acbad0 and its atexit
// destructor 0x142bf35c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Radius("fLoadingMenuSceneLight2Radius:Interface", 4000.0f);
}   // namespace f4m_142bf35c0

// @f4 0x142bf3600
namespace f4m_142bf3600 {
// src: PC_PDB_2019 0x142acbb40: fLoadingMenuSceneLight2SpotFOV. One definition, two functions: its dynamic initializer 0x142acbb40 and its atexit
// destructor 0x142bf3600.
SettingT<INISettingCollection> fLoadingMenuSceneLight2SpotFOV("fLoadingMenuSceneLight2SpotFOV:Interface", 10.0f);
}   // namespace f4m_142bf3600

// @f4 0x142bf3640
namespace f4m_142bf3640 {
// src: PC_PDB_2019 0x142acbbb0: fLoadingMenuSceneLight2X. One definition, two functions: its dynamic initializer 0x142acbbb0 and its atexit
// destructor 0x142bf3640.
SettingT<INISettingCollection> fLoadingMenuSceneLight2X("fLoadingMenuSceneLight2X:Interface", 1450.0f);
}   // namespace f4m_142bf3640

// @f4 0x142bf3680
namespace f4m_142bf3680 {
// src: PC_PDB_2019 0x142acbc20: fLoadingMenuSceneLight2Y. One definition, two functions: its dynamic initializer 0x142acbc20 and its atexit
// destructor 0x142bf3680.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Y("fLoadingMenuSceneLight2Y:Interface", 2400.0f);
}   // namespace f4m_142bf3680

// @f4 0x142bf36c0
namespace f4m_142bf36c0 {
// src: PC_PDB_2019 0x142acbc90: fLoadingMenuSceneLight2Z. One definition, two functions: its dynamic initializer 0x142acbc90 and its atexit
// destructor 0x142bf36c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Z("fLoadingMenuSceneLight2Z:Interface", 1700.0f);
}   // namespace f4m_142bf36c0

// @f4 0x142bf3700
namespace f4m_142bf3700 {
// src: PC_PDB_2019 0x142acbd00: fLoadingMenuSceneLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acbd00 and its atexit
// destructor 0x142bf3700.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorB("fLoadingMenuSceneLight3DiffuseColorB:Interface", 0.74f);
}   // namespace f4m_142bf3700

// @f4 0x142bf3740
namespace f4m_142bf3740 {
// src: PC_PDB_2019 0x142acbd70: fLoadingMenuSceneLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acbd70 and its atexit
// destructor 0x142bf3740.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorG("fLoadingMenuSceneLight3DiffuseColorG:Interface", 0.82f);
}   // namespace f4m_142bf3740

// @f4 0x142bf3780
namespace f4m_142bf3780 {
// src: PC_PDB_2019 0x142acbde0: fLoadingMenuSceneLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acbde0 and its atexit
// destructor 0x142bf3780.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorR("fLoadingMenuSceneLight3DiffuseColorR:Interface", 0.8f);
}   // namespace f4m_142bf3780

// @f4 0x142bf37c0
namespace f4m_142bf37c0 {
// src: PC_PDB_2019 0x142acbe50: fLoadingMenuSceneLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acbe50 and its atexit
// destructor 0x142bf37c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DimmerValue("fLoadingMenuSceneLight3DimmerValue:Interface", 1.2f);
}   // namespace f4m_142bf37c0

// @f4 0x142bf3800
namespace f4m_142bf3800 {
// src: PC_PDB_2019 0x142acbec0: fLoadingMenuSceneLight3Radius. One definition, two functions: its dynamic initializer 0x142acbec0 and its atexit
// destructor 0x142bf3800.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Radius("fLoadingMenuSceneLight3Radius:Interface", 5000.0f);
}   // namespace f4m_142bf3800

// @f4 0x142bf3840
namespace f4m_142bf3840 {
// src: PC_PDB_2019 0x142acbf30: fLoadingMenuSceneLight3SpotFOV. One definition, two functions: its dynamic initializer 0x142acbf30 and its atexit
// destructor 0x142bf3840.
SettingT<INISettingCollection> fLoadingMenuSceneLight3SpotFOV("fLoadingMenuSceneLight3SpotFOV:Interface", 10.0f);
}   // namespace f4m_142bf3840

// @f4 0x142bf3880
namespace f4m_142bf3880 {
// src: PC_PDB_2019 0x142acbfa0: fLoadingMenuSceneLight3X. One definition, two functions: its dynamic initializer 0x142acbfa0 and its atexit
// destructor 0x142bf3880.
SettingT<INISettingCollection> fLoadingMenuSceneLight3X("fLoadingMenuSceneLight3X:Interface", 400.0f);
}   // namespace f4m_142bf3880

// @f4 0x142bf38c0
namespace f4m_142bf38c0 {
// src: PC_PDB_2019 0x142acc010: fLoadingMenuSceneLight3Y. One definition, two functions: its dynamic initializer 0x142acc010 and its atexit
// destructor 0x142bf38c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Y("fLoadingMenuSceneLight3Y:Interface", -800.0f);
}   // namespace f4m_142bf38c0

// @f4 0x142bf3900
namespace f4m_142bf3900 {
// src: PC_PDB_2019 0x142acc080: fLoadingMenuSceneLight3Z. One definition, two functions: its dynamic initializer 0x142acc080 and its atexit
// destructor 0x142bf3900.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Z("fLoadingMenuSceneLight3Z:Interface", 220.0f);
}   // namespace f4m_142bf3900

// @f4 0x142bf3940
namespace f4m_142bf3940 {
// src: PC_PDB_2019 0x142acc0f0: fLoadingMenuSceneLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acc0f0 and its atexit
// destructor 0x142bf3940.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorB("fLoadingMenuSceneLightDiffuseColorB:Interface", 0.9f);
}   // namespace f4m_142bf3940

// @f4 0x142bf3980
namespace f4m_142bf3980 {
// src: PC_PDB_2019 0x142acc160: fLoadingMenuSceneLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acc160 and its atexit
// destructor 0x142bf3980.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorG("fLoadingMenuSceneLightDiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142bf3980

// @f4 0x142bf39c0
namespace f4m_142bf39c0 {
// src: PC_PDB_2019 0x142acc1d0: fLoadingMenuSceneLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acc1d0 and its atexit
// destructor 0x142bf39c0.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorR("fLoadingMenuSceneLightDiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142bf39c0

// @f4 0x142bf3a00
namespace f4m_142bf3a00 {
// src: PC_PDB_2019 0x142acc240: fLoadingMenuSceneLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acc240 and its atexit
// destructor 0x142bf3a00.
SettingT<INISettingCollection> fLoadingMenuSceneLightDimmerValue("fLoadingMenuSceneLightDimmerValue:Interface", 8.5f);
}   // namespace f4m_142bf3a00

// @f4 0x142bf3a40
namespace f4m_142bf3a40 {
// src: PC_PDB_2019 0x142acc2b0: fLoadingMenuSceneLightRadius. One definition, two functions: its dynamic initializer 0x142acc2b0 and its atexit
// destructor 0x142bf3a40.
SettingT<INISettingCollection> fLoadingMenuSceneLightRadius("fLoadingMenuSceneLightRadius:Interface", 5000.0f);
}   // namespace f4m_142bf3a40

// @f4 0x142bf3a80
namespace f4m_142bf3a80 {
// src: PC_PDB_2019 0x142acc320: fLoadingMenuSceneLightSpotFOV. One definition, two functions: its dynamic initializer 0x142acc320 and its atexit
// destructor 0x142bf3a80.
SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV("fLoadingMenuSceneLightSpotFOV:Interface", 10.0f);
}   // namespace f4m_142bf3a80

// @f4 0x142bf3ac0
namespace f4m_142bf3ac0 {
// src: PC_PDB_2019 0x142acc390: fLoadingMenuSceneLightX. One definition, two functions: its dynamic initializer 0x142acc390 and its atexit
// destructor 0x142bf3ac0.
SettingT<INISettingCollection> fLoadingMenuSceneLightX("fLoadingMenuSceneLightX:Interface", -1800.0f);
}   // namespace f4m_142bf3ac0

// @f4 0x142bf3b00
namespace f4m_142bf3b00 {
// src: PC_PDB_2019 0x142acc400: fLoadingMenuSceneLightY. One definition, two functions: its dynamic initializer 0x142acc400 and its atexit
// destructor 0x142bf3b00.
SettingT<INISettingCollection> fLoadingMenuSceneLightY("fLoadingMenuSceneLightY:Interface", 1000.0f);
}   // namespace f4m_142bf3b00

// @f4 0x142bf3b40
namespace f4m_142bf3b40 {
// src: PC_PDB_2019 0x142acc470: fLoadingMenuSceneLightZ. One definition, two functions: its dynamic initializer 0x142acc470 and its atexit
// destructor 0x142bf3b40.
SettingT<INISettingCollection> fLoadingMenuSceneLightZ("fLoadingMenuSceneLightZ:Interface", 1500.0f);
}   // namespace f4m_142bf3b40

// @f4 0x142bf3b80
namespace f4m_142bf3b80 {
// src: PC_PDB_2019 0x142acc4e0: fLoadingModel_DefaultSpinRate. One definition, two functions: its dynamic initializer 0x142acc4e0 and its atexit
// destructor 0x142bf3b80.
SettingT<INISettingCollection> fLoadingModel_DefaultSpinRate("fLoadingModel_DefaultSpinRate:Interface", 0.08f);
}   // namespace f4m_142bf3b80

// @f4 0x142bf3bc0
namespace f4m_142bf3bc0 {
// src: PC_PDB_2019 0x142acc550: fLoadingModel_KeyToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc550 and its atexit
// destructor 0x142bf3bc0.
SettingT<INISettingCollection> fLoadingModel_KeyToPanSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.005f);
}   // namespace f4m_142bf3bc0

// @f4 0x142bf3c00
namespace f4m_142bf3c00 {
// src: PC_PDB_2019 0x142acc5c0: fLoadingModel_MaxScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc5c0 and its atexit
// destructor 0x142bf3c00.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdX("fLoadingModel_MaxScreenThresholdX:Interface", 0.85f);
}   // namespace f4m_142bf3c00

// @f4 0x142bf3c40
namespace f4m_142bf3c40 {
// src: PC_PDB_2019 0x142acc630: fLoadingModel_MaxScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc630 and its atexit
// destructor 0x142bf3c40.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdY("fLoadingModel_MaxScreenThresholdX:Interface", 0.65f);
}   // namespace f4m_142bf3c40

// @f4 0x142bf3c80
namespace f4m_142bf3c80 {
// src: PC_PDB_2019 0x142acc6a0: fLoadingModel_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142acc6a0 and its atexit
// destructor 0x142bf3c80.
SettingT<INISettingCollection> fLoadingModel_MaxZoomDistance("fLoadingModel_MaxZoomDistance:Interface", 1.0f);
}   // namespace f4m_142bf3c80

// @f4 0x142bf3cc0
namespace f4m_142bf3cc0 {
// src: PC_PDB_2019 0x142acc710: fLoadingModel_MinScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc710 and its atexit
// destructor 0x142bf3cc0.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdX("fLoadingModel_MinScreenThresholdX:Interface", 0.15f);
}   // namespace f4m_142bf3cc0

// @f4 0x142bf3d00
namespace f4m_142bf3d00 {
// src: PC_PDB_2019 0x142acc780: fLoadingModel_MinScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc780 and its atexit
// destructor 0x142bf3d00.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdY("fLoadingModel_MinScreenThresholdX:Interface", 0.35f);
}   // namespace f4m_142bf3d00

// @f4 0x142bf3d40
namespace f4m_142bf3d40 {
// src: PC_PDB_2019 0x142acc7f0: fLoadingModel_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142acc7f0 and its atexit
// destructor 0x142bf3d40.
SettingT<INISettingCollection> fLoadingModel_MinZoomDistance("fLoadingModel_MinZoomDistance:Interface", -1.0f);
}   // namespace f4m_142bf3d40

// @f4 0x142bf3d80
namespace f4m_142bf3d80 {
// src: PC_PDB_2019 0x142acc860: fLoadingModel_MouseToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acc860 and its atexit
// destructor 0x142bf3d80.
SettingT<INISettingCollection> fLoadingModel_MouseToRotateSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.1f);
}   // namespace f4m_142bf3d80

// @f4 0x142bf3dc0
namespace f4m_142bf3dc0 {
// src: PC_PDB_2019 0x142acc8d0: fLoadingModel_MouseToZoomSpeed. One definition, two functions: its dynamic initializer 0x142acc8d0 and its atexit
// destructor 0x142bf3dc0.
SettingT<INISettingCollection> fLoadingModel_MouseToZoomSpeed("fLoadingModel_MouseToZoomSpeed:Interface", 0.025f);
}   // namespace f4m_142bf3dc0

// @f4 0x142bf3e00
namespace f4m_142bf3e00 {
// src: PC_PDB_2019 0x142acc940: fLoadingModel_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142acc940 and its atexit
// destructor 0x142bf3e00.
SettingT<INISettingCollection> fLoadingModel_ThumbstickAxisMin("fLoadingModel_ThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142bf3e00

// @f4 0x142bf3e40
namespace f4m_142bf3e40 {
// src: PC_PDB_2019 0x142acc9b0: fLoadingModel_ThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc9b0 and its atexit
// destructor 0x142bf3e40.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToPanSpeed("fLoadingModel_ThumbstickToPanSpeed:Interface", 0.2f);
}   // namespace f4m_142bf3e40

// @f4 0x142bf3e80
namespace f4m_142bf3e80 {
// src: PC_PDB_2019 0x142acca20: fLoadingModel_ThumbstickToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acca20 and its atexit
// destructor 0x142bf3e80.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToRotateSpeed("fLoadingModel_ThumbstickToRotateSpeed:Interface", 0.6f);
}   // namespace f4m_142bf3e80

// @f4 0x142bf3ec0
namespace f4m_142bf3ec0 {
// src: PC_PDB_2019 0x142acca90: fLoadingModel_TriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142acca90 and its atexit
// destructor 0x142bf3ec0.
SettingT<INISettingCollection> fLoadingModel_TriggerRepeatRate("fLoadingModel_TriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142bf3ec0

// @f4 0x142bf3f00
namespace f4m_142bf3f00 {
// src: PC_PDB_2019 0x142accb00: fLoadingModel_TriggerZoomSpeed. One definition, two functions: its dynamic initializer 0x142accb00 and its atexit
// destructor 0x142bf3f00.
SettingT<INISettingCollection> fLoadingModel_TriggerZoomSpeed("fLoadingModel_TriggerZoomSpeed:Interface", 0.02f);
}   // namespace f4m_142bf3f00

// @f4 0x142bf3f40
namespace f4m_142bf3f40 {
// src: PC_PDB_2019 0x142accc10: sForcedLoadScreenEditorID. One definition, two functions: its dynamic initializer 0x142accc10 and its atexit
// destructor 0x142bf3f40.
SettingT<INISettingCollection> sForcedLoadScreenEditorID("sForcedLoadScreenEditorID:Interface", "");
}   // namespace f4m_142bf3f40

// @f4 0x142bf3f80
namespace f4m_142bf3f80 {
// src: PC_PDB_2019 0x142accc70: sLoadScreenLUT. One definition, two functions: its dynamic initializer 0x142accc70 and its atexit
// destructor 0x142bf3f80.
SettingT<INISettingCollection> sLoadScreenLUT("sLoadScreenLUT:Display", "Textures\\Effects\\LUTs\\LoadingMenuColorLUT.dds");
}   // namespace f4m_142bf3f80
