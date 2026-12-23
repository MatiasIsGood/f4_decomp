// src/f4staging/f4blk_1429e0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e3040
namespace f4m_1429e3040 {
// src: PC_PDB_2019 0x1429e3040: fDetectionVisualDistanceDownMult. One definition, two functions: its dynamic initializer 0x1429e3040 and its atexit
// destructor 0x142b75a50.
SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult("fDetectionVisualDistanceDownMult", 0.1f);
}   // namespace f4m_1429e3040

// @f4 0x1429e3120
namespace f4m_1429e3120 {
// src: PC_PDB_2019 0x1429e3120: fDetectionVisualDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e3120 and its atexit
// destructor 0x142b75ad0.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior("fDetectionVisualDistanceMultInterior", 0.33f);
}   // namespace f4m_1429e3120

// @f4 0x1429e3190
namespace f4m_1429e3190 {
// src: PC_PDB_2019 0x1429e3190: fDetectionVisualDistanceUpMult. One definition, two functions: its dynamic initializer 0x1429e3190 and its atexit
// destructor 0x142b75b10.
SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult("fDetectionVisualDistanceUpMult", 0.1f);
}   // namespace f4m_1429e3190

// @f4 0x1429e3200
namespace f4m_1429e3200 {
// src: PC_PDB_2019 0x1429e3200: fDialogueCameraPlayerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e3200 and its atexit
// destructor 0x142b75b50.
SettingT<GameSettingCollection> fDialogueCameraPlayerAngleTolerance("fDialogueCameraPlayerAngleTolerance", 10.0f);
}   // namespace f4m_1429e3200

// @f4 0x1429e3270
namespace f4m_1429e3270 {
// src: PC_PDB_2019 0x1429e3270: fDirectionalFogPower. One definition, two functions: its dynamic initializer 0x1429e3270 and its atexit
// destructor 0x142b75b90.
SettingT<GameSettingCollection> fDirectionalFogPower("fDirectionalFogPower", 8.0f);
}   // namespace f4m_1429e3270

// @f4 0x1429e32e0
namespace f4m_1429e32e0 {
// src: PC_PDB_2019 0x1429e32e0: fDistanceExteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e32e0 and its atexit
// destructor 0x142b75bd0.
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 600.0f);
}   // namespace f4m_1429e32e0

// @f4 0x1429e3350
namespace f4m_1429e3350 {
// src: PC_PDB_2019 0x1429e3350: fDistanceInteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e3350 and its atexit
// destructor 0x142b75c10.
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 300.0f);
}   // namespace f4m_1429e3350

// @f4 0x1429e33c0
namespace f4m_1429e33c0 {
// src: PC_PDB_2019 0x1429e33c0: fDistanceProjectileExplosionDetection. One definition, two functions: its dynamic initializer 0x1429e33c0 and its atexit
// destructor 0x142b75c50.
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 400.0f);
}   // namespace f4m_1429e33c0

// @f4 0x1429e3430
namespace f4m_1429e3430 {
// src: PC_PDB_2019 0x1429e3430: fDistanceforAttractionObject. One definition, two functions: its dynamic initializer 0x1429e3430 and its atexit
// destructor 0x142b75c90.
SettingT<GameSettingCollection> fDistanceforAttractionObject("fDistanceforAttractionObject", 600.0f);
}   // namespace f4m_1429e3430

// @f4 0x1429e34a0
namespace f4m_1429e34a0 {
// src: PC_PDB_2019 0x1429e34a0: fDistancetoPlayerforConversations. One definition, two functions: its dynamic initializer 0x1429e34a0 and its atexit
// destructor 0x142b75cd0.
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3000.0f);
}   // namespace f4m_1429e34a0

// @f4 0x1429e3510
namespace f4m_1429e3510 {
// src: PC_PDB_2019 0x1429e3510: fDrinkRepeatRate. One definition, two functions: its dynamic initializer 0x1429e3510 and its atexit
// destructor 0x142b75d10.
SettingT<GameSettingCollection> fDrinkRepeatRate("fDrinkRepeatRate", 1.0f);
}   // namespace f4m_1429e3510

// @f4 0x1429e3580
namespace f4m_1429e3580 {
// src: PC_PDB_2019 0x1429e3580: fDyingTimer. One definition, two functions: its dynamic initializer 0x1429e3580 and its atexit
// destructor 0x142b75d50.
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 3.0f);
}   // namespace f4m_1429e3580

// @f4 0x1429e35f0
namespace f4m_1429e35f0 {
// src: PC_PDB_2019 0x1429e35f0: fEssentialDownCombatHealthRegenMult. One definition, two functions: its dynamic initializer 0x1429e35f0 and its atexit
// destructor 0x142b75d90.
SettingT<GameSettingCollection> fEssentialDownCombatHealthRegenMult("fEssentialDownCombatHealthRegenMult", 0.75f);
}   // namespace f4m_1429e35f0

