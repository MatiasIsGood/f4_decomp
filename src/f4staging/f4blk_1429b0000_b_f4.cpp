// src/f4staging/f4blk_1429b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429bbf00
namespace f4m_1429bbf00 {
// src: PC_PDB_2019 0x1429bbf00: fWorkshopSnapIntersectAdjust. One definition, two functions: its dynamic initializer 0x1429bbf00 and its atexit
// destructor 0x142b5fef0.
SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);
}   // namespace f4m_1429bbf00
