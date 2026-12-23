// src/f4staging/f4blk_142a10000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a10030
namespace f4m_142a10030 {
// src: PC_PDB_2019 0x142a10030: fCombatSuppressiveFireFallbackDistance. One definition, two functions: its dynamic initializer 0x142a10030 and its atexit
// destructor 0x142b8f810.
SettingT<GameSettingCollection> fCombatSuppressiveFireFallbackDistance("fCombatSuppressiveFireFallbackDistance", 384.0f);
}   // namespace f4m_142a10030

// @f4 0x142a102d0
namespace f4m_142a102d0 {
// src: PC_PDB_2019 0x142a102d0: fCombatSuppressiveFireReloadImmediateScoreMult. One definition, two functions: its dynamic initializer 0x142a102d0 and its atexit
// destructor 0x142b8f990.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadImmediateScoreMult("fCombatSuppressiveFireReloadImmediateScoreMult", 0.1f);
}   // namespace f4m_142a102d0

// @f4 0x142a10340
namespace f4m_142a10340 {
// src: PC_PDB_2019 0x142a10340: fCombatSuppressiveFireReloadScoreMult. One definition, two functions: its dynamic initializer 0x142a10340 and its atexit
// destructor 0x142b8f9d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadScoreMult("fCombatSuppressiveFireReloadScoreMult", 0.5f);
}   // namespace f4m_142a10340

// @f4 0x142a103b0
namespace f4m_142a103b0 {
// src: PC_PDB_2019 0x142a103b0: fCombatSuppressiveFireScoreAngle. One definition, two functions: its dynamic initializer 0x142a103b0 and its atexit
// destructor 0x142b8fa10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngle("fCombatSuppressiveFireScoreAngle", 30.0f);
}   // namespace f4m_142a103b0

// @f4 0x142a10490
namespace f4m_142a10490 {
// src: PC_PDB_2019 0x142a10490: fCombatSuppressiveFireScoreDistance. One definition, two functions: its dynamic initializer 0x142a10490 and its atexit
// destructor 0x142b8fa90.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistance("fCombatSuppressiveFireScoreDistance", 1024.0f);
}   // namespace f4m_142a10490

// @f4 0x142a10500
namespace f4m_142a10500 {
// src: PC_PDB_2019 0x142a10500: fCombatSuppressiveFireScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a10500 and its atexit
// destructor 0x142b8fad0.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistanceMax("fCombatSuppressiveFireScoreDistanceMax", 16.0f);
}   // namespace f4m_142a10500

// @f4 0x142a10570
namespace f4m_142a10570 {
// src: PC_PDB_2019 0x142a10570: fCombatSuppressiveFireScoreSelf. One definition, two functions: its dynamic initializer 0x142a10570 and its atexit
// destructor 0x142b8fb10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreSelf("fCombatSuppressiveFireScoreSelf", 0.05f);
}   // namespace f4m_142a10570

// @f4 0x142a105e0
namespace f4m_142a105e0 {
// src: PC_PDB_2019 0x142a105e0: fCombatSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x142a105e0 and its atexit
// destructor 0x142b8fb50.
SettingT<GameSettingCollection> fCombatSuppressiveFireThreatDistance("fCombatSuppressiveFireThreatDistance", 256.0f);
}   // namespace f4m_142a105e0

// @f4 0x142a10650
namespace f4m_142a10650 {
// src: PC_PDB_2019 0x142a10650: fCombatSurroundDistanceMax. One definition, two functions: its dynamic initializer 0x142a10650 and its atexit
// destructor 0x142b8fb90.
SettingT<GameSettingCollection> fCombatSurroundDistanceMax("fCombatSurroundDistanceMax", 384.0f);
}   // namespace f4m_142a10650

// @f4 0x142a106c0
namespace f4m_142a106c0 {
// src: PC_PDB_2019 0x142a106c0: fCombatSurroundDistanceMin. One definition, two functions: its dynamic initializer 0x142a106c0 and its atexit
// destructor 0x142b8fbd0.
SettingT<GameSettingCollection> fCombatSurroundDistanceMin("fCombatSurroundDistanceMin", 128.0f);
}   // namespace f4m_142a106c0

// @f4 0x142a107a0
namespace f4m_142a107a0 {
// src: PC_PDB_2019 0x142a107a0: fCombatTargetEngagedLastSeenTimeMax. One definition, two functions: its dynamic initializer 0x142a107a0 and its atexit
// destructor 0x142b8fc50.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMax("fCombatTargetEngagedLastSeenTimeMax", 8.0f);
}   // namespace f4m_142a107a0

// @f4 0x142a108f0
namespace f4m_142a108f0 {
// src: PC_PDB_2019 0x142a108f0: fCombatTargetLocationCurrentReservationDistanceMult. One definition, two functions: its dynamic initializer 0x142a108f0 and its atexit
// destructor 0x142b8fd10.
SettingT<GameSettingCollection> fCombatTargetLocationCurrentReservationDistanceMult("fCombatTargetLocationCurrentReservationDistanceMult", 0.75f);
}   // namespace f4m_142a108f0

// @f4 0x142a10ce0
namespace f4m_142a10ce0 {
// src: PC_PDB_2019 0x142a10ce0: fCombatTargetRecentlySeenTime. One definition, two functions: its dynamic initializer 0x142a10ce0 and its atexit
// destructor 0x142b8ff50.
SettingT<GameSettingCollection> fCombatTargetRecentlySeenTime("fCombatTargetRecentlySeenTime", 15.0f);
}   // namespace f4m_142a10ce0

// @f4 0x142a10d50
namespace f4m_142a10d50 {
// src: PC_PDB_2019 0x142a10d50: fCombatTargetRefValidMinDistance. One definition, two functions: its dynamic initializer 0x142a10d50 and its atexit
// destructor 0x142b8ff90.
SettingT<GameSettingCollection> fCombatTargetRefValidMinDistance("fCombatTargetRefValidMinDistance", 256.0f);
}   // namespace f4m_142a10d50

// @f4 0x142a10ea0
namespace f4m_142a10ea0 {
// src: PC_PDB_2019 0x142a10ea0: fCombatTargetSelectorDistanceHeightMult. One definition, two functions: its dynamic initializer 0x142a10ea0 and its atexit
// destructor 0x142b90050.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceHeightMult("fCombatTargetSelectorDistanceHeightMult", 2.0f);
}   // namespace f4m_142a10ea0

// @f4 0x142a10f10
namespace f4m_142a10f10 {
// src: PC_PDB_2019 0x142a10f10: fCombatTargetSelectorDistanceMax. One definition, two functions: its dynamic initializer 0x142a10f10 and its atexit
// destructor 0x142b90090.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceMax("fCombatTargetSelectorDistanceMax", 4096.0f);
}   // namespace f4m_142a10f10

// @f4 0x142a10f80
namespace f4m_142a10f80 {
// src: PC_PDB_2019 0x142a10f80: fCombatTargetSelectorFocusTargetDistance. One definition, two functions: its dynamic initializer 0x142a10f80 and its atexit
// destructor 0x142b900d0.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetDistance("fCombatTargetSelectorFocusTargetDistance", 512.0f);
}   // namespace f4m_142a10f80

// @f4 0x142a10ff0
namespace f4m_142a10ff0 {
// src: PC_PDB_2019 0x142a10ff0: fCombatTargetSelectorFocusTargetLastAttackTime. One definition, two functions: its dynamic initializer 0x142a10ff0 and its atexit
// destructor 0x142b90110.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetLastAttackTime("fCombatTargetSelectorFocusTargetLastAttackTime", 5.0f);
}   // namespace f4m_142a10ff0
