// src/f4staging/f4blk_142b80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b8e010
namespace f4m_142b8e010 {
// src: PC_PDB_2019 0x142a0d630: fCombatSearchLocationCheckDistance. One definition, two functions: its dynamic initializer 0x142a0d630 and its atexit
// destructor 0x142b8e010.
SettingT<GameSettingCollection> fCombatSearchLocationCheckDistance("fCombatSearchLocationCheckDistance", 512.0f);
}   // namespace f4m_142b8e010

// @f4 0x142b8e050
namespace f4m_142b8e050 {
// src: PC_PDB_2019 0x142a0d6a0: fCombatSearchLocationCheckTime. One definition, two functions: its dynamic initializer 0x142a0d6a0 and its atexit
// destructor 0x142b8e050.
SettingT<GameSettingCollection> fCombatSearchLocationCheckTime("fCombatSearchLocationCheckTime", 1.0f);
}   // namespace f4m_142b8e050

// @f4 0x142b8e090
namespace f4m_142b8e090 {
// src: PC_PDB_2019 0x142a0d710: fCombatSearchLocationCoverActiveDistance. One definition, two functions: its dynamic initializer 0x142a0d710 and its atexit
// destructor 0x142b8e090.
SettingT<GameSettingCollection> fCombatSearchLocationCoverActiveDistance("fCombatSearchLocationCoverActiveDistance", 1280.0f);
}   // namespace f4m_142b8e090

// @f4 0x142b8e0d0
namespace f4m_142b8e0d0 {
// src: PC_PDB_2019 0x142a0d780: fCombatSearchLocationCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a0d780 and its atexit
// destructor 0x142b8e0d0.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMax("fCombatSearchLocationCoverDistanceMax", 1280.0f);
}   // namespace f4m_142b8e0d0

// @f4 0x142b8e110
namespace f4m_142b8e110 {
// src: PC_PDB_2019 0x142a0d7f0: fCombatSearchLocationCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a0d7f0 and its atexit
// destructor 0x142b8e110.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMin("fCombatSearchLocationCoverDistanceMin", 768.0f);
}   // namespace f4m_142b8e110

// @f4 0x142b8e150
namespace f4m_142b8e150 {
// src: PC_PDB_2019 0x142a0d860: fCombatSearchLocationCriticalScore. One definition, two functions: its dynamic initializer 0x142a0d860 and its atexit
// destructor 0x142b8e150.
SettingT<GameSettingCollection> fCombatSearchLocationCriticalScore("fCombatSearchLocationCriticalScore", 40.0f);
}   // namespace f4m_142b8e150

// @f4 0x142b8e190
namespace f4m_142b8e190 {
// src: PC_PDB_2019 0x142a0d8d0: fCombatSearchLocationDetectionEventScore. One definition, two functions: its dynamic initializer 0x142a0d8d0 and its atexit
// destructor 0x142b8e190.
SettingT<GameSettingCollection> fCombatSearchLocationDetectionEventScore("fCombatSearchLocationDetectionEventScore", 35.0f);
}   // namespace f4m_142b8e190

// @f4 0x142b8e1d0
namespace f4m_142b8e1d0 {
// src: PC_PDB_2019 0x142a0d940: fCombatSearchLocationDuplicateDistance. One definition, two functions: its dynamic initializer 0x142a0d940 and its atexit
// destructor 0x142b8e1d0.
SettingT<GameSettingCollection> fCombatSearchLocationDuplicateDistance("fCombatSearchLocationDuplicateDistance", 128.0f);
}   // namespace f4m_142b8e1d0

// @f4 0x142b8e210
namespace f4m_142b8e210 {
// src: PC_PDB_2019 0x142a0d9b0: fCombatSearchLocationEventHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d9b0 and its atexit
// destructor 0x142b8e210.
SettingT<GameSettingCollection> fCombatSearchLocationEventHeardRadius("fCombatSearchLocationEventHeardRadius", 256.0f);
}   // namespace f4m_142b8e210

