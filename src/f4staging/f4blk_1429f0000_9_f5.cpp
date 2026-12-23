// src/f4staging/f4blk_1429f0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f90b0
namespace f4m_1429f90b0 {
// src: PC_PDB_2019 0x1429f90b0: fCombatCoverMantleHeightDeltaAbove. One definition, two functions: its dynamic initializer 0x1429f90b0 and its atexit
// destructor 0x142b82610.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaAbove("fCombatCoverMantleHeightDeltaAbove", 64.0f);
}   // namespace f4m_1429f90b0

// @f4 0x1429f93c0
namespace f4m_1429f93c0 {
// src: PC_PDB_2019 0x1429f93c0: fCombatCoverMinimumRangeSize. One definition, two functions: its dynamic initializer 0x1429f93c0 and its atexit
// destructor 0x142b827d0.
SettingT<GameSettingCollection> fCombatCoverMinimumRangeSize("fCombatCoverMinimumRangeSize", 128.0f);
}   // namespace f4m_1429f93c0

// @f4 0x1429f9660
namespace f4m_1429f9660 {
// src: PC_PDB_2019 0x1429f9660: fCombatCoverPairedRushDestinationRadius. One definition, two functions: its dynamic initializer 0x1429f9660 and its atexit
// destructor 0x142b82950.
SettingT<GameSettingCollection> fCombatCoverPairedRushDestinationRadius("fCombatCoverPairedRushDestinationRadius", 128.0f);
}   // namespace f4m_1429f9660
