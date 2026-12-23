// src/f4staging/f4blk_1429a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429af490
namespace f4m_1429af490 {
// src: PC_PDB_2019 0x1429af490: fLinePrimitiveWidth. One definition, two functions: its dynamic initializer 0x1429af490 and its atexit
// destructor 0x142b59950.
SettingT<INISettingCollection> fLinePrimitiveWidth("fLinePrimitiveWidth:Display", 8.0f);
}   // namespace f4m_1429af490

// @f4 0x1429af810
namespace f4m_1429af810 {
// src: PC_PDB_2019 0x1429af810: sHandToHandIcon. One definition, two functions: its dynamic initializer 0x1429af810 and its atexit
// destructor 0x142b59b20.
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
}   // namespace f4m_1429af810

// @f4 0x1429af930
namespace f4m_1429af930 {
// src: PC_PDB_2019 0x1429af930: bUseAttachRefController. One definition, two functions: its dynamic initializer 0x1429af930 and its atexit
// destructor 0x142b59b80.
SettingT<INISettingCollection> bUseAttachRefController("bUseAttachRefController:Animation", true);
}   // namespace f4m_1429af930
