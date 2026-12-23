// src/f4staging/f4blk_142a80000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8b110
namespace f4m_142a8b110 {
// src: PC_PDB_2019 0x142a8b110: bInvertMovementThumbstick. One definition, two functions: its dynamic initializer 0x142a8b110 and its atexit
// destructor 0x142bd04b0.
SettingT<INISettingCollection> bInvertMovementThumbstick("bInvertMovementThumbstick:Controls", false);
}   // namespace f4m_142a8b110

// @f4 0x142a8b170
namespace f4m_142a8b170 {
// src: PC_PDB_2019 0x142a8b170: bSaveOnPause. One definition, two functions: its dynamic initializer 0x142a8b170 and its atexit
// destructor 0x142bd04f0.
SettingT<INIPrefSettingCollection> bSaveOnPause("bSaveOnPause", true);
}   // namespace f4m_142a8b170

// @f4 0x142a8b1d0
namespace f4m_142a8b1d0 {
// src: PC_PDB_2019 0x142a8b1d0: bSaveOnRest. One definition, two functions: its dynamic initializer 0x142a8b1d0 and its atexit
// destructor 0x142bd0530.
SettingT<INIPrefSettingCollection> bSaveOnRest("bSaveOnRest", true);
}   // namespace f4m_142a8b1d0

// @f4 0x142a8b230
namespace f4m_142a8b230 {
// src: PC_PDB_2019 0x142a8b230: bSaveOnTravel. One definition, two functions: its dynamic initializer 0x142a8b230 and its atexit
// destructor 0x142bd0570.
SettingT<INIPrefSettingCollection> bSaveOnTravel("bSaveOnTravel", true);
}   // namespace f4m_142a8b230

// @f4 0x142a8b290
namespace f4m_142a8b290 {
// src: PC_PDB_2019 0x142a8b290: bSaveOnWait. One definition, two functions: its dynamic initializer 0x142a8b290 and its atexit
// destructor 0x142bd05b0.
SettingT<INIPrefSettingCollection> bSaveOnWait("bSaveOnWait", true);
}   // namespace f4m_142a8b290

// @f4 0x142a8b2f0
namespace f4m_142a8b2f0 {
// src: PC_PDB_2019 0x142a8b2f0: bShowFloatingQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b2f0 and its atexit
// destructor 0x142bd05f0.
SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers("bShowFloatingQuestMarkers:GamePlay", true);
}   // namespace f4m_142a8b2f0

// @f4 0x142a8b350
namespace f4m_142a8b350 {
// src: PC_PDB_2019 0x142a8b350: bShowQuestMarkers. One definition, two functions: its dynamic initializer 0x142a8b350 and its atexit
// destructor 0x142bd0630.
SettingT<INIPrefSettingCollection> bShowQuestMarkers("bShowQuestMarkers:GamePlay", true);
}   // namespace f4m_142a8b350

// @f4 0x142a8bb30
namespace f4m_142a8bb30 {
// src: PC_PDB_2019 0x142a8bb30: fSpecularLODFadeMin. One definition, two functions: its dynamic initializer 0x142a8bb30 and its atexit
// destructor 0x142bd0a70.
SettingT<INISettingCollection> fSpecularLODFadeMin("fSpecularLODFadeMin:LOD", 0.0f);
}   // namespace f4m_142a8bb30

// @f4 0x142a8bf50
namespace f4m_142a8bf50 {
// src: PC_PDB_2019 0x142a8bf50: bLoadVideoAsync. One definition, two functions: its dynamic initializer 0x142a8bf50 and its atexit
// destructor 0x142bd0ca0.
SettingT<INISettingCollection> bLoadVideoAsync("bInstallMenuLoadVideoAsync:General", false);
}   // namespace f4m_142a8bf50

// @f4 0x142a8bff0
namespace f4m_142a8bff0 {
// src: PC_PDB_2019 0x142a8bff0: sStreamInstallVideoPlayList. One definition, two functions: its dynamic initializer 0x142a8bff0 and its atexit
// destructor 0x142bd0ce0.
SettingT<INISettingCollection> sStreamInstallVideoPlayList("sStreamInstallVideoPlayList:General", "STRENGTH.bk2;PERCEPTION.bk2;ENDURANCE.bk2;CHARISMA.bk2;INTELLIGENCE.bk2;AGILITY.bk2;LUCK.bk2");
}   // namespace f4m_142a8bff0
