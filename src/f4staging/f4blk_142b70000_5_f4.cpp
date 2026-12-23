// src/f4staging/f4blk_142b70000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b75010
namespace f4m_142b75010 {
// src: PC_PDB_2019 0x1429e1e50: fDetectEventDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e1e50 and its atexit
// destructor 0x142b75010.
SettingT<GameSettingCollection> fDetectEventDistanceNPC("fDetectEventDistanceNPC", 512.0f);
}   // namespace f4m_142b75010

// @f4 0x142b75050
namespace f4m_142b75050 {
// src: PC_PDB_2019 0x1429e1ec0: fDetectEventDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e1ec0 and its atexit
// destructor 0x142b75050.
SettingT<GameSettingCollection> fDetectEventDistancePlayer("fDetectEventDistancePlayer", 2048.0f);
}   // namespace f4m_142b75050

// @f4 0x142b75090
namespace f4m_142b75090 {
// src: PC_PDB_2019 0x1429e1f30: fDetectEventDistanceVeryLoudMult. One definition, two functions: its dynamic initializer 0x1429e1f30 and its atexit
// destructor 0x142b75090.
SettingT<GameSettingCollection> fDetectEventDistanceVeryLoudMult("fDetectEventDistanceVeryLoudMult", 2.0f);
}   // namespace f4m_142b75090

// @f4 0x142b750d0
namespace f4m_142b750d0 {
// src: PC_PDB_2019 0x1429e1fa0: fDetectEventMaxDistanceMult. One definition, two functions: its dynamic initializer 0x1429e1fa0 and its atexit
// destructor 0x142b750d0.
SettingT<GameSettingCollection> fDetectEventMaxDistanceMult("fDetectEventMaxDistanceMult", 2.0f);
}   // namespace f4m_142b750d0

// @f4 0x142b75110
namespace f4m_142b75110 {
// src: PC_PDB_2019 0x1429e2010: fDetectProjectileDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e2010 and its atexit
// destructor 0x142b75110.
SettingT<GameSettingCollection> fDetectProjectileDistanceNPC("fDetectProjectileDistanceNPC", 256.0f);
}   // namespace f4m_142b75110

// @f4 0x142b75150
namespace f4m_142b75150 {
// src: PC_PDB_2019 0x1429e2080: fDetectProjectileDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2080 and its atexit
// destructor 0x142b75150.
SettingT<GameSettingCollection> fDetectProjectileDistancePlayer("fDetectProjectileDistancePlayer", 512.0f);
}   // namespace f4m_142b75150

// @f4 0x142b75190
namespace f4m_142b75190 {
// src: PC_PDB_2019 0x1429e20f0: fDetectProjectileTime. One definition, two functions: its dynamic initializer 0x1429e20f0 and its atexit
// destructor 0x142b75190.
SettingT<GameSettingCollection> fDetectProjectileTime("fDetectProjectileTime", 0.33f);
}   // namespace f4m_142b75190

// @f4 0x142b751d0
namespace f4m_142b751d0 {
// src: PC_PDB_2019 0x1429e2160: fDetectionActionTimer. One definition, two functions: its dynamic initializer 0x1429e2160 and its atexit
// destructor 0x142b751d0.
SettingT<GameSettingCollection> fDetectionActionTimer("fDetectionActionTimer", 1.2f);
}   // namespace f4m_142b751d0

// @f4 0x142b75210
namespace f4m_142b75210 {
// src: PC_PDB_2019 0x1429e21d0: fDetectionCheckShouldHelpDeadAllyTime. One definition, two functions: its dynamic initializer 0x1429e21d0 and its atexit
// destructor 0x142b75210.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpDeadAllyTime("fDetectionCheckShouldHelpDeadAllyTime", 5.0f);
}   // namespace f4m_142b75210

// @f4 0x142b75250
namespace f4m_142b75250 {
// src: PC_PDB_2019 0x1429e2240: fDetectionCheckShouldHelpTargetDistance. One definition, two functions: its dynamic initializer 0x1429e2240 and its atexit
// destructor 0x142b75250.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpTargetDistance("fDetectionCheckShouldHelpTargetDistance", 8192.0f);
}   // namespace f4m_142b75250

