// src/f4staging/f4blk_142a10000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a12020
namespace f4m_142a12020 {
// src: PC_PDB_2019 0x142a12020: fCombatTargetSelectorThreatDistanceMax. One definition, two functions: its dynamic initializer 0x142a12020 and its atexit
// destructor 0x142b90a50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMax("fCombatTargetSelectorThreatDistanceMax", 3072.0f);
}   // namespace f4m_142a12020

// @f4 0x142a12090
namespace f4m_142a12090 {
// src: PC_PDB_2019 0x142a12090: fCombatTargetSelectorThreatDistanceMin. One definition, two functions: its dynamic initializer 0x142a12090 and its atexit
// destructor 0x142b90a90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMin("fCombatTargetSelectorThreatDistanceMin", 1536.0f);
}   // namespace f4m_142a12090

// @f4 0x142a12100
namespace f4m_142a12100 {
// src: PC_PDB_2019 0x142a12100: fCombatTargetSelectorThreatDistanceMultMax. One definition, two functions: its dynamic initializer 0x142a12100 and its atexit
// destructor 0x142b90ad0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMax("fCombatTargetSelectorThreatDistanceMultMax", 0.25f);
}   // namespace f4m_142a12100

// @f4 0x142a12170
namespace f4m_142a12170 {
// src: PC_PDB_2019 0x142a12170: fCombatTargetSelectorThreatDistanceMultMin. One definition, two functions: its dynamic initializer 0x142a12170 and its atexit
// destructor 0x142b90b10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMin("fCombatTargetSelectorThreatDistanceMultMin", 1.0f);
}   // namespace f4m_142a12170

// @f4 0x142a121e0
namespace f4m_142a121e0 {
// src: PC_PDB_2019 0x142a121e0: fCombatTargetSelectorThreatEngagedDistanceOffset. One definition, two functions: its dynamic initializer 0x142a121e0 and its atexit
// destructor 0x142b90b50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatEngagedDistanceOffset("fCombatTargetSelectorThreatEngagedDistanceOffset", 768.0f);
}   // namespace f4m_142a121e0

// @f4 0x142a12250
namespace f4m_142a12250 {
// src: PC_PDB_2019 0x142a12250: fCombatTargetSelectorThreatPercent1. One definition, two functions: its dynamic initializer 0x142a12250 and its atexit
// destructor 0x142b90b90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent1("fCombatTargetSelectorThreatPercent1", 0.01f);
}   // namespace f4m_142a12250

// @f4 0x142a122c0
namespace f4m_142a122c0 {
// src: PC_PDB_2019 0x142a122c0: fCombatTargetSelectorThreatPercent2. One definition, two functions: its dynamic initializer 0x142a122c0 and its atexit
// destructor 0x142b90bd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent2("fCombatTargetSelectorThreatPercent2", 0.05f);
}   // namespace f4m_142a122c0

// @f4 0x142a12330
namespace f4m_142a12330 {
// src: PC_PDB_2019 0x142a12330: fCombatTargetSelectorThreatPercent3. One definition, two functions: its dynamic initializer 0x142a12330 and its atexit
// destructor 0x142b90c10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent3("fCombatTargetSelectorThreatPercent3", 0.1f);
}   // namespace f4m_142a12330

// @f4 0x142a123a0
namespace f4m_142a123a0 {
// src: PC_PDB_2019 0x142a123a0: fCombatTargetSelectorThreatPercent4. One definition, two functions: its dynamic initializer 0x142a123a0 and its atexit
// destructor 0x142b90c50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent4("fCombatTargetSelectorThreatPercent4", 0.25f);
}   // namespace f4m_142a123a0

// @f4 0x142a12410
namespace f4m_142a12410 {
// src: PC_PDB_2019 0x142a12410: fCombatTargetSelectorThreatPercent5. One definition, two functions: its dynamic initializer 0x142a12410 and its atexit
// destructor 0x142b90c90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent5("fCombatTargetSelectorThreatPercent5", 0.5f);
}   // namespace f4m_142a12410

