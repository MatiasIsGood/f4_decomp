// src/f4staging/f4blk_1429e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e9c50
namespace f4m_1429e9c50 {
// src: PC_PDB_2019 0x1429e9c50: fSpellCastingDetectionMod. One definition, two functions: its dynamic initializer 0x1429e9c50 and its atexit
// destructor 0x142b797d0.
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 10.0f);
}   // namespace f4m_1429e9c50