// @f4 0x142b8e250
namespace f4m_142b8e250 {
// src: PC_PDB_2019 0x142a0da20: fCombatSearchLocationEventInitialRadius. One definition, two functions: its dynamic initializer 0x142a0da20 and its atexit
// destructor 0x142b8e250.
SettingT<GameSettingCollection> fCombatSearchLocationEventInitialRadius("fCombatSearchLocationEventInitialRadius", 256.0f);
}   // namespace f4m_142b8e250

// @f4 0x142b8e290
namespace f4m_142b8e290 {
// src: PC_PDB_2019 0x142a0da90: fCombatSearchLocationEventSeenRadius. One definition, two functions: its dynamic initializer 0x142a0da90 and its atexit
// destructor 0x142b8e290.
SettingT<GameSettingCollection> fCombatSearchLocationEventSeenRadius("fCombatSearchLocationEventSeenRadius", 64.0f);
}   // namespace f4m_142b8e290

// @f4 0x142b8e2d0
namespace f4m_142b8e2d0 {
// src: PC_PDB_2019 0x142a0db00: fCombatSearchLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0db00 and its atexit
// destructor 0x142b8e2d0.
SettingT<GameSettingCollection> fCombatSearchLocationFindPartnerDistance("fCombatSearchLocationFindPartnerDistance", 384.0f);
}   // namespace f4m_142b8e2d0

// @f4 0x142b8e310
namespace f4m_142b8e310 {
// src: PC_PDB_2019 0x142a0db70: fCombatSearchLocationImportantScore. One definition, two functions: its dynamic initializer 0x142a0db70 and its atexit
// destructor 0x142b8e310.
SettingT<GameSettingCollection> fCombatSearchLocationImportantScore("fCombatSearchLocationImportantScore", 30.0f);
}   // namespace f4m_142b8e310

// @f4 0x142b8e350
namespace f4m_142b8e350 {
// src: PC_PDB_2019 0x142a0dbe0: fCombatSearchLocationInitialCheckTime. One definition, two functions: its dynamic initializer 0x142a0dbe0 and its atexit
// destructor 0x142b8e350.
SettingT<GameSettingCollection> fCombatSearchLocationInitialCheckTime("fCombatSearchLocationInitialCheckTime", 2.0f);
}   // namespace f4m_142b8e350

// @f4 0x142b8e390
namespace f4m_142b8e390 {
// src: PC_PDB_2019 0x142a0dc50: fCombatSearchLocationInvestigateDistance. One definition, two functions: its dynamic initializer 0x142a0dc50 and its atexit
// destructor 0x142b8e390.
SettingT<GameSettingCollection> fCombatSearchLocationInvestigateDistance("fCombatSearchLocationInvestigateDistance", 256.0f);
}   // namespace f4m_142b8e390

// @f4 0x142b8e3d0
namespace f4m_142b8e3d0 {
// src: PC_PDB_2019 0x142a0dcc0: fCombatSearchLocationLOSDistance. One definition, two functions: its dynamic initializer 0x142a0dcc0 and its atexit
// destructor 0x142b8e3d0.
SettingT<GameSettingCollection> fCombatSearchLocationLOSDistance("fCombatSearchLocationLOSDistance", 768.0f);
}   // namespace f4m_142b8e3d0

// @f4 0x142b8e410
namespace f4m_142b8e410 {
// src: PC_PDB_2019 0x142a0dd30: fCombatSearchLocationLOSGoalHeuristic. One definition, two functions: its dynamic initializer 0x142a0dd30 and its atexit
// destructor 0x142b8e410.
SettingT<GameSettingCollection> fCombatSearchLocationLOSGoalHeuristic("fCombatSearchLocationLOSGoalHeuristic", 1536.0f);
}   // namespace f4m_142b8e410

// @f4 0x142b8e450
namespace f4m_142b8e450 {
// src: PC_PDB_2019 0x142a0dda0: fCombatSearchLocationLostTargetScore. One definition, two functions: its dynamic initializer 0x142a0dda0 and its atexit
// destructor 0x142b8e450.
SettingT<GameSettingCollection> fCombatSearchLocationLostTargetScore("fCombatSearchLocationLostTargetScore", 45.0f);
}   // namespace f4m_142b8e450