// @f4 0x1429e3660
namespace f4m_1429e3660 {
// src: PC_PDB_2019 0x1429e3660: fEssentialNPCMinimumHealth. One definition, two functions: its dynamic initializer 0x1429e3660 and its atexit
// destructor 0x142b75dd0.
SettingT<GameSettingCollection> fEssentialNPCMinimumHealth("fEssentialNPCMinimumHealth", -30.0f);
}   // namespace f4m_1429e3660

// @f4 0x1429e36d0
namespace f4m_1429e36d0 {
// src: PC_PDB_2019 0x1429e36d0: fEssentialNonCombatFatigueRate. One definition, two functions: its dynamic initializer 0x1429e36d0 and its atexit
// destructor 0x142b75e10.
SettingT<GameSettingCollection> fEssentialNonCombatFatigueRate("fEssentialNonCombatFatigueRate", 10.0f);
}   // namespace f4m_1429e36d0

// @f4 0x1429e3740
namespace f4m_1429e3740 {
// src: PC_PDB_2019 0x1429e3740: fEssentialNonCombatHealRateBonus. One definition, two functions: its dynamic initializer 0x1429e3740 and its atexit
// destructor 0x142b75e50.
SettingT<GameSettingCollection> fEssentialNonCombatHealRateBonus("fEssentialNonCombatHealRateBonus", 5.0f);
}   // namespace f4m_1429e3740

// @f4 0x1429e37b0
namespace f4m_1429e37b0 {
// src: PC_PDB_2019 0x1429e37b0: fEssentialNonCombatRadsRate. One definition, two functions: its dynamic initializer 0x1429e37b0 and its atexit
// destructor 0x142b75e90.
SettingT<GameSettingCollection> fEssentialNonCombatRadsRate("fEssentialNonCombatRadsRate", 10.0f);
}   // namespace f4m_1429e37b0

// @f4 0x1429e3820
namespace f4m_1429e3820 {
// src: PC_PDB_2019 0x1429e3820: fEvaluatePackageTimer. One definition, two functions: its dynamic initializer 0x1429e3820 and its atexit
// destructor 0x142b75ed0.
SettingT<GameSettingCollection> fEvaluatePackageTimer("fEvaluatePackageTimer", 15.0f);
}   // namespace f4m_1429e3820

// @f4 0x1429e3890
namespace f4m_1429e3890 {
// src: PC_PDB_2019 0x1429e3890: fEvaluateProcedureTimer. One definition, two functions: its dynamic initializer 0x1429e3890 and its atexit
// destructor 0x142b75f10.
SettingT<GameSettingCollection> fEvaluateProcedureTimer("fEvaluateProcedureTimer", 3.0f);
}   // namespace f4m_1429e3890

// @f4 0x1429e3900
namespace f4m_1429e3900 {
// src: PC_PDB_2019 0x1429e3900: fFastWalkInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e3900 and its atexit
// destructor 0x142b75f50.
SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun("fFastWalkInterpolationBetweenWalkAndRun", 0.25f);
}   // namespace f4m_1429e3900

// @f4 0x1429e3970
namespace f4m_1429e3970 {
// src: PC_PDB_2019 0x1429e3970: fFatigueAPCurve. One definition, two functions: its dynamic initializer 0x1429e3970 and its atexit
// destructor 0x142b75f90.
SettingT<GameSettingCollection> fFatigueAPCurve("fFatigueAPCurve", 1.0f);
}   // namespace f4m_1429e3970

// @f4 0x1429e39e0
namespace f4m_1429e39e0 {
// src: PC_PDB_2019 0x1429e39e0: fFatigueAPMin. One definition, two functions: its dynamic initializer 0x1429e39e0 and its atexit
// destructor 0x142b75fd0.
SettingT<GameSettingCollection> fFatigueAPMin("fFatigueAPMin", 0.0f);
}   // namespace f4m_1429e39e0

// @f4 0x1429e3a50
namespace f4m_1429e3a50 {
// src: PC_PDB_2019 0x1429e3a50: fFavorCostActivator. One definition, two functions: its dynamic initializer 0x1429e3a50 and its atexit
// destructor 0x142b76010.
SettingT<GameSettingCollection> fFavorCostActivator("fFavorCostActivator", 5.0f);
}   // namespace f4m_1429e3a50

// @f4 0x1429e3ac0
namespace f4m_1429e3ac0 {
// src: PC_PDB_2019 0x1429e3ac0: fFavorCostAttack. One definition, two functions: its dynamic initializer 0x1429e3ac0 and its atexit
// destructor 0x142b76050.
SettingT<GameSettingCollection> fFavorCostAttack("fFavorCostAttack", 50.0f);
}   // namespace f4m_1429e3ac0

