// src/f4staging/f4blk_1429c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c8a50
namespace f4m_1429c8a50 {
// src: PC_PDB_2019 0x1429c8a50: fStagger1WeapAR. One definition, two functions: its dynamic initializer 0x1429c8a50 and its atexit
// destructor 0x142b66a90.
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
}   // namespace f4m_1429c8a50

// @f4 0x1429c8ac0
namespace f4m_1429c8ac0 {
// src: PC_PDB_2019 0x1429c8ac0: fStagger2WeapAR. One definition, two functions: its dynamic initializer 0x1429c8ac0 and its atexit
// destructor 0x142b66ad0.
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
}   // namespace f4m_1429c8ac0

// @f4 0x1429c8b30
namespace f4m_1429c8b30 {
// src: PC_PDB_2019 0x1429c8b30: fStaggerBowAR. One definition, two functions: its dynamic initializer 0x1429c8b30 and its atexit
// destructor 0x142b66b10.
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
}   // namespace f4m_1429c8b30
