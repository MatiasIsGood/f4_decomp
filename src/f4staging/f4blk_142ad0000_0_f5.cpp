// src/f4staging/f4blk_142ad0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ad0060
namespace f4m_142ad0060 {
// src: PC_PDB_2019 0x142ad0060: fBackgroundScreenLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0060 and its atexit
// destructor 0x142bf5e40.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorR("fBackgroundScreenLight3DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142ad0060

// @f4 0x142ad00d0
namespace f4m_142ad00d0 {
// src: PC_PDB_2019 0x142ad00d0: fBackgroundScreenLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142ad00d0 and its atexit
// destructor 0x142bf5e80.
SettingT<INISettingCollection> fBackgroundScreenLight3DimmerValue("fBackgroundScreenLight3DimmerValue:Interface", 0.1f);
}   // namespace f4m_142ad00d0

// @f4 0x142ad0140
namespace f4m_142ad0140 {
// src: PC_PDB_2019 0x142ad0140: fBackgroundScreenLight3Radius. One definition, two functions: its dynamic initializer 0x142ad0140 and its atexit
// destructor 0x142bf5ec0.
SettingT<INISettingCollection> fBackgroundScreenLight3Radius("fBackgroundScreenLight3Radius:Interface", 1024.0f);
}   // namespace f4m_142ad0140

// @f4 0x142ad01b0
namespace f4m_142ad01b0 {
// src: PC_PDB_2019 0x142ad01b0: fBackgroundScreenLight3X. One definition, two functions: its dynamic initializer 0x142ad01b0 and its atexit
// destructor 0x142bf5f00.
SettingT<INISettingCollection> fBackgroundScreenLight3X("fBackgroundScreenLight3X:Interface", 128.0f);
}   // namespace f4m_142ad01b0

// @f4 0x142ad0220
namespace f4m_142ad0220 {
// src: PC_PDB_2019 0x142ad0220: fBackgroundScreenLight3Y. One definition, two functions: its dynamic initializer 0x142ad0220 and its atexit
// destructor 0x142bf5f40.
SettingT<INISettingCollection> fBackgroundScreenLight3Y("fBackgroundScreenLight3Y:Interface", -160.0f);
}   // namespace f4m_142ad0220

// @f4 0x142ad0300
namespace f4m_142ad0300 {
// src: PC_PDB_2019 0x142ad0300: fBackgroundScreenLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0300 and its atexit
// destructor 0x142bf5fc0.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorB("fBackgroundScreenLightDiffuseColorB:Interface", 0.82f);
}   // namespace f4m_142ad0300

// @f4 0x142ad0370
namespace f4m_142ad0370 {
// src: PC_PDB_2019 0x142ad0370: fBackgroundScreenLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0370 and its atexit
// destructor 0x142bf6000.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorG("fBackgroundScreenLightDiffuseColorG:Interface", 0.96f);
}   // namespace f4m_142ad0370

// @f4 0x142ad03e0
namespace f4m_142ad03e0 {
// src: PC_PDB_2019 0x142ad03e0: fBackgroundScreenLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad03e0 and its atexit
// destructor 0x142bf6040.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorR("fBackgroundScreenLightDiffuseColorR:Interface", 0.96f);
}   // namespace f4m_142ad03e0

// @f4 0x142ad0450
namespace f4m_142ad0450 {
// src: PC_PDB_2019 0x142ad0450: fBackgroundScreenLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0450 and its atexit
// destructor 0x142bf6080.
SettingT<INISettingCollection> fBackgroundScreenLightDimmerValue("fBackgroundScreenLightDimmerValue:Interface", 1.6f);
}   // namespace f4m_142ad0450

// @f4 0x142ad04c0
namespace f4m_142ad04c0 {
// src: PC_PDB_2019 0x142ad04c0: fBackgroundScreenLightRadius. One definition, two functions: its dynamic initializer 0x142ad04c0 and its atexit
// destructor 0x142bf60c0.
SettingT<INISettingCollection> fBackgroundScreenLightRadius("fBackgroundScreenLightRadius:Interface", 1500.0f);
}   // namespace f4m_142ad04c0

// @f4 0x142ad0530
namespace f4m_142ad0530 {
// src: PC_PDB_2019 0x142ad0530: fBackgroundScreenLightX. One definition, two functions: its dynamic initializer 0x142ad0530 and its atexit
// destructor 0x142bf6100.
SettingT<INISettingCollection> fBackgroundScreenLightX("fBackgroundScreenLightX:Interface", -160.0f);
}   // namespace f4m_142ad0530

// @f4 0x142ad05a0
namespace f4m_142ad05a0 {
// src: PC_PDB_2019 0x142ad05a0: fBackgroundScreenLightY. One definition, two functions: its dynamic initializer 0x142ad05a0 and its atexit
// destructor 0x142bf6140.
SettingT<INISettingCollection> fBackgroundScreenLightY("fBackgroundScreenLightY:Interface", -160.0f);
}   // namespace f4m_142ad05a0

// @f4 0x142ad0610
namespace f4m_142ad0610 {
// src: PC_PDB_2019 0x142ad0610: fBackgroundScreenLightZ. One definition, two functions: its dynamic initializer 0x142ad0610 and its atexit
// destructor 0x142bf6180.
SettingT<INISettingCollection> fBackgroundScreenLightZ("fBackgroundScreenLightZ:Interface", 128.0f);
}   // namespace f4m_142ad0610

// @f4 0x142ad0680
namespace f4m_142ad0680 {
// src: PC_PDB_2019 0x142ad0680: fLockpickLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0680 and its atexit
// destructor 0x142bf61c0.
SettingT<INISettingCollection> fLockpickLightDiffuseColorB("fLockpickLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142ad0680

// @f4 0x142ad06f0
namespace f4m_142ad06f0 {
// src: PC_PDB_2019 0x142ad06f0: fLockpickLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad06f0 and its atexit
// destructor 0x142bf6200.
SettingT<INISettingCollection> fLockpickLightDiffuseColorG("fLockpickLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142ad06f0

// @f4 0x142ad0760
namespace f4m_142ad0760 {
// src: PC_PDB_2019 0x142ad0760: fLockpickLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0760 and its atexit
// destructor 0x142bf6240.
SettingT<INISettingCollection> fLockpickLightDiffuseColorR("fLockpickLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142ad0760

// @f4 0x142ad07d0
namespace f4m_142ad07d0 {
// src: PC_PDB_2019 0x142ad07d0: fLockpickLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad07d0 and its atexit
// destructor 0x142bf6280.
SettingT<INISettingCollection> fLockpickLightDimmerValue("fLockpickLightDimmerValue:Interface", 1.75f);
}   // namespace f4m_142ad07d0

// @f4 0x142ad0840
namespace f4m_142ad0840 {
// src: PC_PDB_2019 0x142ad0840: fLockpickLightRadius. One definition, two functions: its dynamic initializer 0x142ad0840 and its atexit
// destructor 0x142bf62c0.
SettingT<INISettingCollection> fLockpickLightRadius("fLockpickLightRadius:Interface", 400.0f);
}   // namespace f4m_142ad0840

// @f4 0x142ad08b0
namespace f4m_142ad08b0 {
// src: PC_PDB_2019 0x142ad08b0: fLockpickLightX. One definition, two functions: its dynamic initializer 0x142ad08b0 and its atexit
// destructor 0x142bf6300.
SettingT<INISettingCollection> fLockpickLightX("fLockpickLightX:Interface", 100.0f);
}   // namespace f4m_142ad08b0

// @f4 0x142ad0920
namespace f4m_142ad0920 {
// src: PC_PDB_2019 0x142ad0920: fLockpickLightY. One definition, two functions: its dynamic initializer 0x142ad0920 and its atexit
// destructor 0x142bf6340.
SettingT<INISettingCollection> fLockpickLightY("fLockpickLightY:Interface", 1000.0f);
}   // namespace f4m_142ad0920

// @f4 0x142ad0990
namespace f4m_142ad0990 {
// src: PC_PDB_2019 0x142ad0990: fLockpickLightZ. One definition, two functions: its dynamic initializer 0x142ad0990 and its atexit
// destructor 0x142bf6380.
SettingT<INISettingCollection> fLockpickLightZ("fLockpickLightZ:Interface", 100.0f);
}   // namespace f4m_142ad0990

// @f4 0x142ad0a00
namespace f4m_142ad0a00 {
// src: PC_PDB_2019 0x142ad0a00: fUIRaceSexLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0a00 and its atexit
// destructor 0x142bf63c0.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorB("fUIRaceSexLight2DiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142ad0a00

// @f4 0x142ad0a70
namespace f4m_142ad0a70 {
// src: PC_PDB_2019 0x142ad0a70: fUIRaceSexLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0a70 and its atexit
// destructor 0x142bf6400.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorG("fUIRaceSexLight2DiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142ad0a70

// @f4 0x142ad0ae0
namespace f4m_142ad0ae0 {
// src: PC_PDB_2019 0x142ad0ae0: fUIRaceSexLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0ae0 and its atexit
// destructor 0x142bf6440.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorR("fUIRaceSexLight2DiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142ad0ae0

// @f4 0x142ad0b50
namespace f4m_142ad0b50 {
// src: PC_PDB_2019 0x142ad0b50: fUIRaceSexLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142ad0b50 and its atexit
// destructor 0x142bf6480.
SettingT<INISettingCollection> fUIRaceSexLight2DimmerValue("fUIRaceSexLight2DimmerValue:Interface", 1.75f);
}   // namespace f4m_142ad0b50

// @f4 0x142ad0bc0
namespace f4m_142ad0bc0 {
// src: PC_PDB_2019 0x142ad0bc0: fUIRaceSexLight2Radius. One definition, two functions: its dynamic initializer 0x142ad0bc0 and its atexit
// destructor 0x142bf64c0.
SettingT<INISettingCollection> fUIRaceSexLight2Radius("fUIRaceSexLight2Radius:Interface", 1400.0f);
}   // namespace f4m_142ad0bc0

// @f4 0x142ad0c30
namespace f4m_142ad0c30 {
// src: PC_PDB_2019 0x142ad0c30: fUIRaceSexLight2X. One definition, two functions: its dynamic initializer 0x142ad0c30 and its atexit
// destructor 0x142bf6500.
SettingT<INISettingCollection> fUIRaceSexLight2X("fUIRaceSexLight2X:Interface", 0.5f);
}   // namespace f4m_142ad0c30

// @f4 0x142ad0ca0
namespace f4m_142ad0ca0 {
// src: PC_PDB_2019 0x142ad0ca0: fUIRaceSexLight2Y. One definition, two functions: its dynamic initializer 0x142ad0ca0 and its atexit
// destructor 0x142bf6540.
SettingT<INISettingCollection> fUIRaceSexLight2Y("fUIRaceSexLight2Y:Interface", 150.0f);
}   // namespace f4m_142ad0ca0

// @f4 0x142ad0d10
namespace f4m_142ad0d10 {
// src: PC_PDB_2019 0x142ad0d10: fUIRaceSexLight2Z. One definition, two functions: its dynamic initializer 0x142ad0d10 and its atexit
// destructor 0x142bf6580.
SettingT<INISettingCollection> fUIRaceSexLight2Z("fUIRaceSexLight2Z:Interface", 60.5f);
}   // namespace f4m_142ad0d10

// @f4 0x142ad0d80
namespace f4m_142ad0d80 {
// src: PC_PDB_2019 0x142ad0d80: fUIRaceSexLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0d80 and its atexit
// destructor 0x142bf65c0.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorB("fUIRaceSexLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142ad0d80

// @f4 0x142ad0df0
namespace f4m_142ad0df0 {
// src: PC_PDB_2019 0x142ad0df0: fUIRaceSexLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0df0 and its atexit
// destructor 0x142bf6600.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorG("fUIRaceSexLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142ad0df0

// @f4 0x142ad0e60
namespace f4m_142ad0e60 {
// src: PC_PDB_2019 0x142ad0e60: fUIRaceSexLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0e60 and its atexit
// destructor 0x142bf6640.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorR("fUIRaceSexLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142ad0e60

// @f4 0x142ad0ed0
namespace f4m_142ad0ed0 {
// src: PC_PDB_2019 0x142ad0ed0: fUIRaceSexLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0ed0 and its atexit
// destructor 0x142bf6680.
SettingT<INISettingCollection> fUIRaceSexLightDimmerValue("fUIRaceSexLightDimmerValue:Interface", 0.65f);
}   // namespace f4m_142ad0ed0

// @f4 0x142ad0f40
namespace f4m_142ad0f40 {
// src: PC_PDB_2019 0x142ad0f40: fUIRaceSexLightRadius. One definition, two functions: its dynamic initializer 0x142ad0f40 and its atexit
// destructor 0x142bf66c0.
SettingT<INISettingCollection> fUIRaceSexLightRadius("fUIRaceSexLightRadius:Interface", 1400.0f);
}   // namespace f4m_142ad0f40

// @f4 0x142ad0fb0
namespace f4m_142ad0fb0 {
// src: PC_PDB_2019 0x142ad0fb0: fUIRaceSexLightX. One definition, two functions: its dynamic initializer 0x142ad0fb0 and its atexit
// destructor 0x142bf6700.
SettingT<INISettingCollection> fUIRaceSexLightX("fUIRaceSexLightX:Interface", 0.5f);
}   // namespace f4m_142ad0fb0
