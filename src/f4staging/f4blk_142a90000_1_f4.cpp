// src/f4staging/f4blk_142a90000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a91110
namespace f4m_142a91110 {
// src: PC_PDB_2019 0x142a91110: uPipboyConstraintHeight. One definition, two functions: its dynamic initializer 0x142a91110 and its atexit
// destructor 0x142bd3630.
SettingT<INISettingCollection> uPipboyConstraintHeight("uPipboyConstraintHeight:Pipboy", 510u);
}   // namespace f4m_142a91110

// @f4 0x142a91170
namespace f4m_142a91170 {
// src: PC_PDB_2019 0x142a91170: uPipboyConstraintHeight_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91170 and its atexit
// destructor 0x142bd3670.
SettingT<INISettingCollection> uPipboyConstraintHeight_PowerArmor("uPipboyConstraintHeight_PowerArmor:Pipboy", 380u);
}   // namespace f4m_142a91170

// @f4 0x142a911d0
namespace f4m_142a911d0 {
// src: PC_PDB_2019 0x142a911d0: uPipboyConstraintTLX. One definition, two functions: its dynamic initializer 0x142a911d0 and its atexit
// destructor 0x142bd36b0.
SettingT<INISettingCollection> uPipboyConstraintTLX("uPipboyConstraintTLX:Pipboy", 75u);
}   // namespace f4m_142a911d0

// @f4 0x142a91230
namespace f4m_142a91230 {
// src: PC_PDB_2019 0x142a91230: uPipboyConstraintTLX_PowerArmor. One definition, two functions: its dynamic initializer 0x142a91230 and its atexit
// destructor 0x142bd36f0.
SettingT<INISettingCollection> uPipboyConstraintTLX_PowerArmor("uPipboyConstraintTLX_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142a91230

// @f4 0x142a91290
namespace f4m_142a91290 {
// src: PC_PDB_2019 0x142a91290: uPipboyConstraintTLY. One definition, two functions: its dynamic initializer 0x142a91290 and its atexit
// destructor 0x142bd3730.
SettingT<INISettingCollection> uPipboyConstraintTLY("uPipboyConstraintTLY:Pipboy", 95u);
}   // namespace f4m_142a91290

// @f4 0x142a912f0
namespace f4m_142a912f0 {
// src: PC_PDB_2019 0x142a912f0: uPipboyConstraintTLY_PowerArmor. One definition, two functions: its dynamic initializer 0x142a912f0 and its atexit
// destructor 0x142bd3770.
SettingT<INISettingCollection> uPipboyConstraintTLY_PowerArmor("uPipboyConstraintTLY_PowerArmor:Pipboy", 160u);
}   // namespace f4m_142a912f0

// @f4 0x142a91350
namespace f4m_142a91350 {
// src: PC_PDB_2019 0x142a91350: uPipboyConstraintWidth. One definition, two functions: its dynamic initializer 0x142a91350 and its atexit
// destructor 0x142bd37b0.
SettingT<INISettingCollection> uPipboyConstraintWidth("uPipboyConstraintWidth:Pipboy", 725u);
}   // namespace f4m_142a91350

// @f4 0x142a913b0
namespace f4m_142a913b0 {
// src: PC_PDB_2019 0x142a913b0: uPipboyConstraintWidth_PowerArmor. One definition, two functions: its dynamic initializer 0x142a913b0 and its atexit
// destructor 0x142bd37f0.
SettingT<INISettingCollection> uPipboyConstraintWidth_PowerArmor("uPipboyConstraintWidth_PowerArmor:Pipboy", 555u);
}   // namespace f4m_142a913b0
