// src/f4staging/f4blk_142bf0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf1040
namespace f4m_142bf1040 {
// src: PC_PDB_2019 0x142ac7b10: uConfirmContainerTakeAllMinimumItems. One definition, two functions: its dynamic initializer 0x142ac7b10 and its atexit
// destructor 0x142bf1040.
SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);
}   // namespace f4m_142bf1040

// @f4 0x142bf1100
namespace f4m_142bf1100 {
// src: PC_PDB_2019 0x142ac7cd0: sCreditsFile. One definition, two functions: its dynamic initializer 0x142ac7cd0 and its atexit
// destructor 0x142bf1100.
SettingT<INISettingCollection> sCreditsFile("sCreditsFile:Interface", "Interface/Credits.txt");
}   // namespace f4m_142bf1100

// @f4 0x142bf1210
namespace f4m_142bf1210 {
// src: PC_PDB_2019 0x142ac7ed0: bUseDialogueCursor. One definition, two functions: its dynamic initializer 0x142ac7ed0 and its atexit
// destructor 0x142bf1210.
SettingT<INISettingCollection> bUseDialogueCursor("bUseDialogueCursor:Dialogue", true);
}   // namespace f4m_142bf1210

// @f4 0x142bf1250
namespace f4m_142bf1250 {
// src: PC_PDB_2019 0x142ac7f50: fDialogueMaxCursorLookSpeed. One definition, two functions: its dynamic initializer 0x142ac7f50 and its atexit
// destructor 0x142bf1250.
SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed("fDialogueMaxCursorLookSpeed:Dialogue", 10.0f);
}   // namespace f4m_142bf1250

// @f4 0x142bf1290
namespace f4m_142bf1290 {
// src: PC_PDB_2019 0x142ac7fc0: fDialogueScreenBottomDivider. One definition, two functions: its dynamic initializer 0x142ac7fc0 and its atexit
// destructor 0x142bf1290.
SettingT<INISettingCollection> fDialogueScreenBottomDivider("fDialogueScreenBottomDivider:Dialogue", 0.1f);
}   // namespace f4m_142bf1290

// @f4 0x142bf12d0
namespace f4m_142bf12d0 {
// src: PC_PDB_2019 0x142ac8030: fDialogueScreenDivider. One definition, two functions: its dynamic initializer 0x142ac8030 and its atexit
// destructor 0x142bf12d0.
SettingT<INISettingCollection> fDialogueScreenDivider("fDialogueScreenDivider:Dialogue", 0.2f);
}   // namespace f4m_142bf12d0

// @f4 0x142bf1310
namespace f4m_142bf1310 {
// src: PC_PDB_2019 0x142ac8140: iDialogueSC_Easy_GlowB. One definition, two functions: its dynamic initializer 0x142ac8140 and its atexit
// destructor 0x142bf1310.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowB("iDialogueSC_Easy_GlowB:Interface", 45);
}   // namespace f4m_142bf1310

// @f4 0x142bf1350
namespace f4m_142bf1350 {
// src: PC_PDB_2019 0x142ac81a0: iDialogueSC_Easy_GlowG. One definition, two functions: its dynamic initializer 0x142ac81a0 and its atexit
// destructor 0x142bf1350.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowG("iDialogueSC_Easy_GlowG:Interface", 73);
}   // namespace f4m_142bf1350

// @f4 0x142bf1390
namespace f4m_142bf1390 {
// src: PC_PDB_2019 0x142ac8200: iDialogueSC_Easy_GlowR. One definition, two functions: its dynamic initializer 0x142ac8200 and its atexit
// destructor 0x142bf1390.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowR("iDialogueSC_Easy_GlowR:Interface", 125);
}   // namespace f4m_142bf1390

// @f4 0x142bf13d0
namespace f4m_142bf13d0 {
// src: PC_PDB_2019 0x142ac8260: iDialogueSC_Easy_TintB. One definition, two functions: its dynamic initializer 0x142ac8260 and its atexit
// destructor 0x142bf13d0.
SettingT<INISettingCollection> iDialogueSC_Easy_TintB("iDialogueSC_Easy_TintB:Interface", 57);
}   // namespace f4m_142bf13d0

