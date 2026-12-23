// src/f4staging/f4blk_142bf0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf6000
namespace f4m_142bf6000 {
// src: PC_PDB_2019 0x142ad0370: fBackgroundScreenLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0370 and its atexit
// destructor 0x142bf6000.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorG("fBackgroundScreenLightDiffuseColorG:Interface", 0.96f);
}   // namespace f4m_142bf6000

// @f4 0x142bf6040
namespace f4m_142bf6040 {
// src: PC_PDB_2019 0x142ad03e0: fBackgroundScreenLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad03e0 and its atexit
// destructor 0x142bf6040.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorR("fBackgroundScreenLightDiffuseColorR:Interface", 0.96f);
}   // namespace f4m_142bf6040

// @f4 0x142bf6080
namespace f4m_142bf6080 {
// src: PC_PDB_2019 0x142ad0450: fBackgroundScreenLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0450 and its atexit
// destructor 0x142bf6080.
SettingT<INISettingCollection> fBackgroundScreenLightDimmerValue("fBackgroundScreenLightDimmerValue:Interface", 1.6f);
}   // namespace f4m_142bf6080

// @f4 0x142bf60c0
namespace f4m_142bf60c0 {
// src: PC_PDB_2019 0x142ad04c0: fBackgroundScreenLightRadius. One definition, two functions: its dynamic initializer 0x142ad04c0 and its atexit
// destructor 0x142bf60c0.
SettingT<INISettingCollection> fBackgroundScreenLightRadius("fBackgroundScreenLightRadius:Interface", 1500.0f);
}   // namespace f4m_142bf60c0

// @f4 0x142bf6100
namespace f4m_142bf6100 {
// src: PC_PDB_2019 0x142ad0530: fBackgroundScreenLightX. One definition, two functions: its dynamic initializer 0x142ad0530 and its atexit
// destructor 0x142bf6100.
SettingT<INISettingCollection> fBackgroundScreenLightX("fBackgroundScreenLightX:Interface", -160.0f);
}   // namespace f4m_142bf6100

// @f4 0x142bf6140
namespace f4m_142bf6140 {
// src: PC_PDB_2019 0x142ad05a0: fBackgroundScreenLightY. One definition, two functions: its dynamic initializer 0x142ad05a0 and its atexit
// destructor 0x142bf6140.
SettingT<INISettingCollection> fBackgroundScreenLightY("fBackgroundScreenLightY:Interface", -160.0f);
}   // namespace f4m_142bf6140

// @f4 0x142bf6180
namespace f4m_142bf6180 {
// src: PC_PDB_2019 0x142ad0610: fBackgroundScreenLightZ. One definition, two functions: its dynamic initializer 0x142ad0610 and its atexit
// destructor 0x142bf6180.
SettingT<INISettingCollection> fBackgroundScreenLightZ("fBackgroundScreenLightZ:Interface", 128.0f);
}   // namespace f4m_142bf6180

