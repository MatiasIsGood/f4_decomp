// src/f4staging/f4blk_142bf0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf7430
namespace f4m_142bf7430 {
// src: PC_PDB_2019 0x142ad3380: bVMEnableLogging. One definition, two functions: its dynamic initializer 0x142ad3380 and its atexit
// destructor 0x142bf7430.
SettingT<INISettingCollection> bVMEnableLogging("bEnableLogging:Papyrus", false);
}   // namespace f4m_142bf7430

// @f4 0x142bf7e80
namespace f4m_142bf7e80 {
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
}   // namespace f4m_142bf7e80

// @f4 0x142bf7f70
namespace f4m_142bf7f70 {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace f4m_142bf7f70

// @f4 0x142bf7fb0
namespace f4m_142bf7fb0 {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace f4m_142bf7fb0

// @f4 0x142bf7ff0
namespace f4m_142bf7ff0 {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace f4m_142bf7ff0