// @f4 0x142b8e490
namespace f4m_142b8e490 {
// src: PC_PDB_2019 0x142a0de10: fCombatSearchLocationRadiusStandard. One definition, two functions: its dynamic initializer 0x142a0de10 and its atexit
// destructor 0x142b8e490.
SettingT<GameSettingCollection> fCombatSearchLocationRadiusStandard("fCombatSearchLocationRadiusStandard", 64.0f);
}   // namespace f4m_142b8e490

// @f4 0x142b8e4d0
namespace f4m_142b8e4d0 {
// src: PC_PDB_2019 0x142a0de80: fCombatSearchLocationRemoveScoreThreshold. One definition, two functions: its dynamic initializer 0x142a0de80 and its atexit
// destructor 0x142b8e4d0.
SettingT<GameSettingCollection> fCombatSearchLocationRemoveScoreThreshold("fCombatSearchLocationRemoveScoreThreshold", -30.0f);
}   // namespace f4m_142b8e4d0

// @f4 0x142b8e510
namespace f4m_142b8e510 {
// src: PC_PDB_2019 0x142a0def0: fCombatSearchLocationScoreMaxRadius. One definition, two functions: its dynamic initializer 0x142a0def0 and its atexit
// destructor 0x142b8e510.
SettingT<GameSettingCollection> fCombatSearchLocationScoreMaxRadius("fCombatSearchLocationScoreMaxRadius", 4096.0f);
}   // namespace f4m_142b8e510

// @f4 0x142b8e550
namespace f4m_142b8e550 {
// src: PC_PDB_2019 0x142a0df60: fCombatSearchLocationScoreRadius. One definition, two functions: its dynamic initializer 0x142a0df60 and its atexit
// destructor 0x142b8e550.
SettingT<GameSettingCollection> fCombatSearchLocationScoreRadius("fCombatSearchLocationScoreRadius", 600.0f);
}   // namespace f4m_142b8e550

// @f4 0x142b8e590
namespace f4m_142b8e590 {
// src: PC_PDB_2019 0x142a0dfd0: fCombatSearchLocationSearchCenterScore. One definition, two functions: its dynamic initializer 0x142a0dfd0 and its atexit
// destructor 0x142b8e590.
SettingT<GameSettingCollection> fCombatSearchLocationSearchCenterScore("fCombatSearchLocationSearchCenterScore", 20.0f);
}   // namespace f4m_142b8e590

// @f4 0x142b8e5d0
namespace f4m_142b8e5d0 {
// src: PC_PDB_2019 0x142a0e040: fCombatSearchLocationStandardScore. One definition, two functions: its dynamic initializer 0x142a0e040 and its atexit
// destructor 0x142b8e5d0.
SettingT<GameSettingCollection> fCombatSearchLocationStandardScore("fCombatSearchLocationStandardScore", 0.0f);
}   // namespace f4m_142b8e5d0

// @f4 0x142b8e610
namespace f4m_142b8e610 {
// src: PC_PDB_2019 0x142a0e0b0: fCombatSearchLookTime. One definition, two functions: its dynamic initializer 0x142a0e0b0 and its atexit
// destructor 0x142b8e610.
SettingT<GameSettingCollection> fCombatSearchLookTime("fCombatSearchLookTime", 1.0f);
}   // namespace f4m_142b8e610

// @f4 0x142b8e650
namespace f4m_142b8e650 {
// src: PC_PDB_2019 0x142a0e120: fCombatSearchRadiusBufferDistance. One definition, two functions: its dynamic initializer 0x142a0e120 and its atexit
// destructor 0x142b8e650.
SettingT<GameSettingCollection> fCombatSearchRadiusBufferDistance("fCombatSearchRadiusBufferDistance", 256.0f);
}   // namespace f4m_142b8e650