// @f4 0x142bf1410
namespace f4m_142bf1410 {
// src: PC_PDB_2019 0x142ac82c0: iDialogueSC_Easy_TintG. One definition, two functions: its dynamic initializer 0x142ac82c0 and its atexit
// destructor 0x142bf1410.
SettingT<INISettingCollection> iDialogueSC_Easy_TintG("iDialogueSC_Easy_TintG:Interface", 255);
}   // namespace f4m_142bf1410

// @f4 0x142bf1450
namespace f4m_142bf1450 {
// src: PC_PDB_2019 0x142ac8320: iDialogueSC_Easy_TintR. One definition, two functions: its dynamic initializer 0x142ac8320 and its atexit
// destructor 0x142bf1450.
SettingT<INISettingCollection> iDialogueSC_Easy_TintR("iDialogueSC_Easy_TintR:Interface", 240);
}   // namespace f4m_142bf1450

// @f4 0x142bf1490
namespace f4m_142bf1490 {
// src: PC_PDB_2019 0x142ac8380: iDialogueSC_Hard_GlowB. One definition, two functions: its dynamic initializer 0x142ac8380 and its atexit
// destructor 0x142bf1490.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowB("iDialogueSC_Hard_GlowB:Interface", 6);
}   // namespace f4m_142bf1490

// @f4 0x142bf14d0
namespace f4m_142bf14d0 {
// src: PC_PDB_2019 0x142ac83e0: iDialogueSC_Hard_GlowG. One definition, two functions: its dynamic initializer 0x142ac83e0 and its atexit
// destructor 0x142bf14d0.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowG("iDialogueSC_Hard_GlowG:Interface", 12);
}   // namespace f4m_142bf14d0

// @f4 0x142bf1510
namespace f4m_142bf1510 {
// src: PC_PDB_2019 0x142ac8440: iDialogueSC_Hard_GlowR. One definition, two functions: its dynamic initializer 0x142ac8440 and its atexit
// destructor 0x142bf1510.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowR("iDialogueSC_Hard_GlowR:Interface", 124);
}   // namespace f4m_142bf1510

// @f4 0x142bf1550
namespace f4m_142bf1550 {
// src: PC_PDB_2019 0x142ac84a0: iDialogueSC_Hard_TintB. One definition, two functions: its dynamic initializer 0x142ac84a0 and its atexit
// destructor 0x142bf1550.
SettingT<INISettingCollection> iDialogueSC_Hard_TintB("iDialogueSC_Hard_TintB:Interface", 55);
}   // namespace f4m_142bf1550

// @f4 0x142bf1590
namespace f4m_142bf1590 {
// src: PC_PDB_2019 0x142ac8500: iDialogueSC_Hard_TintG. One definition, two functions: its dynamic initializer 0x142ac8500 and its atexit
// destructor 0x142bf1590.
SettingT<INISettingCollection> iDialogueSC_Hard_TintG("iDialogueSC_Hard_TintG:Interface", 86);
}   // namespace f4m_142bf1590

// @f4 0x142bf15d0
namespace f4m_142bf15d0 {
// src: PC_PDB_2019 0x142ac8560: iDialogueSC_Hard_TintR. One definition, two functions: its dynamic initializer 0x142ac8560 and its atexit
// destructor 0x142bf15d0.
SettingT<INISettingCollection> iDialogueSC_Hard_TintR("iDialogueSC_Hard_TintR:Interface", 238);
}   // namespace f4m_142bf15d0

// @f4 0x142bf1610
namespace f4m_142bf1610 {
// src: PC_PDB_2019 0x142ac85c0: iDialogueSC_Med_GlowB. One definition, two functions: its dynamic initializer 0x142ac85c0 and its atexit
// destructor 0x142bf1610.
SettingT<INISettingCollection> iDialogueSC_Med_GlowB("iDialogueSC_Med_GlowB:Interface", 14);
}   // namespace f4m_142bf1610