// @f4 0x142bf61c0
namespace f4m_142bf61c0 {
// src: PC_PDB_2019 0x142ad0680: fLockpickLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0680 and its atexit
// destructor 0x142bf61c0.
SettingT<INISettingCollection> fLockpickLightDiffuseColorB("fLockpickLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142bf61c0

// @f4 0x142bf6200
namespace f4m_142bf6200 {
// src: PC_PDB_2019 0x142ad06f0: fLockpickLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad06f0 and its atexit
// destructor 0x142bf6200.
SettingT<INISettingCollection> fLockpickLightDiffuseColorG("fLockpickLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142bf6200

// @f4 0x142bf6240
namespace f4m_142bf6240 {
// src: PC_PDB_2019 0x142ad0760: fLockpickLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0760 and its atexit
// destructor 0x142bf6240.
SettingT<INISettingCollection> fLockpickLightDiffuseColorR("fLockpickLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142bf6240

// @f4 0x142bf6280
namespace f4m_142bf6280 {
// src: PC_PDB_2019 0x142ad07d0: fLockpickLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad07d0 and its atexit
// destructor 0x142bf6280.
SettingT<INISettingCollection> fLockpickLightDimmerValue("fLockpickLightDimmerValue:Interface", 1.75f);
}   // namespace f4m_142bf6280

// @f4 0x142bf62c0
namespace f4m_142bf62c0 {
// src: PC_PDB_2019 0x142ad0840: fLockpickLightRadius. One definition, two functions: its dynamic initializer 0x142ad0840 and its atexit
// destructor 0x142bf62c0.
SettingT<INISettingCollection> fLockpickLightRadius("fLockpickLightRadius:Interface", 400.0f);
}   // namespace f4m_142bf62c0

// @f4 0x142bf6300
namespace f4m_142bf6300 {
// src: PC_PDB_2019 0x142ad08b0: fLockpickLightX. One definition, two functions: its dynamic initializer 0x142ad08b0 and its atexit
// destructor 0x142bf6300.
SettingT<INISettingCollection> fLockpickLightX("fLockpickLightX:Interface", 100.0f);
}   // namespace f4m_142bf6300

// @f4 0x142bf6340
namespace f4m_142bf6340 {
// src: PC_PDB_2019 0x142ad0920: fLockpickLightY. One definition, two functions: its dynamic initializer 0x142ad0920 and its atexit
// destructor 0x142bf6340.
SettingT<INISettingCollection> fLockpickLightY("fLockpickLightY:Interface", 1000.0f);
}   // namespace f4m_142bf6340

// @f4 0x142bf6380
namespace f4m_142bf6380 {
// src: PC_PDB_2019 0x142ad0990: fLockpickLightZ. One definition, two functions: its dynamic initializer 0x142ad0990 and its atexit
// destructor 0x142bf6380.
SettingT<INISettingCollection> fLockpickLightZ("fLockpickLightZ:Interface", 100.0f);
}   // namespace f4m_142bf6380

// @f4 0x142bf63c0
namespace f4m_142bf63c0 {
// src: PC_PDB_2019 0x142ad0a00: fUIRaceSexLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0a00 and its atexit
// destructor 0x142bf63c0.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorB("fUIRaceSexLight2DiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142bf63c0

// @f4 0x142bf6400
namespace f4m_142bf6400 {
// src: PC_PDB_2019 0x142ad0a70: fUIRaceSexLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0a70 and its atexit
// destructor 0x142bf6400.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorG("fUIRaceSexLight2DiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142bf6400

// @f4 0x142bf6440
namespace f4m_142bf6440 {
// src: PC_PDB_2019 0x142ad0ae0: fUIRaceSexLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0ae0 and its atexit
// destructor 0x142bf6440.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorR("fUIRaceSexLight2DiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142bf6440

// @f4 0x142bf6480
namespace f4m_142bf6480 {
// src: PC_PDB_2019 0x142ad0b50: fUIRaceSexLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142ad0b50 and its atexit
// destructor 0x142bf6480.
SettingT<INISettingCollection> fUIRaceSexLight2DimmerValue("fUIRaceSexLight2DimmerValue:Interface", 1.75f);
}   // namespace f4m_142bf6480

// @f4 0x142bf64c0
namespace f4m_142bf64c0 {
// src: PC_PDB_2019 0x142ad0bc0: fUIRaceSexLight2Radius. One definition, two functions: its dynamic initializer 0x142ad0bc0 and its atexit
// destructor 0x142bf64c0.
SettingT<INISettingCollection> fUIRaceSexLight2Radius("fUIRaceSexLight2Radius:Interface", 1400.0f);
}   // namespace f4m_142bf64c0

// @f4 0x142bf6500
namespace f4m_142bf6500 {
// src: PC_PDB_2019 0x142ad0c30: fUIRaceSexLight2X. One definition, two functions: its dynamic initializer 0x142ad0c30 and its atexit
// destructor 0x142bf6500.
SettingT<INISettingCollection> fUIRaceSexLight2X("fUIRaceSexLight2X:Interface", 0.5f);
}   // namespace f4m_142bf6500

// @f4 0x142bf6540
namespace f4m_142bf6540 {
// src: PC_PDB_2019 0x142ad0ca0: fUIRaceSexLight2Y. One definition, two functions: its dynamic initializer 0x142ad0ca0 and its atexit
// destructor 0x142bf6540.
SettingT<INISettingCollection> fUIRaceSexLight2Y("fUIRaceSexLight2Y:Interface", 150.0f);
}   // namespace f4m_142bf6540

// @f4 0x142bf6580
namespace f4m_142bf6580 {
// src: PC_PDB_2019 0x142ad0d10: fUIRaceSexLight2Z. One definition, two functions: its dynamic initializer 0x142ad0d10 and its atexit
// destructor 0x142bf6580.
SettingT<INISettingCollection> fUIRaceSexLight2Z("fUIRaceSexLight2Z:Interface", 60.5f);
}   // namespace f4m_142bf6580

// @f4 0x142bf65c0
namespace f4m_142bf65c0 {
// src: PC_PDB_2019 0x142ad0d80: fUIRaceSexLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0d80 and its atexit
// destructor 0x142bf65c0.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorB("fUIRaceSexLightDiffuseColorB:Interface", 0.83f);
}   // namespace f4m_142bf65c0

// @f4 0x142bf6600
namespace f4m_142bf6600 {
// src: PC_PDB_2019 0x142ad0df0: fUIRaceSexLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0df0 and its atexit
// destructor 0x142bf6600.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorG("fUIRaceSexLightDiffuseColorG:Interface", 0.95f);
}   // namespace f4m_142bf6600

// @f4 0x142bf6640
namespace f4m_142bf6640 {
// src: PC_PDB_2019 0x142ad0e60: fUIRaceSexLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0e60 and its atexit
// destructor 0x142bf6640.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorR("fUIRaceSexLightDiffuseColorR:Interface", 0.98f);
}   // namespace f4m_142bf6640

// @f4 0x142bf6680
namespace f4m_142bf6680 {
// src: PC_PDB_2019 0x142ad0ed0: fUIRaceSexLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0ed0 and its atexit
// destructor 0x142bf6680.
SettingT<INISettingCollection> fUIRaceSexLightDimmerValue("fUIRaceSexLightDimmerValue:Interface", 0.65f);
}   // namespace f4m_142bf6680

// @f4 0x142bf66c0
namespace f4m_142bf66c0 {
// src: PC_PDB_2019 0x142ad0f40: fUIRaceSexLightRadius. One definition, two functions: its dynamic initializer 0x142ad0f40 and its atexit
// destructor 0x142bf66c0.
SettingT<INISettingCollection> fUIRaceSexLightRadius("fUIRaceSexLightRadius:Interface", 1400.0f);
}   // namespace f4m_142bf66c0

// @f4 0x142bf6700
namespace f4m_142bf6700 {
// src: PC_PDB_2019 0x142ad0fb0: fUIRaceSexLightX. One definition, two functions: its dynamic initializer 0x142ad0fb0 and its atexit
// destructor 0x142bf6700.
SettingT<INISettingCollection> fUIRaceSexLightX("fUIRaceSexLightX:Interface", 0.5f);
}   // namespace f4m_142bf6700

// @f4 0x142bf6740
namespace f4m_142bf6740 {
// src: PC_PDB_2019 0x142ad1020: fUIRaceSexLightY. One definition, two functions: its dynamic initializer 0x142ad1020 and its atexit
// destructor 0x142bf6740.
SettingT<INISettingCollection> fUIRaceSexLightY("fUIRaceSexLightY:Interface", 600.0f);
}   // namespace f4m_142bf6740

// @f4 0x142bf6780
namespace f4m_142bf6780 {
// src: PC_PDB_2019 0x142ad1090: fUIRaceSexLightZ. One definition, two functions: its dynamic initializer 0x142ad1090 and its atexit
// destructor 0x142bf6780.
SettingT<INISettingCollection> fUIRaceSexLightZ("fUIRaceSexLightZ:Interface", 60.5f);
}   // namespace f4m_142bf6780

// @f4 0x142bf68f0
namespace f4m_142bf68f0 {
// src: PC_PDB_2019 0x142ad1420: uUISaveBatchLoadInterval. One definition, two functions: its dynamic initializer 0x142ad1420 and its atexit
// destructor 0x142bf68f0.
SettingT<INISettingCollection> uUISaveBatchLoadInterval("uUISaveBatchLoadInterval:Menu", 125u);
}   // namespace f4m_142bf68f0
