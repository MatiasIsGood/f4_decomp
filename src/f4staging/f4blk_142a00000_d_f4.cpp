// src/f4staging/f4blk_142a00000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0d010
namespace f4m_142a0d010 {
// src: PC_PDB_2019 0x142a0d010: fCombatSearchExteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d010 and its atexit
// destructor 0x142b8dc90.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMax("fCombatSearchExteriorRadiusMax", 3072.0f);
}   // namespace f4m_142a0d010

// @f4 0x142a0d080
namespace f4m_142a0d080 {
// src: PC_PDB_2019 0x142a0d080: fCombatSearchExteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d080 and its atexit
// destructor 0x142b8dcd0.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMin("fCombatSearchExteriorRadiusMin", 1536.0f);
}   // namespace f4m_142a0d080

// @f4 0x142a0d160
namespace f4m_142a0d160 {
// src: PC_PDB_2019 0x142a0d160: fCombatSearchIgnoreLocationRadius. One definition, two functions: its dynamic initializer 0x142a0d160 and its atexit
// destructor 0x142b8dd50.
SettingT<GameSettingCollection> fCombatSearchIgnoreLocationRadius("fCombatSearchIgnoreLocationRadius", 384.0f);
}   // namespace f4m_142a0d160

// @f4 0x142a0d1d0
namespace f4m_142a0d1d0 {
// src: PC_PDB_2019 0x142a0d1d0: fCombatSearchInteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d1d0 and its atexit
// destructor 0x142b8dd90.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMax("fCombatSearchInteriorRadiusMax", 1536.0f);
}   // namespace f4m_142a0d1d0

// @f4 0x142a0d240
namespace f4m_142a0d240 {
// src: PC_PDB_2019 0x142a0d240: fCombatSearchInteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d240 and its atexit
// destructor 0x142b8ddd0.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMin("fCombatSearchInteriorRadiusMin", 768.0f);
}   // namespace f4m_142a0d240

// @f4 0x142a0d2b0
namespace f4m_142a0d2b0 {
// src: PC_PDB_2019 0x142a0d2b0: fCombatSearchInvestigateTime. One definition, two functions: its dynamic initializer 0x142a0d2b0 and its atexit
// destructor 0x142b8de10.
SettingT<GameSettingCollection> fCombatSearchInvestigateTime("fCombatSearchInvestigateTime", 2.5f);
}   // namespace f4m_142a0d2b0

// @f4 0x142a0d320
namespace f4m_142a0d320 {
// src: PC_PDB_2019 0x142a0d320: fCombatSearchLocationAlertTargetScore. One definition, two functions: its dynamic initializer 0x142a0d320 and its atexit
// destructor 0x142b8de50.
SettingT<GameSettingCollection> fCombatSearchLocationAlertTargetScore("fCombatSearchLocationAlertTargetScore", 15.0f);
}   // namespace f4m_142a0d320

// @f4 0x142a0d390
namespace f4m_142a0d390 {
// src: PC_PDB_2019 0x142a0d390: fCombatSearchLocationAttackHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d390 and its atexit
// destructor 0x142b8de90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius("fCombatSearchLocationAttackHeardRadius", 512.0f);
}   // namespace f4m_142a0d390

// @f4 0x142a0d470
namespace f4m_142a0d470 {
// src: PC_PDB_2019 0x142a0d470: fCombatSearchLocationAttackInitialRadius. One definition, two functions: its dynamic initializer 0x142a0d470 and its atexit
// destructor 0x142b8df10.
SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius("fCombatSearchLocationAttackInitialRadius", 1536.0f);
}   // namespace f4m_142a0d470

// @f4 0x142a0d4e0
namespace f4m_142a0d4e0 {
// src: PC_PDB_2019 0x142a0d4e0: fCombatSearchLocationAttackKilledRadius. One definition, two functions: its dynamic initializer 0x142a0d4e0 and its atexit
// destructor 0x142b8df50.
SettingT<GameSettingCollection> fCombatSearchLocationAttackKilledRadius("fCombatSearchLocationAttackKilledRadius", 256.0f);
}   // namespace f4m_142a0d4e0