// @f4 0x142b75290
namespace f4m_142b75290 {
// src: PC_PDB_2019 0x1429e22b0: fDetectionCombatNonTargetDistanceMult. One definition, two functions: its dynamic initializer 0x1429e22b0 and its atexit
// destructor 0x142b75290.
SettingT<GameSettingCollection> fDetectionCombatNonTargetDistanceMult("fDetectionCombatNonTargetDistanceMult", 0.75f);
}   // namespace f4m_142b75290

// @f4 0x142b752d0
namespace f4m_142b752d0 {
// src: PC_PDB_2019 0x1429e2320: fDetectionCommentTimer. One definition, two functions: its dynamic initializer 0x1429e2320 and its atexit
// destructor 0x142b752d0.
SettingT<GameSettingCollection> fDetectionCommentTimer("fDetectionCommentTimer", 20.0f);
}   // namespace f4m_142b752d0

// @f4 0x142b75310
namespace f4m_142b75310 {
// src: PC_PDB_2019 0x1429e2390: fDetectionCoverDistance. One definition, two functions: its dynamic initializer 0x1429e2390 and its atexit
// destructor 0x142b75310.
SettingT<GameSettingCollection> fDetectionCoverDistance("fDetectionCoverDistance", 192.0f);
}   // namespace f4m_142b75310

// @f4 0x142b75350
namespace f4m_142b75350 {
// src: PC_PDB_2019 0x1429e2400: fDetectionCoverOffset. One definition, two functions: its dynamic initializer 0x1429e2400 and its atexit
// destructor 0x142b75350.
SettingT<GameSettingCollection> fDetectionCoverOffset("fDetectionCoverOffset", 12.0f);
}   // namespace f4m_142b75350

// @f4 0x142b75390
namespace f4m_142b75390 {
// src: PC_PDB_2019 0x1429e2470: fDetectionCoverVerticalDistanceMult. One definition, two functions: its dynamic initializer 0x1429e2470 and its atexit
// destructor 0x142b75390.
SettingT<GameSettingCollection> fDetectionCoverVerticalDistanceMult("fDetectionCoverVerticalDistanceMult", 2.0f);
}   // namespace f4m_142b75390

// @f4 0x142b753d0
namespace f4m_142b753d0 {
// src: PC_PDB_2019 0x1429e24e0: fDetectionCoverVerticalHeight. One definition, two functions: its dynamic initializer 0x1429e24e0 and its atexit
// destructor 0x142b753d0.
SettingT<GameSettingCollection> fDetectionCoverVerticalHeight("fDetectionCoverVerticalHeight", 256.0f);
}   // namespace f4m_142b753d0

// @f4 0x142b75410
namespace f4m_142b75410 {
// src: PC_PDB_2019 0x1429e2550: fDetectionCoverVerticalOffset. One definition, two functions: its dynamic initializer 0x1429e2550 and its atexit
// destructor 0x142b75410.
SettingT<GameSettingCollection> fDetectionCoverVerticalOffset("fDetectionCoverVerticalOffset", 18.0f);
}   // namespace f4m_142b75410

// @f4 0x142b75450
namespace f4m_142b75450 {
// src: PC_PDB_2019 0x1429e25c0: fDetectionDistanceHeightMult. One definition, two functions: its dynamic initializer 0x1429e25c0 and its atexit
// destructor 0x142b75450.
SettingT<GameSettingCollection> fDetectionDistanceHeightMult("fDetectionDistanceHeightMult", 0.25f);
}   // namespace f4m_142b75450

// @f4 0x142b75490
namespace f4m_142b75490 {
// src: PC_PDB_2019 0x1429e2630: fDetectionForceDetectTime. One definition, two functions: its dynamic initializer 0x1429e2630 and its atexit
// destructor 0x142b75490.
SettingT<GameSettingCollection> fDetectionForceDetectTime("fDetectionForceDetectTime", 1.0f);
}   // namespace f4m_142b75490

// @f4 0x142b754d0
namespace f4m_142b754d0 {
// src: PC_PDB_2019 0x1429e26a0: fDetectionLOSDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e26a0 and its atexit
// destructor 0x142b754d0.
SettingT<GameSettingCollection> fDetectionLOSDistanceAngle("fDetectionLOSDistanceAngle", 45.0f);
}   // namespace f4m_142b754d0

