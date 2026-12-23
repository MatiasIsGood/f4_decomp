// src/f4staging/f4blk_142b40000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4af50
namespace f4m_142b4af50 {
// src: PC_PDB_2019 0x142b4af50: bDo30VFog. One definition, two functions: its dynamic initializer 0x142b4af50 and its atexit
// destructor 0x142c08be0.
SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
}   // namespace f4m_142b4af50

// @f4 0x142b4afb0
namespace f4m_142b4afb0 {
// src: PC_PDB_2019 0x142b4afb0: bDoTestHDR. One definition, two functions: its dynamic initializer 0x142b4afb0 and its atexit
// destructor 0x142c08c20.
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
}   // namespace f4m_142b4afb0