// @f4 0x142a0d5c0
namespace f4m_142a0d5c0 {
// src: PC_PDB_2019 0x142a0d5c0: fCombatSearchLocationAttackSeenRadius. One definition, two functions: its dynamic initializer 0x142a0d5c0 and its atexit
// destructor 0x142b8dfd0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius("fCombatSearchLocationAttackSeenRadius", 256.0f);
}   // namespace f4m_142a0d5c0

// @f4 0x142a0d630
namespace f4m_142a0d630 {
// src: PC_PDB_2019 0x142a0d630: fCombatSearchLocationCheckDistance. One definition, two functions: its dynamic initializer 0x142a0d630 and its atexit
// destructor 0x142b8e010.
SettingT<GameSettingCollection> fCombatSearchLocationCheckDistance("fCombatSearchLocationCheckDistance", 512.0f);
}   // namespace f4m_142a0d630

// @f4 0x142a0d6a0
namespace f4m_142a0d6a0 {
// src: PC_PDB_2019 0x142a0d6a0: fCombatSearchLocationCheckTime. One definition, two functions: its dynamic initializer 0x142a0d6a0 and its atexit
// destructor 0x142b8e050.
SettingT<GameSettingCollection> fCombatSearchLocationCheckTime("fCombatSearchLocationCheckTime", 1.0f);
}   // namespace f4m_142a0d6a0

// @f4 0x142a0d710
namespace f4m_142a0d710 {
// src: PC_PDB_2019 0x142a0d710: fCombatSearchLocationCoverActiveDistance. One definition, two functions: its dynamic initializer 0x142a0d710 and its atexit
// destructor 0x142b8e090.
SettingT<GameSettingCollection> fCombatSearchLocationCoverActiveDistance("fCombatSearchLocationCoverActiveDistance", 1280.0f);
}   // namespace f4m_142a0d710

// @f4 0x142a0d780
namespace f4m_142a0d780 {
// src: PC_PDB_2019 0x142a0d780: fCombatSearchLocationCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a0d780 and its atexit
// destructor 0x142b8e0d0.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMax("fCombatSearchLocationCoverDistanceMax", 1280.0f);
}   // namespace f4m_142a0d780

// @f4 0x142a0d7f0
namespace f4m_142a0d7f0 {
// src: PC_PDB_2019 0x142a0d7f0: fCombatSearchLocationCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a0d7f0 and its atexit
// destructor 0x142b8e110.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMin("fCombatSearchLocationCoverDistanceMin", 768.0f);
}   // namespace f4m_142a0d7f0

// @f4 0x142a0d860
namespace f4m_142a0d860 {
// src: PC_PDB_2019 0x142a0d860: fCombatSearchLocationCriticalScore. One definition, two functions: its dynamic initializer 0x142a0d860 and its atexit
// destructor 0x142b8e150.
SettingT<GameSettingCollection> fCombatSearchLocationCriticalScore("fCombatSearchLocationCriticalScore", 40.0f);
}   // namespace f4m_142a0d860

// @f4 0x142a0d8d0
namespace f4m_142a0d8d0 {
// src: PC_PDB_2019 0x142a0d8d0: fCombatSearchLocationDetectionEventScore. One definition, two functions: its dynamic initializer 0x142a0d8d0 and its atexit
// destructor 0x142b8e190.
SettingT<GameSettingCollection> fCombatSearchLocationDetectionEventScore("fCombatSearchLocationDetectionEventScore", 35.0f);
}   // namespace f4m_142a0d8d0

