// src/f4staging/f4blk_142b50000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b56030
namespace f4m_142b56030 {
// src: PC_PDB_2019 0x1429a8db0: iEntityBatchRemoveRate. One definition, two functions: its dynamic initializer 0x1429a8db0 and its atexit
// destructor 0x142b56030.
SettingT<INISettingCollection> iEntityBatchRemoveRate("iEntityBatchRemoveRate:HAVOK", 100);
}   // namespace f4m_142b56030

// @f4 0x142b560b0
namespace f4m_142b560b0 {
// src: PC_PDB_2019 0x1429a8e90: iInteriorBufferSize. One definition, two functions: its dynamic initializer 0x1429a8e90 and its atexit
// destructor 0x142b560b0.
SettingT<INISettingCollection> iInteriorBufferSize("uInterior Cell Buffer:General", 3u);
}   // namespace f4m_142b560b0

// @f4 0x142b560f0
namespace f4m_142b560f0 {
// src: PC_PDB_2019 0x1429a8ef0: iLargeIntRefCount. One definition, two functions: its dynamic initializer 0x1429a8ef0 and its atexit
// destructor 0x142b560f0.
SettingT<INISettingCollection> iLargeIntRefCount("iLargeIntRefCount:General", 1000);
}   // namespace f4m_142b560f0

// @f4 0x142b56130
namespace f4m_142b56130 {
// src: PC_PDB_2019 0x1429a8f50: iNumHWThreads. One definition, two functions: its dynamic initializer 0x1429a8f50 and its atexit
// destructor 0x142b56130.
SettingT<INISettingCollection> iNumHWThreads("iNumHWThreads:General", 4);
}   // namespace f4m_142b56130

// @f4 0x142b56180
namespace f4m_142b56180 {
// src: PC_PDB_2019 0x1429a8fb0: sBumpFadeColor. One definition, two functions: its dynamic initializer 0x1429a8fb0 and its atexit
// destructor 0x142b56180.
SettingT<INISettingCollection> sBumpFadeColor("sBumpFadeColor:Weather", "255,255,255,255");
}   // namespace f4m_142b56180

// @f4 0x142b561c0
namespace f4m_142b561c0 {
// src: PC_PDB_2019 0x1429a9010: sEnvReduceColor. One definition, two functions: its dynamic initializer 0x1429a9010 and its atexit
// destructor 0x142b561c0.
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
}   // namespace f4m_142b561c0

// @f4 0x142b56200
namespace f4m_142b56200 {
// src: PC_PDB_2019 0x1429a9070: sFailureMessage. One definition, two functions: its dynamic initializer 0x1429a9070 and its atexit
// destructor 0x142b56200.
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");
}   // namespace f4m_142b56200

// @f4 0x142b56240
namespace f4m_142b56240 {
// src: PC_PDB_2019 0x1429a90d0: sLanguage. One definition, two functions: its dynamic initializer 0x1429a90d0 and its atexit
// destructor 0x142b56240.
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
}   // namespace f4m_142b56240

// @f4 0x142b56280
namespace f4m_142b56280 {
// src: PC_PDB_2019 0x1429a9130: sLerpCloseColor. One definition, two functions: its dynamic initializer 0x1429a9130 and its atexit
// destructor 0x142b56280.
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
}   // namespace f4m_142b56280

