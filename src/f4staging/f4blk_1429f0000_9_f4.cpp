// src/f4staging/f4blk_1429f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f9040
namespace f4m_1429f9040 {
// src: PC_PDB_2019 0x1429f9040: fCombatCoverMantleCollisionQueryTestOffset. One definition, two functions: its dynamic initializer 0x1429f9040 and its atexit
// destructor 0x142b825d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryTestOffset("fCombatMantleCollisionQueryTestOffset", 4.0f);
}   // namespace f4m_1429f9040

// @f4 0x1429f9120
namespace f4m_1429f9120 {
// src: PC_PDB_2019 0x1429f9120: fCombatCoverMantleHeightDeltaBelow. One definition, two functions: its dynamic initializer 0x1429f9120 and its atexit
// destructor 0x142b82650.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaBelow("fCombatCoverMantleHeightDeltaBelow", 32.0f);
}   // namespace f4m_1429f9120

// @f4 0x1429f9190
namespace f4m_1429f9190 {
// src: PC_PDB_2019 0x1429f9190: fCombatCoverMidPointMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f9190 and its atexit
// destructor 0x142b82690.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer("fCombatCoverMidPointMaxRangeBuffer", 256.0f);
}   // namespace f4m_1429f9190

// @f4 0x1429f9200
namespace f4m_1429f9200 {
// src: PC_PDB_2019 0x1429f9200: fCombatCoverMidPointMaxThreatAngle. One definition, two functions: its dynamic initializer 0x1429f9200 and its atexit
// destructor 0x142b826d0.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxThreatAngle("fCombatCoverMidPointMaxThreatAngle", 75.0f);
}   // namespace f4m_1429f9200

// @f4 0x1429f9270
namespace f4m_1429f9270 {
// src: PC_PDB_2019 0x1429f9270: fCombatCoverMinHeightMult. One definition, two functions: its dynamic initializer 0x1429f9270 and its atexit
// destructor 0x142b82710.
SettingT<GameSettingCollection> fCombatCoverMinHeightMult("fCombatCoverMinHeightMult", 0.5f);
}   // namespace f4m_1429f9270

// @f4 0x1429f92e0
namespace f4m_1429f92e0 {
// src: PC_PDB_2019 0x1429f92e0: fCombatCoverMinimumActiveRange. One definition, two functions: its dynamic initializer 0x1429f92e0 and its atexit
// destructor 0x142b82750.
SettingT<GameSettingCollection> fCombatCoverMinimumActiveRange("fCombatCoverMinimumActiveRange", 192.0f);
}   // namespace f4m_1429f92e0

// @f4 0x1429f9350
namespace f4m_1429f9350 {
// src: PC_PDB_2019 0x1429f9350: fCombatCoverMinimumRange. One definition, two functions: its dynamic initializer 0x1429f9350 and its atexit
// destructor 0x142b82790.
SettingT<GameSettingCollection> fCombatCoverMinimumRange("fCombatCoverMinimumRange", 512.0f);
}   // namespace f4m_1429f9350

// @f4 0x1429f9430
namespace f4m_1429f9430 {
// src: PC_PDB_2019 0x1429f9430: fCombatCoverObstacleMovedTime. One definition, two functions: its dynamic initializer 0x1429f9430 and its atexit
// destructor 0x142b82810.
SettingT<GameSettingCollection> fCombatCoverObstacleMovedTime("fCombatCoverObstacleMovedTime", 1.0f);
}   // namespace f4m_1429f9430

// @f4 0x1429f94a0
namespace f4m_1429f94a0 {
// src: PC_PDB_2019 0x1429f94a0: fCombatCoverPairedRushChanceMax. One definition, two functions: its dynamic initializer 0x1429f94a0 and its atexit
// destructor 0x142b82850.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMax("fCombatCoverPairedRushChanceMax", 1.0f);
}   // namespace f4m_1429f94a0

// @f4 0x1429f9510
namespace f4m_1429f9510 {
// src: PC_PDB_2019 0x1429f9510: fCombatCoverPairedRushChanceMid. One definition, two functions: its dynamic initializer 0x1429f9510 and its atexit
// destructor 0x142b82890.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMid("fCombatCoverPairedRushChanceMid", 0.75f);
}   // namespace f4m_1429f9510