// @f4 0x142a0d940
namespace f4m_142a0d940 {
// src: PC_PDB_2019 0x142a0d940: fCombatSearchLocationDuplicateDistance. One definition, two functions: its dynamic initializer 0x142a0d940 and its atexit
// destructor 0x142b8e1d0.
SettingT<GameSettingCollection> fCombatSearchLocationDuplicateDistance("fCombatSearchLocationDuplicateDistance", 128.0f);
}   // namespace f4m_142a0d940

// @f4 0x142a0d9b0
namespace f4m_142a0d9b0 {
// src: PC_PDB_2019 0x142a0d9b0: fCombatSearchLocationEventHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d9b0 and its atexit
// destructor 0x142b8e210.
SettingT<GameSettingCollection> fCombatSearchLocationEventHeardRadius("fCombatSearchLocationEventHeardRadius", 256.0f);
}   // namespace f4m_142a0d9b0

// @f4 0x142a0da20
namespace f4m_142a0da20 {
// src: PC_PDB_2019 0x142a0da20: fCombatSearchLocationEventInitialRadius. One definition, two functions: its dynamic initializer 0x142a0da20 and its atexit
// destructor 0x142b8e250.
SettingT<GameSettingCollection> fCombatSearchLocationEventInitialRadius("fCombatSearchLocationEventInitialRadius", 256.0f);
}   // namespace f4m_142a0da20

// @f4 0x142a0da90
namespace f4m_142a0da90 {
// src: PC_PDB_2019 0x142a0da90: fCombatSearchLocationEventSeenRadius. One definition, two functions: its dynamic initializer 0x142a0da90 and its atexit
// destructor 0x142b8e290.
SettingT<GameSettingCollection> fCombatSearchLocationEventSeenRadius("fCombatSearchLocationEventSeenRadius", 64.0f);
}   // namespace f4m_142a0da90

// @f4 0x142a0db00
namespace f4m_142a0db00 {
// src: PC_PDB_2019 0x142a0db00: fCombatSearchLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0db00 and its atexit
// destructor 0x142b8e2d0.
SettingT<GameSettingCollection> fCombatSearchLocationFindPartnerDistance("fCombatSearchLocationFindPartnerDistance", 384.0f);
}   // namespace f4m_142a0db00

// @f4 0x142a0db70
namespace f4m_142a0db70 {
// src: PC_PDB_2019 0x142a0db70: fCombatSearchLocationImportantScore. One definition, two functions: its dynamic initializer 0x142a0db70 and its atexit
// destructor 0x142b8e310.
SettingT<GameSettingCollection> fCombatSearchLocationImportantScore("fCombatSearchLocationImportantScore", 30.0f);
}   // namespace f4m_142a0db70

// @f4 0x142a0dbe0
namespace f4m_142a0dbe0 {
// src: PC_PDB_2019 0x142a0dbe0: fCombatSearchLocationInitialCheckTime. One definition, two functions: its dynamic initializer 0x142a0dbe0 and its atexit
// destructor 0x142b8e350.
SettingT<GameSettingCollection> fCombatSearchLocationInitialCheckTime("fCombatSearchLocationInitialCheckTime", 2.0f);
}   // namespace f4m_142a0dbe0

// @f4 0x142a0dcc0
namespace f4m_142a0dcc0 {
// src: PC_PDB_2019 0x142a0dcc0: fCombatSearchLocationLOSDistance. One definition, two functions: its dynamic initializer 0x142a0dcc0 and its atexit
// destructor 0x142b8e3d0.
SettingT<GameSettingCollection> fCombatSearchLocationLOSDistance("fCombatSearchLocationLOSDistance", 768.0f);
}   // namespace f4m_142a0dcc0

// @f4 0x142a0de10
namespace f4m_142a0de10 {
// src: PC_PDB_2019 0x142a0de10: fCombatSearchLocationRadiusStandard. One definition, two functions: its dynamic initializer 0x142a0de10 and its atexit
// destructor 0x142b8e490.
SettingT<GameSettingCollection> fCombatSearchLocationRadiusStandard("fCombatSearchLocationRadiusStandard", 64.0f);
}   // namespace f4m_142a0de10
