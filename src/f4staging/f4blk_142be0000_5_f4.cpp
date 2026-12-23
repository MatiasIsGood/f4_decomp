// src/f4staging/f4blk_142be0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be5050
namespace f4m_142be5050 {
// src: PC_PDB_2019 0x142aae680: fActorAvoidanceDialogRadiusMult. One definition, two functions: its dynamic initializer 0x142aae680 and its atexit
// destructor 0x142be5050.
SettingT<INISettingCollection> fActorAvoidanceDialogRadiusMult("fActorAvoidanceDialogRadiusMult:Pathing", 2.0f);
}   // namespace f4m_142be5050

// @f4 0x142be52f0
namespace f4m_142be52f0 {
// src: PC_PDB_2019 0x142aaf180: fSprintAccelerationMultSC. One definition, two functions: its dynamic initializer 0x142aaf180 and its atexit
// destructor 0x142be52f0.
SettingT<INISettingCollection> fSprintAccelerationMultSC("fSprintAccelerationMult:Pathfinding", 10.0f);
}   // namespace f4m_142be52f0

// @f4 0x142be5330
namespace f4m_142be5330 {
// src: PC_PDB_2019 0x142aaf1f0: fSprintAngleToPathThresholdSC. One definition, two functions: its dynamic initializer 0x142aaf1f0 and its atexit
// destructor 0x142be5330.
SettingT<INISettingCollection> fSprintAngleToPathThresholdSC("fSprintAngleToPathThreshold:Pathfinding", 5.0f);
}   // namespace f4m_142be5330

// @f4 0x142be5370
namespace f4m_142be5370 {
// src: PC_PDB_2019 0x142aaf260: fSprintDistToPathThresholdRadiusMultSC. One definition, two functions: its dynamic initializer 0x142aaf260 and its atexit
// destructor 0x142be5370.
SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC("fSprintDistToPathThresholdRadiusMult:Pathfinding", 0.5f);
}   // namespace f4m_142be5370

// @f4 0x142be5460
namespace f4m_142be5460 {
// src: PC_PDB_2019 0x142aaf550: fMinStairSpeedSC. One definition, two functions: its dynamic initializer 0x142aaf550 and its atexit
// destructor 0x142be5460.
SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);
}   // namespace f4m_142be5460

// @f4 0x142be58e0
namespace f4m_142be58e0 {
// src: PC_PDB_2019 0x142ab0310: FirstToThirdPersonAngularScalarSC. One definition, two functions: its dynamic initializer 0x142ab0310 and its atexit
// destructor 0x142be58e0.
SettingT<INISettingCollection> FirstToThirdPersonAngularScalarSC("fFirstToThirdPersonAngularScalar:Controls", 4.0f);
}   // namespace f4m_142be58e0

// @f4 0x142be5930
namespace f4m_142be5930 {
// src: PC_PDB_2019 0x142ab03a0: MaxAngleToConsiderFullInputSC. One definition, two functions: its dynamic initializer 0x142ab03a0 and its atexit
// destructor 0x142be5930.
SettingT<INISettingCollection> MaxAngleToConsiderFullInputSC("fMaxAngleToConsiderFullInput:Controls", 60.0f);
}   // namespace f4m_142be5930

// @f4 0x142be5a20
namespace f4m_142be5a20 {
// src: PC_PDB_2019 0x142ab0470: bForceFirstPersonLerpGraph_G. One definition, two functions: its dynamic initializer 0x142ab0470 and its atexit
// destructor 0x142be5a20.
SettingT<INISettingCollection> bForceFirstPersonLerpGraph_G("bForceFirstPersonLerpGraph:Controls", false);
}   // namespace f4m_142be5a20

// @f4 0x142be5a60
namespace f4m_142be5a60 {
// src: PC_PDB_2019 0x142ab04d0: bGamePadRumble_G. One definition, two functions: its dynamic initializer 0x142ab04d0 and its atexit
// destructor 0x142be5a60.
SettingT<INIPrefSettingCollection> bGamePadRumble_G("bGamePadRumble:Controls", true);
}   // namespace f4m_142be5a60

// @f4 0x142be5aa0
namespace f4m_142be5aa0 {
// src: PC_PDB_2019 0x142ab0530: bInvertYValues_G. One definition, two functions: its dynamic initializer 0x142ab0530 and its atexit
// destructor 0x142be5aa0.
SettingT<INIPrefSettingCollection> bInvertYValues_G("bInvertYValues:Controls", false);
}   // namespace f4m_142be5aa0

// @f4 0x142be5bd0
namespace f4m_142be5bd0 {
// src: PC_PDB_2019 0x142ab0590: fAlternateFurnitureExitDelayS. One definition, two functions: its dynamic initializer 0x142ab0590 and its atexit
// destructor 0x142be5bd0.
SettingT<INISettingCollection> fAlternateFurnitureExitDelayS("fAlternateFurnitureExitDelay:Controls", 0.4f);
}   // namespace f4m_142be5bd0

// @f4 0x142be5c10
namespace f4m_142be5c10 {
// src: PC_PDB_2019 0x142ab0600: fAttackQueueThresholdSec. One definition, two functions: its dynamic initializer 0x142ab0600 and its atexit
// destructor 0x142be5c10.
SettingT<INISettingCollection> fAttackQueueThresholdSec("fAttackQueueThresholdSec:Controls", 0.1667f);
}   // namespace f4m_142be5c10