// @f4 0x142b75510
namespace f4m_142b75510 {
// src: PC_PDB_2019 0x1429e2710: fDetectionLOSDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e2710 and its atexit
// destructor 0x142b75510.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultExterior("fDetectionLOSDistanceMultExterior", 0.5f);
}   // namespace f4m_142b75510

// @f4 0x142b75550
namespace f4m_142b75550 {
// src: PC_PDB_2019 0x1429e2780: fDetectionLOSDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e2780 and its atexit
// destructor 0x142b75550.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultInterior("fDetectionLOSDistanceMultInterior", 0.5f);
}   // namespace f4m_142b75550

// @f4 0x142b75590
namespace f4m_142b75590 {
// src: PC_PDB_2019 0x1429e27f0: fDetectionMaxDistance. One definition, two functions: its dynamic initializer 0x1429e27f0 and its atexit
// destructor 0x142b75590.
SettingT<GameSettingCollection> fDetectionMaxDistance("fDetectionMaxDistance", 4096.0f);
}   // namespace f4m_142b75590

// @f4 0x142b755d0
namespace f4m_142b755d0 {
// src: PC_PDB_2019 0x1429e2860: fDetectionMaxDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2860 and its atexit
// destructor 0x142b755d0.
SettingT<GameSettingCollection> fDetectionMaxDistancePlayer("fDetectionMaxDistancePlayer", 8192.0f);
}   // namespace f4m_142b755d0

// @f4 0x142b75610
namespace f4m_142b75610 {
// src: PC_PDB_2019 0x1429e28d0: fDetectionMaxDistanceVisible. One definition, two functions: its dynamic initializer 0x1429e28d0 and its atexit
// destructor 0x142b75610.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisible("fDetectionMaxDistanceVisible", 6144.0f);
}   // namespace f4m_142b75610

// @f4 0x142b75650
namespace f4m_142b75650 {
// src: PC_PDB_2019 0x1429e2940: fDetectionMaxDistanceVisiblePlayer. One definition, two functions: its dynamic initializer 0x1429e2940 and its atexit
// destructor 0x142b75650.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisiblePlayer("fDetectionMaxDistanceVisiblePlayer", 16384.0f);
}   // namespace f4m_142b75650

// @f4 0x142b75690
namespace f4m_142b75690 {
// src: PC_PDB_2019 0x1429e29b0: fDetectionObjectVisibilityMult. One definition, two functions: its dynamic initializer 0x1429e29b0 and its atexit
// destructor 0x142b75690.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMult("fDetectionObjectVisibilityMult", 0.4f);
}   // namespace f4m_142b75690

// @f4 0x142b756d0
namespace f4m_142b756d0 {
// src: PC_PDB_2019 0x1429e2a20: fDetectionObjectVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429e2a20 and its atexit
// destructor 0x142b756d0.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin("fDetectionObjectVisibilityMultMin", 0.15f);
}   // namespace f4m_142b756d0

// @f4 0x142b75710
namespace f4m_142b75710 {
// src: PC_PDB_2019 0x1429e2a90: fDetectionObjectVisibilityMultOffset. One definition, two functions: its dynamic initializer 0x1429e2a90 and its atexit
// destructor 0x142b75710.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset("fDetectionObjectVisibilityMultOffset", 0.15f);
}   // namespace f4m_142b75710

// @f4 0x142b75750
namespace f4m_142b75750 {
// src: PC_PDB_2019 0x1429e2b00: fDetectionSneakLightMod. One definition, two functions: its dynamic initializer 0x1429e2b00 and its atexit
// destructor 0x142b75750.
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 15.0f);
}   // namespace f4m_142b75750

// @f4 0x142b75790
namespace f4m_142b75790 {
// src: PC_PDB_2019 0x1429e2b70: fDetectionStateExpireTime. One definition, two functions: its dynamic initializer 0x1429e2b70 and its atexit
// destructor 0x142b75790.
SettingT<GameSettingCollection> fDetectionStateExpireTime("fDetectionStateExpireTime", 30.0f);
}   // namespace f4m_142b75790

// @f4 0x142b757d0
namespace f4m_142b757d0 {
// src: PC_PDB_2019 0x1429e2be0: fDetectionUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429e2be0 and its atexit
// destructor 0x142b757d0.
SettingT<GameSettingCollection> fDetectionUpdateTimeMax("fDetectionUpdateTimeMax", 2.0f);
}   // namespace f4m_142b757d0

