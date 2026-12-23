// src/f4staging/f4blk_142a80000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a853a0
namespace f4m_142a853a0 {
// src: PC_PDB_2019 0x142a853a0: fLooksMenuHeadTrackYawMax. One definition, two functions: its dynamic initializer 0x142a853a0 and its atexit
// destructor 0x142bcceb0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMax("fLooksMenuHeadTrackYawMax:Interface", 60.0f);
}   // namespace f4m_142a853a0

// @f4 0x142a85410
namespace f4m_142a85410 {
// src: PC_PDB_2019 0x142a85410: fLooksMenuHeadTrackYawMin. One definition, two functions: its dynamic initializer 0x142a85410 and its atexit
// destructor 0x142bccef0.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawMin("fLooksMenuHeadTrackYawMin:Interface", -60.0f);
}   // namespace f4m_142a85410

// @f4 0x142a85480
namespace f4m_142a85480 {
// src: PC_PDB_2019 0x142a85480: fLooksMenuHeadTrackYawScale. One definition, two functions: its dynamic initializer 0x142a85480 and its atexit
// destructor 0x142bccf30.
SettingT<INISettingCollection> fLooksMenuHeadTrackYawScale("fLooksMenuHeadTrackYawScale:Interface", 70.0f);
}   // namespace f4m_142a85480

// @f4 0x142a85680
namespace f4m_142a85680 {
// src: PC_PDB_2019 0x142a85680: sFaceRegionMaskFemale. One definition, two functions: its dynamic initializer 0x142a85680 and its atexit
// destructor 0x142bccfd0.
SettingT<GameSettingCollection> sFaceRegionMaskFemale("sFaceRegionMaskFemale", "Interface\\CharacterGen\\FemaleHeadMask.dds");
}   // namespace f4m_142a85680

// @f4 0x142a856e0
namespace f4m_142a856e0 {
// src: PC_PDB_2019 0x142a856e0: sFaceRegionMaskMale. One definition, two functions: its dynamic initializer 0x142a856e0 and its atexit
// destructor 0x142bcd010.
SettingT<GameSettingCollection> sFaceRegionMaskMale("sFaceRegionMaskMale", "Interface\\CharacterGen\\MaleHeadMask.dds");
}   // namespace f4m_142a856e0

// @f4 0x142a85800
namespace f4m_142a85800 {
// src: PC_PDB_2019 0x142a85800: uMaxLooksMenuFaceUpdateRate. One definition, two functions: its dynamic initializer 0x142a85800 and its atexit
// destructor 0x142bcd090.
SettingT<INISettingCollection> uMaxLooksMenuFaceUpdateRate("uMaxLooksMenuFaceUpdateRate:Interface", 100u);
}   // namespace f4m_142a85800

// @f4 0x142a85bb0
namespace f4m_142a85bb0 {
// src: PC_PDB_2019 0x142a85bb0: fSteamPollInterval. One definition, two functions: its dynamic initializer 0x142a85bb0 and its atexit
// destructor 0x142bcd590.
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
}   // namespace f4m_142a85bb0

// @f4 0x142a85c60
namespace f4m_142a85c60 {
// src: PC_PDB_2019 0x142a85c60: sCClubCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a85c60 and its atexit
// destructor 0x142bcd5d0.
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
}   // namespace f4m_142a85c60

// @f4 0x142a85cc0
namespace f4m_142a85cc0 {
// src: PC_PDB_2019 0x142a85cc0: sCClubFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a85cc0 and its atexit
// destructor 0x142bcd610.
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
}   // namespace f4m_142a85cc0

// @f4 0x142a85d20
namespace f4m_142a85d20 {
// src: PC_PDB_2019 0x142a85d20: sCClubOKSoundFile. One definition, two functions: its dynamic initializer 0x142a85d20 and its atexit
// destructor 0x142bcd650.
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
}   // namespace f4m_142a85d20

// @f4 0x142a85d80
namespace f4m_142a85d80 {
// src: PC_PDB_2019 0x142a85d80: sCClubPopupSoundFile. One definition, two functions: its dynamic initializer 0x142a85d80 and its atexit
// destructor 0x142bcd690.
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
}   // namespace f4m_142a85d80

// @f4 0x142a85de0
namespace f4m_142a85de0 {
// src: PC_PDB_2019 0x142a85de0: sCClubPurchaseSoundFile. One definition, two functions: its dynamic initializer 0x142a85de0 and its atexit
// destructor 0x142bcd6d0.
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");
}   // namespace f4m_142a85de0

// @f4 0x142a85e40
namespace f4m_142a85e40 {
// src: PC_PDB_2019 0x142a85e40: sCClubTabLeftSoundFile. One definition, two functions: its dynamic initializer 0x142a85e40 and its atexit
// destructor 0x142bcd710.
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
}   // namespace f4m_142a85e40

// @f4 0x142a85ea0
namespace f4m_142a85ea0 {
// src: PC_PDB_2019 0x142a85ea0: sCClubTabRightSoundFile. One definition, two functions: its dynamic initializer 0x142a85ea0 and its atexit
// destructor 0x142bcd750.
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
}   // namespace f4m_142a85ea0

// @f4 0x142a85f00
namespace f4m_142a85f00 {
// src: PC_PDB_2019 0x142a85f00: sCreationsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a85f00 and its atexit
// destructor 0x142bcd790.
SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
}   // namespace f4m_142a85f00

// @f4 0x142a85f60
namespace f4m_142a85f60 {
// src: PC_PDB_2019 0x142a85f60: sCreationsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a85f60 and its atexit
// destructor 0x142bcd7d0.
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");
}   // namespace f4m_142a85f60
