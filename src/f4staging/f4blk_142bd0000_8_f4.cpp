// src/f4staging/f4blk_142bd0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd8260
namespace f4m_142bd8260 {
// src: PC_PDB_2019 0x142a9cb20: sSaveGameFaceScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb20 and its atexit
// destructor 0x142bd8260.
SettingT<INISettingCollection> sSaveGameFaceScreenshotName("sSaveGameFaceScreenshotName", "BGSSaveLoadHeader_FaceScreenshot");
}   // namespace f4m_142bd8260

// @f4 0x142bd82a0
namespace f4m_142bd82a0 {
// src: PC_PDB_2019 0x142a9cb80: sSaveGameScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb80 and its atexit
// destructor 0x142bd82a0.
SettingT<INISettingCollection> sSaveGameScreenshotName("sSaveGameScreenshotName", "BGSSaveLoadHeader_Screenshot");
}   // namespace f4m_142bd82a0

// @f4 0x142bd82e0
namespace f4m_142bd82e0 {
// src: PC_PDB_2019 0x142a9cc40: bUseSaveGameHistory. One definition, two functions: its dynamic initializer 0x142a9cc40 and its atexit
// destructor 0x142bd82e0.
SettingT<INISettingCollection> bUseSaveGameHistory("bUseSaveGameHistory:SaveGame", false);
}   // namespace f4m_142bd82e0

// @f4 0x142bd84d0
namespace f4m_142bd84d0 {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace f4m_142bd84d0

// @f4 0x142bd8510
namespace f4m_142bd8510 {
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
}   // namespace f4m_142bd8510

// @f4 0x142bd8550
namespace f4m_142bd8550 {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace f4m_142bd8550

// @f4 0x142bd8590
namespace f4m_142bd8590 {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace f4m_142bd8590

// @f4 0x142bd85d0
namespace f4m_142bd85d0 {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace f4m_142bd85d0

// @f4 0x142bd8610
namespace f4m_142bd8610 {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142bd8610

// @f4 0x142bd8650
namespace f4m_142bd8650 {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142bd8650

// @f4 0x142bd8690
namespace f4m_142bd8690 {
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
}   // namespace f4m_142bd8690

// @f4 0x142bd86d0
namespace f4m_142bd86d0 {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace f4m_142bd86d0

// @f4 0x142bd8710
namespace f4m_142bd8710 {
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
}   // namespace f4m_142bd8710

// @f4 0x142bd8790
namespace f4m_142bd8790 {
// src: PC_PDB_2019 0x142a9d460: fAutosaveEveryXMins. One definition, two functions: its dynamic initializer 0x142a9d460 and its atexit
// destructor 0x142bd8790.
SettingT<INIPrefSettingCollection> fAutosaveEveryXMins("fAutosaveEveryXMins:SaveGame", 10.0f);
}   // namespace f4m_142bd8790

// @f4 0x142bd87d0
namespace f4m_142bd87d0 {
// src: PC_PDB_2019 0x142a9d510: fSaveGameFadeInDuration. One definition, two functions: its dynamic initializer 0x142a9d510 and its atexit
// destructor 0x142bd87d0.
SettingT<INISettingCollection> fSaveGameFadeInDuration("fSaveGameFadeInDuration:SaveGame", -1.0f);
}   // namespace f4m_142bd87d0

// @f4 0x142bd8810
namespace f4m_142bd8810 {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace f4m_142bd8810

// @f4 0x142bd8850
namespace f4m_142bd8850 {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace f4m_142bd8850

// @f4 0x142bd88b0
namespace f4m_142bd88b0 {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace f4m_142bd88b0

// @f4 0x142bd88f0
namespace f4m_142bd88f0 {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace f4m_142bd88f0