// @f4 0x142b75810
namespace f4m_142b75810 {
// src: PC_PDB_2019 0x1429e2c50: fDetectionUpdateTimeMaxComplex. One definition, two functions: its dynamic initializer 0x1429e2c50 and its atexit
// destructor 0x142b75810.
SettingT<GameSettingCollection> fDetectionUpdateTimeMaxComplex("fDetectionUpdateTimeMaxComplex", 5.0f);
}   // namespace f4m_142b75810

// @f4 0x142b75850
namespace f4m_142b75850 {
// src: PC_PDB_2019 0x1429e2cc0: fDetectionUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429e2cc0 and its atexit
// destructor 0x142b75850.
SettingT<GameSettingCollection> fDetectionUpdateTimeMin("fDetectionUpdateTimeMin", 1.0f);
}   // namespace f4m_142b75850

// @f4 0x142b75890
namespace f4m_142b75890 {
// src: PC_PDB_2019 0x1429e2d30: fDetectionUpdateTimeMinComplex. One definition, two functions: its dynamic initializer 0x1429e2d30 and its atexit
// destructor 0x142b75890.
SettingT<GameSettingCollection> fDetectionUpdateTimeMinComplex("fDetectionUpdateTimeMinComplex", 2.5f);
}   // namespace f4m_142b75890

// @f4 0x142b758d0
namespace f4m_142b758d0 {
// src: PC_PDB_2019 0x1429e2da0: fDetectionViewCone. One definition, two functions: its dynamic initializer 0x1429e2da0 and its atexit
// destructor 0x142b758d0.
SettingT<GameSettingCollection> fDetectionViewCone("fDetectionViewCone", 190.0f);
}   // namespace f4m_142b758d0

// @f4 0x142b75910
namespace f4m_142b75910 {
// src: PC_PDB_2019 0x1429e2e10: fDetectionVisualDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e2e10 and its atexit
// destructor 0x142b75910.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngle("fDetectionVisualDistanceAngle", 30.0f);
}   // namespace f4m_142b75910

// @f4 0x142b75950
namespace f4m_142b75950 {
// src: PC_PDB_2019 0x1429e2e80: fDetectionVisualDistanceAngleDownMax. One definition, two functions: its dynamic initializer 0x1429e2e80 and its atexit
// destructor 0x142b75950.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax("fDetectionVisualDistanceAngleDownMax", 60.0f);
}   // namespace f4m_142b75950

// @f4 0x142b75990
namespace f4m_142b75990 {
// src: PC_PDB_2019 0x1429e2ef0: fDetectionVisualDistanceAngleDownMin. One definition, two functions: its dynamic initializer 0x1429e2ef0 and its atexit
// destructor 0x142b75990.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin("fDetectionVisualDistanceAngleDownMin", 15.0f);
}   // namespace f4m_142b75990

// @f4 0x142b759d0
namespace f4m_142b759d0 {
// src: PC_PDB_2019 0x1429e2f60: fDetectionVisualDistanceAngleUpMax. One definition, two functions: its dynamic initializer 0x1429e2f60 and its atexit
// destructor 0x142b759d0.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax("fDetectionVisualDistanceAngleUpMax", 45.0f);
}   // namespace f4m_142b759d0

// @f4 0x142b75a10
namespace f4m_142b75a10 {
// src: PC_PDB_2019 0x1429e2fd0: fDetectionVisualDistanceAngleUpMin. One definition, two functions: its dynamic initializer 0x1429e2fd0 and its atexit
// destructor 0x142b75a10.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin("fDetectionVisualDistanceAngleUpMin", 15.0f);
}   // namespace f4m_142b75a10

// @f4 0x142b75a50
namespace f4m_142b75a50 {
// src: PC_PDB_2019 0x1429e3040: fDetectionVisualDistanceDownMult. One definition, two functions: its dynamic initializer 0x1429e3040 and its atexit
// destructor 0x142b75a50.
SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult("fDetectionVisualDistanceDownMult", 0.1f);
}   // namespace f4m_142b75a50

