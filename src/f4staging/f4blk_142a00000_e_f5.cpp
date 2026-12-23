// src/f4staging/f4blk_142a00000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0e0b0
namespace f4m_142a0e0b0 {
// src: PC_PDB_2019 0x142a0e0b0: fCombatSearchLookTime. One definition, two functions: its dynamic initializer 0x142a0e0b0 and its atexit
// destructor 0x142b8e610.
SettingT<GameSettingCollection> fCombatSearchLookTime("fCombatSearchLookTime", 1.0f);
}   // namespace f4m_142a0e0b0

// @f4 0x142a0e120
namespace f4m_142a0e120 {
// src: PC_PDB_2019 0x142a0e120: fCombatSearchRadiusBufferDistance. One definition, two functions: its dynamic initializer 0x142a0e120 and its atexit
// destructor 0x142b8e650.
SettingT<GameSettingCollection> fCombatSearchRadiusBufferDistance("fCombatSearchRadiusBufferDistance", 256.0f);
}   // namespace f4m_142a0e120

// @f4 0x142a0e190
namespace f4m_142a0e190 {
// src: PC_PDB_2019 0x142a0e190: fCombatSearchRadiusMemberDistance. One definition, two functions: its dynamic initializer 0x142a0e190 and its atexit
// destructor 0x142b8e690.
SettingT<GameSettingCollection> fCombatSearchRadiusMemberDistance("fCombatSearchRadiusMemberDistance", 4096.0f);
}   // namespace f4m_142a0e190

// @f4 0x142a0e350
namespace f4m_142a0e350 {
// src: PC_PDB_2019 0x142a0e350: fCombatSearchStartKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e350 and its atexit
// destructor 0x142b8e790.
SettingT<GameSettingCollection> fCombatSearchStartKnownLocationTimeLimit("fCombatSearchStartKnownLocationTimeLimit", 30.0f);
}   // namespace f4m_142a0e350

// @f4 0x142a0e3c0
namespace f4m_142a0e3c0 {
// src: PC_PDB_2019 0x142a0e3c0: fCombatSearchStartWaitDistanceMax. One definition, two functions: its dynamic initializer 0x142a0e3c0 and its atexit
// destructor 0x142b8e7d0.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMax("fCombatSearchStartWaitDistanceMax", 1024.0f);
}   // namespace f4m_142a0e3c0

// @f4 0x142a0e430
namespace f4m_142a0e430 {
// src: PC_PDB_2019 0x142a0e430: fCombatSearchStartWaitDistanceMin. One definition, two functions: its dynamic initializer 0x142a0e430 and its atexit
// destructor 0x142b8e810.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMin("fCombatSearchStartWaitDistanceMin", 256.0f);
}   // namespace f4m_142a0e430

// @f4 0x142a0e4a0
namespace f4m_142a0e4a0 {
// src: PC_PDB_2019 0x142a0e4a0: fCombatSearchStartWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e4a0 and its atexit
// destructor 0x142b8e850.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMax("fCombatSearchStartWaitTimeMax", 1.0f);
}   // namespace f4m_142a0e4a0

// @f4 0x142a0e510
namespace f4m_142a0e510 {
// src: PC_PDB_2019 0x142a0e510: fCombatSearchStartWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e510 and its atexit
// destructor 0x142b8e890.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMin("fCombatSearchStartWaitTimeMin", 0.25f);
}   // namespace f4m_142a0e510

// @f4 0x142a0e580
namespace f4m_142a0e580 {
// src: PC_PDB_2019 0x142a0e580: fCombatSearchTakeCoverPeekTimeMax. One definition, two functions: its dynamic initializer 0x142a0e580 and its atexit
// destructor 0x142b8e8d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMax("fCombatSearchTakeCoverPeekTimeMax", 3.0f);
}   // namespace f4m_142a0e580

// @f4 0x142a0e5f0
namespace f4m_142a0e5f0 {
// src: PC_PDB_2019 0x142a0e5f0: fCombatSearchTakeCoverPeekTimeMin. One definition, two functions: its dynamic initializer 0x142a0e5f0 and its atexit
// destructor 0x142b8e910.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMin("fCombatSearchTakeCoverPeekTimeMin", 2.0f);
}   // namespace f4m_142a0e5f0

// @f4 0x142a0e660
namespace f4m_142a0e660 {
// src: PC_PDB_2019 0x142a0e660: fCombatSearchTakeCoverReactionTime. One definition, two functions: its dynamic initializer 0x142a0e660 and its atexit
// destructor 0x142b8e950.
SettingT<GameSettingCollection> fCombatSearchTakeCoverReactionTime("fCombatSearchTakeCoverReactionTime", 2.5f);
}   // namespace f4m_142a0e660

