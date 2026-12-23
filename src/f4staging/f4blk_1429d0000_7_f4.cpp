// src/f4staging/f4blk_1429d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d7450
namespace f4m_1429d7450 {
// src: PC_PDB_2019 0x1429d7450: sInvalidTagString. One definition, two functions: its dynamic initializer 0x1429d7450 and its atexit
// destructor 0x142b6f1d0.
SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");
}   // namespace f4m_1429d7450

// @f4 0x1429d7c80
namespace f4m_1429d7c80 {
// src: PC_PDB_2019 0x1429d7c80: fDefaultActionPoints. One definition, two functions: its dynamic initializer 0x1429d7c80 and its atexit
// destructor 0x142b6f5b0.
SettingT<GameSettingCollection> fDefaultActionPoints("fDefaultActionPoints", 50.0f);
}   // namespace f4m_1429d7c80

// @f4 0x1429d7cf0
namespace f4m_1429d7cf0 {
// src: PC_PDB_2019 0x1429d7cf0: fDefaultHealth. One definition, two functions: its dynamic initializer 0x1429d7cf0 and its atexit
// destructor 0x142b6f5f0.
SettingT<GameSettingCollection> fDefaultHealth("fDefaultHealth", 50.0f);
}   // namespace f4m_1429d7cf0

// @f4 0x1429d7d60
namespace f4m_1429d7d60 {
// src: PC_PDB_2019 0x1429d7d60: fDefaultMass. One definition, two functions: its dynamic initializer 0x1429d7d60 and its atexit
// destructor 0x142b6f630.
SettingT<GameSettingCollection> fDefaultMass("fDefaultMass", 1.0f);
}   // namespace f4m_1429d7d60

// @f4 0x1429d7dd0
namespace f4m_1429d7dd0 {
// src: PC_PDB_2019 0x1429d7dd0: fDefaultStamina. One definition, two functions: its dynamic initializer 0x1429d7dd0 and its atexit
// destructor 0x142b6f670.
SettingT<GameSettingCollection> fDefaultStamina("fDefaultStamina", 50.0f);
}   // namespace f4m_1429d7dd0