// @f4 0x1429f9580
namespace f4m_1429f9580 {
// src: PC_PDB_2019 0x1429f9580: fCombatCoverPairedRushChanceMin. One definition, two functions: its dynamic initializer 0x1429f9580 and its atexit
// destructor 0x142b828d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMin("fCombatCoverPairedRushChanceMin", 0.25f);
}   // namespace f4m_1429f9580

// @f4 0x1429f95f0
namespace f4m_1429f95f0 {
// src: PC_PDB_2019 0x1429f95f0: fCombatCoverPairedRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f95f0 and its atexit
// destructor 0x142b82910.
SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime("fCombatCoverPairedRushCoverSearchDelayTime", 10.0f);
}   // namespace f4m_1429f95f0

// @f4 0x1429f96d0
namespace f4m_1429f96d0 {
// src: PC_PDB_2019 0x1429f96d0: fCombatCoverPairedRushFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429f96d0 and its atexit
// destructor 0x142b82990.
SettingT<GameSettingCollection> fCombatCoverPairedRushFindPartnerDistance("fCombatCoverPairedRushFindPartnerDistance", 768.0f);
}   // namespace f4m_1429f96d0

// @f4 0x1429f9740
namespace f4m_1429f9740 {
// src: PC_PDB_2019 0x1429f9740: fCombatCoverPairedRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9740 and its atexit
// destructor 0x142b829d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime("fCombatCoverPairedRushInitialUpdateTime", 2.0f);
}   // namespace f4m_1429f9740

// @f4 0x1429f97b0
namespace f4m_1429f97b0 {
// src: PC_PDB_2019 0x1429f97b0: fCombatCoverPairedRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f97b0 and its atexit
// destructor 0x142b82a10.
SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime("fCombatCoverPairedRushUpdateTime", 1.0f);
}   // namespace f4m_1429f97b0

// @f4 0x1429f9820
namespace f4m_1429f9820 {
// src: PC_PDB_2019 0x1429f9820: fCombatCoverPairedRushVisibilityMax. One definition, two functions: its dynamic initializer 0x1429f9820 and its atexit
// destructor 0x142b82a50.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMax("fCombatCoverPairedRushVisibilityMax", 0.5f);
}   // namespace f4m_1429f9820

// @f4 0x1429f9890
namespace f4m_1429f9890 {
// src: PC_PDB_2019 0x1429f9890: fCombatCoverPairedRushVisibilityMin. One definition, two functions: its dynamic initializer 0x1429f9890 and its atexit
// destructor 0x142b82a90.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMin("fCombatCoverPairedRushVisibilityMin", 0.1f);
}   // namespace f4m_1429f9890

// @f4 0x1429f9900
namespace f4m_1429f9900 {
// src: PC_PDB_2019 0x1429f9900: fCombatCoverPairedRushVisibilityMultMax. One definition, two functions: its dynamic initializer 0x1429f9900 and its atexit
// destructor 0x142b82ad0.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMax("fCombatCoverPairedRushVisibilityMultMax", 1.0f);
}   // namespace f4m_1429f9900

// @f4 0x1429f9970
namespace f4m_1429f9970 {
// src: PC_PDB_2019 0x1429f9970: fCombatCoverPairedRushVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429f9970 and its atexit
// destructor 0x142b82b10.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMin("fCombatCoverPairedRushVisibilityMultMin", 0.0f);
}   // namespace f4m_1429f9970

// @f4 0x1429f99e0
namespace f4m_1429f99e0 {
// src: PC_PDB_2019 0x1429f99e0: fCombatCoverRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f99e0 and its atexit
// destructor 0x142b82b50.
SettingT<GameSettingCollection> fCombatCoverRangeMultMax("fCombatCoverRangeMultMax", 1.25f);
}   // namespace f4m_1429f99e0

// @f4 0x1429f9a50
namespace f4m_1429f9a50 {
// src: PC_PDB_2019 0x1429f9a50: fCombatCoverRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f9a50 and its atexit
// destructor 0x142b82b90.
SettingT<GameSettingCollection> fCombatCoverRangeMultMin("fCombatCoverRangeMultMin", 1.0f);
}   // namespace f4m_1429f9a50

// @f4 0x1429f9ac0
namespace f4m_1429f9ac0 {
// src: PC_PDB_2019 0x1429f9ac0: fCombatCoverRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f9ac0 and its atexit
// destructor 0x142b82bd0.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax("fCombatCoverRangeOffsetMax", 512.0f);
}   // namespace f4m_1429f9ac0

