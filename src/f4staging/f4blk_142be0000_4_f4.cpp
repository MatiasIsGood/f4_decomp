// src/f4staging/f4blk_142be0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be4000
namespace f4m_142be4000 {
// src: PC_PDB_2019 0x142aac780: fMagnetismMeleeRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac780 and its atexit
// destructor 0x142be4000.
SettingT<INISettingCollection> fMagnetismMeleeRotationPitchLimit("fMagnetismMeleeRotationPitchLimit:Combat", 0.3f);
}   // namespace f4m_142be4000

// @f4 0x142be4040
namespace f4m_142be4040 {
// src: PC_PDB_2019 0x142aac7f0: fMagnetismMeleeRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac7f0 and its atexit
// destructor 0x142be4040.
SettingT<INISettingCollection> fMagnetismMeleeRotationYawLimit("fMagnetismMeleeRotationYawLimit:Combat", 0.6f);
}   // namespace f4m_142be4040

// @f4 0x142be4080
namespace f4m_142be4080 {
// src: PC_PDB_2019 0x142aac860: fMagnetismMinActorWidth. One definition, two functions: its dynamic initializer 0x142aac860 and its atexit
// destructor 0x142be4080.
SettingT<INISettingCollection> fMagnetismMinActorWidth("fMagnetismMinActorWidth:Combat", 60.0f);
}   // namespace f4m_142be4080

// @f4 0x142be40c0
namespace f4m_142be40c0 {
// src: PC_PDB_2019 0x142aac8d0: fMagnetismObjHeadingMult. One definition, two functions: its dynamic initializer 0x142aac8d0 and its atexit
// destructor 0x142be40c0.
SettingT<INISettingCollection> fMagnetismObjHeadingMult("fMagnetismObjHeadingMult:Combat", 0.3f);
}   // namespace f4m_142be40c0

// @f4 0x142be4100
namespace f4m_142be4100 {
// src: PC_PDB_2019 0x142aac940: fMagnetismObjLookingMult. One definition, two functions: its dynamic initializer 0x142aac940 and its atexit
// destructor 0x142be4100.
SettingT<INISettingCollection> fMagnetismObjLookingMult("fMagnetismObjLookingMult:Combat", 0.0f);
}   // namespace f4m_142be4100

// @f4 0x142be4140
namespace f4m_142be4140 {
// src: PC_PDB_2019 0x142aac9b0: fMagnetismSightsFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac9b0 and its atexit
// destructor 0x142be4140.
SettingT<INISettingCollection> fMagnetismSightsFalloffBorderWidth("fMagnetismSightsFalloffBorderWidth:Combat", 100.0f);
}   // namespace f4m_142be4140

// @f4 0x142be4180
namespace f4m_142be4180 {
// src: PC_PDB_2019 0x142aaca20: fMagnetismSightsInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aaca20 and its atexit
// destructor 0x142be4180.
SettingT<INISettingCollection> fMagnetismSightsInputRotationTargetMoveYaw("fMagnetismSightsInputRotationTargetMoveYaw:Combat", 0.4f);
}   // namespace f4m_142be4180

// @f4 0x142be41c0
namespace f4m_142be41c0 {
// src: PC_PDB_2019 0x142aaca90: fMagnetismSightsMovementLimit. One definition, two functions: its dynamic initializer 0x142aaca90 and its atexit
// destructor 0x142be41c0.
SettingT<INISettingCollection> fMagnetismSightsMovementLimit("fMagnetismSightsMovementLimit:Combat", 0.45f);
}   // namespace f4m_142be41c0

// @f4 0x142be4200
namespace f4m_142be4200 {
// src: PC_PDB_2019 0x142aacb00: fMagnetismSightsRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aacb00 and its atexit
// destructor 0x142be4200.
SettingT<INISettingCollection> fMagnetismSightsRotationPitchLimit("fMagnetismSightsRotationPitchLimit:Combat", 0.45f);
}   // namespace f4m_142be4200

// @f4 0x142be4240
namespace f4m_142be4240 {
// src: PC_PDB_2019 0x142aacb70: fMagnetismSightsRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aacb70 and its atexit
// destructor 0x142be4240.
SettingT<INISettingCollection> fMagnetismSightsRotationYawLimit("fMagnetismSightsRotationYawLimit:Combat", 0.6f);
}   // namespace f4m_142be4240

// @f4 0x142be4280
namespace f4m_142be4280 {
// src: PC_PDB_2019 0x142aacbe0: fMagnetismStrafeMinDistance. One definition, two functions: its dynamic initializer 0x142aacbe0 and its atexit
// destructor 0x142be4280.
SettingT<INISettingCollection> fMagnetismStrafeMinDistance("fMagnetismStrafeMinDistance:Combat", 200.0f);
}   // namespace f4m_142be4280

