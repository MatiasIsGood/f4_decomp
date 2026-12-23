// src/f4staging/f4blk_142a90000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a9d040
namespace f4m_142a9d040 {
// src: PC_PDB_2019 0x142a9d040: bAllowProfileTransfer. One definition, two functions: its dynamic initializer 0x142a9d040 and its atexit
// destructor 0x142bd84d0.
SettingT<INISettingCollection> bAllowProfileTransfer("bAllowProfileTransfer:SaveGame", false);
}   // namespace f4m_142a9d040

// @f4 0x142a9d0a0
namespace f4m_142a9d0a0 {
// src: PC_PDB_2019 0x142a9d0a0: bAllowScriptedAutosave. One definition, two functions: its dynamic initializer 0x142a9d0a0 and its atexit
// destructor 0x142bd8510.
SettingT<INISettingCollection> bAllowScriptedAutosave("bAllowScriptedAutosave:SaveGame", true);
}   // namespace f4m_142a9d0a0

// @f4 0x142a9d100
namespace f4m_142a9d100 {
// src: PC_PDB_2019 0x142a9d100: bAllowScriptedForceSave. One definition, two functions: its dynamic initializer 0x142a9d100 and its atexit
// destructor 0x142bd8550.
SettingT<INISettingCollection> bAllowScriptedForceSave("bAllowScriptedForceSave:SaveGame", true);
}   // namespace f4m_142a9d100

// @f4 0x142a9d160
namespace f4m_142a9d160 {
// src: PC_PDB_2019 0x142a9d160: bAsyncDownload. One definition, two functions: its dynamic initializer 0x142a9d160 and its atexit
// destructor 0x142bd8590.
SettingT<INISettingCollection> bAsyncDownload("bUseAsyncDownload:SaveGame", false);
}   // namespace f4m_142a9d160

// @f4 0x142a9d1c0
namespace f4m_142a9d1c0 {
// src: PC_PDB_2019 0x142a9d1c0: bConvertNonUtilitySaves. One definition, two functions: its dynamic initializer 0x142a9d1c0 and its atexit
// destructor 0x142bd85d0.
SettingT<INISettingCollection> bConvertNonUtilitySaves("bConvertNonUtilitySaves:SaveGame", false);
}   // namespace f4m_142a9d1c0

// @f4 0x142a9d220
namespace f4m_142a9d220 {
// src: PC_PDB_2019 0x142a9d220: bCopyLoadGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d220 and its atexit
// destructor 0x142bd8610.
SettingT<INISettingCollection> bCopyLoadGameToHostOrMemStick("bCopyLoadGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142a9d220

// @f4 0x142a9d280
namespace f4m_142a9d280 {
// src: PC_PDB_2019 0x142a9d280: bCopySaveGameToHostOrMemStick. One definition, two functions: its dynamic initializer 0x142a9d280 and its atexit
// destructor 0x142bd8650.
SettingT<INISettingCollection> bCopySaveGameToHostOrMemStick("bCopySaveGameToHostOrMemStick:SaveGame", false);
}   // namespace f4m_142a9d280

// @f4 0x142a9d2e0
namespace f4m_142a9d2e0 {
// src: PC_PDB_2019 0x142a9d2e0: bDisableAutoSave. One definition, two functions: its dynamic initializer 0x142a9d2e0 and its atexit
// destructor 0x142bd8690.
SettingT<INISettingCollection> bDisableAutoSave("bDisableAutoSave:SaveGame", false);
}   // namespace f4m_142a9d2e0

// @f4 0x142a9d340
namespace f4m_142a9d340 {
// src: PC_PDB_2019 0x142a9d340: bDisplayMissingContentDialogue. One definition, two functions: its dynamic initializer 0x142a9d340 and its atexit
// destructor 0x142bd86d0.
SettingT<INISettingCollection> bDisplayMissingContentDialogue("bDisplayMissingContentDialogue:SaveGame", true);
}   // namespace f4m_142a9d340

// @f4 0x142a9d3a0
namespace f4m_142a9d3a0 {
// src: PC_PDB_2019 0x142a9d3a0: bDownloadOldSaves. One definition, two functions: its dynamic initializer 0x142a9d3a0 and its atexit
// destructor 0x142bd8710.
SettingT<INISettingCollection> bDownloadOldSaves("bDownloadOldSaves:SaveGame", true);
}   // namespace f4m_142a9d3a0

// @f4 0x142a9d5c0
namespace f4m_142a9d5c0 {
// src: PC_PDB_2019 0x142a9d5c0: iAutoSaveCount. One definition, two functions: its dynamic initializer 0x142a9d5c0 and its atexit
// destructor 0x142bd8810.
SettingT<INISettingCollection> iAutoSaveCount("iAutoSaveCount:SaveGame", 3);
}   // namespace f4m_142a9d5c0

// @f4 0x142a9d620
namespace f4m_142a9d620 {
// src: PC_PDB_2019 0x142a9d620: iSaveGameBackupCount. One definition, two functions: its dynamic initializer 0x142a9d620 and its atexit
// destructor 0x142bd8850.
SettingT<INISettingCollection> iSaveGameBackupCount("iSaveGameBackupCount:SaveGame", 1);
}   // namespace f4m_142a9d620

// @f4 0x142a9d6e0
namespace f4m_142a9d6e0 {
// src: PC_PDB_2019 0x142a9d6e0: sSaveGameGameVersionOutdated. One definition, two functions: its dynamic initializer 0x142a9d6e0 and its atexit
// destructor 0x142bd88b0.
SettingT<INISettingCollection> sSaveGameGameVersionOutdated("sSaveGameGameVersionOutdated:SaveGame", "This save game was created on a later version of Fallout 4. Please download any updates.");
}   // namespace f4m_142a9d6e0

// @f4 0x142a9d740
namespace f4m_142a9d740 {
// src: PC_PDB_2019 0x142a9d740: sSaveGameSafeMarkerID. One definition, two functions: its dynamic initializer 0x142a9d740 and its atexit
// destructor 0x142bd88f0.
SettingT<INISettingCollection> sSaveGameSafeMarkerID("sSaveGameSafeMarkerID:SaveGame", "A3701");
}   // namespace f4m_142a9d740

// @f4 0x142a9de70
namespace f4m_142a9de70 {
// src: the msvcp import std::locale::id::id(size_t) (declared by hand; the game calls the exported constructor)
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 value);
            unsigned __int64 _Id;
        };
    };
}

extern std::locale::id DAT_145a73898; // the facet id

// Static initialiser of a facet id (std::locale::id(0)).
void FUN_142a9de70()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142a9de70
