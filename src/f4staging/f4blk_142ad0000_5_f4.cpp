// src/f4staging/f4blk_142ad0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ad5280
namespace f4m_142ad5280 {
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
}   // namespace f4m_142ad5280

// @f4 0x142ad5490
namespace f4m_142ad5490 {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace f4m_142ad5490

// @f4 0x142ad54f0
namespace f4m_142ad54f0 {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace f4m_142ad54f0

// @f4 0x142ad5550
namespace f4m_142ad5550 {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace f4m_142ad5550

// @f4 0x142ad5780
namespace f4m_142ad5780 {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace f4m_142ad5780

// @f4 0x142ad57e0
namespace f4m_142ad57e0 {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace f4m_142ad57e0

// @f4 0x142ad5840
namespace f4m_142ad5840 {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace f4m_142ad5840

// @f4 0x142ad58a0
namespace f4m_142ad58a0 {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace f4m_142ad58a0
