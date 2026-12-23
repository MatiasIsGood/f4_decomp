// src/f4staging/f4blk_142a80000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8d010
namespace f4m_142a8d010 {
// src: PC_PDB_2019 0x142a8d010: fVATSTargetUpdateSec. One definition, two functions: its dynamic initializer 0x142a8d010 and its atexit
// destructor 0x142bd1880.
SettingT<INISettingCollection> fVATSTargetUpdateSec("fVATSTargetUpdateSec:VATS", 1.0f);
}   // namespace f4m_142a8d010

// @f4 0x142a8d080
namespace f4m_142a8d080 {
// src: PC_PDB_2019 0x142a8d080: fVATSThumbstickSelectionAngle. One definition, two functions: its dynamic initializer 0x142a8d080 and its atexit
// destructor 0x142bd18c0.
SettingT<INISettingCollection> fVATSThumbstickSelectionAngle("fVATSThumbstickSelectionAngle:VATS", 80.0f);
}   // namespace f4m_142a8d080

// @f4 0x142a8d0f0
namespace f4m_142a8d0f0 {
// src: PC_PDB_2019 0x142a8d0f0: fVATSThumbstickSelectionAnglePower. One definition, two functions: its dynamic initializer 0x142a8d0f0 and its atexit
// destructor 0x142bd1900.
SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower("fVATSThumbstickSelectionAnglePower:VATS", 1.8f);
}   // namespace f4m_142a8d0f0

// @f4 0x142a8d160
namespace f4m_142a8d160 {
// src: PC_PDB_2019 0x142a8d160: fVATSWaitIntroDelay. One definition, two functions: its dynamic initializer 0x142a8d160 and its atexit
// destructor 0x142bd1940.
SettingT<INISettingCollection> fVATSWaitIntroDelay("fVATSWaitIntroDelay:VATS", 0.1f);
}   // namespace f4m_142a8d160

// @f4 0x142a8d1d0
namespace f4m_142a8d1d0 {
// src: PC_PDB_2019 0x142a8d1d0: fVATSWaitWeaponSightedRelease. One definition, two functions: its dynamic initializer 0x142a8d1d0 and its atexit
// destructor 0x142bd1980.
SettingT<INISettingCollection> fVATSWaitWeaponSightedRelease("fVATSWaitWeaponSightedRelease:VATS", 0.5f);
}   // namespace f4m_142a8d1d0

// @f4 0x142a8d880
namespace f4m_142a8d880 {
// src: PC_PDB_2019 0x142a8d880: fExamine3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a8d880 and its atexit
// destructor 0x142bd1c40.
SettingT<INISettingCollection> fExamine3DScreenPositionX("fExamine3DScreenPositionX:Interface", 0.5f);
}   // namespace f4m_142a8d880

// @f4 0x142a8d8f0
namespace f4m_142a8d8f0 {
// src: PC_PDB_2019 0x142a8d8f0: fExamine3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a8d8f0 and its atexit
// destructor 0x142bd1c80.
SettingT<INISettingCollection> fExamine3DScreenPositionY("fExamine3DScreenPositionY:Interface", 0.35f);
}   // namespace f4m_142a8d8f0

// @f4 0x142a8d960
namespace f4m_142a8d960 {
// src: PC_PDB_2019 0x142a8d960: fExamineAnimTime. One definition, two functions: its dynamic initializer 0x142a8d960 and its atexit
// destructor 0x142bd1cc0.
SettingT<INISettingCollection> fExamineAnimTime("fExamineAnimTime:Interface", 128.0f);
}   // namespace f4m_142a8d960

// @f4 0x142a8da30
namespace f4m_142a8da30 {
// src: PC_PDB_2019 0x142a8da30: fWorkbenchItemScreenScale. One definition, two functions: its dynamic initializer 0x142a8da30 and its atexit
// destructor 0x142bd1d00.
SettingT<INISettingCollection> fWorkbenchItemScreenScale("fWorkbenchItemScreenScale:Interface", 1.5f);
}   // namespace f4m_142a8da30

// @f4 0x142a8ddb0
namespace f4m_142a8ddb0 {
// src: PC_PDB_2019 0x142a8ddb0: fWorkshopAnimTime. One definition, two functions: its dynamic initializer 0x142a8ddb0 and its atexit
// destructor 0x142bd1eb0.
SettingT<INISettingCollection> fWorkshopAnimTime("fWorkshopAnimTime:Interface", 500.0f);
}   // namespace f4m_142a8ddb0

// @f4 0x142a8de20
namespace f4m_142a8de20 {
// src: PC_PDB_2019 0x142a8de20: fWorkshopDirectionalLIghtDimmer. One definition, two functions: its dynamic initializer 0x142a8de20 and its atexit
// destructor 0x142bd1ef0.
SettingT<INISettingCollection> fWorkshopDirectionalLIghtDimmer("fWorkshopDirectionalLIghtDimmer:Interface", 3.0f);
}   // namespace f4m_142a8de20

// @f4 0x142a8de90
namespace f4m_142a8de90 {
// src: PC_PDB_2019 0x142a8de90: fWorkshopDirectionalLightColorB. One definition, two functions: its dynamic initializer 0x142a8de90 and its atexit
// destructor 0x142bd1f30.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorB("fWorkshopDirectionalLightColorB:Interface", 0.65f);
}   // namespace f4m_142a8de90

// @f4 0x142a8df00
namespace f4m_142a8df00 {
// src: PC_PDB_2019 0x142a8df00: fWorkshopDirectionalLightColorG. One definition, two functions: its dynamic initializer 0x142a8df00 and its atexit
// destructor 0x142bd1f70.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorG("fWorkshopDirectionalLightColorG:Interface", 0.7f);
}   // namespace f4m_142a8df00

// @f4 0x142a8df70
namespace f4m_142a8df70 {
// src: PC_PDB_2019 0x142a8df70: fWorkshopDirectionalLightColorR. One definition, two functions: its dynamic initializer 0x142a8df70 and its atexit
// destructor 0x142bd1fb0.
SettingT<INISettingCollection> fWorkshopDirectionalLightColorR("fWorkshopDirectionalLightColorR:Interface", 0.7f);
}   // namespace f4m_142a8df70

// @f4 0x142a8dfe0
namespace f4m_142a8dfe0 {
// src: PC_PDB_2019 0x142a8dfe0: fWorkshopDirectionalLightXYAngle. One definition, two functions: its dynamic initializer 0x142a8dfe0 and its atexit
// destructor 0x142bd1ff0.
SettingT<INISettingCollection> fWorkshopDirectionalLightXYAngle("fWorkshopDirectionalLightXYAngle:Interface", -80.0f);
}   // namespace f4m_142a8dfe0
