// src/f4staging/f4blk_1429f0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f61e0
namespace f4m_1429f61e0 {
// src: PC_PDB_2019 0x1429f61e0: fCombatCoverAttackStopAttackedTime. One definition, two functions: its dynamic initializer 0x1429f61e0 and its atexit
// destructor 0x142b80b50.
SettingT<GameSettingCollection> fCombatCoverAttackStopAttackedTime("fCombatCoverAttackStopAttackedTime", 0.5f);
}   // namespace f4m_1429f61e0

// @f4 0x1429f6bf0
namespace f4m_1429f6bf0 {
// src: PC_PDB_2019 0x1429f6bf0: fCombatCoverBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f6bf0 and its atexit
// destructor 0x142b81110.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMin("fCombatCoverBlindFireChanceMin", 0.05f);
}   // namespace f4m_1429f6bf0

// @f4 0x1429f6cd0
namespace f4m_1429f6cd0 {
// src: PC_PDB_2019 0x1429f6cd0: fCombatCoverBlindFireMinRateOfFire. One definition, two functions: its dynamic initializer 0x1429f6cd0 and its atexit
// destructor 0x142b81190.
SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire("fCombatCoverBlindFireMinRateOfFire", 1.0f);
}   // namespace f4m_1429f6cd0

// @f4 0x1429f6db0
namespace f4m_1429f6db0 {
// src: PC_PDB_2019 0x1429f6db0: fCombatCoverBlindFireThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f6db0 and its atexit
// destructor 0x142b81210.
SettingT<GameSettingCollection> fCombatCoverBlindFireThreatenedBonus("fCombatCoverBlindFireThreatenedBonus", 0.5f);
}   // namespace f4m_1429f6db0

// @f4 0x1429f6e90
namespace f4m_1429f6e90 {
// src: PC_PDB_2019 0x1429f6e90: fCombatCoverBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f6e90 and its atexit
// destructor 0x142b81290.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMin("fCombatCoverBlindFireTimeMin", 2.0f);
}   // namespace f4m_1429f6e90
