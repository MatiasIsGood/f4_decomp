// src/f4staging/f4blk_142a10000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a1f120
namespace f4m_142a1f120 {
// src: PC_PDB_2019 0x142a1f120: fGunDownRetryTime. One definition, two functions: its dynamic initializer 0x142a1f120 and its atexit
// destructor 0x142b98070.
SettingT<GameSettingCollection> fGunDownRetryTime("fGunDownRetryTime", 1.0f);
}   // namespace f4m_142a1f120

// @f4 0x142a1f190
namespace f4m_142a1f190 {
// src: PC_PDB_2019 0x142a1f190: fGunDownUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f190 and its atexit
// destructor 0x142b980b0.
SettingT<GameSettingCollection> fGunDownUpdateTimeDown("fGunDownUpdateTimeDown", 1.5f);
}   // namespace f4m_142a1f190

// @f4 0x142a1f200
namespace f4m_142a1f200 {
// src: PC_PDB_2019 0x142a1f200: fGunDownUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f200 and its atexit
// destructor 0x142b980f0.
SettingT<GameSettingCollection> fGunDownUpdateTimeUp("fGunDownUpdateTimeUp", 0.1f);
}   // namespace f4m_142a1f200

// @f4 0x142a1f270
namespace f4m_142a1f270 {
// src: PC_PDB_2019 0x142a1f270: fGunParticleCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f270 and its atexit
// destructor 0x142b98130.
SettingT<GameSettingCollection> fGunParticleCameraDistance("fGunParticleCameraDistance", 1024.0f);
}   // namespace f4m_142a1f270

// @f4 0x142a1f2e0
namespace f4m_142a1f2e0 {
// src: PC_PDB_2019 0x142a1f2e0: fGunPlayerRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f2e0 and its atexit
// destructor 0x142b98170.
SettingT<GameSettingCollection> fGunPlayerRelaxedWaitTime("fGunPlayerRelaxedWaitTime", 6.0f);
}   // namespace f4m_142a1f2e0

// @f4 0x142a1f350
namespace f4m_142a1f350 {
// src: PC_PDB_2019 0x142a1f350: fGunReferenceSkill. One definition, two functions: its dynamic initializer 0x142a1f350 and its atexit
// destructor 0x142b981b0.
SettingT<GameSettingCollection> fGunReferenceSkill("fGunReferenceSkill", 0.0f);
}   // namespace f4m_142a1f350

// @f4 0x142a1f3c0
namespace f4m_142a1f3c0 {
// src: PC_PDB_2019 0x142a1f3c0: fGunRelaxedWaitTime. One definition, two functions: its dynamic initializer 0x142a1f3c0 and its atexit
// destructor 0x142b981f0.
SettingT<GameSettingCollection> fGunRelaxedWaitTime("fGunRelaxedWaitTime", 2.5f);
}   // namespace f4m_142a1f3c0

// @f4 0x142a1f430
namespace f4m_142a1f430 {
// src: PC_PDB_2019 0x142a1f430: fGunShellCameraDistance. One definition, two functions: its dynamic initializer 0x142a1f430 and its atexit
// destructor 0x142b98230.
SettingT<GameSettingCollection> fGunShellCameraDistance("fGunShellCameraDistance", 512.0f);
}   // namespace f4m_142a1f430

// @f4 0x142a1f4a0
namespace f4m_142a1f4a0 {
// src: PC_PDB_2019 0x142a1f4a0: fGunShellDirectionRandomize. One definition, two functions: its dynamic initializer 0x142a1f4a0 and its atexit
// destructor 0x142b98270.
SettingT<GameSettingCollection> fGunShellDirectionRandomize("fGunShellDirectionRandomize", 0.1f);
}   // namespace f4m_142a1f4a0

// @f4 0x142a1f510
namespace f4m_142a1f510 {
// src: PC_PDB_2019 0x142a1f510: fGunShellEjectSpeed. One definition, two functions: its dynamic initializer 0x142a1f510 and its atexit
// destructor 0x142b982b0.
SettingT<GameSettingCollection> fGunShellEjectSpeed("fGunShellEjectSpeed", 100.0f);
}   // namespace f4m_142a1f510

// @f4 0x142a1f580
namespace f4m_142a1f580 {
// src: PC_PDB_2019 0x142a1f580: fGunShellLifetime. One definition, two functions: its dynamic initializer 0x142a1f580 and its atexit
// destructor 0x142b982f0.
SettingT<GameSettingCollection> fGunShellLifetime("fGunShellLifetime", 5.0f);
}   // namespace f4m_142a1f580