// @f4 0x142be42c0
namespace f4m_142be42c0 {
// src: PC_PDB_2019 0x142aacc50: fMagnetismTargetScoreAngleWeight. One definition, two functions: its dynamic initializer 0x142aacc50 and its atexit
// destructor 0x142be42c0.
SettingT<INISettingCollection> fMagnetismTargetScoreAngleWeight("fMagnetismTargetScoreAngleWeight:Combat", 6000.0f);
}   // namespace f4m_142be42c0

// @f4 0x142be4300
namespace f4m_142be4300 {
// src: PC_PDB_2019 0x142aaccc0: fMagnetismTargetSpeedMax. One definition, two functions: its dynamic initializer 0x142aaccc0 and its atexit
// destructor 0x142be4300.
SettingT<INISettingCollection> fMagnetismTargetSpeedMax("fMagnetismTargetSpeedMax:Combat", 300.0f);
}   // namespace f4m_142be4300

// @f4 0x142be4340
namespace f4m_142be4340 {
// src: PC_PDB_2019 0x142aacd30: fMagnetismZeroInputFalloffSec. One definition, two functions: its dynamic initializer 0x142aacd30 and its atexit
// destructor 0x142be4340.
SettingT<INISettingCollection> fMagnetismZeroInputFalloffSec("fMagnetismZeroInputFalloffSec:Combat", 0.33f);
}   // namespace f4m_142be4340

// @f4 0x142be4380
namespace f4m_142be4380 {
// src: PC_PDB_2019 0x142aacde0: fPlayerBulletAutoAimControllerOffset. One definition, two functions: its dynamic initializer 0x142aacde0 and its atexit
// destructor 0x142be4380.
SettingT<INISettingCollection> fPlayerBulletAutoAimControllerOffset("fPlayerBulletAutoAimControllerOffset:General", 200.0f);
}   // namespace f4m_142be4380

// @f4 0x142be43c0
namespace f4m_142be43c0 {
// src: PC_PDB_2019 0x142aace90: fTeammateAutoAimScreenMult. One definition, two functions: its dynamic initializer 0x142aace90 and its atexit
// destructor 0x142be43c0.
SettingT<INISettingCollection> fTeammateAutoAimScreenMult("fTeammateAutoAimScreenMult:Combat", 4.0f);
}   // namespace f4m_142be43c0

// @f4 0x142be4770
namespace f4m_142be4770 {
// src: PC_PDB_2019 0x142aad420: bAnimateClothOnDead. One definition, two functions: its dynamic initializer 0x142aad420 and its atexit
// destructor 0x142be4770.
SettingT<INISettingCollection> bAnimateClothOnDead("bAnimateClothOnDead:Cloth", false);
}   // namespace f4m_142be4770

// @f4 0x142be47b0
namespace f4m_142be47b0 {
// src: PC_PDB_2019 0x142aad480: bAnimateClothOnDown. One definition, two functions: its dynamic initializer 0x142aad480 and its atexit
// destructor 0x142be47b0.
SettingT<INISettingCollection> bAnimateClothOnDown("bAnimateClothOnDown:Cloth", true);
}   // namespace f4m_142be47b0

// @f4 0x142be47f0
namespace f4m_142be47f0 {
// src: PC_PDB_2019 0x142aad4e0: bAnimateClothOnSitSleep. One definition, two functions: its dynamic initializer 0x142aad4e0 and its atexit
// destructor 0x142be47f0.
SettingT<INISettingCollection> bAnimateClothOnSitSleep("bAnimateClothOnSitSleep:Cloth", true);
}   // namespace f4m_142be47f0

// @f4 0x142be4830
namespace f4m_142be4830 {
// src: PC_PDB_2019 0x142aad540: bAnimateClothOnSwim. One definition, two functions: its dynamic initializer 0x142aad540 and its atexit
// destructor 0x142be4830.
SettingT<INISettingCollection> bAnimateClothOnSwim("bAnimateClothOnSwim:Cloth", true);
}   // namespace f4m_142be4830

// @f4 0x142be4870
namespace f4m_142be4870 {
// src: PC_PDB_2019 0x142aad5a0: bConstantlySwitchClothLOD. One definition, two functions: its dynamic initializer 0x142aad5a0 and its atexit
// destructor 0x142be4870.
SettingT<INISettingCollection> bConstantlySwitchClothLOD("bConstantlySwitchClothLOD:Cloth", false);
}   // namespace f4m_142be4870

