// src/f4staging/f4blk_142a90000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9cb20
namespace f4m_142a9cb20 {
// src: PC_PDB_2019 0x142a9cb20: sSaveGameFaceScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb20 and its atexit
// destructor 0x142bd8260.
SettingT<INISettingCollection> sSaveGameFaceScreenshotName("sSaveGameFaceScreenshotName", "BGSSaveLoadHeader_FaceScreenshot");
}   // namespace f4m_142a9cb20

// @f4 0x142a9cb80
namespace f4m_142a9cb80 {
// src: PC_PDB_2019 0x142a9cb80: sSaveGameScreenshotName. One definition, two functions: its dynamic initializer 0x142a9cb80 and its atexit
// destructor 0x142bd82a0.
SettingT<INISettingCollection> sSaveGameScreenshotName("sSaveGameScreenshotName", "BGSSaveLoadHeader_Screenshot");
}   // namespace f4m_142a9cb80

// @f4 0x142a9cc40
namespace f4m_142a9cc40 {
// src: PC_PDB_2019 0x142a9cc40: bUseSaveGameHistory. One definition, two functions: its dynamic initializer 0x142a9cc40 and its atexit
// destructor 0x142bd82e0.
SettingT<INISettingCollection> bUseSaveGameHistory("bUseSaveGameHistory:SaveGame", false);
}   // namespace f4m_142a9cc40