// @f4 0x142a0e6d0
namespace f4m_142a0e6d0 {
// src: PC_PDB_2019 0x142a0e6d0: fCombatSearchTakeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a0e6d0 and its atexit
// destructor 0x142b8e990.
SettingT<GameSettingCollection> fCombatSearchTakeCoverSearchDistance("fCombatSearchTakeCoverSearchDistance", 2048.0f);
}   // namespace f4m_142a0e6d0

// @f4 0x142a0e740
namespace f4m_142a0e740 {
// src: PC_PDB_2019 0x142a0e740: fCombatSearchTakeCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e740 and its atexit
// destructor 0x142b8e9d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMax("fCombatSearchTakeCoverWaitTimeMax", 3.0f);
}   // namespace f4m_142a0e740

// @f4 0x142a0e7b0
namespace f4m_142a0e7b0 {
// src: PC_PDB_2019 0x142a0e7b0: fCombatSearchTakeCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e7b0 and its atexit
// destructor 0x142b8ea10.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMin("fCombatSearchTakeCoverWaitTimeMin", 1.5f);
}   // namespace f4m_142a0e7b0

// @f4 0x142a0e820
namespace f4m_142a0e820 {
// src: PC_PDB_2019 0x142a0e820: fCombatSearchUpdateTime. One definition, two functions: its dynamic initializer 0x142a0e820 and its atexit
// destructor 0x142b8ea50.
SettingT<GameSettingCollection> fCombatSearchUpdateTime("fCombatSearchUpdateTime", 1.0f);
}   // namespace f4m_142a0e820

// @f4 0x142a0e890
namespace f4m_142a0e890 {
// src: PC_PDB_2019 0x142a0e890: fCombatSearchWanderDistance. One definition, two functions: its dynamic initializer 0x142a0e890 and its atexit
// destructor 0x142b8ea90.
SettingT<GameSettingCollection> fCombatSearchWanderDistance("fCombatSearchWanderDistance", 512.0f);
}   // namespace f4m_142a0e890

// @f4 0x142a0e900
namespace f4m_142a0e900 {
// src: PC_PDB_2019 0x142a0e900: fCombatSearchWanderFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0e900 and its atexit
// destructor 0x142b8ead0.
SettingT<GameSettingCollection> fCombatSearchWanderFindPartnerDistance("fCombatSearchWanderFindPartnerDistance", 384.0f);
}   // namespace f4m_142a0e900

// @f4 0x142a0e970
namespace f4m_142a0e970 {
// src: PC_PDB_2019 0x142a0e970: fCombatSharedPathMeetPartnerFollowPathMinimumLength. One definition, two functions: its dynamic initializer 0x142a0e970 and its atexit
// destructor 0x142b8eb10.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerFollowPathMinimumLength("fCombatSharedPathMeetPartnerFollowPathMinimumLength", 256.0f);
}   // namespace f4m_142a0e970

// @f4 0x142a0e9e0
namespace f4m_142a0e9e0 {
// src: PC_PDB_2019 0x142a0e9e0: fCombatSharedPathMeetPartnerStartPathDistance. One definition, two functions: its dynamic initializer 0x142a0e9e0 and its atexit
// destructor 0x142b8eb50.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerStartPathDistance("fCombatSharedPathMeetPartnerStartPathDistance", 96.0f);
}   // namespace f4m_142a0e9e0

// @f4 0x142a0ea50
namespace f4m_142a0ea50 {
// src: PC_PDB_2019 0x142a0ea50: fCombatSharedPathPartnerFollowDistance. One definition, two functions: its dynamic initializer 0x142a0ea50 and its atexit
// destructor 0x142b8eb90.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowDistance("fCombatSharedPathPartnerFollowDistance", 64.0f);
}   // namespace f4m_142a0ea50

// @f4 0x142a0eac0
namespace f4m_142a0eac0 {
// src: PC_PDB_2019 0x142a0eac0: fCombatSharedPathPartnerFollowSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eac0 and its atexit
// destructor 0x142b8ebd0.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowSearchDistanceMult("fCombatSharedPathPartnerFollowSearchDistanceMult", 1.5f);
}   // namespace f4m_142a0eac0

