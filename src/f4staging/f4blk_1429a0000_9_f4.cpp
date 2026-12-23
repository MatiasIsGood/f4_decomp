// src/f4staging/f4blk_1429a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429a9010
namespace f4m_1429a9010 {
// src: PC_PDB_2019 0x1429a9010: sEnvReduceColor. One definition, two functions: its dynamic initializer 0x1429a9010 and its atexit
// destructor 0x142b561c0.
SettingT<INISettingCollection> sEnvReduceColor("sEnvReduceColor:Weather", "255,255,255,255");
}   // namespace f4m_1429a9010

// @f4 0x1429a9070
namespace f4m_1429a9070 {
// src: PC_PDB_2019 0x1429a9070: sFailureMessage. One definition, two functions: its dynamic initializer 0x1429a9070 and its atexit
// destructor 0x142b56200.
SettingT<INISettingCollection> sFailureMessage("sFailureMessage:LANGUAGE", "Something is broken");
}   // namespace f4m_1429a9070

// @f4 0x1429a90d0
namespace f4m_1429a90d0 {
// src: PC_PDB_2019 0x1429a90d0: sLanguage. One definition, two functions: its dynamic initializer 0x1429a90d0 and its atexit
// destructor 0x142b56240.
SettingT<INISettingCollection> sLanguage("sLanguage:General", "en");
}   // namespace f4m_1429a90d0

// @f4 0x1429a9130
namespace f4m_1429a9130 {
// src: PC_PDB_2019 0x1429a9130: sLerpCloseColor. One definition, two functions: its dynamic initializer 0x1429a9130 and its atexit
// destructor 0x142b56280.
SettingT<INISettingCollection> sLerpCloseColor("sLerpCloseColor:Weather", "255,255,255,255");
}   // namespace f4m_1429a9130

