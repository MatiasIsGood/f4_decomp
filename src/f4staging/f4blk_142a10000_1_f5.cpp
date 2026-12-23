// src/f4staging/f4blk_142a10000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a11060
namespace f4m_142a11060 {
// src: PC_PDB_2019 0x142a11060: fCombatTargetSelectorLastAttackTimeLimit. One definition, two functions: its dynamic initializer 0x142a11060 and its atexit
// destructor 0x142b90150.
SettingT<GameSettingCollection> fCombatTargetSelectorLastAttackTimeLimit("fCombatTargetSelectorLastAttackTimeLimit", 5.0f);
}   // namespace f4m_142a11060

// @f4 0x142a110d0
namespace f4m_142a110d0 {
// src: PC_PDB_2019 0x142a110d0: fCombatTargetSelectorLastKnownTimeLimit. One definition, two functions: its dynamic initializer 0x142a110d0 and its atexit
// destructor 0x142b90190.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeLimit("fCombatTargetSelectorLastKnownTimeLimit", 1.0f);
}   // namespace f4m_142a110d0

// @f4 0x142a11140
namespace f4m_142a11140 {
// src: PC_PDB_2019 0x142a11140: fCombatTargetSelectorLastKnownTimeMax. One definition, two functions: its dynamic initializer 0x142a11140 and its atexit
// destructor 0x142b901d0.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeMax("fCombatTargetSelectorLastKnownTimeMax", 120.0f);
}   // namespace f4m_142a11140

// @f4 0x142a111b0
namespace f4m_142a111b0 {
// src: PC_PDB_2019 0x142a111b0: fCombatTargetSelectorLastSuspectedTimeLimit. One definition, two functions: its dynamic initializer 0x142a111b0 and its atexit
// destructor 0x142b90210.
SettingT<GameSettingCollection> fCombatTargetSelectorLastSuspectedTimeLimit("fCombatTargetSelectorLastSuspectedTimeLimit", 30.0f);
}   // namespace f4m_142a111b0

// @f4 0x142a11220
namespace f4m_142a11220 {
// src: PC_PDB_2019 0x142a11220: fCombatTargetSelectorOptimalRangeMult. One definition, two functions: its dynamic initializer 0x142a11220 and its atexit
// destructor 0x142b90250.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeMult("fCombatTargetSelectorOptimalRangeMult", 0.5f);
}   // namespace f4m_142a11220

// @f4 0x142a11290
namespace f4m_142a11290 {
// src: PC_PDB_2019 0x142a11290: fCombatTargetSelectorOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x142a11290 and its atexit
// destructor 0x142b90290.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeOffset("fCombatTargetSelectorOptimalRangeOffset", 384.0f);
}   // namespace f4m_142a11290

// @f4 0x142a11370
namespace f4m_142a11370 {
// src: PC_PDB_2019 0x142a11370: fCombatTargetSelectorScore360LOS. One definition, two functions: its dynamic initializer 0x142a11370 and its atexit
// destructor 0x142b90310.
SettingT<GameSettingCollection> fCombatTargetSelectorScore360LOS("fCombatTargetSelectorScore360LOS", 1000.0f);
}   // namespace f4m_142a11370

// @f4 0x142a113e0
namespace f4m_142a113e0 {
// src: PC_PDB_2019 0x142a113e0: fCombatTargetSelectorScoreCurrentTarget. One definition, two functions: its dynamic initializer 0x142a113e0 and its atexit
// destructor 0x142b90350.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreCurrentTarget("fCombatTargetSelectorScoreCurrentTarget", 100.0f);
}   // namespace f4m_142a113e0

// @f4 0x142a116f0
namespace f4m_142a116f0 {
// src: PC_PDB_2019 0x142a116f0: fCombatTargetSelectorScoreTargetClose. One definition, two functions: its dynamic initializer 0x142a116f0 and its atexit
// destructor 0x142b90510.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetClose("fCombatTargetSelectorScoreTargetClose", 50.0f);
}   // namespace f4m_142a116f0

// @f4 0x142a117d0
namespace f4m_142a117d0 {
// src: PC_PDB_2019 0x142a117d0: fCombatTargetSelectorScoreTargetDying. One definition, two functions: its dynamic initializer 0x142a117d0 and its atexit
// destructor 0x142b90590.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDying("fCombatTargetSelectorScoreTargetDying", -500.0f);
}   // namespace f4m_142a117d0

// @f4 0x142a11ae0
namespace f4m_142a11ae0 {
// src: PC_PDB_2019 0x142a11ae0: fCombatTargetSelectorScoreTargetUnreachable. One definition, two functions: its dynamic initializer 0x142a11ae0 and its atexit
// destructor 0x142b90750.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetUnreachable("fCombatTargetSelectorScoreTargetUnreachable", -2000.0f);
}   // namespace f4m_142a11ae0

