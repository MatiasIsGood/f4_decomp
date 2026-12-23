// src/f4staging/f4blk_142ac0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acb060
namespace f4m_142acb060 {
// src: PC_PDB_2019 0x142acb060: fInventoryLightRadius. One definition, two functions: its dynamic initializer 0x142acb060 and its atexit
// destructor 0x142bf3010.
SettingT<INISettingCollection> fInventoryLightRadius("fInventoryLightRadius:Interface", 2400.0f);
}   // namespace f4m_142acb060

// @f4 0x142acb0d0
namespace f4m_142acb0d0 {
// src: PC_PDB_2019 0x142acb0d0: fInventoryMenuLight2X. One definition, two functions: its dynamic initializer 0x142acb0d0 and its atexit
// destructor 0x142bf3050.
SettingT<INISettingCollection> fInventoryMenuLight2X("fInventoryMenuLight2X:Interface", 500.0f);
}   // namespace f4m_142acb0d0

// @f4 0x142acb140
namespace f4m_142acb140 {
// src: PC_PDB_2019 0x142acb140: fInventoryMenuLight2Y. One definition, two functions: its dynamic initializer 0x142acb140 and its atexit
// destructor 0x142bf3090.
SettingT<INISettingCollection> fInventoryMenuLight2Y("fInventoryMenuLight2Y:Interface", -250.0f);
}   // namespace f4m_142acb140

// @f4 0x142acb1b0
namespace f4m_142acb1b0 {
// src: PC_PDB_2019 0x142acb1b0: fInventoryMenuLight2Z. One definition, two functions: its dynamic initializer 0x142acb1b0 and its atexit
// destructor 0x142bf30d0.
SettingT<INISettingCollection> fInventoryMenuLight2Z("fInventoryMenuLight2Z:Interface", 400.0f);
}   // namespace f4m_142acb1b0

// @f4 0x142acb220
namespace f4m_142acb220 {
// src: PC_PDB_2019 0x142acb220: fInventoryMenuLight3X. One definition, two functions: its dynamic initializer 0x142acb220 and its atexit
// destructor 0x142bf3110.
SettingT<INISettingCollection> fInventoryMenuLight3X("fInventoryMenuLight3X:Interface", -650.0f);
}   // namespace f4m_142acb220

// @f4 0x142acb290
namespace f4m_142acb290 {
// src: PC_PDB_2019 0x142acb290: fInventoryMenuLight3Y. One definition, two functions: its dynamic initializer 0x142acb290 and its atexit
// destructor 0x142bf3150.
SettingT<INISettingCollection> fInventoryMenuLight3Y("fInventoryMenuLight3Y:Interface", -512.0f);
}   // namespace f4m_142acb290

// @f4 0x142acb300
namespace f4m_142acb300 {
// src: PC_PDB_2019 0x142acb300: fInventoryMenuLight3Z. One definition, two functions: its dynamic initializer 0x142acb300 and its atexit
// destructor 0x142bf3190.
SettingT<INISettingCollection> fInventoryMenuLight3Z("fInventoryMenuLight3Z:Interface", -300.0f);
}   // namespace f4m_142acb300

// @f4 0x142acb370
namespace f4m_142acb370 {
// src: PC_PDB_2019 0x142acb370: fInventoryMenuLightX. One definition, two functions: its dynamic initializer 0x142acb370 and its atexit
// destructor 0x142bf31d0.
SettingT<INISettingCollection> fInventoryMenuLightX("fInventoryMenuLightX:Interface", -300.0f);
}   // namespace f4m_142acb370

// @f4 0x142acb3e0
namespace f4m_142acb3e0 {
// src: PC_PDB_2019 0x142acb3e0: fInventoryMenuLightY. One definition, two functions: its dynamic initializer 0x142acb3e0 and its atexit
// destructor 0x142bf3210.
SettingT<INISettingCollection> fInventoryMenuLightY("fInventoryMenuLightY:Interface", 600.0f);
}   // namespace f4m_142acb3e0

// @f4 0x142acb450
namespace f4m_142acb450 {
// src: PC_PDB_2019 0x142acb450: fInventoryMenuLightZ. One definition, two functions: its dynamic initializer 0x142acb450 and its atexit
// destructor 0x142bf3250.
SettingT<INISettingCollection> fInventoryMenuLightZ("fInventoryMenuLightZ:Interface", 460.0f);
}   // namespace f4m_142acb450

// @f4 0x142acb4e0
namespace f4m_142acb4e0 {
// src: PC_PDB_2019 0x142acb4e0: fModOffset. One definition, two functions: its dynamic initializer 0x142acb4e0 and its atexit
// destructor 0x142bf3290.
SettingT<INISettingCollection> fModOffset("fModOffset:Interface", 5.0f);
}   // namespace f4m_142acb4e0

// @f4 0x142acb550
namespace f4m_142acb550 {
// src: PC_PDB_2019 0x142acb550: fModZoom. One definition, two functions: its dynamic initializer 0x142acb550 and its atexit
// destructor 0x142bf32d0.
SettingT<INISettingCollection> fModZoom("fModZoom:Interface", 0.8f);
}   // namespace f4m_142acb550

// @f4 0x142acb910
namespace f4m_142acb910 {
// src: PC_PDB_2019 0x142acb910: fLoadingMenuSceneLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acb910 and its atexit
// destructor 0x142bf34c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorB("fLoadingMenuSceneLight2DiffuseColorB:Interface", 0.74f);
}   // namespace f4m_142acb910

// @f4 0x142acb980
namespace f4m_142acb980 {
// src: PC_PDB_2019 0x142acb980: fLoadingMenuSceneLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acb980 and its atexit
// destructor 0x142bf3500.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorG("fLoadingMenuSceneLight2DiffuseColorG:Interface", 0.78f);
}   // namespace f4m_142acb980

