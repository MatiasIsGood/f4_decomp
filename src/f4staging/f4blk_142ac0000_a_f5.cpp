// src/f4staging/f4blk_142ac0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aca110
namespace f4m_142aca110 {
// src: PC_PDB_2019 0x142aca110: fInventory3DItemPosXWide. One definition, two functions: its dynamic initializer 0x142aca110 and its atexit
// destructor 0x142bf2750.
SettingT<INISettingCollection> fInventory3DItemPosXWide("fInventory3DItemPosXWide:Interface", 0.0f);
}   // namespace f4m_142aca110

// @f4 0x142aca180
namespace f4m_142aca180 {
// src: PC_PDB_2019 0x142aca180: fInventory3DItemPosY. One definition, two functions: its dynamic initializer 0x142aca180 and its atexit
// destructor 0x142bf2790.
SettingT<INISettingCollection> fInventory3DItemPosY("fInventory3DItemPosY:Interface", 120.0f);
}   // namespace f4m_142aca180

// @f4 0x142aca1f0
namespace f4m_142aca1f0 {
// src: PC_PDB_2019 0x142aca1f0: fInventory3DItemPosYOffset. One definition, two functions: its dynamic initializer 0x142aca1f0 and its atexit
// destructor 0x142bf27d0.
SettingT<INISettingCollection> fInventory3DItemPosYOffset("fInventory3DItemPosYOffset:Interface", -40.0f);
}   // namespace f4m_142aca1f0

// @f4 0x142aca260
namespace f4m_142aca260 {
// src: PC_PDB_2019 0x142aca260: fInventory3DItemPosYWide. One definition, two functions: its dynamic initializer 0x142aca260 and its atexit
// destructor 0x142bf2810.
SettingT<INISettingCollection> fInventory3DItemPosYWide("fInventory3DItemPosYWide:Interface", 45.0f);
}   // namespace f4m_142aca260

// @f4 0x142aca2d0
namespace f4m_142aca2d0 {
// src: PC_PDB_2019 0x142aca2d0: fInventory3DItemPosZ. One definition, two functions: its dynamic initializer 0x142aca2d0 and its atexit
// destructor 0x142bf2850.
SettingT<INISettingCollection> fInventory3DItemPosZ("fInventory3DItemPosZ:Interface", 0.0f);
}   // namespace f4m_142aca2d0

// @f4 0x142aca340
namespace f4m_142aca340 {
// src: PC_PDB_2019 0x142aca340: fInventory3DItemPosZOffset. One definition, two functions: its dynamic initializer 0x142aca340 and its atexit
// destructor 0x142bf2890.
SettingT<INISettingCollection> fInventory3DItemPosZOffset("fInventory3DItemPosZOffset:Interface", 40.0f);
}   // namespace f4m_142aca340

// @f4 0x142aca3b0
namespace f4m_142aca3b0 {
// src: PC_PDB_2019 0x142aca3b0: fInventory3DItemPosZWide. One definition, two functions: its dynamic initializer 0x142aca3b0 and its atexit
// destructor 0x142bf28d0.
SettingT<INISettingCollection> fInventory3DItemPosZWide("fInventory3DItemPosZWide:Interface", 0.0f);
}   // namespace f4m_142aca3b0

// @f4 0x142aca420
namespace f4m_142aca420 {
// src: PC_PDB_2019 0x142aca420: fInventory3DItemRotMouseSpeed. One definition, two functions: its dynamic initializer 0x142aca420 and its atexit
// destructor 0x142bf2910.
SettingT<INISettingCollection> fInventory3DItemRotMouseSpeed("fInventory3DItemRotMouseSpeed:Interface", 5.0f);
}   // namespace f4m_142aca420

// @f4 0x142aca490
namespace f4m_142aca490 {
// src: PC_PDB_2019 0x142aca490: fInventory3DItemRotSpeed. One definition, two functions: its dynamic initializer 0x142aca490 and its atexit
// destructor 0x142bf2950.
SettingT<INISettingCollection> fInventory3DItemRotSpeed("fInventory3DItemRotSpeed:Interface", 1.5f);
}   // namespace f4m_142aca490

