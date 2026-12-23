// src/f4staging/f4blk_1429a0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429aa140
namespace f4m_1429aa140 {
// src: PC_PDB_2019 0x1429aa140: iUpdateESMVersion. One definition, two functions: its dynamic initializer 0x1429aa140 and its atexit
// destructor 0x142b56d80.
SettingT<GameSettingCollection> iUpdateESMVersion("iUpdateESMVersion", 0);
}   // namespace f4m_1429aa140

// @f4 0x1429aa1d0
namespace f4m_1429aa1d0 {
// src: PC_PDB_2019 0x1429aa1d0: sDLCDefaultVoiceSuffix. One definition, two functions: its dynamic initializer 0x1429aa1d0 and its atexit
// destructor 0x142b56df0.
SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");
}   // namespace f4m_1429aa1d0

// @f4 0x1429aa260
namespace f4m_1429aa260 {
// src: PC_PDB_2019 0x1429aa260: sGMMismatch. One definition, two functions: its dynamic initializer 0x1429aa260 and its atexit
// destructor 0x142b56e40.
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\015\n");
}   // namespace f4m_1429aa260

// @f4 0x1429aa2c0
namespace f4m_1429aa2c0 {
// src: PC_PDB_2019 0x1429aa2c0: sLocalMasterPath. One definition, two functions: its dynamic initializer 0x1429aa2c0 and its atexit
// destructor 0x142b56e80.
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
}   // namespace f4m_1429aa2c0

// @f4 0x1429aa320
namespace f4m_1429aa320 {
// src: PC_PDB_2019 0x1429aa320: sLocalSavePath. One definition, two functions: its dynamic initializer 0x1429aa320 and its atexit
// destructor 0x142b56ec0.
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
}   // namespace f4m_1429aa320

// @f4 0x1429aa380
namespace f4m_1429aa380 {
// src: PC_PDB_2019 0x1429aa380: sMasterMismatch. One definition, two functions: its dynamic initializer 0x1429aa380 and its atexit
// destructor 0x142b56f00.
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");
}   // namespace f4m_1429aa380

// @f4 0x1429aa3e0
namespace f4m_1429aa3e0 {
// src: PC_PDB_2019 0x1429aa3e0: sResourcePrefixList. One definition, two functions: its dynamic initializer 0x1429aa3e0 and its atexit
// destructor 0x142b56f40.
SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive", "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");
}   // namespace f4m_1429aa3e0

// @f4 0x1429aa570
namespace f4m_1429aa570 {
// src: PC_PDB_2019 0x1429aa570: bEnableFileStreamerForESM. One definition, two functions: its dynamic initializer 0x1429aa570 and its atexit
// destructor 0x142b56ff0.
SettingT<INISettingCollection> bEnableFileStreamerForESM("bEnableFileStreamerForESM:General", true);
}   // namespace f4m_1429aa570

// @f4 0x1429aa5d0
namespace f4m_1429aa5d0 {
// src: PC_PDB_2019 0x1429aa5d0: fMasterFilePreLoadMB. One definition, two functions: its dynamic initializer 0x1429aa5d0 and its atexit
// destructor 0x142b57030.
SettingT<INISettingCollection> fMasterFilePreLoadMB("fMasterFilePreLoadMB:General", 40.0f);
}   // namespace f4m_1429aa5d0

// @f4 0x1429aa640
namespace f4m_1429aa640 {
// src: PC_PDB_2019 0x1429aa640: iESMFileStreamerPriority. One definition, two functions: its dynamic initializer 0x1429aa640 and its atexit
// destructor 0x142b57070.
SettingT<INISettingCollection> iESMFileStreamerPriority("iESMFileStreamerPriority:General", 1);
}   // namespace f4m_1429aa640

// @f4 0x1429aafe0
namespace f4m_1429aafe0 {
// src: PC_PDB_2019 0x1429aafe0: bAnimateDoorPhysics. One definition, two functions: its dynamic initializer 0x1429aafe0 and its atexit
// destructor 0x142b574c0.
SettingT<INISettingCollection> bAnimateDoorPhysics("bAnimateDoorPhysics:General", false);
}   // namespace f4m_1429aafe0