// @f4 0x142b75a90
namespace f4m_142b75a90 {
// src: PC_PDB_2019 0x1429e30b0: fDetectionVisualDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e30b0 and its atexit
// destructor 0x142b75a90.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultExterior("fDetectionVisualDistanceMultExterior", 0.33f);
}   // namespace f4m_142b75a90

// @f4 0x142b75ad0
namespace f4m_142b75ad0 {
// src: PC_PDB_2019 0x1429e3120: fDetectionVisualDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e3120 and its atexit
// destructor 0x142b75ad0.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior("fDetectionVisualDistanceMultInterior", 0.33f);
}   // namespace f4m_142b75ad0

// @f4 0x142b75b10
namespace f4m_142b75b10 {
// src: PC_PDB_2019 0x1429e3190: fDetectionVisualDistanceUpMult. One definition, two functions: its dynamic initializer 0x1429e3190 and its atexit
// destructor 0x142b75b10.
SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult("fDetectionVisualDistanceUpMult", 0.1f);
}   // namespace f4m_142b75b10

// @f4 0x142b75b50
namespace f4m_142b75b50 {
// src: PC_PDB_2019 0x1429e3200: fDialogueCameraPlayerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e3200 and its atexit
// destructor 0x142b75b50.
SettingT<GameSettingCollection> fDialogueCameraPlayerAngleTolerance("fDialogueCameraPlayerAngleTolerance", 10.0f);
}   // namespace f4m_142b75b50

// @f4 0x142b75b90
namespace f4m_142b75b90 {
// src: PC_PDB_2019 0x1429e3270: fDirectionalFogPower. One definition, two functions: its dynamic initializer 0x1429e3270 and its atexit
// destructor 0x142b75b90.
SettingT<GameSettingCollection> fDirectionalFogPower("fDirectionalFogPower", 8.0f);
}   // namespace f4m_142b75b90

// @f4 0x142b75bd0
namespace f4m_142b75bd0 {
// src: PC_PDB_2019 0x1429e32e0: fDistanceExteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e32e0 and its atexit
// destructor 0x142b75bd0.
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 600.0f);
}   // namespace f4m_142b75bd0

// @f4 0x142b75c10
namespace f4m_142b75c10 {
// src: PC_PDB_2019 0x1429e3350: fDistanceInteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e3350 and its atexit
// destructor 0x142b75c10.
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 300.0f);
}   // namespace f4m_142b75c10

// @f4 0x142b75c50
namespace f4m_142b75c50 {
// src: PC_PDB_2019 0x1429e33c0: fDistanceProjectileExplosionDetection. One definition, two functions: its dynamic initializer 0x1429e33c0 and its atexit
// destructor 0x142b75c50.
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 400.0f);
}   // namespace f4m_142b75c50

// @f4 0x142b75c90
namespace f4m_142b75c90 {
// src: PC_PDB_2019 0x1429e3430: fDistanceforAttractionObject. One definition, two functions: its dynamic initializer 0x1429e3430 and its atexit
// destructor 0x142b75c90.
SettingT<GameSettingCollection> fDistanceforAttractionObject("fDistanceforAttractionObject", 600.0f);
}   // namespace f4m_142b75c90

// @f4 0x142b75cd0
namespace f4m_142b75cd0 {
// src: PC_PDB_2019 0x1429e34a0: fDistancetoPlayerforConversations. One definition, two functions: its dynamic initializer 0x1429e34a0 and its atexit
// destructor 0x142b75cd0.
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3000.0f);
}   // namespace f4m_142b75cd0

// @f4 0x142b75d10
namespace f4m_142b75d10 {
// src: PC_PDB_2019 0x1429e3510: fDrinkRepeatRate. One definition, two functions: its dynamic initializer 0x1429e3510 and its atexit
// destructor 0x142b75d10.
SettingT<GameSettingCollection> fDrinkRepeatRate("fDrinkRepeatRate", 1.0f);
}   // namespace f4m_142b75d10

// @f4 0x142b75d50
namespace f4m_142b75d50 {
// src: PC_PDB_2019 0x1429e3580: fDyingTimer. One definition, two functions: its dynamic initializer 0x1429e3580 and its atexit
// destructor 0x142b75d50.
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 3.0f);
}   // namespace f4m_142b75d50