// @f4 0x142a11b50
namespace f4m_142a11b50 {
// src: PC_PDB_2019 0x142a11b50: fCombatTargetSelectorScoreThreatPercent1. One definition, two functions: its dynamic initializer 0x142a11b50 and its atexit
// destructor 0x142b90790.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent1("fCombatTargetSelectorScoreThreatPercent1", -500.0f);
}   // namespace f4m_142a11b50

// @f4 0x142a11bc0
namespace f4m_142a11bc0 {
// src: PC_PDB_2019 0x142a11bc0: fCombatTargetSelectorScoreThreatPercent2. One definition, two functions: its dynamic initializer 0x142a11bc0 and its atexit
// destructor 0x142b907d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent2("fCombatTargetSelectorScoreThreatPercent2", -250.0f);
}   // namespace f4m_142a11bc0

// @f4 0x142a11c30
namespace f4m_142a11c30 {
// src: PC_PDB_2019 0x142a11c30: fCombatTargetSelectorScoreThreatPercent3. One definition, two functions: its dynamic initializer 0x142a11c30 and its atexit
// destructor 0x142b90810.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent3("fCombatTargetSelectorScoreThreatPercent3", 0.0f);
}   // namespace f4m_142a11c30

// @f4 0x142a11ca0
namespace f4m_142a11ca0 {
// src: PC_PDB_2019 0x142a11ca0: fCombatTargetSelectorScoreThreatPercent4. One definition, two functions: its dynamic initializer 0x142a11ca0 and its atexit
// destructor 0x142b90850.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent4("fCombatTargetSelectorScoreThreatPercent4", 150.0f);
}   // namespace f4m_142a11ca0

// @f4 0x142a11d10
namespace f4m_142a11d10 {
// src: PC_PDB_2019 0x142a11d10: fCombatTargetSelectorScoreThreatPercent5. One definition, two functions: its dynamic initializer 0x142a11d10 and its atexit
// destructor 0x142b90890.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent5("fCombatTargetSelectorScoreThreatPercent5", 250.0f);
}   // namespace f4m_142a11d10

// @f4 0x142a11d80
namespace f4m_142a11d80 {
// src: PC_PDB_2019 0x142a11d80: fCombatTargetSelectorScoreUndetected. One definition, two functions: its dynamic initializer 0x142a11d80 and its atexit
// destructor 0x142b908d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreUndetected("fCombatTargetSelectorScoreUndetected", -100000.0f);
}   // namespace f4m_142a11d80

// @f4 0x142a11df0
namespace f4m_142a11df0 {
// src: PC_PDB_2019 0x142a11df0: fCombatTargetSelectorScoreWeaponType. One definition, two functions: its dynamic initializer 0x142a11df0 and its atexit
// destructor 0x142b90910.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreWeaponType("fCombatTargetSelectorScoreWeaponType", 100.0f);
}   // namespace f4m_142a11df0

// @f4 0x142a11e60
namespace f4m_142a11e60 {
// src: PC_PDB_2019 0x142a11e60: fCombatTargetSelectorSwitchedUpdateTime. One definition, two functions: its dynamic initializer 0x142a11e60 and its atexit
// destructor 0x142b90950.
SettingT<GameSettingCollection> fCombatTargetSelectorSwitchedUpdateTime("fCombatTargetSelectorSwitchedUpdateTime", 3.0f);
}   // namespace f4m_142a11e60

// @f4 0x142a11ed0
namespace f4m_142a11ed0 {
// src: PC_PDB_2019 0x142a11ed0: fCombatTargetSelectorTargetBehindLastAttackTime. One definition, two functions: its dynamic initializer 0x142a11ed0 and its atexit
// destructor 0x142b90990.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetBehindLastAttackTime("fCombatTargetSelectorTargetBehindLastAttackTime", 5.0f);
}   // namespace f4m_142a11ed0

// @f4 0x142a11f40
namespace f4m_142a11f40 {
// src: PC_PDB_2019 0x142a11f40: fCombatTargetSelectorTargetCloseDistance. One definition, two functions: its dynamic initializer 0x142a11f40 and its atexit
// destructor 0x142b909d0.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetCloseDistance("fCombatTargetSelectorTargetCloseDistance", 256.0f);
}   // namespace f4m_142a11f40

// @f4 0x142a11fb0
namespace f4m_142a11fb0 {
// src: PC_PDB_2019 0x142a11fb0: fCombatTargetSelectorTargetDirectionCone. One definition, two functions: its dynamic initializer 0x142a11fb0 and its atexit
// destructor 0x142b90a10.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetDirectionCone("fCombatTargetSelectorTargetDirectionCone", 120.0f);
}   // namespace f4m_142a11fb0