// @f4 0x142a1f5f0
namespace f4m_142a1f5f0 {
// src: PC_PDB_2019 0x142a1f5f0: fGunShellRotateRandomize. One definition, two functions: its dynamic initializer 0x142a1f5f0 and its atexit
// destructor 0x142b98330.
SettingT<GameSettingCollection> fGunShellRotateRandomize("fGunShellRotateRandomize", 0.1f);
}   // namespace f4m_142a1f5f0

// @f4 0x142a1f660
namespace f4m_142a1f660 {
// src: PC_PDB_2019 0x142a1f660: fGunShellRotateSpeed. One definition, two functions: its dynamic initializer 0x142a1f660 and its atexit
// destructor 0x142b98370.
SettingT<GameSettingCollection> fGunShellRotateSpeed("fGunShellRotateSpeed", 300.0f);
}   // namespace f4m_142a1f660

// @f4 0x142a1f6d0
namespace f4m_142a1f6d0 {
// src: PC_PDB_2019 0x142a1f6d0: fHandDamageSkillBase. One definition, two functions: its dynamic initializer 0x142a1f6d0 and its atexit
// destructor 0x142b983b0.
SettingT<GameSettingCollection> fHandDamageSkillBase("fHandDamageSkillBase", 0.0f);
}   // namespace f4m_142a1f6d0

// @f4 0x142a1f740
namespace f4m_142a1f740 {
// src: PC_PDB_2019 0x142a1f740: fHandDamageSkillMult. One definition, two functions: its dynamic initializer 0x142a1f740 and its atexit
// destructor 0x142b983f0.
SettingT<GameSettingCollection> fHandDamageSkillMult("fHandDamageSkillMult", 1.0f);
}   // namespace f4m_142a1f740

// @f4 0x142a1f7b0
namespace f4m_142a1f7b0 {
// src: PC_PDB_2019 0x142a1f7b0: fHandDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1f7b0 and its atexit
// destructor 0x142b98430.
SettingT<GameSettingCollection> fHandDamageStrengthBase("fHandDamageStrengthBase", 0.0f);
}   // namespace f4m_142a1f7b0

// @f4 0x142a1f820
namespace f4m_142a1f820 {
// src: PC_PDB_2019 0x142a1f820: fHandDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1f820 and its atexit
// destructor 0x142b98470.
SettingT<GameSettingCollection> fHandDamageStrengthMult("fHandDamageStrengthMult", 0.75f);
}   // namespace f4m_142a1f820

// @f4 0x142a1f890
namespace f4m_142a1f890 {
// src: PC_PDB_2019 0x142a1f890: fHandHealthMax. One definition, two functions: its dynamic initializer 0x142a1f890 and its atexit
// destructor 0x142b984b0.
SettingT<GameSettingCollection> fHandHealthMax("fHandHealthMax", 20.0f);
}   // namespace f4m_142a1f890

// @f4 0x142a1f900
namespace f4m_142a1f900 {
// src: PC_PDB_2019 0x142a1f900: fHandHealthMin. One definition, two functions: its dynamic initializer 0x142a1f900 and its atexit
// destructor 0x142b984f0.
SettingT<GameSettingCollection> fHandHealthMin("fHandHealthMin", 1.0f);
}   // namespace f4m_142a1f900

// @f4 0x142a1f970
namespace f4m_142a1f970 {
// src: PC_PDB_2019 0x142a1f970: fHandReachDefault. One definition, two functions: its dynamic initializer 0x142a1f970 and its atexit
// destructor 0x142b98530.
SettingT<GameSettingCollection> fHandReachDefault("fHandReachDefault", 64.0f);
}   // namespace f4m_142a1f970

// @f4 0x142a1f9e0
namespace f4m_142a1f9e0 {
// src: PC_PDB_2019 0x142a1f9e0: fHitReactionTimer. One definition, two functions: its dynamic initializer 0x142a1f9e0 and its atexit
// destructor 0x142b98570.
SettingT<GameSettingCollection> fHitReactionTimer("fHitReactionTimer", 0.2f);
}   // namespace f4m_142a1f9e0

// @f4 0x142a1fa50
namespace f4m_142a1fa50 {
// src: PC_PDB_2019 0x142a1fa50: fHomingTargetExpireSec. One definition, two functions: its dynamic initializer 0x142a1fa50 and its atexit
// destructor 0x142b985b0.
SettingT<GameSettingCollection> fHomingTargetExpireSec("fHomingTargetExpireSec", 5.0f);
}   // namespace f4m_142a1fa50

// @f4 0x142a1fac0
namespace f4m_142a1fac0 {
// src: PC_PDB_2019 0x142a1fac0: fIronSightsDOFMaxDist. One definition, two functions: its dynamic initializer 0x142a1fac0 and its atexit
// destructor 0x142b985f0.
SettingT<GameSettingCollection> fIronSightsDOFMaxDist("fIronSightsDOFMaxDist", 4000.0f);
}   // namespace f4m_142a1fac0

