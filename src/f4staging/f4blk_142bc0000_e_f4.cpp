// src/f4staging/f4blk_142bc0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bce030
namespace f4m_142bce030 {
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
}   // namespace f4m_142bce030

// @f4 0x142bce070
namespace f4m_142bce070 {
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
}   // namespace f4m_142bce070

// @f4 0x142bce0b0
namespace f4m_142bce0b0 {
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142bce0b0

// @f4 0x142bce2d0
namespace f4m_142bce2d0 {
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
}   // namespace f4m_142bce2d0

// @f4 0x142bce310
namespace f4m_142bce310 {
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
}   // namespace f4m_142bce310

// @f4 0x142bce4b0
namespace f4m_142bce4b0 {
// src: PC_PDB_2019 0x142a86a20: bSaveGameOnQuitToMainMenu. One definition, two functions: its dynamic initializer 0x142a86a20 and its atexit
// destructor 0x142bce4b0.
SettingT<INISettingCollection> bSaveGameOnQuitToMainMenu("bSaveGameOnQuitToMainMenu:General", true);
}   // namespace f4m_142bce4b0

// @f4 0x142bce4f0
namespace f4m_142bce4f0 {
// src: PC_PDB_2019 0x142a86aa0: fLoadGameFadeSecs. One definition, two functions: its dynamic initializer 0x142a86aa0 and its atexit
// destructor 0x142bce4f0.
SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
}   // namespace f4m_142bce4f0

// @f4 0x142bcea30
namespace f4m_142bcea30 {
// src: PC_PDB_2019 0x142a87260: fLocalCompanionMapLoadedAreaRadius. One definition, two functions: its dynamic initializer 0x142a87260 and its atexit
// destructor 0x142bcea30.
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius("fLocalCompanionMapLoadedAreaRadius:MapMenu", 4096.0f);
}   // namespace f4m_142bcea30

// @f4 0x142bcea70
namespace f4m_142bcea70 {
// src: PC_PDB_2019 0x142a872d0: fLocalCompanionMapLoadedAreaRadius_Interior. One definition, two functions: its dynamic initializer 0x142a872d0 and its atexit
// destructor 0x142bcea70.
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius_Interior("fLocalCompanionMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142bcea70

// @f4 0x142bceab0
namespace f4m_142bceab0 {
// src: PC_PDB_2019 0x142a87340: fLocalCompanionMapMinFrustumWidth_G. One definition, two functions: its dynamic initializer 0x142a87340 and its atexit
// destructor 0x142bceab0.
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_G("fLocalCompanionMapMinFrustumWidth:MapMenu", 4096.0f);
}   // namespace f4m_142bceab0

// @f4 0x142bceaf0
namespace f4m_142bceaf0 {
// src: PC_PDB_2019 0x142a873b0: fLocalCompanionMapMinFrustumWidth_Interior_G. One definition, two functions: its dynamic initializer 0x142a873b0 and its atexit
// destructor 0x142bceaf0.
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_Interior_G("fLocalCompanionMapMinFrustumWidth_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142bceaf0

// @f4 0x142bceb30
namespace f4m_142bceb30 {
// src: PC_PDB_2019 0x142a87420: fLocalCompanionMapRatio. One definition, two functions: its dynamic initializer 0x142a87420 and its atexit
// destructor 0x142bceb30.
SettingT<INISettingCollection> fLocalCompanionMapRatio("fLocalCompanionMapRatio:MapMenu", 0.63f);
}   // namespace f4m_142bceb30

// @f4 0x142bceb70
namespace f4m_142bceb70 {
// src: PC_PDB_2019 0x142a87490: fLocalMapLoadedAreaRadius. One definition, two functions: its dynamic initializer 0x142a87490 and its atexit
// destructor 0x142bceb70.
SettingT<INISettingCollection> fLocalMapLoadedAreaRadius("fLocalMapLoadedAreaRadius:MapMenu", 4096.0f);
}   // namespace f4m_142bceb70

// @f4 0x142bcebb0
namespace f4m_142bcebb0 {
// src: PC_PDB_2019 0x142a87500: fLocalMapLoadedAreaRadius_Interior. One definition, two functions: its dynamic initializer 0x142a87500 and its atexit
// destructor 0x142bcebb0.
SettingT<INISettingCollection> fLocalMapLoadedAreaRadius_Interior("fLocalMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142bcebb0

// @f4 0x142bcebf0
namespace f4m_142bcebf0 {
// src: PC_PDB_2019 0x142a87570: fLocalMapMinFrustumWidth_G. One definition, two functions: its dynamic initializer 0x142a87570 and its atexit
// destructor 0x142bcebf0.
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_G("fLocalMapMinFrustumWidth:MapMenu", 4096.0f);
}   // namespace f4m_142bcebf0

// @f4 0x142bcec30
namespace f4m_142bcec30 {
// src: PC_PDB_2019 0x142a875e0: fLocalMapMinFrustumWidth_Interior_G. One definition, two functions: its dynamic initializer 0x142a875e0 and its atexit
// destructor 0x142bcec30.
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_Interior_G("fLocalMapMinFrustumWidth_Interior:MapMenu", 4096.0f);
}   // namespace f4m_142bcec30

// @f4 0x142bcec70
namespace f4m_142bcec70 {
// src: PC_PDB_2019 0x142a87650: fMapMoveSpeedMult_G. One definition, two functions: its dynamic initializer 0x142a87650 and its atexit
// destructor 0x142bcec70.
SettingT<INISettingCollection> fMapMoveSpeedMult_G("fMapMoveSpeedMult_G:MapMenu", 65.0f);
}   // namespace f4m_142bcec70

// @f4 0x142bcecc0
namespace f4m_142bcecc0 {
// src: PC_PDB_2019 0x142a87720: uiLocalMapRenderDelay. One definition, two functions: its dynamic initializer 0x142a87720 and its atexit
// destructor 0x142bcecc0.
SettingT<INISettingCollection> uiLocalMapRenderDelay("uiLocalMapRenderDelay:MapMenu", 4u);
}   // namespace f4m_142bcecc0