// @f4 0x142b8e690
namespace f4m_142b8e690 {
// src: PC_PDB_2019 0x142a0e190: fCombatSearchRadiusMemberDistance. One definition, two functions: its dynamic initializer 0x142a0e190 and its atexit
// destructor 0x142b8e690.
SettingT<GameSettingCollection> fCombatSearchRadiusMemberDistance("fCombatSearchRadiusMemberDistance", 4096.0f);
}   // namespace f4m_142b8e690

// @f4 0x142b8e6d0
namespace f4m_142b8e6d0 {
// src: PC_PDB_2019 0x142a0e200: fCombatSearchSightRadius. One definition, two functions: its dynamic initializer 0x142a0e200 and its atexit
// destructor 0x142b8e6d0.
SettingT<GameSettingCollection> fCombatSearchSightRadius("fCombatSearchSightRadius", 1536.0f);
}   // namespace f4m_142b8e6d0

// @f4 0x142b8e710
namespace f4m_142b8e710 {
// src: PC_PDB_2019 0x142a0e270: fCombatSearchStartAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e270 and its atexit
// destructor 0x142b8e710.
SettingT<GameSettingCollection> fCombatSearchStartAttackLocationTimeLimit("fCombatSearchStartAttackLocationTimeLimit", 10.0f);
}   // namespace f4m_142b8e710

// @f4 0x142b8e750
namespace f4m_142b8e750 {
// src: PC_PDB_2019 0x142a0e2e0: fCombatSearchStartDetectionEventTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e2e0 and its atexit
// destructor 0x142b8e750.
SettingT<GameSettingCollection> fCombatSearchStartDetectionEventTimeLimit("fCombatSearchStartDetectionEventTimeLimit", 5.0f);
}   // namespace f4m_142b8e750

// @f4 0x142b8e790
namespace f4m_142b8e790 {
// src: PC_PDB_2019 0x142a0e350: fCombatSearchStartKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e350 and its atexit
// destructor 0x142b8e790.
SettingT<GameSettingCollection> fCombatSearchStartKnownLocationTimeLimit("fCombatSearchStartKnownLocationTimeLimit", 30.0f);
}   // namespace f4m_142b8e790

// @f4 0x142b8e7d0
namespace f4m_142b8e7d0 {
// src: PC_PDB_2019 0x142a0e3c0: fCombatSearchStartWaitDistanceMax. One definition, two functions: its dynamic initializer 0x142a0e3c0 and its atexit
// destructor 0x142b8e7d0.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMax("fCombatSearchStartWaitDistanceMax", 1024.0f);
}   // namespace f4m_142b8e7d0

// @f4 0x142b8e810
namespace f4m_142b8e810 {
// src: PC_PDB_2019 0x142a0e430: fCombatSearchStartWaitDistanceMin. One definition, two functions: its dynamic initializer 0x142a0e430 and its atexit
// destructor 0x142b8e810.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMin("fCombatSearchStartWaitDistanceMin", 256.0f);
}   // namespace f4m_142b8e810

// @f4 0x142b8e850
namespace f4m_142b8e850 {
// src: PC_PDB_2019 0x142a0e4a0: fCombatSearchStartWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e4a0 and its atexit
// destructor 0x142b8e850.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMax("fCombatSearchStartWaitTimeMax", 1.0f);
}   // namespace f4m_142b8e850

// @f4 0x142b8e890
namespace f4m_142b8e890 {
// src: PC_PDB_2019 0x142a0e510: fCombatSearchStartWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e510 and its atexit
// destructor 0x142b8e890.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMin("fCombatSearchStartWaitTimeMin", 0.25f);
}   // namespace f4m_142b8e890

// @f4 0x142b8e8d0
namespace f4m_142b8e8d0 {
// src: PC_PDB_2019 0x142a0e580: fCombatSearchTakeCoverPeekTimeMax. One definition, two functions: its dynamic initializer 0x142a0e580 and its atexit
// destructor 0x142b8e8d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMax("fCombatSearchTakeCoverPeekTimeMax", 3.0f);
}   // namespace f4m_142b8e8d0

