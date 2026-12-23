// src/f4staging/f4blk_142be0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142beb0f0
namespace f4m_142beb0f0 {
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
}   // namespace f4m_142beb0f0

// @f4 0x142beb130
namespace f4m_142beb130 {
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
}   // namespace f4m_142beb130

// @f4 0x142beb170
namespace f4m_142beb170 {
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
}   // namespace f4m_142beb170

// @f4 0x142beb1b0
namespace f4m_142beb1b0 {
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
}   // namespace f4m_142beb1b0

// @f4 0x142beb1f0
namespace f4m_142beb1f0 {
// src: PC_PDB_2019 0x142abb5e0: fDebugCombatTextSize. One definition, two functions: its dynamic initializer 0x142abb5e0 and its atexit
// destructor 0x142beb1f0.
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
}   // namespace f4m_142beb1f0

// @f4 0x142beb230
namespace f4m_142beb230 {
// src: PC_PDB_2019 0x142abb650: fLowPerfCombatantVoiceDistance. One definition, two functions: its dynamic initializer 0x142abb650 and its atexit
// destructor 0x142beb230.
SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
}   // namespace f4m_142beb230

// @f4 0x142beb270
namespace f4m_142beb270 {
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
}   // namespace f4m_142beb270