// @f4 0x1429f9b30
namespace f4m_1429f9b30 {
// src: PC_PDB_2019 0x1429f9b30: fCombatCoverRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f9b30 and its atexit
// destructor 0x142b82c10.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin("fCombatCoverRangeOffsetMin", 0.0f);
}   // namespace f4m_1429f9b30

// @f4 0x1429f9ba0
namespace f4m_1429f9ba0 {
// src: PC_PDB_2019 0x1429f9ba0: fCombatCoverRangeOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429f9ba0 and its atexit
// destructor 0x142b82c50.
SettingT<GameSettingCollection> fCombatCoverRangeOptimalRangeOffset("fCombatCoverRangeOptimalRangeOffset", 256.0f);
}   // namespace f4m_1429f9ba0

// @f4 0x1429f9c10
namespace f4m_1429f9c10 {
// src: PC_PDB_2019 0x1429f9c10: fCombatCoverRangeTargetDistanceMax. One definition, two functions: its dynamic initializer 0x1429f9c10 and its atexit
// destructor 0x142b82c90.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMax("fCombatCoverRangeTargetDistanceMax", 2048.0f);
}   // namespace f4m_1429f9c10

// @f4 0x1429f9c80
namespace f4m_1429f9c80 {
// src: PC_PDB_2019 0x1429f9c80: fCombatCoverRangeTargetDistanceMin. One definition, two functions: its dynamic initializer 0x1429f9c80 and its atexit
// destructor 0x142b82cd0.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMin("fCombatCoverRangeTargetDistanceMin", 1024.0f);
}   // namespace f4m_1429f9c80

// @f4 0x1429f9cf0
namespace f4m_1429f9cf0 {
// src: PC_PDB_2019 0x1429f9cf0: fCombatCoverReservationRadius. One definition, two functions: its dynamic initializer 0x1429f9cf0 and its atexit
// destructor 0x142b82d10.
SettingT<GameSettingCollection> fCombatCoverReservationRadius("fCombatCoverReservationRadius", 24.0f);
}   // namespace f4m_1429f9cf0

// @f4 0x1429f9d60
namespace f4m_1429f9d60 {
// src: PC_PDB_2019 0x1429f9d60: fCombatCoverRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f9d60 and its atexit
// destructor 0x142b82d50.
SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime("fCombatCoverRushCoverSearchDelayTime", 10.0f);
}   // namespace f4m_1429f9d60

// @f4 0x1429f9dd0
namespace f4m_1429f9dd0 {
// src: PC_PDB_2019 0x1429f9dd0: fCombatCoverRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9dd0 and its atexit
// destructor 0x142b82d90.
SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime("fCombatCoverRushInitialUpdateTime", 1.0f);
}   // namespace f4m_1429f9dd0

// @f4 0x1429f9e40
namespace f4m_1429f9e40 {
// src: PC_PDB_2019 0x1429f9e40: fCombatCoverRushMinAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429f9e40 and its atexit
// destructor 0x142b82dd0.
SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance("fCombatCoverRushMinAdvanceDistance", 256.0f);
}   // namespace f4m_1429f9e40

// @f4 0x1429f9eb0
namespace f4m_1429f9eb0 {
// src: PC_PDB_2019 0x1429f9eb0: fCombatCoverRushOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f9eb0 and its atexit
// destructor 0x142b82e10.
SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult("fCombatCoverRushOptimalRangeMult", 1.25f);
}   // namespace f4m_1429f9eb0

// @f4 0x1429f9f20
namespace f4m_1429f9f20 {
// src: PC_PDB_2019 0x1429f9f20: fCombatCoverRushSearchDistance. One definition, two functions: its dynamic initializer 0x1429f9f20 and its atexit
// destructor 0x142b82e50.
SettingT<GameSettingCollection> fCombatCoverRushSearchDistance("fCombatCoverRushSearchDistance", 1024.0f);
}   // namespace f4m_1429f9f20

// @f4 0x1429f9f90
namespace f4m_1429f9f90 {
// src: PC_PDB_2019 0x1429f9f90: fCombatCoverRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9f90 and its atexit
// destructor 0x142b82e90.
SettingT<GameSettingCollection> fCombatCoverRushUpdateTime("fCombatCoverRushUpdateTime", 0.25f);
}   // namespace f4m_1429f9f90