// @f4 0x142b75d90
namespace f4m_142b75d90 {
// src: PC_PDB_2019 0x1429e35f0: fEssentialDownCombatHealthRegenMult. One definition, two functions: its dynamic initializer 0x1429e35f0 and its atexit
// destructor 0x142b75d90.
SettingT<GameSettingCollection> fEssentialDownCombatHealthRegenMult("fEssentialDownCombatHealthRegenMult", 0.75f);
}   // namespace f4m_142b75d90

// @f4 0x142b75dd0
namespace f4m_142b75dd0 {
// src: PC_PDB_2019 0x1429e3660: fEssentialNPCMinimumHealth. One definition, two functions: its dynamic initializer 0x1429e3660 and its atexit
// destructor 0x142b75dd0.
SettingT<GameSettingCollection> fEssentialNPCMinimumHealth("fEssentialNPCMinimumHealth", -30.0f);
}   // namespace f4m_142b75dd0

// @f4 0x142b75e10
namespace f4m_142b75e10 {
// src: PC_PDB_2019 0x1429e36d0: fEssentialNonCombatFatigueRate. One definition, two functions: its dynamic initializer 0x1429e36d0 and its atexit
// destructor 0x142b75e10.
SettingT<GameSettingCollection> fEssentialNonCombatFatigueRate("fEssentialNonCombatFatigueRate", 10.0f);
}   // namespace f4m_142b75e10

// @f4 0x142b75e50
namespace f4m_142b75e50 {
// src: PC_PDB_2019 0x1429e3740: fEssentialNonCombatHealRateBonus. One definition, two functions: its dynamic initializer 0x1429e3740 and its atexit
// destructor 0x142b75e50.
SettingT<GameSettingCollection> fEssentialNonCombatHealRateBonus("fEssentialNonCombatHealRateBonus", 5.0f);
}   // namespace f4m_142b75e50

// @f4 0x142b75e90
namespace f4m_142b75e90 {
// src: PC_PDB_2019 0x1429e37b0: fEssentialNonCombatRadsRate. One definition, two functions: its dynamic initializer 0x1429e37b0 and its atexit
// destructor 0x142b75e90.
SettingT<GameSettingCollection> fEssentialNonCombatRadsRate("fEssentialNonCombatRadsRate", 10.0f);
}   // namespace f4m_142b75e90

// @f4 0x142b75ed0
namespace f4m_142b75ed0 {
// src: PC_PDB_2019 0x1429e3820: fEvaluatePackageTimer. One definition, two functions: its dynamic initializer 0x1429e3820 and its atexit
// destructor 0x142b75ed0.
SettingT<GameSettingCollection> fEvaluatePackageTimer("fEvaluatePackageTimer", 15.0f);
}   // namespace f4m_142b75ed0

// @f4 0x142b75f10
namespace f4m_142b75f10 {
// src: PC_PDB_2019 0x1429e3890: fEvaluateProcedureTimer. One definition, two functions: its dynamic initializer 0x1429e3890 and its atexit
// destructor 0x142b75f10.
SettingT<GameSettingCollection> fEvaluateProcedureTimer("fEvaluateProcedureTimer", 3.0f);
}   // namespace f4m_142b75f10

// @f4 0x142b75f50
namespace f4m_142b75f50 {
// src: PC_PDB_2019 0x1429e3900: fFastWalkInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e3900 and its atexit
// destructor 0x142b75f50.
SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun("fFastWalkInterpolationBetweenWalkAndRun", 0.25f);
}   // namespace f4m_142b75f50

// @f4 0x142b75f90
namespace f4m_142b75f90 {
// src: PC_PDB_2019 0x1429e3970: fFatigueAPCurve. One definition, two functions: its dynamic initializer 0x1429e3970 and its atexit
// destructor 0x142b75f90.
SettingT<GameSettingCollection> fFatigueAPCurve("fFatigueAPCurve", 1.0f);
}   // namespace f4m_142b75f90

// @f4 0x142b75fd0
namespace f4m_142b75fd0 {
// src: PC_PDB_2019 0x1429e39e0: fFatigueAPMin. One definition, two functions: its dynamic initializer 0x1429e39e0 and its atexit
// destructor 0x142b75fd0.
SettingT<GameSettingCollection> fFatigueAPMin("fFatigueAPMin", 0.0f);
}   // namespace f4m_142b75fd0
