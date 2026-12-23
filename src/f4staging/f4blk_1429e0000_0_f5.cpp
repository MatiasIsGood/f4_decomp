// src/f4staging/f4blk_1429e0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e0310
namespace f4m_1429e0310 {
// src: PC_PDB_2019 0x1429e0310: fAVDUnarmedDamageMult. One definition, two functions: its dynamic initializer 0x1429e0310 and its atexit
// destructor 0x142b74090.
SettingT<GameSettingCollection> fAVDUnarmedDamageMult("fAVDUnarmedDamageMult", 0.5f);
}   // namespace f4m_1429e0310

// @f4 0x1429e0700
namespace f4m_1429e0700 {
// src: PC_PDB_2019 0x1429e0700: fAggroRadiusViolatedCheckProjectileTime. One definition, two functions: its dynamic initializer 0x1429e0700 and its atexit
// destructor 0x142b742d0.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileTime("fAggroRadiusViolatedCheckProjectileTime", 0.1f);
}   // namespace f4m_1429e0700

// @f4 0x1429e0e90
namespace f4m_1429e0e90 {
// src: PC_PDB_2019 0x1429e0e90: fBleedoutCheck. One definition, two functions: its dynamic initializer 0x1429e0e90 and its atexit
// destructor 0x142b74710.
SettingT<GameSettingCollection> fBleedoutCheck("fBleedoutCheck", 1.0f);
}   // namespace f4m_1429e0e90