// @f4 0x142b8e910
namespace f4m_142b8e910 {
// src: PC_PDB_2019 0x142a0e5f0: fCombatSearchTakeCoverPeekTimeMin. One definition, two functions: its dynamic initializer 0x142a0e5f0 and its atexit
// destructor 0x142b8e910.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMin("fCombatSearchTakeCoverPeekTimeMin", 2.0f);
}   // namespace f4m_142b8e910

// @f4 0x142b8e950
namespace f4m_142b8e950 {
// src: PC_PDB_2019 0x142a0e660: fCombatSearchTakeCoverReactionTime. One definition, two functions: its dynamic initializer 0x142a0e660 and its atexit
// destructor 0x142b8e950.
SettingT<GameSettingCollection> fCombatSearchTakeCoverReactionTime("fCombatSearchTakeCoverReactionTime", 2.5f);
}   // namespace f4m_142b8e950

// @f4 0x142b8e990
namespace f4m_142b8e990 {
// src: PC_PDB_2019 0x142a0e6d0: fCombatSearchTakeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a0e6d0 and its atexit
// destructor 0x142b8e990.
SettingT<GameSettingCollection> fCombatSearchTakeCoverSearchDistance("fCombatSearchTakeCoverSearchDistance", 2048.0f);
}   // namespace f4m_142b8e990

// @f4 0x142b8e9d0
namespace f4m_142b8e9d0 {
// src: PC_PDB_2019 0x142a0e740: fCombatSearchTakeCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e740 and its atexit
// destructor 0x142b8e9d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMax("fCombatSearchTakeCoverWaitTimeMax", 3.0f);
}   // namespace f4m_142b8e9d0

// @f4 0x142b8ea10
namespace f4m_142b8ea10 {
// src: PC_PDB_2019 0x142a0e7b0: fCombatSearchTakeCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e7b0 and its atexit
// destructor 0x142b8ea10.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMin("fCombatSearchTakeCoverWaitTimeMin", 1.5f);
}   // namespace f4m_142b8ea10

// @f4 0x142b8ea50
namespace f4m_142b8ea50 {
// src: PC_PDB_2019 0x142a0e820: fCombatSearchUpdateTime. One definition, two functions: its dynamic initializer 0x142a0e820 and its atexit
// destructor 0x142b8ea50.
SettingT<GameSettingCollection> fCombatSearchUpdateTime("fCombatSearchUpdateTime", 1.0f);
}   // namespace f4m_142b8ea50

// @f4 0x142b8ea90
namespace f4m_142b8ea90 {
// src: PC_PDB_2019 0x142a0e890: fCombatSearchWanderDistance. One definition, two functions: its dynamic initializer 0x142a0e890 and its atexit
// destructor 0x142b8ea90.
SettingT<GameSettingCollection> fCombatSearchWanderDistance("fCombatSearchWanderDistance", 512.0f);
}   // namespace f4m_142b8ea90

// @f4 0x142b8ead0
namespace f4m_142b8ead0 {
// src: PC_PDB_2019 0x142a0e900: fCombatSearchWanderFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0e900 and its atexit
// destructor 0x142b8ead0.
SettingT<GameSettingCollection> fCombatSearchWanderFindPartnerDistance("fCombatSearchWanderFindPartnerDistance", 384.0f);
}   // namespace f4m_142b8ead0

// @f4 0x142b8eb10
namespace f4m_142b8eb10 {
// src: PC_PDB_2019 0x142a0e970: fCombatSharedPathMeetPartnerFollowPathMinimumLength. One definition, two functions: its dynamic initializer 0x142a0e970 and its atexit
// destructor 0x142b8eb10.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerFollowPathMinimumLength("fCombatSharedPathMeetPartnerFollowPathMinimumLength", 256.0f);
}   // namespace f4m_142b8eb10