// @f4 0x1429a9190
namespace f4m_1429a9190 {
// src: PC_PDB_2019 0x1429a9190: sSysUtil_AutoSaveWarning. One definition, two functions: its dynamic initializer 0x1429a9190 and its atexit
// destructor 0x142b562c0.
SettingT<INISettingCollection> sSysUtil_AutoSaveWarning("sSysUtil_AutoSaveWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9190

// @f4 0x1429a91f0
namespace f4m_1429a91f0 {
// src: PC_PDB_2019 0x1429a91f0: sSysUtil_AwardsConfiguring. One definition, two functions: its dynamic initializer 0x1429a91f0 and its atexit
// destructor 0x142b56300.
SettingT<INISettingCollection> sSysUtil_AwardsConfiguring("sSysUtil_AwardsConfiguring:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a91f0

// @f4 0x1429a9250
namespace f4m_1429a9250 {
// src: PC_PDB_2019 0x1429a9250: sSysUtil_AwardsInstalling. One definition, two functions: its dynamic initializer 0x1429a9250 and its atexit
// destructor 0x142b56340.
SettingT<INISettingCollection> sSysUtil_AwardsInstalling("sSysUtil_AwardsInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9250

// @f4 0x1429a92b0
namespace f4m_1429a92b0 {
// src: PC_PDB_2019 0x1429a92b0: sSysUtil_AwardsLoading. One definition, two functions: its dynamic initializer 0x1429a92b0 and its atexit
// destructor 0x142b56380.
SettingT<INISettingCollection> sSysUtil_AwardsLoading("sSysUtil_AwardsLoading:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a92b0

// @f4 0x1429a9310
namespace f4m_1429a9310 {
// src: PC_PDB_2019 0x1429a9310: sSysUtil_AwardsReinstalling. One definition, two functions: its dynamic initializer 0x1429a9310 and its atexit
// destructor 0x142b563c0.
SettingT<INISettingCollection> sSysUtil_AwardsReinstalling("sSysUtil_AwardsReinstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9310

// @f4 0x1429a9370
namespace f4m_1429a9370 {
// src: PC_PDB_2019 0x1429a9370: sSysUtil_AwardsUpdating. One definition, two functions: its dynamic initializer 0x1429a9370 and its atexit
// destructor 0x142b56400.
SettingT<INISettingCollection> sSysUtil_AwardsUpdating("sSysUtil_AwardsUpdating:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9370

// @f4 0x1429a93d0
namespace f4m_1429a93d0 {
// src: PC_PDB_2019 0x1429a93d0: sSysUtil_DirtyDisc. One definition, two functions: its dynamic initializer 0x1429a93d0 and its atexit
// destructor 0x142b56440.
SettingT<INISettingCollection> sSysUtil_DirtyDisc("sSysUtil_DirtyDisc:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a93d0

// @f4 0x1429a9430
namespace f4m_1429a9430 {
// src: PC_PDB_2019 0x1429a9430: sSysUtil_DiscEject. One definition, two functions: its dynamic initializer 0x1429a9430 and its atexit
// destructor 0x142b56480.
SettingT<INISettingCollection> sSysUtil_DiscEject("sSysUtil_DiscEject:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9430

// @f4 0x1429a9490
namespace f4m_1429a9490 {
// src: PC_PDB_2019 0x1429a9490: sSysUtil_GameContentInstalling. One definition, two functions: its dynamic initializer 0x1429a9490 and its atexit
// destructor 0x142b564c0.
SettingT<INISettingCollection> sSysUtil_GameContentInstalling("sSysUtil_GameContentInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9490

// @f4 0x1429a94f0
namespace f4m_1429a94f0 {
// src: PC_PDB_2019 0x1429a94f0: sSysUtil_GameDataCorrupt. One definition, two functions: its dynamic initializer 0x1429a94f0 and its atexit
// destructor 0x142b56500.
SettingT<INISettingCollection> sSysUtil_GameDataCorrupt("sSysUtil_GameDataCorrupt:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a94f0

// @f4 0x1429a9550
namespace f4m_1429a9550 {
// src: PC_PDB_2019 0x1429a9550: sSysUtil_GameDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a9550 and its atexit
// destructor 0x142b56540.
SettingT<INISettingCollection> sSysUtil_GameDataInsufficientSpace("sSysUtil_GameDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9550

// @f4 0x1429a95b0
namespace f4m_1429a95b0 {
// src: PC_PDB_2019 0x1429a95b0: sSysUtil_NPDRMInstalling. One definition, two functions: its dynamic initializer 0x1429a95b0 and its atexit
// destructor 0x142b56580.
SettingT<INISettingCollection> sSysUtil_NPDRMInstalling("sSysUtil_NPDRMInstalling:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a95b0

// @f4 0x1429a9610
namespace f4m_1429a9610 {
// src: PC_PDB_2019 0x1429a9610: sSysUtil_Retry. One definition, two functions: its dynamic initializer 0x1429a9610 and its atexit
// destructor 0x142b565c0.
SettingT<INISettingCollection> sSysUtil_Retry("sSysUtil_Retry:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9610

// @f4 0x1429a9670
namespace f4m_1429a9670 {
// src: PC_PDB_2019 0x1429a9670: sSysUtil_SaveDataCreateNew. One definition, two functions: its dynamic initializer 0x1429a9670 and its atexit
// destructor 0x142b56600.
SettingT<INISettingCollection> sSysUtil_SaveDataCreateNew("sSysUtil_SaveDataCreateNew:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9670

// @f4 0x1429a96d0
namespace f4m_1429a96d0 {
// src: PC_PDB_2019 0x1429a96d0: sSysUtil_SaveDataInsufficientSpace. One definition, two functions: its dynamic initializer 0x1429a96d0 and its atexit
// destructor 0x142b56640.
SettingT<INISettingCollection> sSysUtil_SaveDataInsufficientSpace("sSysUtil_SaveDataInsufficientSpace:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a96d0

// @f4 0x1429a9730
namespace f4m_1429a9730 {
// src: PC_PDB_2019 0x1429a9730: sSysUtil_SaveDataOwnershipWarning. One definition, two functions: its dynamic initializer 0x1429a9730 and its atexit
// destructor 0x142b56680.
SettingT<INISettingCollection> sSysUtil_SaveDataOwnershipWarning("sSysUtil_SaveDataOwnershipWarning:LANGUAGE", "No Default string.  Must be loaded from INIFile");
}   // namespace f4m_1429a9730

// @f4 0x1429a9790
namespace f4m_1429a9790 {
// src: PC_PDB_2019 0x1429a9790: uiCellFrameCaptureMinTime. One definition, two functions: its dynamic initializer 0x1429a9790 and its atexit
// destructor 0x142b567b0.
SettingT<INISettingCollection> uiCellFrameCaptureMinTime("uiCellFrameCaptureMinTime:General", 25000u);
}   // namespace f4m_1429a9790

// @f4 0x1429a97f0
namespace f4m_1429a97f0 {
// src: PC_PDB_2019 0x1429a97f0: uiWaitCellReadyTime. One definition, two functions: its dynamic initializer 0x1429a97f0 and its atexit
// destructor 0x142b567f0.
SettingT<INISettingCollection> uiWaitCellReadyTime("uiWaitCellReadyTime:General", 5000u);
}   // namespace f4m_1429a97f0

// @f4 0x1429a9bc0
namespace f4m_1429a9bc0 {
// src: PC_PDB_2019 0x1429a9bc0: bDisableDuplicateReferenceCheck_G. One definition, two functions: its dynamic initializer 0x1429a9bc0 and its atexit
// destructor 0x142b56a40.
SettingT<INISettingCollection> bDisableDuplicateReferenceCheck_G("bDisableDuplicateReferenceCheck:General", true);
}   // namespace f4m_1429a9bc0

// @f4 0x1429a9c20
namespace f4m_1429a9c20 {
// src: PC_PDB_2019 0x1429a9c20: bFileCheckModelCollision. One definition, two functions: its dynamic initializer 0x1429a9c20 and its atexit
// destructor 0x142b56a80.
SettingT<INISettingCollection> bFileCheckModelCollision("bFileCheckModelCollision:TestAllCells", false);
}   // namespace f4m_1429a9c20

// @f4 0x1429a9c80
namespace f4m_1429a9c80 {
// src: PC_PDB_2019 0x1429a9c80: bFileGoneMessage. One definition, two functions: its dynamic initializer 0x1429a9c80 and its atexit
// destructor 0x142b56ac0.
SettingT<INISettingCollection> bFileGoneMessage("bFileGoneMessage:TestAllCells", true);
}   // namespace f4m_1429a9c80

// @f4 0x1429a9ce0
namespace f4m_1429a9ce0 {
// src: PC_PDB_2019 0x1429a9ce0: bFileNeededMessage. One definition, two functions: its dynamic initializer 0x1429a9ce0 and its atexit
// destructor 0x142b56b00.
SettingT<INISettingCollection> bFileNeededMessage("bFileNeededMessage:TestAllCells", true);
}   // namespace f4m_1429a9ce0

// @f4 0x1429a9d40
namespace f4m_1429a9d40 {
// src: PC_PDB_2019 0x1429a9d40: bFileShowIcons. One definition, two functions: its dynamic initializer 0x1429a9d40 and its atexit
// destructor 0x142b56b40.
SettingT<INISettingCollection> bFileShowIcons("bFileShowIcons:TestAllCells", true);
}   // namespace f4m_1429a9d40

// @f4 0x1429a9da0
namespace f4m_1429a9da0 {
// src: PC_PDB_2019 0x1429a9da0: bFileShowTextures. One definition, two functions: its dynamic initializer 0x1429a9da0 and its atexit
// destructor 0x142b56b80.
SettingT<INISettingCollection> bFileShowTextures("bFileShowTextures:TestAllCells", true);
}   // namespace f4m_1429a9da0

// @f4 0x1429a9e00
namespace f4m_1429a9e00 {
// src: PC_PDB_2019 0x1429a9e00: bFileSkipIconChecks. One definition, two functions: its dynamic initializer 0x1429a9e00 and its atexit
// destructor 0x142b56bc0.
SettingT<INISettingCollection> bFileSkipIconChecks("bFileSkipIconChecks:TestAllCells", false);
}   // namespace f4m_1429a9e00

// @f4 0x1429a9e60
namespace f4m_1429a9e60 {
// src: PC_PDB_2019 0x1429a9e60: bFileSkipModelChecks. One definition, two functions: its dynamic initializer 0x1429a9e60 and its atexit
// destructor 0x142b56c00.
SettingT<INISettingCollection> bFileSkipModelChecks("bFileSkipModelChecks:TestAllCells", false);
}   // namespace f4m_1429a9e60

// @f4 0x1429a9ec0
namespace f4m_1429a9ec0 {
// src: PC_PDB_2019 0x1429a9ec0: bFileTestLoad. One definition, two functions: its dynamic initializer 0x1429a9ec0 and its atexit
// destructor 0x142b56c40.
SettingT<INISettingCollection> bFileTestLoad("bFileTestLoad:TestAllCells", false);
}   // namespace f4m_1429a9ec0

// @f4 0x1429a9f20
namespace f4m_1429a9f20 {
// src: PC_PDB_2019 0x1429a9f20: bFileUnusedObject. One definition, two functions: its dynamic initializer 0x1429a9f20 and its atexit
// destructor 0x142b56c80.
SettingT<INISettingCollection> bFileUnusedObject("bFileUnusedObject:TestAllCells", false);
}   // namespace f4m_1429a9f20

// @f4 0x1429a9f80
namespace f4m_1429a9f80 {
// src: PC_PDB_2019 0x1429a9f80: bKeepPlugin. One definition, two functions: its dynamic initializer 0x1429a9f80 and its atexit
// destructor 0x142b56cc0.
SettingT<INISettingCollection> bKeepPlugin("bKeepPluginWhenMerging:General", false);
}   // namespace f4m_1429a9f80

// @f4 0x1429a9fe0
namespace f4m_1429a9fe0 {
// src: PC_PDB_2019 0x1429a9fe0: bLoadTheMap. One definition, two functions: its dynamic initializer 0x1429a9fe0 and its atexit
// destructor 0x142b56d00.
SettingT<INISettingCollection> bLoadTheMap("bCreate Maps Enable:General", false);
}   // namespace f4m_1429a9fe0
