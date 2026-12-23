// src/f4staging/f4blk_142a70000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a778a0
namespace f4m_142a778a0 {
// src: PC_PDB_2019 0x142a778a0: fUIFlatModel_TranslateX. One definition, two functions: its dynamic initializer 0x142a778a0 and its atexit
// destructor 0x142bc7b70.
SettingT<INISettingCollection> fUIFlatModel_TranslateX("fUIFlatModel_TranslateX:Interface", 0.0f);
}   // namespace f4m_142a778a0

// @f4 0x142a77910
namespace f4m_142a77910 {
// src: PC_PDB_2019 0x142a77910: fUIFlatModel_TranslateY. One definition, two functions: its dynamic initializer 0x142a77910 and its atexit
// destructor 0x142bc7bb0.
SettingT<INISettingCollection> fUIFlatModel_TranslateY("fUIFlatModel_TranslateY:Interface", 350.0f);
}   // namespace f4m_142a77910

// @f4 0x142a77980
namespace f4m_142a77980 {
// src: PC_PDB_2019 0x142a77980: fUIFlatModel_TranslateZ. One definition, two functions: its dynamic initializer 0x142a77980 and its atexit
// destructor 0x142bc7bf0.
SettingT<INISettingCollection> fUIFlatModel_TranslateZ("fUIFlatModel_TranslateZ:Interface", 0.0f);
}   // namespace f4m_142a77980