// @f4 0x142be5c50
namespace f4m_142be5c50 {
// src: PC_PDB_2019 0x142ab0690: fDualCastChordTime. One definition, two functions: its dynamic initializer 0x142ab0690 and its atexit
// destructor 0x142be5c50.
SettingT<INISettingCollection> fDualCastChordTime("fDualCastChordTime:Controls", 0.05f);
}   // namespace f4m_142be5c50

// @f4 0x142be5c90
namespace f4m_142be5c90 {
// src: PC_PDB_2019 0x142ab0700: fEnterWorkshopDelay. One definition, two functions: its dynamic initializer 0x142ab0700 and its atexit
// destructor 0x142be5c90.
SettingT<INISettingCollection> fEnterWorkshopDelay("fEnterWorkshopDelay:Controls", 1.5f);
}   // namespace f4m_142be5c90

// @f4 0x142be5d50
namespace f4m_142be5d50 {
// src: PC_PDB_2019 0x142ab0860: fGamepadLookAccelPitchMult. One definition, two functions: its dynamic initializer 0x142ab0860 and its atexit
// destructor 0x142be5d50.
SettingT<INISettingCollection> fGamepadLookAccelPitchMult("fGamepadLookAccelPitchMult:Controls", 3.0f);
}   // namespace f4m_142be5d50

// @f4 0x142be5d90
namespace f4m_142be5d90 {
// src: PC_PDB_2019 0x142ab08d0: fGamepadLookAccelSec. One definition, two functions: its dynamic initializer 0x142ab08d0 and its atexit
// destructor 0x142be5d90.
SettingT<INISettingCollection> fGamepadLookAccelSec("fGamepadLookAccelSec:Controls", 1.1f);
}   // namespace f4m_142be5d90

// @f4 0x142be5dd0
namespace f4m_142be5dd0 {
// src: PC_PDB_2019 0x142ab0940: fGamepadLookAccelYawMult. One definition, two functions: its dynamic initializer 0x142ab0940 and its atexit
// destructor 0x142be5dd0.
SettingT<INISettingCollection> fGamepadLookAccelYawMult("fGamepadLookAccelYawMult:Controls", 3.0f);
}   // namespace f4m_142be5dd0

// @f4 0x142be5e10
namespace f4m_142be5e10 {
// src: PC_PDB_2019 0x142ab09b0: fGamepadLookMaxRotationSpring. One definition, two functions: its dynamic initializer 0x142ab09b0 and its atexit
// destructor 0x142be5e10.
SettingT<INISettingCollection> fGamepadLookMaxRotationSpring("fGamepadLookMaxRotationSpring:Controls", 20.0f);
}   // namespace f4m_142be5e10

// @f4 0x142be5e50
namespace f4m_142be5e50 {
// src: PC_PDB_2019 0x142ab0a20: fGamepadLookMultExponent. One definition, two functions: its dynamic initializer 0x142ab0a20 and its atexit
// destructor 0x142be5e50.
SettingT<INISettingCollection> fGamepadLookMultExponent("fGamepadLookMultExponent:Controls", 0.0f);
}   // namespace f4m_142be5e50

// @f4 0x142be5e90
namespace f4m_142be5e90 {
// src: PC_PDB_2019 0x142ab0a90: fHorseHeadingMovementMult_G. One definition, two functions: its dynamic initializer 0x142ab0a90 and its atexit
// destructor 0x142be5e90.
SettingT<INISettingCollection> fHorseHeadingMovementMult_G("fHorseHeadingMovementMult:Controls", 0.75f);
}   // namespace f4m_142be5e90

// @f4 0x142be5ed0
namespace f4m_142be5ed0 {
// src: PC_PDB_2019 0x142ab0b00: fInitialPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b00 and its atexit
// destructor 0x142be5ed0.
SettingT<INISettingCollection> fInitialPowerAttackDelay_G("fInitialPowerAttackDelay:Controls", 0.3f);
}   // namespace f4m_142be5ed0

// @f4 0x142be5f10
namespace f4m_142be5f10 {
// src: PC_PDB_2019 0x142ab0b70: fInitialPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b70 and its atexit
// destructor 0x142be5f10.
SettingT<INISettingCollection> fInitialPowerBashDelay_G("fInitialPowerBashDelay:Controls", 0.3f);
}   // namespace f4m_142be5f10

// @f4 0x142be5f50
namespace f4m_142be5f50 {
// src: PC_PDB_2019 0x142ab0be0: fLookCurveSensitivityThreshold_G. One definition, two functions: its dynamic initializer 0x142ab0be0 and its atexit
// destructor 0x142be5f50.
SettingT<INISettingCollection> fLookCurveSensitivityThreshold_G("fLookCurveSensitivityThreshold:Controls", 0.1f);
}   // namespace f4m_142be5f50

// @f4 0x142be5f90
namespace f4m_142be5f90 {
// src: PC_PDB_2019 0x142ab0c50: fLookGraphCoefficient1. One definition, two functions: its dynamic initializer 0x142ab0c50 and its atexit
// destructor 0x142be5f90.
SettingT<INISettingCollection> fLookGraphCoefficient1("fLookGraphCoefficient1:Controls", 0.115141f);
}   // namespace f4m_142be5f90

// @f4 0x142be5fd0
namespace f4m_142be5fd0 {
// src: PC_PDB_2019 0x142ab0cc0: fLookGraphCoefficient2. One definition, two functions: its dynamic initializer 0x142ab0cc0 and its atexit
// destructor 0x142be5fd0.
SettingT<INISettingCollection> fLookGraphCoefficient2("fLookGraphCoefficient2:Controls", -0.382666f);
}   // namespace f4m_142be5fd0