// @f4 0x142aca500
namespace f4m_142aca500 {
// src: PC_PDB_2019 0x142aca500: fInventory3DItemScale. One definition, two functions: its dynamic initializer 0x142aca500 and its atexit
// destructor 0x142bf2990.
SettingT<INISettingCollection> fInventory3DItemScale("fInventory3DItemPosScale:Interface", 1.87f);
}   // namespace f4m_142aca500

// @f4 0x142aca570
namespace f4m_142aca570 {
// src: PC_PDB_2019 0x142aca570: fInventory3DItemScaleWide. One definition, two functions: its dynamic initializer 0x142aca570 and its atexit
// destructor 0x142bf29d0.
SettingT<INISettingCollection> fInventory3DItemScaleWide("fInventory3DItemPosScaleWide:Interface", 1.5f);
}   // namespace f4m_142aca570

// @f4 0x142aca5e0
namespace f4m_142aca5e0 {
// src: PC_PDB_2019 0x142aca5e0: fInventory3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142aca5e0 and its atexit
// destructor 0x142bf2a10.
SettingT<INISettingCollection> fInventory3DItemScreenPosX("fInventory3DItemScreenPosX:Interface", 0.5f);
}   // namespace f4m_142aca5e0

// @f4 0x142aca7a0
namespace f4m_142aca7a0 {
// src: PC_PDB_2019 0x142aca7a0: fInventory3DItemZoomX. One definition, two functions: its dynamic initializer 0x142aca7a0 and its atexit
// destructor 0x142bf2b10.
SettingT<INISettingCollection> fInventory3DItemZoomX("fInventory3DItemZoomX:Interface", 0.0f);
}   // namespace f4m_142aca7a0

// @f4 0x142aca810
namespace f4m_142aca810 {
// src: PC_PDB_2019 0x142aca810: fInventory3DItemZoomY. One definition, two functions: its dynamic initializer 0x142aca810 and its atexit
// destructor 0x142bf2b50.
SettingT<INISettingCollection> fInventory3DItemZoomY("fInventory3DItemZoomY:Interface", -500.0f);
}   // namespace f4m_142aca810

// @f4 0x142aca880
namespace f4m_142aca880 {
// src: PC_PDB_2019 0x142aca880: fInventory3DItemZoomZ. One definition, two functions: its dynamic initializer 0x142aca880 and its atexit
// destructor 0x142bf2b90.
SettingT<INISettingCollection> fInventory3DItemZoomZ("fInventory3DItemZoomZ:Interface", 0.0f);
}   // namespace f4m_142aca880

// @f4 0x142aca8f0
namespace f4m_142aca8f0 {
// src: PC_PDB_2019 0x142aca8f0: fInventory3DMaxScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca8f0 and its atexit
// destructor 0x142bf2bd0.
SettingT<INISettingCollection> fInventory3DMaxScreenThreshold("fInventory3DMaxScreenThreshold:Interface", 0.7f);
}   // namespace f4m_142aca8f0

// @f4 0x142aca960
namespace f4m_142aca960 {
// src: PC_PDB_2019 0x142aca960: fInventory3DMinScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca960 and its atexit
// destructor 0x142bf2c10.
SettingT<INISettingCollection> fInventory3DMinScreenThreshold("fInventory3DMinScreenThreshold:Interface", 0.25f);
}   // namespace f4m_142aca960

// @f4 0x142aca9d0
namespace f4m_142aca9d0 {
// src: PC_PDB_2019 0x142aca9d0: fInventory3DTransitionTime. One definition, two functions: its dynamic initializer 0x142aca9d0 and its atexit
// destructor 0x142bf2c50.
SettingT<INISettingCollection> fInventory3DTransitionTime("fInventory3DTransitionTime:Interface", 0.0f);
}   // namespace f4m_142aca9d0

