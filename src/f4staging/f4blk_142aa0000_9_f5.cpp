// src/f4staging/f4blk_142aa0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa9070
namespace f4m_142aa9070 {
// src: PC_PDB_2019 0x142aa9070: fMountDismountTimeoutG. One definition, two functions: its dynamic initializer 0x142aa9070 and its atexit
// destructor 0x142bdfdd0.
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);
}   // namespace f4m_142aa9070

// @f4 0x142aa90e0
namespace f4m_142aa90e0 {
// src: PC_PDB_2019 0x142aa90e0: fMovementBlockedTimer. One definition, two functions: its dynamic initializer 0x142aa90e0 and its atexit
// destructor 0x142bdfe10.
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
}   // namespace f4m_142aa90e0

// @f4 0x142aa9930
namespace f4m_142aa9930 {
// src: PC_PDB_2019 0x142aa9930: fHorseControlsDampenTimeMultiplierS. One definition, two functions: its dynamic initializer 0x142aa9930 and its atexit
// destructor 0x142be01c0.
SettingT<INISettingCollection> fHorseControlsDampenTimeMultiplierS("fHorseControlsDampenTimeMultiplier:Controls", 10.0f);
}   // namespace f4m_142aa9930
