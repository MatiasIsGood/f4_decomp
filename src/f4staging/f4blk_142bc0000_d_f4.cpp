// src/f4staging/f4blk_142bc0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bcd010
namespace f4m_142bcd010 {
// src: PC_PDB_2019 0x142a856e0: sFaceRegionMaskMale. One definition, two functions: its dynamic initializer 0x142a856e0 and its atexit
// destructor 0x142bcd010.
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
}   // namespace f4m_142bcd010

// @f4 0x142bcd090
namespace f4m_142bcd090 {
// src: PC_PDB_2019 0x142a85800: uMaxLooksMenuFaceUpdateRate. One definition, two functions: its dynamic initializer 0x142a85800 and its atexit
// destructor 0x142bcd090.
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
}   // namespace f4m_142bcd090

// @f4 0x142bcd550
namespace f4m_142bcd550 {
// src: PC_PDB_2019 0x142a85b40: fSteamPollDuration. One definition, two functions: its dynamic initializer 0x142a85b40 and its atexit
// destructor 0x142bcd550.
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);
}   // namespace f4m_142bcd550

// @f4 0x142bcd590
namespace f4m_142bcd590 {
// src: PC_PDB_2019 0x142a85bb0: fSteamPollInterval. One definition, two functions: its dynamic initializer 0x142a85bb0 and its atexit
// destructor 0x142bcd590.
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
}   // namespace f4m_142bcd590

// @f4 0x142bcd5d0
namespace f4m_142bcd5d0 {
// src: PC_PDB_2019 0x142a85c60: sCClubCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a85c60 and its atexit
// destructor 0x142bcd5d0.
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
}   // namespace f4m_142bcd5d0

// @f4 0x142bcd610
namespace f4m_142bcd610 {
// src: PC_PDB_2019 0x142a85cc0: sCClubFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a85cc0 and its atexit
// destructor 0x142bcd610.
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
}   // namespace f4m_142bcd610

// @f4 0x142bcd650
namespace f4m_142bcd650 {
// src: PC_PDB_2019 0x142a85d20: sCClubOKSoundFile. One definition, two functions: its dynamic initializer 0x142a85d20 and its atexit
// destructor 0x142bcd650.
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
}   // namespace f4m_142bcd650

// @f4 0x142bcd690
namespace f4m_142bcd690 {
// src: PC_PDB_2019 0x142a85d80: sCClubPopupSoundFile. One definition, two functions: its dynamic initializer 0x142a85d80 and its atexit
// destructor 0x142bcd690.
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
}   // namespace f4m_142bcd690

// @f4 0x142bcd6d0
namespace f4m_142bcd6d0 {
// src: PC_PDB_2019 0x142a85de0: sCClubPurchaseSoundFile. One definition, two functions: its dynamic initializer 0x142a85de0 and its atexit
// destructor 0x142bcd6d0.
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");
}   // namespace f4m_142bcd6d0

// @f4 0x142bcd710
namespace f4m_142bcd710 {
// src: PC_PDB_2019 0x142a85e40: sCClubTabLeftSoundFile. One definition, two functions: its dynamic initializer 0x142a85e40 and its atexit
// destructor 0x142bcd710.
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
}   // namespace f4m_142bcd710

// @f4 0x142bcd750
namespace f4m_142bcd750 {
// src: PC_PDB_2019 0x142a85ea0: sCClubTabRightSoundFile. One definition, two functions: its dynamic initializer 0x142a85ea0 and its atexit
// destructor 0x142bcd750.
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
}   // namespace f4m_142bcd750

// @f4 0x142bcd790
namespace f4m_142bcd790 {
// src: PC_PDB_2019 0x142a85f00: sCreationsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a85f00 and its atexit
// destructor 0x142bcd790.
SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
}   // namespace f4m_142bcd790

// @f4 0x142bcd7d0
namespace f4m_142bcd7d0 {
// src: PC_PDB_2019 0x142a85f60: sCreationsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a85f60 and its atexit
// destructor 0x142bcd7d0.
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142bcd7d0

// @f4 0x142bcdf30
namespace f4m_142bcdf30 {
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);
}   // namespace f4m_142bcdf30

// @f4 0x142bcdf70
namespace f4m_142bcdf70 {
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
}   // namespace f4m_142bcdf70

// @f4 0x142bcdfb0
namespace f4m_142bcdfb0 {
// src: PC_PDB_2019 0x142a86380: fEULATimeOutSeconds. One definition, two functions: its dynamic initializer 0x142a86380 and its atexit
// destructor 0x142bcdfb0.
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);
}   // namespace f4m_142bcdfb0

// @f4 0x142bcdff0
namespace f4m_142bcdff0 {
// src: PC_PDB_2019 0x142a863f0: fModLimitVisibilityThreshold. One definition, two functions: its dynamic initializer 0x142a863f0 and its atexit
// destructor 0x142bcdff0.
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);
}   // namespace f4m_142bcdff0