// @f4 0x142b562c0
namespace f4m_142b562c0 {
// src: PC_PDB_2019 0x1429a9190: sSysUtil_AutoSaveWarning. One definition, two functions: its dynamic initializer 0x1429a9190 and its atexit
// destructor 0x142b562c0.
SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b562c0

// @f4 0x142b56300
namespace f4m_142b56300 {
// src: PC_PDB_2019 0x1429a91f0: sSysUtil_AwardsConfiguring. One definition, two functions: its dynamic initializer 0x1429a91f0 and its atexit
// destructor 0x142b56300.
SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56300

// @f4 0x142b56340
namespace f4m_142b56340 {
// src: PC_PDB_2019 0x1429a9250: sSysUtil_AwardsInstalling. One definition, two functions: its dynamic initializer 0x1429a9250 and its atexit
// destructor 0x142b56340.
SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56340

// @f4 0x142b56380
namespace f4m_142b56380 {
// src: PC_PDB_2019 0x1429a92b0: sSysUtil_AwardsLoading. One definition, two functions: its dynamic initializer 0x1429a92b0 and its atexit
// destructor 0x142b56380.
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56380

// @f4 0x142b563c0
namespace f4m_142b563c0 {
// src: PC_PDB_2019 0x1429a9310: sSysUtil_AwardsReinstalling. One definition, two functions: its dynamic initializer 0x1429a9310 and its atexit
// destructor 0x142b563c0.
SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b563c0

// @f4 0x142b56400
namespace f4m_142b56400 {
// src: PC_PDB_2019 0x1429a9370: sSysUtil_AwardsUpdating. One definition, two functions: its dynamic initializer 0x1429a9370 and its atexit
// destructor 0x142b56400.
SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56400

// @f4 0x142b56440
namespace f4m_142b56440 {
// src: PC_PDB_2019 0x1429a93d0: sSysUtil_DirtyDisc. One definition, two functions: its dynamic initializer 0x1429a93d0 and its atexit
// destructor 0x142b56440.
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56440

// @f4 0x142b56480
namespace f4m_142b56480 {
// src: PC_PDB_2019 0x1429a9430: sSysUtil_DiscEject. One definition, two functions: its dynamic initializer 0x1429a9430 and its atexit
// destructor 0x142b56480.
SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56480

// @f4 0x142b564c0
namespace f4m_142b564c0 {
// src: PC_PDB_2019 0x1429a9490: sSysUtil_GameContentInstalling. One definition, two functions: its dynamic initializer 0x1429a9490 and its atexit
// destructor 0x142b564c0.
SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b564c0

// @f4 0x142b56500
namespace f4m_142b56500 {
// src: PC_PDB_2019 0x1429a94f0: sSysUtil_GameDataCorrupt. One definition, two functions: its dynamic initializer 0x1429a94f0 and its atexit
// destructor 0x142b56500.
SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56500

// @f4 0x142b56540
namespace f4m_142b56540 {
// src: PC_PDB_2019 0x1429a9550: sSysUtil_GameDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a9550 and its atexit
// destructor 0x142b56540.
SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56540

// @f4 0x142b56580
namespace f4m_142b56580 {
// src: PC_PDB_2019 0x1429a95b0: sSysUtil_NPDRMInstalling. One definition, two functions: its dynamic initializer 0x1429a95b0 and its atexit
// destructor 0x142b56580.
SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56580

// @f4 0x142b565c0
namespace f4m_142b565c0 {
// src: PC_PDB_2019 0x1429a9610: sSysUtil_Retry. One definition, two functions: its dynamic initializer 0x1429a9610 and its atexit
// destructor 0x142b565c0.
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b565c0

// @f4 0x142b56600
namespace f4m_142b56600 {
// src: PC_PDB_2019 0x1429a9670: sSysUtil_SaveDataCreateNew. One definition, two functions: its dynamic initializer 0x1429a9670 and its atexit
// destructor 0x142b56600.
SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56600

// @f4 0x142b56640
namespace f4m_142b56640 {
// src: PC_PDB_2019 0x1429a96d0: sSysUtil_SaveDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a96d0 and its atexit
// destructor 0x142b56640.
SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56640

// @f4 0x142b56680
namespace f4m_142b56680 {
// src: PC_PDB_2019 0x1429a9730: sSysUtil_SaveDataOwnershipWarning. One definition, two functions: its dynamic initializer 0x1429a9730 and its atexit
// destructor 0x142b56680.
SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_142b56680

// @f4 0x142b567b0
namespace f4m_142b567b0 {
// src: PC_PDB_2019 0x1429a9790: uiCellFrameCaptureMinTime. One definition, two functions: its dynamic initializer 0x1429a9790 and its atexit
// destructor 0x142b567b0.
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
}   // namespace f4m_142b567b0

// @f4 0x142b567f0
namespace f4m_142b567f0 {
// src: PC_PDB_2019 0x1429a97f0: uiWaitCellReadyTime. One definition, two functions: its dynamic initializer 0x1429a97f0 and its atexit
// destructor 0x142b567f0.
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
}   // namespace f4m_142b567f0

// @f4 0x142b56a40
namespace f4m_142b56a40 {
// src: PC_PDB_2019 0x1429a9bc0: bDisableDuplicateReferenceCheck_G. One definition, two functions: its dynamic initializer 0x1429a9bc0 and its atexit
// destructor 0x142b56a40.
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);
}   // namespace f4m_142b56a40

// @f4 0x142b56a80
namespace f4m_142b56a80 {
// src: PC_PDB_2019 0x1429a9c20: bFileCheckModelCollision. One definition, two functions: its dynamic initializer 0x1429a9c20 and its atexit
// destructor 0x142b56a80.
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);
}   // namespace f4m_142b56a80

// @f4 0x142b56ac0
namespace f4m_142b56ac0 {
// src: PC_PDB_2019 0x1429a9c80: bFileGoneMessage. One definition, two functions: its dynamic initializer 0x1429a9c80 and its atexit
// destructor 0x142b56ac0.
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);
}   // namespace f4m_142b56ac0

// @f4 0x142b56b00
namespace f4m_142b56b00 {
// src: PC_PDB_2019 0x1429a9ce0: bFileNeededMessage. One definition, two functions: its dynamic initializer 0x1429a9ce0 and its atexit
// destructor 0x142b56b00.
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);
}   // namespace f4m_142b56b00

// @f4 0x142b56b40
namespace f4m_142b56b40 {
// src: PC_PDB_2019 0x1429a9d40: bFileShowIcons. One definition, two functions: its dynamic initializer 0x1429a9d40 and its atexit
// destructor 0x142b56b40.
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);
}   // namespace f4m_142b56b40

// @f4 0x142b56b80
namespace f4m_142b56b80 {
// src: PC_PDB_2019 0x1429a9da0: bFileShowTextures. One definition, two functions: its dynamic initializer 0x1429a9da0 and its atexit
// destructor 0x142b56b80.
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);
}   // namespace f4m_142b56b80

// @f4 0x142b56bc0
namespace f4m_142b56bc0 {
// src: PC_PDB_2019 0x1429a9e00: bFileSkipIconChecks. One definition, two functions: its dynamic initializer 0x1429a9e00 and its atexit
// destructor 0x142b56bc0.
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);
}   // namespace f4m_142b56bc0

// @f4 0x142b56c00
namespace f4m_142b56c00 {
// src: PC_PDB_2019 0x1429a9e60: bFileSkipModelChecks. One definition, two functions: its dynamic initializer 0x1429a9e60 and its atexit
// destructor 0x142b56c00.
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);
}   // namespace f4m_142b56c00

// @f4 0x142b56c40
namespace f4m_142b56c40 {
// src: PC_PDB_2019 0x1429a9ec0: bFileTestLoad. One definition, two functions: its dynamic initializer 0x1429a9ec0 and its atexit
// destructor 0x142b56c40.
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);
}   // namespace f4m_142b56c40

// @f4 0x142b56c80
namespace f4m_142b56c80 {
// src: PC_PDB_2019 0x1429a9f20: bFileUnusedObject. One definition, two functions: its dynamic initializer 0x1429a9f20 and its atexit
// destructor 0x142b56c80.
SettingT<INISettingCollection> bFileUnusedObject("bFileUnusedObject:TestAllCells", false);
}   // namespace f4m_142b56c80

// @f4 0x142b56cc0
namespace f4m_142b56cc0 {
// src: PC_PDB_2019 0x1429a9f80: bKeepPlugin. One definition, two functions: its dynamic initializer 0x1429a9f80 and its atexit
// destructor 0x142b56cc0.
SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);
}   // namespace f4m_142b56cc0

// @f4 0x142b56d00
namespace f4m_142b56d00 {
// src: PC_PDB_2019 0x1429a9fe0: bLoadTheMap. One definition, two functions: its dynamic initializer 0x1429a9fe0 and its atexit
// destructor 0x142b56d00.
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);
}   // namespace f4m_142b56d00

// @f4 0x142b56d80
namespace f4m_142b56d80 {
// src: PC_PDB_2019 0x1429aa140: iUpdateESMVersion. One definition, two functions: its dynamic initializer 0x1429aa140 and its atexit
// destructor 0x142b56d80.
SettingT<GameSettingCollection> iUpdateESMVersion("iUpdateESMVersion", 0);
}   // namespace f4m_142b56d80

// @f4 0x142b56df0
namespace f4m_142b56df0 {
// src: PC_PDB_2019 0x1429aa1d0: sDLCDefaultVoiceSuffix. One definition, two functions: its dynamic initializer 0x1429aa1d0 and its atexit
// destructor 0x142b56df0.
SettingT<INISettingCollection> sDLCDefaultVoiceSuffix("sDLCDefaultVoiceSuffix:Archive", "en");
}   // namespace f4m_142b56df0

// @f4 0x142b56e40
namespace f4m_142b56e40 {
// src: PC_PDB_2019 0x1429aa260: sGMMismatch. One definition, two functions: its dynamic initializer 0x1429aa260 and its atexit
// destructor 0x142b56e40.
SettingT<INISettingCollection> sGMMismatch("sGeneralMasterMismatchWarning:GeneralWarnings", "One or more plugins could not find the correct versions of the master files they depend on. Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\015\n");
}   // namespace f4m_142b56e40

// @f4 0x142b56e80
namespace f4m_142b56e80 {
// src: PC_PDB_2019 0x1429aa2c0: sLocalMasterPath. One definition, two functions: its dynamic initializer 0x1429aa2c0 and its atexit
// destructor 0x142b56e80.
SettingT<INISettingCollection> sLocalMasterPath("sLocalMasterPath:General", "Data\\");
}   // namespace f4m_142b56e80

// @f4 0x142b56ec0
namespace f4m_142b56ec0 {
// src: PC_PDB_2019 0x1429aa320: sLocalSavePath. One definition, two functions: its dynamic initializer 0x1429aa320 and its atexit
// destructor 0x142b56ec0.
SettingT<INISettingCollection> sLocalSavePath("sLocalSavePath:General", "Saves\\");
}   // namespace f4m_142b56ec0

// @f4 0x142b56f00
namespace f4m_142b56f00 {
// src: PC_PDB_2019 0x1429aa380: sMasterMismatch. One definition, two functions: its dynamic initializer 0x1429aa380 and its atexit
// destructor 0x142b56f00.
SettingT<INISettingCollection> sMasterMismatch("sMasterMismatchWarning:GeneralWarnings", "One of the files that \"%s\" is dependent on has changed since the last save.");
}   // namespace f4m_142b56f00

// @f4 0x142b56f40
namespace f4m_142b56f40 {
// src: PC_PDB_2019 0x1429aa3e0: sResourcePrefixList. One definition, two functions: its dynamic initializer 0x1429aa3e0 and its atexit
// destructor 0x142b56f40.
SettingT<INISettingCollection> sResourcePrefixList("sResourcePrefixList:Archive", "TEXTURES\\, MESHES\\, FACEGEN\\, INTERFACE\\ , MUSIC\\, SOUND\\, SCRIPTS\\, MAXHEIGHTS\\, VIS\\, GRASS\\, STRINGS\\, MATERIALS\\, LODSETTINGS\\, MISC\\, SHADERSFX\\, PROGRAMS\\");
}   // namespace f4m_142b56f40

// @f4 0x142b56ff0
namespace f4m_142b56ff0 {
// src: PC_PDB_2019 0x1429aa570: bEnableFileStreamerForESM. One definition, two functions: its dynamic initializer 0x1429aa570 and its atexit
// destructor 0x142b56ff0.
SettingT<INISettingCollection> bEnableFileStreamerForESM("bEnableFileStreamerForESM:General", true);
}   // namespace f4m_142b56ff0
