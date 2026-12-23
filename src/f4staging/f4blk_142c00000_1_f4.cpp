// src/f4staging/f4blk_142c00000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c01220
namespace f4m_142c01220 {
// src: PC_PDB_2019 0x142b15540: bFileUncacheOnMenuOpen. One definition, two functions: its dynamic initializer 0x142b15540 and its atexit
// destructor 0x142c01220.
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);
}   // namespace f4m_142c01220

// @f4 0x142c01260
namespace f4m_142c01260 {
// src: PC_PDB_2019 0x142b155a0: fDebugFontSize. One definition, two functions: its dynamic initializer 0x142b155a0 and its atexit
// destructor 0x142c01260.
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);
}   // namespace f4m_142c01260

// @f4 0x142c01420
namespace f4m_142c01420 {
// src: PC_PDB_2019 0x142b158b0: sDebugTextFont. One definition, two functions: its dynamic initializer 0x142b158b0 and its atexit
// destructor 0x142c01420.
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
}   // namespace f4m_142c01420

// @f4 0x142c01460
namespace f4m_142c01460 {
// src: PC_PDB_2019 0x142b15910: sFontConfigFile. One definition, two functions: its dynamic initializer 0x142b15910 and its atexit
// destructor 0x142c01460.
SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
}   // namespace f4m_142c01460

// @f4 0x142c014a0
namespace f4m_142c014a0 {
// src: PC_PDB_2019 0x142b159c0: fDefaultGamepadCursorSpeed_G. One definition, two functions: its dynamic initializer 0x142b159c0 and its atexit
// destructor 0x142c014a0.
SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);
}   // namespace f4m_142c014a0

// @f4 0x142c014e0
namespace f4m_142c014e0 {
// src: PC_PDB_2019 0x142b15a30: fGamepadCursorDeadzone. One definition, two functions: its dynamic initializer 0x142b15a30 and its atexit
// destructor 0x142c014e0.
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);
}   // namespace f4m_142c014e0

// @f4 0x142c01520
namespace f4m_142c01520 {
// src: PC_PDB_2019 0x142b15aa0: iGamepadCursorMouseOverride. One definition, two functions: its dynamic initializer 0x142b15aa0 and its atexit
// destructor 0x142c01520.
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
}   // namespace f4m_142c01520

// @f4 0x142c01580
namespace f4m_142c01580 {
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
}   // namespace f4m_142c01580

// @f4 0x142c015c0
namespace f4m_142c015c0 {
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
}   // namespace f4m_142c015c0

// @f4 0x142c01640
namespace f4m_142c01640 {
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
}   // namespace f4m_142c01640

// @f4 0x142c01790
namespace f4m_142c01790 {
// src: PC_PDB_2019 0x142b242e0: bScaleformLargeCacheModeAllowed. One definition, two functions: its dynamic initializer 0x142b242e0 and its atexit
// destructor 0x142c01790.
SettingT<INISettingCollection> bScaleformLargeCacheModeAllowed("bScaleformLargeCacheModeAllowed:Interface", true);
}   // namespace f4m_142c01790

// @f4 0x142c017d0
namespace f4m_142c017d0 {
// src: PC_PDB_2019 0x142b24340: bWriteTranslationFile. One definition, two functions: its dynamic initializer 0x142b24340 and its atexit
// destructor 0x142c017d0.
SettingT<INISettingCollection> bWriteTranslationFile("bWriteTranslationFile:Interface", false);
}   // namespace f4m_142c017d0

// @f4 0x142c01c40
namespace f4m_142c01c40 {
// src: PC_PDB_2019 0x142b38110: bPreloadIntroSequence. One definition, two functions: its dynamic initializer 0x142b38110 and its atexit
// destructor 0x142c01c40.
SettingT<INISettingCollection> bPreloadIntroSequence("bPreloadIntroSequence:General", true);
}   // namespace f4m_142c01c40

// @f4 0x142c01c80
namespace f4m_142c01c80 {
// src: PC_PDB_2019 0x142b38170: iIntroSequencePriority. One definition, two functions: its dynamic initializer 0x142b38170 and its atexit
// destructor 0x142c01c80.
SettingT<INISettingCollection> iIntroSequencePriority("iIntroSequencePriority:General", 3);
}   // namespace f4m_142c01c80

// @f4 0x142c01cc0
namespace f4m_142c01cc0 {
// src: PC_PDB_2019 0x142b381d0: iPreloadSizeLimit. One definition, two functions: its dynamic initializer 0x142b381d0 and its atexit
// destructor 0x142c01cc0.
SettingT<INISettingCollection> iPreloadSizeLimit("iPreloadSizeLimit:General", 419430400);
}   // namespace f4m_142c01cc0

// @f4 0x142c01d00
namespace f4m_142c01d00 {
// src: PC_PDB_2019 0x142b38230: iPreloadSizeLimitDefault. One definition, two functions: its dynamic initializer 0x142b38230 and its atexit
// destructor 0x142c01d00.
SettingT<INISettingCollection> iPreloadSizeLimitDefault("iPreloadSizeLimitDefault:General", 26214400);
}   // namespace f4m_142c01d00

// @f4 0x142c01fd0
namespace f4m_142c01fd0 {
// src: PC_PDB_2019 0x142b38b10: fTangentMagnitudeForPathEndpoints. One definition, two functions: its dynamic initializer 0x142b38b10 and its atexit
// destructor 0x142c01fd0.
SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);
}   // namespace f4m_142c01fd0