// @f4 0x142bf1650
namespace f4m_142bf1650 {
// src: PC_PDB_2019 0x142ac8620: iDialogueSC_Med_GlowG. One definition, two functions: its dynamic initializer 0x142ac8620 and its atexit
// destructor 0x142bf1650.
SettingT<INISettingCollection> iDialogueSC_Med_GlowG("iDialogueSC_Med_GlowG:Interface", 58);
}   // namespace f4m_142bf1650

// @f4 0x142bf1690
namespace f4m_142bf1690 {
// src: PC_PDB_2019 0x142ac8680: iDialogueSC_Med_GlowR. One definition, two functions: its dynamic initializer 0x142ac8680 and its atexit
// destructor 0x142bf1690.
SettingT<INISettingCollection> iDialogueSC_Med_GlowR("iDialogueSC_Med_GlowR:Interface", 139);
}   // namespace f4m_142bf1690

// @f4 0x142bf16d0
namespace f4m_142bf16d0 {
// src: PC_PDB_2019 0x142ac86e0: iDialogueSC_Med_TintB. One definition, two functions: its dynamic initializer 0x142ac86e0 and its atexit
// destructor 0x142bf16d0.
SettingT<INISettingCollection> iDialogueSC_Med_TintB("iDialogueSC_Med_TintB:Interface", 22);
}   // namespace f4m_142bf16d0

// @f4 0x142bf1710
namespace f4m_142bf1710 {
// src: PC_PDB_2019 0x142ac8740: iDialogueSC_Med_TintG. One definition, two functions: its dynamic initializer 0x142ac8740 and its atexit
// destructor 0x142bf1710.
SettingT<INISettingCollection> iDialogueSC_Med_TintG("iDialogueSC_Med_TintG:Interface", 164);
}   // namespace f4m_142bf1710

// @f4 0x142bf1750
namespace f4m_142bf1750 {
// src: PC_PDB_2019 0x142ac87a0: iDialogueSC_Med_TintR. One definition, two functions: its dynamic initializer 0x142ac87a0 and its atexit
// destructor 0x142bf1750.
SettingT<INISettingCollection> iDialogueSC_Med_TintR("iDialogueSC_Med_TintR:Interface", 240);
}   // namespace f4m_142bf1750

// @f4 0x142bf1810
namespace f4m_142bf1810 {
// src: PC_PDB_2019 0x142ac8920: bCloseMenu. One definition, two functions: its dynamic initializer 0x142ac8920 and its atexit
// destructor 0x142bf1810.
SettingT<INISettingCollection> bCloseMenu("bCloseMenu:Interface", true);
}   // namespace f4m_142bf1810

// @f4 0x142bf1bc0
namespace f4m_142bf1bc0 {
// src: PC_PDB_2019 0x142ac8ee0: bShowAAAAPattern. One definition, two functions: its dynamic initializer 0x142ac8ee0 and its atexit
// destructor 0x142bf1bc0.
SettingT<INISettingCollection> bShowAAAAPattern("bShowAAAAPattern:Interface", false);
}   // namespace f4m_142bf1bc0

// @f4 0x142bf1f90
namespace f4m_142bf1f90 {
// src: PC_PDB_2019 0x142ac8fa0: fPAEmergencyLightBlinkPercent. One definition, two functions: its dynamic initializer 0x142ac8fa0 and its atexit
// destructor 0x142bf1f90.
SettingT<INISettingCollection> fPAEmergencyLightBlinkPercent("fPAEmergencyLightBlinkPercent:Interface", 0.15f);
}   // namespace f4m_142bf1f90

// @f4 0x142bf1fd0
namespace f4m_142bf1fd0 {
// src: PC_PDB_2019 0x142ac9010: fPowerArmorCriticalDamagePercent. One definition, two functions: its dynamic initializer 0x142ac9010 and its atexit
// destructor 0x142bf1fd0.
SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent("fPowerArmorCriticalDamagePercent:Interface", 25.0f);
}   // namespace f4m_142bf1fd0
