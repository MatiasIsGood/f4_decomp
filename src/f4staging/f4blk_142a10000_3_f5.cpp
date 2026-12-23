// src/f4staging/f4blk_142a10000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a13050
namespace f4m_142a13050 {
// src: PC_PDB_2019 0x142a13050: fCombatThreatProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a13050 and its atexit
// destructor 0x142b91390.
SettingT<GameSettingCollection> fCombatThreatProjectileMaxDistance("fCombatThreatProjectileMaxDistance", 8192.0f);
}   // namespace f4m_142a13050

// @f4 0x142a130c0
namespace f4m_142a130c0 {
// src: PC_PDB_2019 0x142a130c0: fCombatThreatSetupPathAnticipateTime. One definition, two functions: its dynamic initializer 0x142a130c0 and its atexit
// destructor 0x142b913d0.
SettingT<GameSettingCollection> fCombatThreatSetupPathAnticipateTime("fCombatThreatSetupPathAnticipateTime", 0.5f);
}   // namespace f4m_142a130c0

// @f4 0x142a13130
namespace f4m_142a13130 {
// src: PC_PDB_2019 0x142a13130: fCombatThreatSetupPathAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a13130 and its atexit
// destructor 0x142b91410.
SettingT<GameSettingCollection> fCombatThreatSetupPathAvoidNodeCost("fCombatThreatSetupPathAvoidNodeCost", 1.5f);
}   // namespace f4m_142a13130

// @f4 0x142a13210
namespace f4m_142a13210 {
// src: PC_PDB_2019 0x142a13210: fCombatThreatSetupPathStartTime. One definition, two functions: its dynamic initializer 0x142a13210 and its atexit
// destructor 0x142b91490.
SettingT<GameSettingCollection> fCombatThreatSetupPathStartTime("fCombatThreatSetupPathStartTime", 0.25f);
}   // namespace f4m_142a13210

// @f4 0x142a13280
namespace f4m_142a13280 {
// src: PC_PDB_2019 0x142a13280: fCombatThreatTimedExplosionLength. One definition, two functions: its dynamic initializer 0x142a13280 and its atexit
// destructor 0x142b914d0.
SettingT<GameSettingCollection> fCombatThreatTimedExplosionLength("fCombatThreatTimedExplosionLength", 7.5f);
}   // namespace f4m_142a13280

// @f4 0x142a132f0
namespace f4m_142a132f0 {
// src: PC_PDB_2019 0x142a132f0: fCombatThreatUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a132f0 and its atexit
// destructor 0x142b91510.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMax("fCombatThreatUpdateTimeMax", 0.25f);
}   // namespace f4m_142a132f0

// @f4 0x142a13440
namespace f4m_142a13440 {
// src: PC_PDB_2019 0x142a13440: fCombatUnreachableTargetCheckTime. One definition, two functions: its dynamic initializer 0x142a13440 and its atexit
// destructor 0x142b915d0.
SettingT<GameSettingCollection> fCombatUnreachableTargetCheckTime("fCombatUnreachableTargetCheckTime", 1.0f);
}   // namespace f4m_142a13440

// @f4 0x142a134b0
namespace f4m_142a134b0 {
// src: PC_PDB_2019 0x142a134b0: fCombatUnreachableTargetCurrentScoreMult. One definition, two functions: its dynamic initializer 0x142a134b0 and its atexit
// destructor 0x142b91610.
SettingT<GameSettingCollection> fCombatUnreachableTargetCurrentScoreMult("fCombatUnreachableTargetCurrentScoreMult", 2.0f);
}   // namespace f4m_142a134b0

// @f4 0x142a13520
namespace f4m_142a13520 {
// src: PC_PDB_2019 0x142a13520: fCombatUnreachableTargetPlayerScoreMult. One definition, two functions: its dynamic initializer 0x142a13520 and its atexit
// destructor 0x142b91650.
SettingT<GameSettingCollection> fCombatUnreachableTargetPlayerScoreMult("fCombatUnreachableTargetPlayerScoreMult", 2.0f);
}   // namespace f4m_142a13520

// @f4 0x142a13590
namespace f4m_142a13590 {
// src: PC_PDB_2019 0x142a13590: fCombatUseTurretInitialUpdateTime. One definition, two functions: its dynamic initializer 0x142a13590 and its atexit
// destructor 0x142b91690.
SettingT<GameSettingCollection> fCombatUseTurretInitialUpdateTime("fCombatUseTurretInitialUpdateTime", 2.0f);
}   // namespace f4m_142a13590

// @f4 0x142a136e0
namespace f4m_142a136e0 {
// src: PC_PDB_2019 0x142a136e0: fCombatViewAngleThresholdMax. One definition, two functions: its dynamic initializer 0x142a136e0 and its atexit
// destructor 0x142b91750.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMax("fCombatViewAngleThresholdMax", 180.0f);
}   // namespace f4m_142a136e0

// @f4 0x142a13910
namespace f4m_142a13910 {
// src: PC_PDB_2019 0x142a13910: fCombatViewPathDistanceMax. One definition, two functions: its dynamic initializer 0x142a13910 and its atexit
// destructor 0x142b91890.
SettingT<GameSettingCollection> fCombatViewPathDistanceMax("fCombatViewPathDistanceMax", 256.0f);
}   // namespace f4m_142a13910

// @f4 0x142a139f0
namespace f4m_142a139f0 {
// src: PC_PDB_2019 0x142a139f0: fCombatViewPathLookAheadTime. One definition, two functions: its dynamic initializer 0x142a139f0 and its atexit
// destructor 0x142b91910.
SettingT<GameSettingCollection> fCombatViewPathLookAheadTime("fCombatViewPathLookAheadTime", 1.0f);
}   // namespace f4m_142a139f0

// @f4 0x142a13b40
namespace f4m_142a13b40 {
// src: PC_PDB_2019 0x142a13b40: fCombatViewPathWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a13b40 and its atexit
// destructor 0x142b919d0.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMin("fCombatViewPathWaitTimeMin", 2.5f);
}   // namespace f4m_142a13b40

// @f4 0x142a13bb0
namespace f4m_142a13bb0 {
// src: PC_PDB_2019 0x142a13bb0: fCombatViewTargetLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a13bb0 and its atexit
// destructor 0x142b91a10.
SettingT<GameSettingCollection> fCombatViewTargetLastSeenTimeLimit("fCombatViewTargetLastSeenTimeLimit", 5.0f);
}   // namespace f4m_142a13bb0

// @f4 0x142a13c20
namespace f4m_142a13c20 {
// src: PC_PDB_2019 0x142a13c20: fcombatRangedGunFireChargeUpdateTime. One definition, two functions: its dynamic initializer 0x142a13c20 and its atexit
// destructor 0x142b91a50.
SettingT<GameSettingCollection> fcombatRangedGunFireChargeUpdateTime("fcombatRangedGunFireChargeUpdateTime", 0.1f);
}   // namespace f4m_142a13c20
