// src/f4staging/f4blk_142a50000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a53840
namespace f4m_142a53840 {
// src: PC_PDB_2019 0x142a53840: bDebugFaceGenCriticalSection. One definition, two functions: its dynamic initializer 0x142a53840 and its atexit
// destructor 0x142bb7330.
SettingT<INISettingCollection> bDebugFaceGenCriticalSection("bDebugFaceGenCriticalSection:Debug", false);
}   // namespace f4m_142a53840

// @f4 0x142a538a0
namespace f4m_142a538a0 {
// src: PC_PDB_2019 0x142a538a0: bDebugFaceGenMultithreading. One definition, two functions: its dynamic initializer 0x142a538a0 and its atexit
// destructor 0x142bb7370.
SettingT<INISettingCollection> bDebugFaceGenMultithreading("bDebugFaceGenMultithreading:Debug", false);
}   // namespace f4m_142a538a0

// @f4 0x142a53900
namespace f4m_142a53900 {
// src: PC_PDB_2019 0x142a53900: bFaceGenWarnings. One definition, two functions: its dynamic initializer 0x142a53900 and its atexit
// destructor 0x142bb73b0.
SettingT<INISettingCollection> bFaceGenWarnings("bFaceGenWarnings:MESSAGES", false);
}   // namespace f4m_142a53900