// @f4 0x142acb9f0
namespace f4m_142acb9f0 {
// src: PC_PDB_2019 0x142acb9f0: fLoadingMenuSceneLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acb9f0 and its atexit
// destructor 0x142bf3540.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorR("fLoadingMenuSceneLight2DiffuseColorR:Interface", 0.64f);
}   // namespace f4m_142acb9f0

// @f4 0x142acba60
namespace f4m_142acba60 {
// src: PC_PDB_2019 0x142acba60: fLoadingMenuSceneLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acba60 and its atexit
// destructor 0x142bf3580.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DimmerValue("fLoadingMenuSceneLight2DimmerValue:Interface", 12.0f);
}   // namespace f4m_142acba60

// @f4 0x142acbad0
namespace f4m_142acbad0 {
// src: PC_PDB_2019 0x142acbad0: fLoadingMenuSceneLight2Radius. One definition, two functions: its dynamic initializer 0x142acbad0 and its atexit
// destructor 0x142bf35c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Radius("fLoadingMenuSceneLight2Radius:Interface", 4000.0f);
}   // namespace f4m_142acbad0

// @f4 0x142acbb40
namespace f4m_142acbb40 {
// src: PC_PDB_2019 0x142acbb40: fLoadingMenuSceneLight2SpotFOV. One definition, two functions: its dynamic initializer 0x142acbb40 and its atexit
// destructor 0x142bf3600.
SettingT<INISettingCollection> fLoadingMenuSceneLight2SpotFOV("fLoadingMenuSceneLight2SpotFOV:Interface", 10.0f);
}   // namespace f4m_142acbb40

// @f4 0x142acbbb0
namespace f4m_142acbbb0 {
// src: PC_PDB_2019 0x142acbbb0: fLoadingMenuSceneLight2X. One definition, two functions: its dynamic initializer 0x142acbbb0 and its atexit
// destructor 0x142bf3640.
SettingT<INISettingCollection> fLoadingMenuSceneLight2X("fLoadingMenuSceneLight2X:Interface", 1450.0f);
}   // namespace f4m_142acbbb0

// @f4 0x142acbc20
namespace f4m_142acbc20 {
// src: PC_PDB_2019 0x142acbc20: fLoadingMenuSceneLight2Y. One definition, two functions: its dynamic initializer 0x142acbc20 and its atexit
// destructor 0x142bf3680.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Y("fLoadingMenuSceneLight2Y:Interface", 2400.0f);
}   // namespace f4m_142acbc20

// @f4 0x142acbc90
namespace f4m_142acbc90 {
// src: PC_PDB_2019 0x142acbc90: fLoadingMenuSceneLight2Z. One definition, two functions: its dynamic initializer 0x142acbc90 and its atexit
// destructor 0x142bf36c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Z("fLoadingMenuSceneLight2Z:Interface", 1700.0f);
}   // namespace f4m_142acbc90

// @f4 0x142acbd00
namespace f4m_142acbd00 {
// src: PC_PDB_2019 0x142acbd00: fLoadingMenuSceneLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acbd00 and its atexit
// destructor 0x142bf3700.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorB("fLoadingMenuSceneLight3DiffuseColorB:Interface", 0.74f);
}   // namespace f4m_142acbd00

// @f4 0x142acbd70
namespace f4m_142acbd70 {
// src: PC_PDB_2019 0x142acbd70: fLoadingMenuSceneLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acbd70 and its atexit
// destructor 0x142bf3740.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorG("fLoadingMenuSceneLight3DiffuseColorG:Interface", 0.82f);
}   // namespace f4m_142acbd70

// @f4 0x142acbde0
namespace f4m_142acbde0 {
// src: PC_PDB_2019 0x142acbde0: fLoadingMenuSceneLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acbde0 and its atexit
// destructor 0x142bf3780.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorR("fLoadingMenuSceneLight3DiffuseColorR:Interface", 0.8f);
}   // namespace f4m_142acbde0

// @f4 0x142acbe50
namespace f4m_142acbe50 {
// src: PC_PDB_2019 0x142acbe50: fLoadingMenuSceneLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acbe50 and its atexit
// destructor 0x142bf37c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DimmerValue("fLoadingMenuSceneLight3DimmerValue:Interface", 1.2f);
}   // namespace f4m_142acbe50

// @f4 0x142acbec0
namespace f4m_142acbec0 {
// src: PC_PDB_2019 0x142acbec0: fLoadingMenuSceneLight3Radius. One definition, two functions: its dynamic initializer 0x142acbec0 and its atexit
// destructor 0x142bf3800.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Radius("fLoadingMenuSceneLight3Radius:Interface", 5000.0f);
}   // namespace f4m_142acbec0

// @f4 0x142acbf30
namespace f4m_142acbf30 {
// src: PC_PDB_2019 0x142acbf30: fLoadingMenuSceneLight3SpotFOV. One definition, two functions: its dynamic initializer 0x142acbf30 and its atexit
// destructor 0x142bf3840.
SettingT<INISettingCollection> fLoadingMenuSceneLight3SpotFOV("fLoadingMenuSceneLight3SpotFOV:Interface", 10.0f);
}   // namespace f4m_142acbf30

// @f4 0x142acbfa0
namespace f4m_142acbfa0 {
// src: PC_PDB_2019 0x142acbfa0: fLoadingMenuSceneLight3X. One definition, two functions: its dynamic initializer 0x142acbfa0 and its atexit
// destructor 0x142bf3880.
SettingT<INISettingCollection> fLoadingMenuSceneLight3X("fLoadingMenuSceneLight3X:Interface", 400.0f);
}   // namespace f4m_142acbfa0
