// src/f4staging/f4blk_142b10000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b15540
namespace f4m_142b15540 {
// src: PC_PDB_2019 0x142b15540: bFileUncacheOnMenuOpen. One definition, two functions: its dynamic initializer 0x142b15540 and its atexit
// destructor 0x142c01220.
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);
}   // namespace f4m_142b15540

// @f4 0x142b158b0
namespace f4m_142b158b0 {
// src: PC_PDB_2019 0x142b158b0: sDebugTextFont. One definition, two functions: its dynamic initializer 0x142b158b0 and its atexit
// destructor 0x142c01420.
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
}   // namespace f4m_142b158b0

// @f4 0x142b15910
namespace f4m_142b15910 {
// src: PC_PDB_2019 0x142b15910: sFontConfigFile. One definition, two functions: its dynamic initializer 0x142b15910 and its atexit
// destructor 0x142c01460.
SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
}   // namespace f4m_142b15910

// @f4 0x142b15aa0
namespace f4m_142b15aa0 {
// src: PC_PDB_2019 0x142b15aa0: iGamepadCursorMouseOverride. One definition, two functions: its dynamic initializer 0x142b15aa0 and its atexit
// destructor 0x142c01520.
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
}   // namespace f4m_142b15aa0

// @f4 0x142b15c60
namespace f4m_142b15c60 {
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
}   // namespace f4m_142b15c60

// @f4 0x142b15cc0
namespace f4m_142b15cc0 {
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
}   // namespace f4m_142b15cc0

// @f4 0x142b15d60
namespace f4m_142b15d60 {
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
}   // namespace f4m_142b15d60
