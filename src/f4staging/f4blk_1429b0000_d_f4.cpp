// src/f4staging/f4blk_1429b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bd030
namespace f4m_1429bd030 {
// src: PC_PDB_2019 0x1429bd030: uWorkshopLogicGateLoopFailsafe. One definition, two functions: its dynamic initializer 0x1429bd030 and its atexit
// destructor 0x142b60b00.
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
}   // namespace f4m_1429bd030

// @f4 0x1429bd090
namespace f4m_1429bd090 {
// src: PC_PDB_2019 0x1429bd090: uWorkshopSnapTargetOnlyThreshold. One definition, two functions: its dynamic initializer 0x1429bd090 and its atexit
// destructor 0x142b60b40.
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);
}   // namespace f4m_1429bd090

// @f4 0x1429bd620
namespace f4m_1429bd620 {
// src: PC_PDB_2019 0x1429bd620: bNVFlexDrawDebris. One definition, two functions: its dynamic initializer 0x1429bd620 and its atexit
// destructor 0x142b60d30.
SettingT<INIPrefSettingCollection> bNVFlexDrawDebris("bNVFlexDrawDebris:NVFlex", true);
}   // namespace f4m_1429bd620

// @f4 0x1429bd680
namespace f4m_1429bd680 {
// src: PC_PDB_2019 0x1429bd680: bNVFlexInstanceDebris. One definition, two functions: its dynamic initializer 0x1429bd680 and its atexit
// destructor 0x142b60d70.
SettingT<INIPrefSettingCollection> bNVFlexInstanceDebris("bNVFlexInstanceDebris:NVFlex", true);
}   // namespace f4m_1429bd680

// @f4 0x1429bd910
namespace f4m_1429bd910 {
// src: PC_PDB_2019 0x1429bd910: bNVFlexEnable. One definition, two functions: its dynamic initializer 0x1429bd910 and its atexit
// destructor 0x142b60e80.
SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);
}   // namespace f4m_1429bd910
