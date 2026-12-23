// src/f4staging/f4blk_1429b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bc050
namespace f4m_1429bc050 {
// src: PC_PDB_2019 0x1429bc050: fWorkshopSplineMaxSlack. One definition, two functions: its dynamic initializer 0x1429bc050 and its atexit
// destructor 0x142b5ffb0.
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);
}   // namespace f4m_1429bc050

// @f4 0x1429bc0c0
namespace f4m_1429bc0c0 {
// src: PC_PDB_2019 0x1429bc0c0: fWorkshopSplineMinSlack. One definition, two functions: its dynamic initializer 0x1429bc0c0 and its atexit
// destructor 0x142b5fff0.
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
}   // namespace f4m_1429bc0c0

// @f4 0x1429bc530
namespace f4m_1429bc530 {
// src: PC_PDB_2019 0x1429bc530: sIn. One definition, two functions: its dynamic initializer 0x1429bc530 and its atexit
// destructor 0x142b60300.
SettingT<GameSettingCollection> sIn("sIn", "In");
}   // namespace f4m_1429bc530

// @f4 0x1429bc590
namespace f4m_1429bc590 {
// src: PC_PDB_2019 0x1429bc590: sOut. One definition, two functions: its dynamic initializer 0x1429bc590 and its atexit
// destructor 0x142b60340.
SettingT<GameSettingCollection> sOut("sOut", "Out");
}   // namespace f4m_1429bc590

// @f4 0x1429bc5f0
namespace f4m_1429bc5f0 {
// src: PC_PDB_2019 0x1429bc5f0: sTerminalLinkKeywordPrefix. One definition, two functions: its dynamic initializer 0x1429bc5f0 and its atexit
// destructor 0x142b60380.
SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");
}   // namespace f4m_1429bc5f0

// @f4 0x1429bc650
namespace f4m_1429bc650 {
// src: PC_PDB_2019 0x1429bc650: sWireDisplayName. One definition, two functions: its dynamic initializer 0x1429bc650 and its atexit
// destructor 0x142b603c0.
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
}   // namespace f4m_1429bc650

// @f4 0x1429bc830
namespace f4m_1429bc830 {
// src: PC_PDB_2019 0x1429bc830: sWorkshopMenuBuildText. One definition, two functions: its dynamic initializer 0x1429bc830 and its atexit
// destructor 0x142b60500.
SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
}   // namespace f4m_1429bc830

// @f4 0x1429bc890
namespace f4m_1429bc890 {
// src: PC_PDB_2019 0x1429bc890: sWorkshopMenuComponentsText. One definition, two functions: its dynamic initializer 0x1429bc890 and its atexit
// destructor 0x142b60540.
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
}   // namespace f4m_1429bc890

// @f4 0x1429bc8f0
namespace f4m_1429bc8f0 {
// src: PC_PDB_2019 0x1429bc8f0: sWorkshopMenuLogicText. One definition, two functions: its dynamic initializer 0x1429bc8f0 and its atexit
// destructor 0x142b60580.
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
}   // namespace f4m_1429bc8f0

// @f4 0x1429bc950
namespace f4m_1429bc950 {
// src: PC_PDB_2019 0x1429bc950: sWorkshopMenuRepairText. One definition, two functions: its dynamic initializer 0x1429bc950 and its atexit
// destructor 0x142b605c0.
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
}   // namespace f4m_1429bc950