// @f4 0x142a12480
namespace f4m_142a12480 {
// src: PC_PDB_2019 0x142a12480: fCombatTargetSelectorThreatPercentMemberHealthMultMax. One definition, two functions: its dynamic initializer 0x142a12480 and its atexit
// destructor 0x142b90cd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMax("fCombatTargetSelectorThreatPercentMemberHealthMultMax", 0.33f);
}   // namespace f4m_142a12480

// @f4 0x142a124f0
namespace f4m_142a124f0 {
// src: PC_PDB_2019 0x142a124f0: fCombatTargetSelectorThreatPercentMemberHealthMultMin. One definition, two functions: its dynamic initializer 0x142a124f0 and its atexit
// destructor 0x142b90d10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMin("fCombatTargetSelectorThreatPercentMemberHealthMultMin", 0.1f);
}   // namespace f4m_142a124f0

// @f4 0x142a12560
namespace f4m_142a12560 {
// src: PC_PDB_2019 0x142a12560: fCombatTargetSelectorUpdateTime. One definition, two functions: its dynamic initializer 0x142a12560 and its atexit
// destructor 0x142b90d50.
SettingT<GameSettingCollection> fCombatTargetSelectorUpdateTime("fCombatTargetSelectorUpdateTime", 1.0f);
}   // namespace f4m_142a12560

// @f4 0x142a125d0
namespace f4m_142a125d0 {
// src: PC_PDB_2019 0x142a125d0: fCombatTargetThreatenedDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a125d0 and its atexit
// destructor 0x142b90d90.
SettingT<GameSettingCollection> fCombatTargetThreatenedDistanceThreshold("fCombatTargetThreatenedDistanceThreshold", 512.0f);
}   // namespace f4m_142a125d0

// @f4 0x142a12640
namespace f4m_142a12640 {
// src: PC_PDB_2019 0x142a12640: fCombatTargetValidLastSeenTime. One definition, two functions: its dynamic initializer 0x142a12640 and its atexit
// destructor 0x142b90dd0.
SettingT<GameSettingCollection> fCombatTargetValidLastSeenTime("fCombatTargetValidLastSeenTime", 60.0f);
}   // namespace f4m_142a12640

// @f4 0x142a126b0
namespace f4m_142a126b0 {
// src: PC_PDB_2019 0x142a126b0: fCombatTargetVisibilityDecayRate. One definition, two functions: its dynamic initializer 0x142a126b0 and its atexit
// destructor 0x142b90e10.
SettingT<GameSettingCollection> fCombatTargetVisibilityDecayRate("fCombatTargetVisibilityDecayRate", 0.1f);
}   // namespace f4m_142a126b0

// @f4 0x142a12720
namespace f4m_142a12720 {
// src: PC_PDB_2019 0x142a12720: fCombatTargetVisibilityGrowthRate. One definition, two functions: its dynamic initializer 0x142a12720 and its atexit
// destructor 0x142b90e50.
SettingT<GameSettingCollection> fCombatTargetVisibilityGrowthRate("fCombatTargetVisibilityGrowthRate", 0.15f);
}   // namespace f4m_142a12720

// @f4 0x142a12790
namespace f4m_142a12790 {
// src: PC_PDB_2019 0x142a12790: fCombatThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12790 and its atexit
// destructor 0x142b90e90.
SettingT<GameSettingCollection> fCombatThreatAnticipateTime("fCombatThreatAnticipateTime", 1.0f);
}   // namespace f4m_142a12790

// @f4 0x142a12800
namespace f4m_142a12800 {
// src: PC_PDB_2019 0x142a12800: fCombatThreatBufferRadius. One definition, two functions: its dynamic initializer 0x142a12800 and its atexit
// destructor 0x142b90ed0.
SettingT<GameSettingCollection> fCombatThreatBufferRadius("fCombatThreatBufferRadius", 16.0f);
}   // namespace f4m_142a12800

// @f4 0x142a12870
namespace f4m_142a12870 {
// src: PC_PDB_2019 0x142a12870: fCombatThreatCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12870 and its atexit
// destructor 0x142b90f10.
SettingT<GameSettingCollection> fCombatThreatCacheVelocityTime("fCombatThreatCacheVelocityTime", 0.33f);
}   // namespace f4m_142a12870

