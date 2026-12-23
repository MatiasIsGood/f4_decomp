// src/f4staging/f4blk_142bd0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bd7360
namespace f4m_142bd7360 {
// src: PC_PDB_2019 0x142a9ab70: bDialogueActiveRefRequired. One definition, two functions: its dynamic initializer 0x142a9ab70 and its atexit
// destructor 0x142bd7360.
SettingT<INISettingCollection> bDialogueActiveRefRequired("bDialogueActiveRefRequired:Dialogue", true);
}   // namespace f4m_142bd7360

// @f4 0x142bd73a0
namespace f4m_142bd73a0 {
// src: PC_PDB_2019 0x142a9abd0: bDialogueSwingCameraNewPlayerInput. One definition, two functions: its dynamic initializer 0x142a9abd0 and its atexit
// destructor 0x142bd73a0.
SettingT<INISettingCollection> bDialogueSwingCameraNewPlayerInput("bDialogueSwingCameraNewPlayerInput:Dialogue", false);
}   // namespace f4m_142bd73a0

// @f4 0x142bd73e0
namespace f4m_142bd73e0 {
// src: PC_PDB_2019 0x142a9ac30: bDialogueUseFrustrumCheckNotPick. One definition, two functions: its dynamic initializer 0x142a9ac30 and its atexit
// destructor 0x142bd73e0.
SettingT<INISettingCollection> bDialogueUseFrustrumCheckNotPick("bDialogueUseFrustrumCheckNotPick:Dialogue", true);
}   // namespace f4m_142bd73e0

// @f4 0x142bd75f0
namespace f4m_142bd75f0 {
// src: PC_PDB_2019 0x142a9b210: uiMaxNumberFaceGenDetailsTextures. One definition, two functions: its dynamic initializer 0x142a9b210 and its atexit
// destructor 0x142bd75f0.
SettingT<INISettingCollection> uiMaxNumberFaceGenDetailsTextures("uiMaxNumberFaceGenDetailsTextures:FaceGen", 128u);
}   // namespace f4m_142bd75f0
