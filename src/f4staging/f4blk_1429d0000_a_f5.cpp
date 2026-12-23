// src/f4staging/f4blk_1429d0000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429da9d0
namespace f4m_1429da9d0 {
// src: PC_PDB_2019 0x1429da9d0: fAuroraFadeOutStart. One definition, two functions: its dynamic initializer 0x1429da9d0 and its atexit
// destructor 0x142b70d50.
SettingT<GameSettingCollection> fAuroraFadeOutStart("fAuroraFadeOutStart", 5.0f);
}   // namespace f4m_1429da9d0

// @f4 0x1429dab60
namespace f4m_1429dab60 {
// src: PC_PDB_2019 0x1429dab60: fMasserAngleFadeStart. One definition, two functions: its dynamic initializer 0x1429dab60 and its atexit
// destructor 0x142b70e10.
SettingT<GameSettingCollection> fMasserAngleFadeStart("fMasserAngleFadeStart", 5.0f);
}   // namespace f4m_1429dab60