// @f4 0x142a128e0
namespace f4m_142a128e0 {
// src: PC_PDB_2019 0x142a128e0: fCombatThreatCheckLocationTime. One definition, two functions: its dynamic initializer 0x142a128e0 and its atexit
// destructor 0x142b90f50.
SettingT<GameSettingCollection> fCombatThreatCheckLocationTime("fCombatThreatCheckLocationTime", 3.0f);
}   // namespace f4m_142a128e0

// @f4 0x142a12950
namespace f4m_142a12950 {
// src: PC_PDB_2019 0x142a12950: fCombatThreatCollisionMaximumMoveTime. One definition, two functions: its dynamic initializer 0x142a12950 and its atexit
// destructor 0x142b90f90.
SettingT<GameSettingCollection> fCombatThreatCollisionMaximumMoveTime("fCombatThreatCollisionMaximumMoveTime", 0.5f);
}   // namespace f4m_142a12950

// @f4 0x142a129c0
namespace f4m_142a129c0 {
// src: PC_PDB_2019 0x142a129c0: fCombatThreatDangerousObjectHealth. One definition, two functions: its dynamic initializer 0x142a129c0 and its atexit
// destructor 0x142b90fd0.
SettingT<GameSettingCollection> fCombatThreatDangerousObjectHealth("fCombatThreatDangerousObjectHealth", 30.0f);
}   // namespace f4m_142a129c0

// @f4 0x142a12a30
namespace f4m_142a12a30 {
// src: PC_PDB_2019 0x142a12a30: fCombatThreatExplosionDetectionDistance. One definition, two functions: its dynamic initializer 0x142a12a30 and its atexit
// destructor 0x142b91010.
SettingT<GameSettingCollection> fCombatThreatExplosionDetectionDistance("fCombatThreatExplosionDetectionDistance", 384.0f);
}   // namespace f4m_142a12a30

// @f4 0x142a12aa0
namespace f4m_142a12aa0 {
// src: PC_PDB_2019 0x142a12aa0: fCombatThreatExplosionExpireTime. One definition, two functions: its dynamic initializer 0x142a12aa0 and its atexit
// destructor 0x142b91050.
SettingT<GameSettingCollection> fCombatThreatExplosionExpireTime("fCombatThreatExplosionExpireTime", 1.0f);
}   // namespace f4m_142a12aa0

// @f4 0x142a12b10
namespace f4m_142a12b10 {
// src: PC_PDB_2019 0x142a12b10: fCombatThreatExplosionMinimumDamage. One definition, two functions: its dynamic initializer 0x142a12b10 and its atexit
// destructor 0x142b91090.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumDamage("fCombatThreatExplosionMinimumDamage", 20.0f);
}   // namespace f4m_142a12b10

// @f4 0x142a12d40
namespace f4m_142a12d40 {
// src: PC_PDB_2019 0x142a12d40: fCombatThreatLOFMaxLength. One definition, two functions: its dynamic initializer 0x142a12d40 and its atexit
// destructor 0x142b911d0.
SettingT<GameSettingCollection> fCombatThreatLOFMaxLength("fCombatThreatLOFMaxLength", 4096.0f);
}   // namespace f4m_142a12d40

// @f4 0x142a12f00
namespace f4m_142a12f00 {
// src: PC_PDB_2019 0x142a12f00: fCombatThreatMissedThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12f00 and its atexit
// destructor 0x142b912d0.
SettingT<GameSettingCollection> fCombatThreatMissedThreatAnticipateTime("fCombatThreatMissedThreatAnticipateTime", 0.25f);
}   // namespace f4m_142a12f00

// @f4 0x142a12f70
namespace f4m_142a12f70 {
// src: PC_PDB_2019 0x142a12f70: fCombatThreatMissedThreatRadius. One definition, two functions: its dynamic initializer 0x142a12f70 and its atexit
// destructor 0x142b91310.
SettingT<GameSettingCollection> fCombatThreatMissedThreatRadius("fCombatThreatMissedThreatRadius", 64.0f);
}   // namespace f4m_142a12f70
