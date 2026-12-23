// src/f4staging/f4blk_142ac0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acb7d0
namespace f4m_142acb7d0 {
// src: PC_PDB_2019 0x142acb7d0: bDefRenderLoadingMenu. One definition, two functions: its dynamic initializer 0x142acb7d0 and its atexit
// destructor 0x142bf3400.
SettingT<INISettingCollection> bDefRenderLoadingMenu("bDefRenderLoadingMenu:Interface", true);
}   // namespace f4m_142acb7d0

// @f4 0x142acb830
namespace f4m_142acb830 {
// src: PC_PDB_2019 0x142acb830: bLoadingModel_PlaySoundLoopDuringAutoSpin. One definition, two functions: its dynamic initializer 0x142acb830 and its atexit
// destructor 0x142bf3440.
SettingT<INISettingCollection> bLoadingModel_PlaySoundLoopDuringAutoSpin("bLoadingModel_PlaySoundLoopDuringAutoSpin:Interface", false);
}   // namespace f4m_142acb830

// @f4 0x142acb890
namespace f4m_142acb890 {
// src: PC_PDB_2019 0x142acb890: bUseAllNonDefaultLoadScreensFirst. One definition, two functions: its dynamic initializer 0x142acb890 and its atexit
// destructor 0x142bf3480.
SettingT<INISettingCollection> bUseAllNonDefaultLoadScreensFirst("bUseAllNonDefaultLoadScreensFirst:Interface", false);
}   // namespace f4m_142acb890