// @f4 0x142a1fb30
namespace f4m_142a1fb30 {
// src: PC_PDB_2019 0x142a1fb30: fIronSightsDOFMinMult. One definition, two functions: its dynamic initializer 0x142a1fb30 and its atexit
// destructor 0x142b98630.
SettingT<GameSettingCollection> fIronSightsDOFMinMult("fIronSightsDOFMinMult", 0.125f);
}   // namespace f4m_142a1fb30

// @f4 0x142a1fba0
namespace f4m_142a1fba0 {
// src: PC_PDB_2019 0x142a1fba0: fIronSightsDOFRange. One definition, two functions: its dynamic initializer 0x142a1fba0 and its atexit
// destructor 0x142b98670.
SettingT<GameSettingCollection> fIronSightsDOFRange("fIronSightsDOFRange", 1200.0f);
}   // namespace f4m_142a1fba0

// @f4 0x142a1fc10
namespace f4m_142a1fc10 {
// src: PC_PDB_2019 0x142a1fc10: fIronSightsDOFRateOfChange. One definition, two functions: its dynamic initializer 0x142a1fc10 and its atexit
// destructor 0x142b986b0.
SettingT<GameSettingCollection> fIronSightsDOFRateOfChange("fIronSightsDOFRateOfChange", 7000.0f);
}   // namespace f4m_142a1fc10

// @f4 0x142a1fc80
namespace f4m_142a1fc80 {
// src: PC_PDB_2019 0x142a1fc80: fIronSightsDOFStrength. One definition, two functions: its dynamic initializer 0x142a1fc80 and its atexit
// destructor 0x142b986f0.
SettingT<GameSettingCollection> fIronSightsDOFStrength("fIronSightsDOFStrength", 0.5f);
}   // namespace f4m_142a1fc80

// @f4 0x142a1fcf0
namespace f4m_142a1fcf0 {
// src: PC_PDB_2019 0x142a1fcf0: fIronSightsGunMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fcf0 and its atexit
// destructor 0x142b98730.
SettingT<GameSettingCollection> fIronSightsGunMotionBlur("fIronSightsGunMotionBlur", 0.1f);
}   // namespace f4m_142a1fcf0

// @f4 0x142a1fd60
namespace f4m_142a1fd60 {
// src: PC_PDB_2019 0x142a1fd60: fIronSightsMotionBlur. One definition, two functions: its dynamic initializer 0x142a1fd60 and its atexit
// destructor 0x142b98770.
SettingT<GameSettingCollection> fIronSightsMotionBlur("fIronSightsMotionBlur", 0.15f);
}   // namespace f4m_142a1fd60

// @f4 0x142a1fdd0
namespace f4m_142a1fdd0 {
// src: PC_PDB_2019 0x142a1fdd0: fKillCamBaseOdds. One definition, two functions: its dynamic initializer 0x142a1fdd0 and its atexit
// destructor 0x142b987b0.
SettingT<GameSettingCollection> fKillCamBaseOdds("fKillCamBaseOdds", 0.1f);
}   // namespace f4m_142a1fdd0

// @f4 0x142a1fe40
namespace f4m_142a1fe40 {
// src: PC_PDB_2019 0x142a1fe40: fKillCamLevelBias. One definition, two functions: its dynamic initializer 0x142a1fe40 and its atexit
// destructor 0x142b987f0.
SettingT<GameSettingCollection> fKillCamLevelBias("fKillCamLevelBias", 0.01f);
}   // namespace f4m_142a1fe40

// @f4 0x142a1feb0
namespace f4m_142a1feb0 {
// src: PC_PDB_2019 0x142a1feb0: fKillCamLevelFactor. One definition, two functions: its dynamic initializer 0x142a1feb0 and its atexit
// destructor 0x142b98830.
SettingT<GameSettingCollection> fKillCamLevelFactor("fKillCamLevelFactor", 0.5f);
}   // namespace f4m_142a1feb0

// @f4 0x142a1ff20
namespace f4m_142a1ff20 {
// src: PC_PDB_2019 0x142a1ff20: fKillCamLevelMaxBias. One definition, two functions: its dynamic initializer 0x142a1ff20 and its atexit
// destructor 0x142b98870.
SettingT<GameSettingCollection> fKillCamLevelMaxBias("fKillCamLevelMaxBias", 0.1f);
}   // namespace f4m_142a1ff20

// @f4 0x142a1ff90
namespace f4m_142a1ff90 {
// src: PC_PDB_2019 0x142a1ff90: fKillMoveMaxDuration. One definition, two functions: its dynamic initializer 0x142a1ff90 and its atexit
// destructor 0x142b988b0.
SettingT<GameSettingCollection> fKillMoveMaxDuration("fKillMoveMaxDuration", 10.0f);
}   // namespace f4m_142a1ff90