// @f4 0x142a0eb30
namespace f4m_142a0eb30 {
// src: PC_PDB_2019 0x142a0eb30: fCombatSharedPathPartnerSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eb30 and its atexit
// destructor 0x142b8ec10.
SettingT<GameSettingCollection> fCombatSharedPathPartnerSearchDistanceMult("fCombatSharedPathPartnerSearchDistanceMult", 1.5f);
}   // namespace f4m_142a0eb30

// @f4 0x142a0eba0
namespace f4m_142a0eba0 {
// src: PC_PDB_2019 0x142a0eba0: fCombatSharedPathStartPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0eba0 and its atexit
// destructor 0x142b8ec50.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance("fCombatSharedPathStartPathPartnerDistance", 256.0f);
}   // namespace f4m_142a0eba0

// @f4 0x142a0ec10
namespace f4m_142a0ec10 {
// src: PC_PDB_2019 0x142a0ec10: fCombatSharedPathStartPartnerPathDistance. One definition, two functions: its dynamic initializer 0x142a0ec10 and its atexit
// destructor 0x142b8ec90.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance("fCombatSharedPathStartPartnerPathDistance", 128.0f);
}   // namespace f4m_142a0ec10

// @f4 0x142a0ec80
namespace f4m_142a0ec80 {
// src: PC_PDB_2019 0x142a0ec80: fCombatSharedPathUpdatePartnerTime. One definition, two functions: its dynamic initializer 0x142a0ec80 and its atexit
// destructor 0x142b8ecd0.
SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime("fCombatSharedPathUpdatePartnerTime", 0.25f);
}   // namespace f4m_142a0ec80

// @f4 0x142a0ecf0
namespace f4m_142a0ecf0 {
// src: PC_PDB_2019 0x142a0ecf0: fCombatShoutHeadTrackingAngleMovingMult. One definition, two functions: its dynamic initializer 0x142a0ecf0 and its atexit
// destructor 0x142b8ed10.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMovingMult("fCombatShoutHeadTrackingAngleMovingMult", 0.5f);
}   // namespace f4m_142a0ecf0

// @f4 0x142a0ed60
namespace f4m_142a0ed60 {
// src: PC_PDB_2019 0x142a0ed60: fCombatShoutHeadTrackingAngleMult. One definition, two functions: its dynamic initializer 0x142a0ed60 and its atexit
// destructor 0x142b8ed50.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMult("fCombatShoutHeadTrackingAngleMult", 0.9f);
}   // namespace f4m_142a0ed60

// @f4 0x142a0edd0
namespace f4m_142a0edd0 {
// src: PC_PDB_2019 0x142a0edd0: fCombatShoutLongRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0edd0 and its atexit
// destructor 0x142b8ed90.
SettingT<GameSettingCollection> fCombatShoutLongRecoveryTime("fCombatShoutLongRecoveryTime", 60.0f);
}   // namespace f4m_142a0edd0

// @f4 0x142a0ee40
namespace f4m_142a0ee40 {
// src: PC_PDB_2019 0x142a0ee40: fCombatShoutMaxHeadTrackingAngle. One definition, two functions: its dynamic initializer 0x142a0ee40 and its atexit
// destructor 0x142b8edd0.
SettingT<GameSettingCollection> fCombatShoutMaxHeadTrackingAngle("fCombatShoutMaxHeadTrackingAngle", 180.0f);
}   // namespace f4m_142a0ee40

// @f4 0x142a0eeb0
namespace f4m_142a0eeb0 {
// src: PC_PDB_2019 0x142a0eeb0: fCombatShoutReleaseTime. One definition, two functions: its dynamic initializer 0x142a0eeb0 and its atexit
// destructor 0x142b8ee10.
SettingT<GameSettingCollection> fCombatShoutReleaseTime("fCombatShoutReleaseTime", 0.5f);
}   // namespace f4m_142a0eeb0

// @f4 0x142a0ef20
namespace f4m_142a0ef20 {
// src: PC_PDB_2019 0x142a0ef20: fCombatShoutShortRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0ef20 and its atexit
// destructor 0x142b8ee50.
SettingT<GameSettingCollection> fCombatShoutShortRecoveryTime("fCombatShoutShortRecoveryTime", 10.0f);
}   // namespace f4m_142a0ef20

// @f4 0x142a0ef90
namespace f4m_142a0ef90 {
// src: PC_PDB_2019 0x142a0ef90: fCombatSpecialAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0ef90 and its atexit
// destructor 0x142b8ee90.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMax("fCombatSpecialAttackChanceMax", 1.0f);
}   // namespace f4m_142a0ef90
