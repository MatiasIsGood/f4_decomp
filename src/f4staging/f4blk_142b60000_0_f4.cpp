// src/f4staging/f4blk_142b60000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b60130
namespace f4m_142b60130 {
// src: PC_PDB_2019 0x1429bc2f0: fWorkshopWireMaxLength. One definition, two functions: its dynamic initializer 0x1429bc2f0 and its atexit
// destructor 0x142b60130.
SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);
}   // namespace f4m_142b60130

// @f4 0x142b60300
namespace f4m_142b60300 {
// src: PC_PDB_2019 0x1429bc530: sIn. One definition, two functions: its dynamic initializer 0x1429bc530 and its atexit
// destructor 0x142b60300.
SettingT<GameSettingCollection> sIn("sIn", "In");
}   // namespace f4m_142b60300

// @f4 0x142b60340
namespace f4m_142b60340 {
// src: PC_PDB_2019 0x1429bc590: sOut. One definition, two functions: its dynamic initializer 0x1429bc590 and its atexit
// destructor 0x142b60340.
SettingT<GameSettingCollection> sOut("sOut", "Out");
}   // namespace f4m_142b60340

// @f4 0x142b60380
namespace f4m_142b60380 {
// src: PC_PDB_2019 0x1429bc5f0: sTerminalLinkKeywordPrefix. One definition, two functions: its dynamic initializer 0x1429bc5f0 and its atexit
// destructor 0x142b60380.
SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");
}   // namespace f4m_142b60380

// @f4 0x142b603c0
namespace f4m_142b603c0 {
// src: PC_PDB_2019 0x1429bc650: sWireDisplayName. One definition, two functions: its dynamic initializer 0x1429bc650 and its atexit
// destructor 0x142b603c0.
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
}   // namespace f4m_142b603c0

// @f4 0x142b60500
namespace f4m_142b60500 {
// src: PC_PDB_2019 0x1429bc830: sWorkshopMenuBuildText. One definition, two functions: its dynamic initializer 0x1429bc830 and its atexit
// destructor 0x142b60500.
SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
}   // namespace f4m_142b60500

// @f4 0x142b60540
namespace f4m_142b60540 {
// src: PC_PDB_2019 0x1429bc890: sWorkshopMenuComponentsText. One definition, two functions: its dynamic initializer 0x1429bc890 and its atexit
// destructor 0x142b60540.
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
}   // namespace f4m_142b60540

// @f4 0x142b60580
namespace f4m_142b60580 {
// src: PC_PDB_2019 0x1429bc8f0: sWorkshopMenuLogicText. One definition, two functions: its dynamic initializer 0x1429bc8f0 and its atexit
// destructor 0x142b60580.
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
}   // namespace f4m_142b60580

// @f4 0x142b605c0
namespace f4m_142b605c0 {
// src: PC_PDB_2019 0x1429bc950: sWorkshopMenuRepairText. One definition, two functions: its dynamic initializer 0x1429bc950 and its atexit
// destructor 0x142b605c0.
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
}   // namespace f4m_142b605c0

// @f4 0x142b60b00
namespace f4m_142b60b00 {
// src: PC_PDB_2019 0x1429bd030: uWorkshopLogicGateLoopFailsafe. One definition, two functions: its dynamic initializer 0x1429bd030 and its atexit
// destructor 0x142b60b00.
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
}   // namespace f4m_142b60b00

// @f4 0x142b60b40
namespace f4m_142b60b40 {
// src: PC_PDB_2019 0x1429bd090: uWorkshopSnapTargetOnlyThreshold. One definition, two functions: its dynamic initializer 0x1429bd090 and its atexit
// destructor 0x142b60b40.
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);
}   // namespace f4m_142b60b40

// @f4 0x142b60d30
namespace f4m_142b60d30 {
// src: PC_PDB_2019 0x1429bd620: bNVFlexDrawDebris. One definition, two functions: its dynamic initializer 0x1429bd620 and its atexit
// destructor 0x142b60d30.
SettingT<INIPrefSettingCollection> bNVFlexDrawDebris("bNVFlexDrawDebris:NVFlex", true);
}   // namespace f4m_142b60d30

// @f4 0x142b60d70
namespace f4m_142b60d70 {
// src: PC_PDB_2019 0x1429bd680: bNVFlexInstanceDebris. One definition, two functions: its dynamic initializer 0x1429bd680 and its atexit
// destructor 0x142b60d70.
SettingT<INIPrefSettingCollection> bNVFlexInstanceDebris("bNVFlexInstanceDebris:NVFlex", true);
}   // namespace f4m_142b60d70

// @f4 0x142b60e80
namespace f4m_142b60e80 {
// src: PC_PDB_2019 0x1429bd910: bNVFlexEnable. One definition, two functions: its dynamic initializer 0x1429bd910 and its atexit
// destructor 0x142b60e80.
SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);
}   // namespace f4m_142b60e80