// @f4 0x1429e3b30
namespace f4m_1429e3b30 {
// src: PC_PDB_2019 0x1429e3b30: fFavorCostAttackCrimeMult. One definition, two functions: its dynamic initializer 0x1429e3b30 and its atexit
// destructor 0x142b76090.
SettingT<GameSettingCollection> fFavorCostAttackCrimeMult("fFavorCostAttackCrimeMult", 3.0f);
}   // namespace f4m_1429e3b30

// @f4 0x1429e3ba0
namespace f4m_1429e3ba0 {
// src: PC_PDB_2019 0x1429e3ba0: fFavorCostLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3ba0 and its atexit
// destructor 0x142b760d0.
SettingT<GameSettingCollection> fFavorCostLoadDoor("fFavorCostLoadDoor", 10.0f);
}   // namespace f4m_1429e3ba0

// @f4 0x1429e3c10
namespace f4m_1429e3c10 {
// src: PC_PDB_2019 0x1429e3c10: fFavorCostNonLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3c10 and its atexit
// destructor 0x142b76110.
SettingT<GameSettingCollection> fFavorCostNonLoadDoor("fFavorCostNonLoadDoor", 0.0f);
}   // namespace f4m_1429e3c10

// @f4 0x1429e3c80
namespace f4m_1429e3c80 {
// src: PC_PDB_2019 0x1429e3c80: fFavorCostOwnedDoorMult. One definition, two functions: its dynamic initializer 0x1429e3c80 and its atexit
// destructor 0x142b76150.
SettingT<GameSettingCollection> fFavorCostOwnedDoorMult("fFavorCostOwnedDoorMult", 2.0f);
}   // namespace f4m_1429e3c80

// @f4 0x1429e3cf0
namespace f4m_1429e3cf0 {
// src: PC_PDB_2019 0x1429e3cf0: fFavorCostStealContainerCrime. One definition, two functions: its dynamic initializer 0x1429e3cf0 and its atexit
// destructor 0x142b76190.
SettingT<GameSettingCollection> fFavorCostStealContainerCrime("fFavorCostStealContainerCrime", 25.0f);
}   // namespace f4m_1429e3cf0

// @f4 0x1429e3d60
namespace f4m_1429e3d60 {
// src: PC_PDB_2019 0x1429e3d60: fFavorCostStealContainerMult. One definition, two functions: its dynamic initializer 0x1429e3d60 and its atexit
// destructor 0x142b761d0.
SettingT<GameSettingCollection> fFavorCostStealContainerMult("fFavorCostStealContainerMult", 1.0f);
}   // namespace f4m_1429e3d60

// @f4 0x1429e3dd0
namespace f4m_1429e3dd0 {
// src: PC_PDB_2019 0x1429e3dd0: fFavorCostStealObjectMult. One definition, two functions: its dynamic initializer 0x1429e3dd0 and its atexit
// destructor 0x142b76210.
SettingT<GameSettingCollection> fFavorCostStealObjectMult("fFavorCostStealObjectMult", 1.0f);
}   // namespace f4m_1429e3dd0

// @f4 0x1429e3e40
namespace f4m_1429e3e40 {
// src: PC_PDB_2019 0x1429e3e40: fFavorCostTakeObject. One definition, two functions: its dynamic initializer 0x1429e3e40 and its atexit
// destructor 0x142b76250.
SettingT<GameSettingCollection> fFavorCostTakeObject("fFavorCostTakeObject", 5.0f);
}   // namespace f4m_1429e3e40

// @f4 0x1429e3eb0
namespace f4m_1429e3eb0 {
// src: PC_PDB_2019 0x1429e3eb0: fFavorCostUnlockContainer. One definition, two functions: its dynamic initializer 0x1429e3eb0 and its atexit
// destructor 0x142b76290.
SettingT<GameSettingCollection> fFavorCostUnlockContainer("fFavorCostUnlockContainer", 25.0f);
}   // namespace f4m_1429e3eb0

// @f4 0x1429e3f20
namespace f4m_1429e3f20 {
// src: PC_PDB_2019 0x1429e3f20: fFavorCostUnlockDoor. One definition, two functions: its dynamic initializer 0x1429e3f20 and its atexit
// destructor 0x142b762d0.
SettingT<GameSettingCollection> fFavorCostUnlockDoor("fFavorCostUnlockDoor", 25.0f);
}   // namespace f4m_1429e3f20

// @f4 0x1429e3f90
namespace f4m_1429e3f90 {
// src: PC_PDB_2019 0x1429e3f90: fFavorEventStopDistance. One definition, two functions: its dynamic initializer 0x1429e3f90 and its atexit
// destructor 0x142b76310.
SettingT<GameSettingCollection> fFavorEventStopDistance("fFavorEventStopDistance", 650.0f);
}   // namespace f4m_1429e3f90
