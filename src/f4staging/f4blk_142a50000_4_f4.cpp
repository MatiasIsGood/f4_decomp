// src/f4staging/f4blk_142a50000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a54200
namespace f4m_142a54200 {
// src: PC_PDB_2019 0x142a54200: bFacegenDisableMorphs. One definition, two functions: its dynamic initializer 0x142a54200 and its atexit
// destructor 0x142bb7520.
SettingT<INISettingCollection> bFacegenDisableMorphs("bFacegenDisableMorphs:General", false);
}   // namespace f4m_142a54200
