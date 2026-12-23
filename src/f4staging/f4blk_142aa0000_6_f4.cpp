// src/f4staging/f4blk_142aa0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa6610
namespace f4m_142aa6610 {
// src: PC_PDB_2019 0x142aa6610: iDetectionHighNumPicks. One definition, two functions: its dynamic initializer 0x142aa6610 and its atexit
// destructor 0x142bde530.
SettingT<INISettingCollection> iDetectionHighNumPicks("iDetectionHighNumPicks", 40);
}   // namespace f4m_142aa6610

// @f4 0x142aa6670
namespace f4m_142aa6670 {
// src: PC_PDB_2019 0x142aa6670: iDetectionPicks. One definition, two functions: its dynamic initializer 0x142aa6670 and its atexit
// destructor 0x142bde570.
SettingT<INISettingCollection> iDetectionPicks("iDetectionPicks:GamePlay", 21);
}   // namespace f4m_142aa6670

// @f4 0x142aa67f0
namespace f4m_142aa67f0 {
// src: PC_PDB_2019 0x142aa67f0: iShowHitVector. One definition, two functions: its dynamic initializer 0x142aa67f0 and its atexit
// destructor 0x142bde670.
SettingT<INISettingCollection> iShowHitVector("iShowHitVector:Combat", 0);
}   // namespace f4m_142aa67f0

// @f4 0x142aa6850
namespace f4m_142aa6850 {
// src: PC_PDB_2019 0x142aa6850: iUpdateActorsPerFrame. One definition, two functions: its dynamic initializer 0x142aa6850 and its atexit
// destructor 0x142bde6b0.
SettingT<INISettingCollection> iUpdateActorsPerFrame("iUpdateActorsPerFrame:HeadTracking", 10);
}   // namespace f4m_142aa6850

// @f4 0x142aa68b0
namespace f4m_142aa68b0 {
// src: PC_PDB_2019 0x142aa68b0: uAwakeSoundTransitionTimeMS. One definition, two functions: its dynamic initializer 0x142aa68b0 and its atexit
// destructor 0x142bde740.
SettingT<INISettingCollection> uAwakeSoundTransitionTimeMS("uAwakeSoundTransitionTimeMS:Audio", 500u);
}   // namespace f4m_142aa68b0

// @f4 0x142aa6910
namespace f4m_142aa6910 {
// src: PC_PDB_2019 0x142aa6910: uiAnimationVariableCacheSizeS. One definition, two functions: its dynamic initializer 0x142aa6910 and its atexit
// destructor 0x142bde780.
SettingT<INISettingCollection> uiAnimationVariableCacheSizeS("uVariableCacheSize:Animation", 64u);
}   // namespace f4m_142aa6910

// @f4 0x142aa6b00
namespace f4m_142aa6b00 {
// src: PC_PDB_2019 0x142aa6b00: bPlayerUnequipAttackCondition. One definition, two functions: its dynamic initializer 0x142aa6b00 and its atexit
// destructor 0x142bde870.
SettingT<INISettingCollection> bPlayerUnequipAttackCondition("bPlayerUnequipAttackCondition:Combat", true);
}   // namespace f4m_142aa6b00

// @f4 0x142aa6dd0
namespace f4m_142aa6dd0 {
// src: PC_PDB_2019 0x142aa6dd0: bCombatDisableAmmoUsage. One definition, two functions: its dynamic initializer 0x142aa6dd0 and its atexit
// destructor 0x142bdea60.
SettingT<INISettingCollection> bCombatDisableAmmoUsage("bCombatDisableAmmoUsage:Combat", false);
}   // namespace f4m_142aa6dd0

// @f4 0x142aa6e30
namespace f4m_142aa6e30 {
// src: PC_PDB_2019 0x142aa6e30: bPlayerAlwaysStaggered. One definition, two functions: its dynamic initializer 0x142aa6e30 and its atexit
// destructor 0x142bdeaa0.
SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);
}   // namespace f4m_142aa6e30
