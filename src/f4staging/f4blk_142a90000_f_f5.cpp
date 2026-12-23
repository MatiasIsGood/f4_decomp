// src/f4staging/f4blk_142a90000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9f0f0
namespace f4m_142a9f0f0 {
// src: PC_PDB_2019 0x142a9f0f0: fDDUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142a9f0f0 and its atexit
// destructor 0x142bd9670.
SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);
}   // namespace f4m_142a9f0f0