// @f4 0x142b8eb50
namespace f4m_142b8eb50 {
// src: PC_PDB_2019 0x142a0e9e0: fCombatSharedPathMeetPartnerStartPathDistance. One definition, two functions: its dynamic initializer 0x142a0e9e0 and its atexit
// destructor 0x142b8eb50.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerStartPathDistance("fCombatSharedPathMeetPartnerStartPathDistance", 96.0f);
}   // namespace f4m_142b8eb50

// @f4 0x142b8eb90
namespace f4m_142b8eb90 {
// src: PC_PDB_2019 0x142a0ea50: fCombatSharedPathPartnerFollowDistance. One definition, two functions: its dynamic initializer 0x142a0ea50 and its atexit
// destructor 0x142b8eb90.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowDistance("fCombatSharedPathPartnerFollowDistance", 64.0f);
}   // namespace f4m_142b8eb90

// @f4 0x142b8ebd0
namespace f4m_142b8ebd0 {
// src: PC_PDB_2019 0x142a0eac0: fCombatSharedPathPartnerFollowSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eac0 and its atexit
// destructor 0x142b8ebd0.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowSearchDistanceMult("fCombatSharedPathPartnerFollowSearchDistanceMult", 1.5f);
}   // namespace f4m_142b8ebd0

// @f4 0x142b8ec10
namespace f4m_142b8ec10 {
// src: PC_PDB_2019 0x142a0eb30: fCombatSharedPathPartnerSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eb30 and its atexit
// destructor 0x142b8ec10.
SettingT<GameSettingCollection> fCombatSharedPathPartnerSearchDistanceMult("fCombatSharedPathPartnerSearchDistanceMult", 1.5f);
}   // namespace f4m_142b8ec10

// @f4 0x142b8ec50
namespace f4m_142b8ec50 {
// src: PC_PDB_2019 0x142a0eba0: fCombatSharedPathStartPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0eba0 and its atexit
// destructor 0x142b8ec50.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance("fCombatSharedPathStartPathPartnerDistance", 256.0f);
}   // namespace f4m_142b8ec50

// @f4 0x142b8ec90
namespace f4m_142b8ec90 {
// src: PC_PDB_2019 0x142a0ec10: fCombatSharedPathStartPartnerPathDistance. One definition, two functions: its dynamic initializer 0x142a0ec10 and its atexit
// destructor 0x142b8ec90.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance("fCombatSharedPathStartPartnerPathDistance", 128.0f);
}   // namespace f4m_142b8ec90

// @f4 0x142b8ecd0
namespace f4m_142b8ecd0 {
// src: PC_PDB_2019 0x142a0ec80: fCombatSharedPathUpdatePartnerTime. One definition, two functions: its dynamic initializer 0x142a0ec80 and its atexit
// destructor 0x142b8ecd0.
SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime("fCombatSharedPathUpdatePartnerTime", 0.25f);
}   // namespace f4m_142b8ecd0

// @f4 0x142b8ed10
namespace f4m_142b8ed10 {
// src: PC_PDB_2019 0x142a0ecf0: fCombatShoutHeadTrackingAngleMovingMult. One definition, two functions: its dynamic initializer 0x142a0ecf0 and its atexit
// destructor 0x142b8ed10.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMovingMult("fCombatShoutHeadTrackingAngleMovingMult", 0.5f);
}   // namespace f4m_142b8ed10

// @f4 0x142b8ed50
namespace f4m_142b8ed50 {
// src: PC_PDB_2019 0x142a0ed60: fCombatShoutHeadTrackingAngleMult. One definition, two functions: its dynamic initializer 0x142a0ed60 and its atexit
// destructor 0x142b8ed50.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMult("fCombatShoutHeadTrackingAngleMult", 0.9f);
}   // namespace f4m_142b8ed50

// @f4 0x142b8ed90
namespace f4m_142b8ed90 {
// src: PC_PDB_2019 0x142a0edd0: fCombatShoutLongRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0edd0 and its atexit
// destructor 0x142b8ed90.
SettingT<GameSettingCollection> fCombatShoutLongRecoveryTime("fCombatShoutLongRecoveryTime", 60.0f);
}   // namespace f4m_142b8ed90

