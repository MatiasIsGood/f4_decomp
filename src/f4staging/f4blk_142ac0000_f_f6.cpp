// src/f4staging/f4blk_142ac0000_f_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acf060
namespace f4m_142acf060 {
// src: PC_PDB_2019 0x142acf060: bDialogueSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf060 and its atexit
// destructor 0x142bf55e0.
SettingT<INIPrefSettingCollection> bDialogueSubtitles_G("bDialogueSubtitles:Interface", false);
}   // namespace f4m_142acf060

// @f4 0x142acf0c0
namespace f4m_142acf0c0 {
// src: PC_PDB_2019 0x142acf0c0: bGeneralSubtitles_G. One definition, two functions: its dynamic initializer 0x142acf0c0 and its atexit
// destructor 0x142bf5620.
SettingT<INIPrefSettingCollection> bGeneralSubtitles_G("bGeneralSubtitles:Interface", false);
}   // namespace f4m_142acf0c0

// @f4 0x142acf410
namespace f4m_142acf410 {
// src: PC_PDB_2019 0x142acf410: bShowTutorials. One definition, two functions: its dynamic initializer 0x142acf410 and its atexit
// destructor 0x142bf5780.
SettingT<INISettingCollection> bShowTutorials("bShowTutorials:Interface", true);
}   // namespace f4m_142acf410
