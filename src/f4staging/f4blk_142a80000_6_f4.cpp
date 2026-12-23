// src/f4staging/f4blk_142a80000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a862c0
namespace f4m_142a862c0 {
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);
}   // namespace f4m_142a862c0

// @f4 0x142a86320
namespace f4m_142a86320 {
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
}   // namespace f4m_142a86320

// @f4 0x142a86460
namespace f4m_142a86460 {
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
}   // namespace f4m_142a86460

// @f4 0x142a864c0
namespace f4m_142a864c0 {
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
}   // namespace f4m_142a864c0

// @f4 0x142a86520
namespace f4m_142a86520 {
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142a86520

// @f4 0x142a865d0
namespace f4m_142a865d0 {
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
}   // namespace f4m_142a865d0

// @f4 0x142a86630
namespace f4m_142a86630 {
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
}   // namespace f4m_142a86630

// @f4 0x142a86a20
namespace f4m_142a86a20 {
// src: PC_PDB_2019 0x142a86a20: bSaveGameOnQuitToMainMenu. One definition, two functions: its dynamic initializer 0x142a86a20 and its atexit
// destructor 0x142bce4b0.
SettingT<INISettingCollection> bSaveGameOnQuitToMainMenu("bSaveGameOnQuitToMainMenu:General", true);
}   // namespace f4m_142a86a20