// @f4 0x142b8edd0
namespace f4m_142b8edd0 {
// src: PC_PDB_2019 0x142a0ee40: fCombatShoutMaxHeadTrackingAngle. One definition, two functions: its dynamic initializer 0x142a0ee40 and its atexit
// destructor 0x142b8edd0.
SettingT<GameSettingCollection> fCombatShoutMaxHeadTrackingAngle("fCombatShoutMaxHeadTrackingAngle", 180.0f);
}   // namespace f4m_142b8edd0

// @f4 0x142b8ee10
namespace f4m_142b8ee10 {
// src: PC_PDB_2019 0x142a0eeb0: fCombatShoutReleaseTime. One definition, two functions: its dynamic initializer 0x142a0eeb0 and its atexit
// destructor 0x142b8ee10.
SettingT<GameSettingCollection> fCombatShoutReleaseTime("fCombatShoutReleaseTime", 0.5f);
}   // namespace f4m_142b8ee10

// @f4 0x142b8ee50
namespace f4m_142b8ee50 {
// src: PC_PDB_2019 0x142a0ef20: fCombatShoutShortRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0ef20 and its atexit
// destructor 0x142b8ee50.
SettingT<GameSettingCollection> fCombatShoutShortRecoveryTime("fCombatShoutShortRecoveryTime", 10.0f);
}   // namespace f4m_142b8ee50

// @f4 0x142b8ee90
namespace f4m_142b8ee90 {
// src: PC_PDB_2019 0x142a0ef90: fCombatSpecialAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0ef90 and its atexit
// destructor 0x142b8ee90.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMax("fCombatSpecialAttackChanceMax", 1.0f);
}   // namespace f4m_142b8ee90

// @f4 0x142b8eed0
namespace f4m_142b8eed0 {
// src: PC_PDB_2019 0x142a0f000: fCombatSpecialAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0f000 and its atexit
// destructor 0x142b8eed0.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMin("fCombatSpecialAttackChanceMin", 0.0f);
}   // namespace f4m_142b8eed0

// @f4 0x142b8ef10
namespace f4m_142b8ef10 {
// src: PC_PDB_2019 0x142a0f070: fCombatSpecialAttackDelayTime. One definition, two functions: its dynamic initializer 0x142a0f070 and its atexit
// destructor 0x142b8ef10.
SettingT<GameSettingCollection> fCombatSpecialAttackDelayTime("fCombatSpecialAttackDelayTime", 5.0f);
}   // namespace f4m_142b8ef10

// @f4 0x142b8ef50
namespace f4m_142b8ef50 {
// src: PC_PDB_2019 0x142a0f0e0: fCombatStealthPointAttackedMaxValue. One definition, two functions: its dynamic initializer 0x142a0f0e0 and its atexit
// destructor 0x142b8ef50.
SettingT<GameSettingCollection> fCombatStealthPointAttackedMaxValue("fCombatStealthPointAttackedMaxValue", 65.0f);
}   // namespace f4m_142b8ef50

// @f4 0x142b8ef90
namespace f4m_142b8ef90 {
// src: PC_PDB_2019 0x142a0f150: fCombatStealthPointDetectedEventMaxValue. One definition, two functions: its dynamic initializer 0x142a0f150 and its atexit
// destructor 0x142b8ef90.
SettingT<GameSettingCollection> fCombatStealthPointDetectedEventMaxValue("fCombatStealthPointDetectedEventMaxValue", 80.0f);
}   // namespace f4m_142b8ef90

// @f4 0x142b8efd0
namespace f4m_142b8efd0 {
// src: PC_PDB_2019 0x142a0f1c0: fCombatStealthPointDetectionSoundThresholdRadius. One definition, two functions: its dynamic initializer 0x142a0f1c0 and its atexit
// destructor 0x142b8efd0.
SettingT<GameSettingCollection> fCombatStealthPointDetectionSoundThresholdRadius("fCombatStealthPointDetectionSoundThresholdRadius", 512.0f);
}   // namespace f4m_142b8efd0
