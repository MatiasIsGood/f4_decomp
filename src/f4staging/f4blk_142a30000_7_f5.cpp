// src/f4staging/f4blk_142a30000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a37d30
namespace f4m_142a37d30 {
// src: PC_PDB_2019 0x142a37d30: fActiveEffectConditionUpdateInterval. One definition, two functions: its dynamic initializer 0x142a37d30 and its atexit
// destructor 0x142ba67a0.
SettingT<GameSettingCollection> fActiveEffectConditionUpdateInterval("fActiveEffectConditionUpdateInterval", 1.0f);
}   // namespace f4m_142a37d30

// @f4 0x142a37da0
namespace f4m_142a37da0 {
// src: PC_PDB_2019 0x142a37da0: fAddictionUsageMonitorThreshold. One definition, two functions: its dynamic initializer 0x142a37da0 and its atexit
// destructor 0x142ba67e0.
SettingT<GameSettingCollection> fAddictionUsageMonitorThreshold("fAddictionUsageMonitorThreshold", 25.0f);
}   // namespace f4m_142a37da0

// @f4 0x142a37e10
namespace f4m_142a37e10 {
// src: PC_PDB_2019 0x142a37e10: fAlchemyGoldMult. One definition, two functions: its dynamic initializer 0x142a37e10 and its atexit
// destructor 0x142ba6820.
SettingT<GameSettingCollection> fAlchemyGoldMult("fAlchemyGoldMult", 1.0f);
}   // namespace f4m_142a37e10

// @f4 0x142a37ea0
namespace f4m_142a37ea0 {
// src: PC_PDB_2019 0x142a37ea0: fConcussionTimer. One definition, two functions: its dynamic initializer 0x142a37ea0 and its atexit
// destructor 0x142ba6860.
SettingT<GameSettingCollection> fConcussionTimer("fConcussionTimer", 15.0f);
}   // namespace f4m_142a37ea0

// @f4 0x142a37f10
namespace f4m_142a37f10 {
// src: PC_PDB_2019 0x142a37f10: fEnchantmentGoldMult. One definition, two functions: its dynamic initializer 0x142a37f10 and its atexit
// destructor 0x142ba68a0.
SettingT<GameSettingCollection> fEnchantmentGoldMult("fEnchantmentGoldMult", 1.0f);
}   // namespace f4m_142a37f10

// @f4 0x142a37f80
namespace f4m_142a37f80 {
// src: PC_PDB_2019 0x142a37f80: fHazardMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a37f80 and its atexit
// destructor 0x142ba68e0.
SettingT<GameSettingCollection> fHazardMaxWaitTime("fHazardMaxWaitTime", 3.0f);
}   // namespace f4m_142a37f80

// @f4 0x142a37ff0
namespace f4m_142a37ff0 {
// src: PC_PDB_2019 0x142a37ff0: fHazardSpacingMult. One definition, two functions: its dynamic initializer 0x142a37ff0 and its atexit
// destructor 0x142ba6920.
SettingT<GameSettingCollection> fHazardSpacingMult("fHazardSpacingMult", 0.8f);
}   // namespace f4m_142a37ff0
