// src/f4staging/f4blk_142ac0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac7b10
namespace f4m_142ac7b10 {
// src: PC_PDB_2019 0x142ac7b10: uConfirmContainerTakeAllMinimumItems. One definition, two functions: its dynamic initializer 0x142ac7b10 and its atexit
// destructor 0x142bf1040.
SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems("uConfirmContainerTakeAllMinimumItems:Interface", 11u);
}   // namespace f4m_142ac7b10

// @f4 0x142ac7cd0
namespace f4m_142ac7cd0 {
// src: PC_PDB_2019 0x142ac7cd0: sCreditsFile. One definition, two functions: its dynamic initializer 0x142ac7cd0 and its atexit
// destructor 0x142bf1100.
SettingT<INISettingCollection> sCreditsFile("sCreditsFile:Interface", "Interface/Credits.txt");
}   // namespace f4m_142ac7cd0

// @f4 0x142ac7ed0
namespace f4m_142ac7ed0 {
// src: PC_PDB_2019 0x142ac7ed0: bUseDialogueCursor. One definition, two functions: its dynamic initializer 0x142ac7ed0 and its atexit
// destructor 0x142bf1210.
SettingT<INISettingCollection> bUseDialogueCursor("bUseDialogueCursor:Dialogue", true);
}   // namespace f4m_142ac7ed0

// @f4 0x142ac7fc0
namespace f4m_142ac7fc0 {
// src: PC_PDB_2019 0x142ac7fc0: fDialogueScreenBottomDivider. One definition, two functions: its dynamic initializer 0x142ac7fc0 and its atexit
// destructor 0x142bf1290.
SettingT<INISettingCollection> fDialogueScreenBottomDivider("fDialogueScreenBottomDivider:Dialogue", 0.1f);
}   // namespace f4m_142ac7fc0