// @f4 0x142acaa40
namespace f4m_142acaa40 {
// src: PC_PDB_2019 0x142acaa40: fInventoryLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaa40 and its atexit
// destructor 0x142bf2c90.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorB("fInventoryLight2DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142acaa40

// @f4 0x142acaab0
namespace f4m_142acaab0 {
// src: PC_PDB_2019 0x142acaab0: fInventoryLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaab0 and its atexit
// destructor 0x142bf2cd0.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorG("fInventoryLight2DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142acaab0

// @f4 0x142acab20
namespace f4m_142acab20 {
// src: PC_PDB_2019 0x142acab20: fInventoryLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acab20 and its atexit
// destructor 0x142bf2d10.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorR("fInventoryLight2DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142acab20

// @f4 0x142acab90
namespace f4m_142acab90 {
// src: PC_PDB_2019 0x142acab90: fInventoryLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acab90 and its atexit
// destructor 0x142bf2d50.
SettingT<INISettingCollection> fInventoryLight2DimmerValue("fInventoryLight2DimmerValue:Interface", 2.25f);
}   // namespace f4m_142acab90

// @f4 0x142acac00
namespace f4m_142acac00 {
// src: PC_PDB_2019 0x142acac00: fInventoryLight2Radius. One definition, two functions: its dynamic initializer 0x142acac00 and its atexit
// destructor 0x142bf2d90.
SettingT<INISettingCollection> fInventoryLight2Radius("fInventoryLight2Radius:Interface", 2000.0f);
}   // namespace f4m_142acac00

// @f4 0x142acac70
namespace f4m_142acac70 {
// src: PC_PDB_2019 0x142acac70: fInventoryLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acac70 and its atexit
// destructor 0x142bf2dd0.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorB("fInventoryLight3DiffuseColorB:Interface", 0.63f);
}   // namespace f4m_142acac70

// @f4 0x142acace0
namespace f4m_142acace0 {
// src: PC_PDB_2019 0x142acace0: fInventoryLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acace0 and its atexit
// destructor 0x142bf2e10.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorG("fInventoryLight3DiffuseColorG:Interface", 0.67f);
}   // namespace f4m_142acace0

// @f4 0x142acad50
namespace f4m_142acad50 {
// src: PC_PDB_2019 0x142acad50: fInventoryLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acad50 and its atexit
// destructor 0x142bf2e50.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorR("fInventoryLight3DiffuseColorR:Interface", 0.71f);
}   // namespace f4m_142acad50

// @f4 0x142acadc0
namespace f4m_142acadc0 {
// src: PC_PDB_2019 0x142acadc0: fInventoryLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acadc0 and its atexit
// destructor 0x142bf2e90.
SettingT<INISettingCollection> fInventoryLight3DimmerValue("fInventoryLight3DimmerValue:Interface", 2.5f);
}   // namespace f4m_142acadc0

// @f4 0x142acae30
namespace f4m_142acae30 {
// src: PC_PDB_2019 0x142acae30: fInventoryLight3Radius. One definition, two functions: its dynamic initializer 0x142acae30 and its atexit
// destructor 0x142bf2ed0.
SettingT<INISettingCollection> fInventoryLight3Radius("fInventoryLight3Radius:Interface", 1800.0f);
}   // namespace f4m_142acae30

// @f4 0x142acaea0
namespace f4m_142acaea0 {
// src: PC_PDB_2019 0x142acaea0: fInventoryLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaea0 and its atexit
// destructor 0x142bf2f10.
SettingT<INISettingCollection> fInventoryLightDiffuseColorB("fInventoryLightDiffuseColorB:Interface", 0.785f);
}   // namespace f4m_142acaea0

// @f4 0x142acaf10
namespace f4m_142acaf10 {
// src: PC_PDB_2019 0x142acaf10: fInventoryLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaf10 and its atexit
// destructor 0x142bf2f50.
SettingT<INISettingCollection> fInventoryLightDiffuseColorG("fInventoryLightDiffuseColorG:Interface", 0.758f);
}   // namespace f4m_142acaf10

// @f4 0x142acaf80
namespace f4m_142acaf80 {
// src: PC_PDB_2019 0x142acaf80: fInventoryLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acaf80 and its atexit
// destructor 0x142bf2f90.
SettingT<INISettingCollection> fInventoryLightDiffuseColorR("fInventoryLightDiffuseColorR:Interface", 0.641f);
}   // namespace f4m_142acaf80

// @f4 0x142acaff0
namespace f4m_142acaff0 {
// src: PC_PDB_2019 0x142acaff0: fInventoryLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acaff0 and its atexit
// destructor 0x142bf2fd0.
SettingT<INISettingCollection> fInventoryLightDimmerValue("fInventoryLightDimmerValue:Interface", 7.0f);
}   // namespace f4m_142acaff0
