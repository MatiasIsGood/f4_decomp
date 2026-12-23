// src/f4staging/f4blk_142a10000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a18040
namespace f4m_142a18040 {
// src: PC_PDB_2019 0x142a18040: fBloodSplatterDuration. One definition, two functions: its dynamic initializer 0x142a18040 and its atexit
// destructor 0x142b93ff0.
SettingT<GameSettingCollection> fBloodSplatterDuration("fBloodSplatterDuration", 5.0f);
}   // namespace f4m_142a18040

// @f4 0x142a185f0
namespace f4m_142a185f0 {
// src: PC_PDB_2019 0x142a185f0: fCheckPositionFallDistance. One definition, two functions: its dynamic initializer 0x142a185f0 and its atexit
// destructor 0x142b94330.
SettingT<GameSettingCollection> fCheckPositionFallDistance("fCheckPositionFallDistance", 72.0f);
}   // namespace f4m_142a185f0

// @f4 0x142a18660
namespace f4m_142a18660 {
// src: PC_PDB_2019 0x142a18660: fCombatAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18660 and its atexit
// destructor 0x142b94370.
SettingT<GameSettingCollection> fCombatAbsoluteMaxRangeMult("fCombatAbsoluteMaxRangeMult", 1.5f);
}   // namespace f4m_142a18660

// @f4 0x142a186d0
namespace f4m_142a186d0 {
// src: PC_PDB_2019 0x142a186d0: fCombatAccuracyBlindFireMult. One definition, two functions: its dynamic initializer 0x142a186d0 and its atexit
// destructor 0x142b943b0.
SettingT<GameSettingCollection> fCombatAccuracyBlindFireMult("fCombatAccuracyBlindFireMult", 0.25f);
}   // namespace f4m_142a186d0

// @f4 0x142a187b0
namespace f4m_142a187b0 {
// src: PC_PDB_2019 0x142a187b0: fCombatAccuracyGroupMultMin. One definition, two functions: its dynamic initializer 0x142a187b0 and its atexit
// destructor 0x142b94430.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMin("fCombatAccuracyGroupMultMin", 1.0f);
}   // namespace f4m_142a187b0

// @f4 0x142a18b30
namespace f4m_142a18b30 {
// src: PC_PDB_2019 0x142a18b30: fCombatBetweenAdvanceTimer. One definition, two functions: its dynamic initializer 0x142a18b30 and its atexit
// destructor 0x142b94630.
SettingT<GameSettingCollection> fCombatBetweenAdvanceTimer("fCombatBetweenAdvanceTimer", 2.0f);
}   // namespace f4m_142a18b30

// @f4 0x142a18cf0
namespace f4m_142a18cf0 {
// src: PC_PDB_2019 0x142a18cf0: fCombatClusterUpdateTime. One definition, two functions: its dynamic initializer 0x142a18cf0 and its atexit
// destructor 0x142b94730.
SettingT<GameSettingCollection> fCombatClusterUpdateTime("fCombatClusterUpdateTime", 1.0f);
}   // namespace f4m_142a18cf0

// @f4 0x142a18d60
namespace f4m_142a18d60 {
// src: PC_PDB_2019 0x142a18d60: fCombatCollectAlliesTimer. One definition, two functions: its dynamic initializer 0x142a18d60 and its atexit
// destructor 0x142b94770.
SettingT<GameSettingCollection> fCombatCollectAlliesTimer("fCombatCollectAlliesTimer", 1.0f);
}   // namespace f4m_142a18d60

// @f4 0x142a18dd0
namespace f4m_142a18dd0 {
// src: PC_PDB_2019 0x142a18dd0: fCombatConfidenceModifierMax. One definition, two functions: its dynamic initializer 0x142a18dd0 and its atexit
// destructor 0x142b947b0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMax("fCombatConfidenceModifierMax", 0.5f);
}   // namespace f4m_142a18dd0

// @f4 0x142a18e40
namespace f4m_142a18e40 {
// src: PC_PDB_2019 0x142a18e40: fCombatConfidenceModifierMin. One definition, two functions: its dynamic initializer 0x142a18e40 and its atexit
// destructor 0x142b947f0.
SettingT<GameSettingCollection> fCombatConfidenceModifierMin("fCombatConfidenceModifierMin", -0.5f);
}   // namespace f4m_142a18e40

// @f4 0x142a18eb0
namespace f4m_142a18eb0 {
// src: PC_PDB_2019 0x142a18eb0: fCombatCoverMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18eb0 and its atexit
// destructor 0x142b94830.
SettingT<GameSettingCollection> fCombatCoverMaxRangeMult("fCombatCoverMaxRangeMult", 1.5f);
}   // namespace f4m_142a18eb0

// @f4 0x142a18f90
namespace f4m_142a18f90 {
// src: PC_PDB_2019 0x142a18f90: fCombatDamageBonusMeleeSneakingMult. One definition, two functions: its dynamic initializer 0x142a18f90 and its atexit
// destructor 0x142b948b0.
SettingT<GameSettingCollection> fCombatDamageBonusMeleeSneakingMult("fCombatDamageBonusMeleeSneakingMult", 5.0f);
}   // namespace f4m_142a18f90