// @f4 0x142be48b0
namespace f4m_142be48b0 {
// src: PC_PDB_2019 0x142aad600: bParallelAnimUpdateS. One definition, two functions: its dynamic initializer 0x142aad600 and its atexit
// destructor 0x142be48b0.
SettingT<INISettingCollection> bParallelAnimUpdateS("bParallelAnimUpdate:General", false);
}   // namespace f4m_142be48b0

// @f4 0x142be48f0
namespace f4m_142be48f0 {
// src: PC_PDB_2019 0x142aad660: bRunMiddleLowLevelProcess. One definition, two functions: its dynamic initializer 0x142aad660 and its atexit
// destructor 0x142be48f0.
SettingT<INISettingCollection> bRunMiddleLowLevelProcess("bRunMiddleLowLevelProcess:General", true);
}   // namespace f4m_142be48f0

// @f4 0x142be4930
namespace f4m_142be4930 {
// src: PC_PDB_2019 0x142aad6c0: bSimulateClothDisable. One definition, two functions: its dynamic initializer 0x142aad6c0 and its atexit
// destructor 0x142be4930.
SettingT<INISettingCollection> bSimulateClothDisable("bSimulateClothDisable:Cloth", false);
}   // namespace f4m_142be4930

// @f4 0x142be4a30
namespace f4m_142be4a30 {
// src: PC_PDB_2019 0x142aad8c0: fProcessListsUpdateHighFrameRate. One definition, two functions: its dynamic initializer 0x142aad8c0 and its atexit
// destructor 0x142be4a30.
SettingT<INISettingCollection> fProcessListsUpdateHighFrameRate("fProcessListsUpdateHighFrameRate:General", 30.0f);
}   // namespace f4m_142be4a30

// @f4 0x142be4a70
namespace f4m_142be4a70 {
// src: PC_PDB_2019 0x142aad930: fProcessListsUpdateLowFrameRate. One definition, two functions: its dynamic initializer 0x142aad930 and its atexit
// destructor 0x142be4a70.
SettingT<INISettingCollection> fProcessListsUpdateLowFrameRate("fProcessListsUpdateLowFrameRate:General", 20.0f);
}   // namespace f4m_142be4a70

// @f4 0x142be4ab0
namespace f4m_142be4ab0 {
// src: PC_PDB_2019 0x142aad9a0: fProcessListsUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142aad9a0 and its atexit
// destructor 0x142be4ab0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMax("fProcessListsUpdateTimeMax:General", 2.0f);
}   // namespace f4m_142be4ab0

// @f4 0x142be4af0
namespace f4m_142be4af0 {
// src: PC_PDB_2019 0x142aada10: fProcessListsUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142aada10 and its atexit
// destructor 0x142be4af0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMin("fProcessListsUpdateTimeMin:General", 0.5f);
}   // namespace f4m_142be4af0

// @f4 0x142be4b30
namespace f4m_142be4b30 {
// src: PC_PDB_2019 0x142aadac0: iLowProcessingMilliseconds. One definition, two functions: its dynamic initializer 0x142aadac0 and its atexit
// destructor 0x142be4b30.
SettingT<INISettingCollection> iLowProcessingMilliseconds("iLowProcessingMilliseconds:General", 2);
}   // namespace f4m_142be4b30

// @f4 0x142be4e20
namespace f4m_142be4e20 {
// src: PC_PDB_2019 0x142aae180: fINICombatTurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae180 and its atexit
// destructor 0x142be4e20.
SettingT<INISettingCollection> fINICombatTurnSpeedScale("fAICombatTurnSpeedScale:Pathfinding", 2.5f);
}   // namespace f4m_142be4e20

// @f4 0x142be4e60
namespace f4m_142be4e60 {
// src: PC_PDB_2019 0x142aae1f0: fINITurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae1f0 and its atexit
// destructor 0x142be4e60.
SettingT<INISettingCollection> fINITurnSpeedScale("fAITurnSpeedScale:Pathfinding", 1.5f);
}   // namespace f4m_142be4e60

// @f4 0x142be4ea0
namespace f4m_142be4ea0 {
// src: PC_PDB_2019 0x142aae2a0: fPathPointTurningSpeed. One definition, two functions: its dynamic initializer 0x142aae2a0 and its atexit
// destructor 0x142be4ea0.
SettingT<GameSettingCollection> fPathPointTurningSpeed("fPathPointTurningSpeed", 10.0f);
}   // namespace f4m_142be4ea0

// @f4 0x142be4ee0
namespace f4m_142be4ee0 {
// src: PC_PDB_2019 0x142aae310: fPathPointZDistanceAllowance. One definition, two functions: its dynamic initializer 0x142aae310 and its atexit
// destructor 0x142be4ee0.
SettingT<GameSettingCollection> fPathPointZDistanceAllowance("fPathPointZDistanceAllowance", 10.0f);
}   // namespace f4m_142be4ee0
