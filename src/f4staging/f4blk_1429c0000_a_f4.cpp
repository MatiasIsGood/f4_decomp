// src/f4staging/f4blk_1429c0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ca9b0
namespace f4m_1429ca9b0 {
// src: PC_PDB_2019 0x1429ca9b0: fLevelScalingMult. One definition, two functions: its dynamic initializer 0x1429ca9b0 and its atexit
// destructor 0x142b67f90.
SettingT<GameSettingCollection> fLevelScalingMult("fLevelScalingMult", 0.6f);
}   // namespace f4m_1429ca9b0

// @f4 0x1429cac10
namespace f4m_1429cac10 {
// src: PC_PDB_2019 0x1429cac10: fLargeRefMinSize. One definition, two functions: its dynamic initializer 0x1429cac10 and its atexit
// destructor 0x142b68110.
SettingT<GameSettingCollection> fLargeRefMinSize("fLargeRefMinSize", 1024.0f);
}   // namespace f4m_1429cac10
