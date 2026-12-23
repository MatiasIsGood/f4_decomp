// src/f4staging/f4blk_142bf0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf2010
namespace f4m_142bf2010 {
// src: PC_PDB_2019 0x142ac9080: fShadedBackgroundDimFactor. One definition, two functions: its dynamic initializer 0x142ac9080 and its atexit
// destructor 0x142bf2010.
SettingT<INISettingCollection> fShadedBackgroundDimFactor("fShadedBackgroundDimFactor:Interface", 4.5f);
}   // namespace f4m_142bf2010

// @f4 0x142bf2050
namespace f4m_142bf2050 {
// src: PC_PDB_2019 0x142ac9130: fUIPowerArmorGeometry_TranslateX16x10. One definition, two functions: its dynamic initializer 0x142ac9130 and its atexit
// destructor 0x142bf2050.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX16x10("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace f4m_142bf2050

// @f4 0x142bf2090
namespace f4m_142bf2090 {
// src: PC_PDB_2019 0x142ac91a0: fUIPowerArmorGeometry_TranslateX. One definition, two functions: its dynamic initializer 0x142ac91a0 and its atexit
// destructor 0x142bf2090.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace f4m_142bf2090

// @f4 0x142bf20d0
namespace f4m_142bf20d0 {
// src: PC_PDB_2019 0x142ac9210: fUIPowerArmorGeometry_TranslateY16x10. One definition, two functions: its dynamic initializer 0x142ac9210 and its atexit
// destructor 0x142bf20d0.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY16x10("fUIPowerArmorGeometry_TranslateY:Interface", 385.0f);
}   // namespace f4m_142bf20d0

// @f4 0x142bf2110
namespace f4m_142bf2110 {
// src: PC_PDB_2019 0x142ac9280: fUIPowerArmorGeometry_TranslateY. One definition, two functions: its dynamic initializer 0x142ac9280 and its atexit
// destructor 0x142bf2110.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY("fUIPowerArmorGeometry_TranslateY:Interface", 350.0f);
}   // namespace f4m_142bf2110

// @f4 0x142bf2150
namespace f4m_142bf2150 {
// src: PC_PDB_2019 0x142ac92f0: fUIPowerArmorGeometry_TranslateZ16x10. One definition, two functions: its dynamic initializer 0x142ac92f0 and its atexit
// destructor 0x142bf2150.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ16x10("fUIPowerArmorGeometry_TranslateZ:Interface", -6.5f);
}   // namespace f4m_142bf2150

// @f4 0x142bf21d0
namespace f4m_142bf21d0 {
// src: PC_PDB_2019 0x142ac9450: iFavoritesDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9450 and its atexit
// destructor 0x142bf21d0.
SettingT<GameSettingCollection> iFavoritesDisplayTime("iFavoritesDisplayTime:Interface", 3000);
}   // namespace f4m_142bf21d0

// @f4 0x142bf2210
namespace f4m_142bf2210 {
// src: PC_PDB_2019 0x142ac94b0: iHUDColorAltWarningB. One definition, two functions: its dynamic initializer 0x142ac94b0 and its atexit
// destructor 0x142bf2210.
SettingT<INISettingCollection> iHUDColorAltWarningB("iHUDColorAltWarningB:Interface", 0);
}   // namespace f4m_142bf2210

// @f4 0x142bf2250
namespace f4m_142bf2250 {
// src: PC_PDB_2019 0x142ac9510: iHUDColorAltWarningG. One definition, two functions: its dynamic initializer 0x142ac9510 and its atexit
// destructor 0x142bf2250.
SettingT<INISettingCollection> iHUDColorAltWarningG("iHUDColorAltWarningG:Interface", 242);
}   // namespace f4m_142bf2250

// @f4 0x142bf2390
namespace f4m_142bf2390 {
// src: PC_PDB_2019 0x142ac9720: iHUDColorWarningB. One definition, two functions: its dynamic initializer 0x142ac9720 and its atexit
// destructor 0x142bf2390.
SettingT<INISettingCollection> iHUDColorWarningB("iHUDColorWarningB:Interface", 55);
}   // namespace f4m_142bf2390

// @f4 0x142bf23d0
namespace f4m_142bf23d0 {
// src: PC_PDB_2019 0x142ac9780: iHUDColorWarningG. One definition, two functions: its dynamic initializer 0x142ac9780 and its atexit
// destructor 0x142bf23d0.
SettingT<INISettingCollection> iHUDColorWarningG("iHUDColorWarningG:Interface", 86);
}   // namespace f4m_142bf23d0

// @f4 0x142bf2450
namespace f4m_142bf2450 {
// src: PC_PDB_2019 0x142ac9840: iHUDElementDisplayTime. One definition, two functions: its dynamic initializer 0x142ac9840 and its atexit
// destructor 0x142bf2450.
SettingT<GameSettingCollection> iHUDElementDisplayTime("iHUDElementDisplayTime", 5000);
}   // namespace f4m_142bf2450

// @f4 0x142bf24d0
namespace f4m_142bf24d0 {
// src: PC_PDB_2019 0x142ac9c80: sPowerArmorGeometryNif. One definition, two functions: its dynamic initializer 0x142ac9c80 and its atexit
// destructor 0x142bf24d0.
SettingT<INISettingCollection> sPowerArmorGeometryNif("sPowerArmorGeometryNif:Interface", "Interface/Objects/PADashDials01.nif");
}   // namespace f4m_142bf24d0

// @f4 0x142bf2510
namespace f4m_142bf2510 {
// src: PC_PDB_2019 0x142ac9ce0: uLocationTextThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142ac9ce0 and its atexit
// destructor 0x142bf2510.
SettingT<INISettingCollection> uLocationTextThrottleTimeMS("uLocationTextThrottleTimeMS:Interface", 30000u);
}   // namespace f4m_142bf2510

// @f4 0x142bf2550
namespace f4m_142bf2550 {
// src: PC_PDB_2019 0x142ac9d40: uPAEmergencyLIghtBlinkTimer. One definition, two functions: its dynamic initializer 0x142ac9d40 and its atexit
// destructor 0x142bf2550.
SettingT<INISettingCollection> uPAEmergencyLIghtBlinkTimer("uPAEmergencyLIghtBlinkTimer", 1000u);
}   // namespace f4m_142bf2550

// @f4 0x142bf2650
namespace f4m_142bf2650 {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace f4m_142bf2650

// @f4 0x142bf2690
namespace f4m_142bf2690 {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace f4m_142bf2690

// @f4 0x142bf26d0
namespace f4m_142bf26d0 {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace f4m_142bf26d0

// @f4 0x142bf2710
namespace f4m_142bf2710 {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace f4m_142bf2710

// @f4 0x142bf2750
namespace f4m_142bf2750 {
// src: PC_PDB_2019 0x142aca110: fInventory3DItemPosXWide. One definition, two functions: its dynamic initializer 0x142aca110 and its atexit
// destructor 0x142bf2750.
SettingT<INISettingCollection> fInventory3DItemPosXWide("fInventory3DItemPosXWide:Interface", 0.0f);
}   // namespace f4m_142bf2750

// @f4 0x142bf2790
namespace f4m_142bf2790 {
// src: PC_PDB_2019 0x142aca180: fInventory3DItemPosY. One definition, two functions: its dynamic initializer 0x142aca180 and its atexit
// destructor 0x142bf2790.
SettingT<INISettingCollection> fInventory3DItemPosY("fInventory3DItemPosY:Interface", 120.0f);
}   // namespace f4m_142bf2790

// @f4 0x142bf27d0
namespace f4m_142bf27d0 {
// src: PC_PDB_2019 0x142aca1f0: fInventory3DItemPosYOffset. One definition, two functions: its dynamic initializer 0x142aca1f0 and its atexit
// destructor 0x142bf27d0.
SettingT<INISettingCollection> fInventory3DItemPosYOffset("fInventory3DItemPosYOffset:Interface", -40.0f);
}   // namespace f4m_142bf27d0

// @f4 0x142bf2810
namespace f4m_142bf2810 {
// src: PC_PDB_2019 0x142aca260: fInventory3DItemPosYWide. One definition, two functions: its dynamic initializer 0x142aca260 and its atexit
// destructor 0x142bf2810.
SettingT<INISettingCollection> fInventory3DItemPosYWide("fInventory3DItemPosYWide:Interface", 45.0f);
}   // namespace f4m_142bf2810

// @f4 0x142bf2850
namespace f4m_142bf2850 {
// src: PC_PDB_2019 0x142aca2d0: fInventory3DItemPosZ. One definition, two functions: its dynamic initializer 0x142aca2d0 and its atexit
// destructor 0x142bf2850.
SettingT<INISettingCollection> fInventory3DItemPosZ("fInventory3DItemPosZ:Interface", 0.0f);
}   // namespace f4m_142bf2850

// @f4 0x142bf2890
namespace f4m_142bf2890 {
// src: PC_PDB_2019 0x142aca340: fInventory3DItemPosZOffset. One definition, two functions: its dynamic initializer 0x142aca340 and its atexit
// destructor 0x142bf2890.
SettingT<INISettingCollection> fInventory3DItemPosZOffset("fInventory3DItemPosZOffset:Interface", 40.0f);
}   // namespace f4m_142bf2890

// @f4 0x142bf28d0
namespace f4m_142bf28d0 {
// src: PC_PDB_2019 0x142aca3b0: fInventory3DItemPosZWide. One definition, two functions: its dynamic initializer 0x142aca3b0 and its atexit
// destructor 0x142bf28d0.
SettingT<INISettingCollection> fInventory3DItemPosZWide("fInventory3DItemPosZWide:Interface", 0.0f);
}   // namespace f4m_142bf28d0

// @f4 0x142bf2910
namespace f4m_142bf2910 {
// src: PC_PDB_2019 0x142aca420: fInventory3DItemRotMouseSpeed. One definition, two functions: its dynamic initializer 0x142aca420 and its atexit
// destructor 0x142bf2910.
SettingT<INISettingCollection> fInventory3DItemRotMouseSpeed("fInventory3DItemRotMouseSpeed:Interface", 5.0f);
}   // namespace f4m_142bf2910

// @f4 0x142bf2950
namespace f4m_142bf2950 {
// src: PC_PDB_2019 0x142aca490: fInventory3DItemRotSpeed. One definition, two functions: its dynamic initializer 0x142aca490 and its atexit
// destructor 0x142bf2950.
SettingT<INISettingCollection> fInventory3DItemRotSpeed("fInventory3DItemRotSpeed:Interface", 1.5f);
}   // namespace f4m_142bf2950

// @f4 0x142bf2990
namespace f4m_142bf2990 {
// src: PC_PDB_2019 0x142aca500: fInventory3DItemScale. One definition, two functions: its dynamic initializer 0x142aca500 and its atexit
// destructor 0x142bf2990.
SettingT<INISettingCollection> fInventory3DItemScale("fInventory3DItemPosScale:Interface", 1.87f);
}   // namespace f4m_142bf2990

// @f4 0x142bf29d0
namespace f4m_142bf29d0 {
// src: PC_PDB_2019 0x142aca570: fInventory3DItemScaleWide. One definition, two functions: its dynamic initializer 0x142aca570 and its atexit
// destructor 0x142bf29d0.
SettingT<INISettingCollection> fInventory3DItemScaleWide("fInventory3DItemPosScaleWide:Interface", 1.5f);
}   // namespace f4m_142bf29d0

// @f4 0x142bf2a10
namespace f4m_142bf2a10 {
// src: PC_PDB_2019 0x142aca5e0: fInventory3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142aca5e0 and its atexit
// destructor 0x142bf2a10.
SettingT<INISettingCollection> fInventory3DItemScreenPosX("fInventory3DItemScreenPosX:Interface", 0.5f);
}   // namespace f4m_142bf2a10

// @f4 0x142bf2a50
namespace f4m_142bf2a50 {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace f4m_142bf2a50

// @f4 0x142bf2a90
namespace f4m_142bf2a90 {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace f4m_142bf2a90

// @f4 0x142bf2ad0
namespace f4m_142bf2ad0 {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace f4m_142bf2ad0

// @f4 0x142bf2b10
namespace f4m_142bf2b10 {
// src: PC_PDB_2019 0x142aca7a0: fInventory3DItemZoomX. One definition, two functions: its dynamic initializer 0x142aca7a0 and its atexit
// destructor 0x142bf2b10.
SettingT<INISettingCollection> fInventory3DItemZoomX("fInventory3DItemZoomX:Interface", 0.0f);
}   // namespace f4m_142bf2b10

// @f4 0x142bf2b50
namespace f4m_142bf2b50 {
// src: PC_PDB_2019 0x142aca810: fInventory3DItemZoomY. One definition, two functions: its dynamic initializer 0x142aca810 and its atexit
// destructor 0x142bf2b50.
SettingT<INISettingCollection> fInventory3DItemZoomY("fInventory3DItemZoomY:Interface", -500.0f);
}   // namespace f4m_142bf2b50

// @f4 0x142bf2b90
namespace f4m_142bf2b90 {
// src: PC_PDB_2019 0x142aca880: fInventory3DItemZoomZ. One definition, two functions: its dynamic initializer 0x142aca880 and its atexit
// destructor 0x142bf2b90.
SettingT<INISettingCollection> fInventory3DItemZoomZ("fInventory3DItemZoomZ:Interface", 0.0f);
}   // namespace f4m_142bf2b90

// @f4 0x142bf2bd0
namespace f4m_142bf2bd0 {
// src: PC_PDB_2019 0x142aca8f0: fInventory3DMaxScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca8f0 and its atexit
// destructor 0x142bf2bd0.
SettingT<INISettingCollection> fInventory3DMaxScreenThreshold("fInventory3DMaxScreenThreshold:Interface", 0.7f);
}   // namespace f4m_142bf2bd0

// @f4 0x142bf2c10
namespace f4m_142bf2c10 {
// src: PC_PDB_2019 0x142aca960: fInventory3DMinScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca960 and its atexit
// destructor 0x142bf2c10.
SettingT<INISettingCollection> fInventory3DMinScreenThreshold("fInventory3DMinScreenThreshold:Interface", 0.25f);
}   // namespace f4m_142bf2c10

// @f4 0x142bf2c50
namespace f4m_142bf2c50 {
// src: PC_PDB_2019 0x142aca9d0: fInventory3DTransitionTime. One definition, two functions: its dynamic initializer 0x142aca9d0 and its atexit
// destructor 0x142bf2c50.
SettingT<INISettingCollection> fInventory3DTransitionTime("fInventory3DTransitionTime:Interface", 0.0f);
}   // namespace f4m_142bf2c50

// @f4 0x142bf2c90
namespace f4m_142bf2c90 {
// src: PC_PDB_2019 0x142acaa40: fInventoryLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaa40 and its atexit
// destructor 0x142bf2c90.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorB("fInventoryLight2DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142bf2c90

// @f4 0x142bf2cd0
namespace f4m_142bf2cd0 {
// src: PC_PDB_2019 0x142acaab0: fInventoryLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaab0 and its atexit
// destructor 0x142bf2cd0.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorG("fInventoryLight2DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142bf2cd0

// @f4 0x142bf2d10
namespace f4m_142bf2d10 {
// src: PC_PDB_2019 0x142acab20: fInventoryLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acab20 and its atexit
// destructor 0x142bf2d10.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorR("fInventoryLight2DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142bf2d10

// @f4 0x142bf2d50
namespace f4m_142bf2d50 {
// src: PC_PDB_2019 0x142acab90: fInventoryLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acab90 and its atexit
// destructor 0x142bf2d50.
SettingT<INISettingCollection> fInventoryLight2DimmerValue("fInventoryLight2DimmerValue:Interface", 2.25f);
}   // namespace f4m_142bf2d50

// @f4 0x142bf2d90
namespace f4m_142bf2d90 {
// src: PC_PDB_2019 0x142acac00: fInventoryLight2Radius. One definition, two functions: its dynamic initializer 0x142acac00 and its atexit
// destructor 0x142bf2d90.
SettingT<INISettingCollection> fInventoryLight2Radius("fInventoryLight2Radius:Interface", 2000.0f);
}   // namespace f4m_142bf2d90

// @f4 0x142bf2dd0
namespace f4m_142bf2dd0 {
// src: PC_PDB_2019 0x142acac70: fInventoryLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acac70 and its atexit
// destructor 0x142bf2dd0.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorB("fInventoryLight3DiffuseColorB:Interface", 0.63f);
}   // namespace f4m_142bf2dd0

// @f4 0x142bf2e10
namespace f4m_142bf2e10 {
// src: PC_PDB_2019 0x142acace0: fInventoryLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acace0 and its atexit
// destructor 0x142bf2e10.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorG("fInventoryLight3DiffuseColorG:Interface", 0.67f);
}   // namespace f4m_142bf2e10

// @f4 0x142bf2e50
namespace f4m_142bf2e50 {
// src: PC_PDB_2019 0x142acad50: fInventoryLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acad50 and its atexit
// destructor 0x142bf2e50.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorR("fInventoryLight3DiffuseColorR:Interface", 0.71f);
}   // namespace f4m_142bf2e50

// @f4 0x142bf2e90
namespace f4m_142bf2e90 {
// src: PC_PDB_2019 0x142acadc0: fInventoryLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acadc0 and its atexit
// destructor 0x142bf2e90.
SettingT<INISettingCollection> fInventoryLight3DimmerValue("fInventoryLight3DimmerValue:Interface", 2.5f);
}   // namespace f4m_142bf2e90

// @f4 0x142bf2ed0
namespace f4m_142bf2ed0 {
// src: PC_PDB_2019 0x142acae30: fInventoryLight3Radius. One definition, two functions: its dynamic initializer 0x142acae30 and its atexit
// destructor 0x142bf2ed0.
SettingT<INISettingCollection> fInventoryLight3Radius("fInventoryLight3Radius:Interface", 1800.0f);
}   // namespace f4m_142bf2ed0

// @f4 0x142bf2f10
namespace f4m_142bf2f10 {
// src: PC_PDB_2019 0x142acaea0: fInventoryLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaea0 and its atexit
// destructor 0x142bf2f10.
SettingT<INISettingCollection> fInventoryLightDiffuseColorB("fInventoryLightDiffuseColorB:Interface", 0.785f);
}   // namespace f4m_142bf2f10

// @f4 0x142bf2f50
namespace f4m_142bf2f50 {
// src: PC_PDB_2019 0x142acaf10: fInventoryLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaf10 and its atexit
// destructor 0x142bf2f50.
SettingT<INISettingCollection> fInventoryLightDiffuseColorG("fInventoryLightDiffuseColorG:Interface", 0.758f);
}   // namespace f4m_142bf2f50

// @f4 0x142bf2f90
namespace f4m_142bf2f90 {
// src: PC_PDB_2019 0x142acaf80: fInventoryLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acaf80 and its atexit
// destructor 0x142bf2f90.
SettingT<INISettingCollection> fInventoryLightDiffuseColorR("fInventoryLightDiffuseColorR:Interface", 0.641f);
}   // namespace f4m_142bf2f90

// @f4 0x142bf2fd0
namespace f4m_142bf2fd0 {
// src: PC_PDB_2019 0x142acaff0: fInventoryLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acaff0 and its atexit
// destructor 0x142bf2fd0.
SettingT<INISettingCollection> fInventoryLightDimmerValue("fInventoryLightDimmerValue:Interface", 7.0f);
}   // namespace f4m_142bf2fd0
