// src/f4staging/f4blk_142be0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bef080
namespace f4m_142bef080 {
// src: PC_PDB_2019 0x142ac3f90: fHorseMaxUpwardPitch. One definition, two functions: its dynamic initializer 0x142ac3f90 and its atexit
// destructor 0x142bef080.
SettingT<GameSettingCollection> fHorseMaxUpwardPitch("fHorseMaxUpwardPitch", 25.0f);
}   // namespace f4m_142bef080

// @f4 0x142bef0c0
namespace f4m_142bef0c0 {
// src: PC_PDB_2019 0x142ac4020: fOverShoulderHorseAddY_G. One definition, two functions: its dynamic initializer 0x142ac4020 and its atexit
// destructor 0x142bef0c0.
SettingT<INISettingCollection> fOverShoulderHorseAddY_G("fOverShoulderHorseAddY:Camera", -300.0f);
}   // namespace f4m_142bef0c0

// @f4 0x142bef100
namespace f4m_142bef100 {
// src: PC_PDB_2019 0x142ac4090: fOverShoulderHorsePosX_G. One definition, two functions: its dynamic initializer 0x142ac4090 and its atexit
// destructor 0x142bef100.
SettingT<INISettingCollection> fOverShoulderHorsePosX_G("fOverShoulderHorsePosX:Camera", 0.0f);
}   // namespace f4m_142bef100

// @f4 0x142bef180
namespace f4m_142bef180 {
// src: PC_PDB_2019 0x142ac4170: fOverShoulderRangedMountedAddY_G. One definition, two functions: its dynamic initializer 0x142ac4170 and its atexit
// destructor 0x142bef180.
SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G("fOverShoulderRangedMountedAddY", -150.0f);
}   // namespace f4m_142bef180

// @f4 0x142bef1c0
namespace f4m_142bef1c0 {
// src: PC_PDB_2019 0x142ac41e0: fOverShoulderRangedMountedPosX_G. One definition, two functions: its dynamic initializer 0x142ac41e0 and its atexit
// destructor 0x142bef1c0.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G("fOverShoulderRangedMountedPosX", 0.0f);
}   // namespace f4m_142bef1c0

// @f4 0x142bef200
namespace f4m_142bef200 {
// src: PC_PDB_2019 0x142ac4250: fOverShoulderRangedMountedPosZ_G. One definition, two functions: its dynamic initializer 0x142ac4250 and its atexit
// destructor 0x142bef200.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G("fOverShoulderRangedMountedPosZ", 90.0f);
}   // namespace f4m_142bef200

// @f4 0x142bef390
namespace f4m_142bef390 {
// src: PC_PDB_2019 0x142ac4640: bDisableAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac4640 and its atexit
// destructor 0x142bef390.
SettingT<INISettingCollection> bDisableAutoVanityMode_G("bDisableAutoVanityMode:Camera", false);
}   // namespace f4m_142bef390

// @f4 0x142bef3d0
namespace f4m_142bef3d0 {
// src: PC_PDB_2019 0x142ac46a0: bForceAutoVanityMode_G. One definition, two functions: its dynamic initializer 0x142ac46a0 and its atexit
// destructor 0x142bef3d0.
SettingT<INISettingCollection> bForceAutoVanityMode_G("bForceAutoVanityMode:Camera", false);
}   // namespace f4m_142bef3d0

// @f4 0x142bef410
namespace f4m_142bef410 {
// src: PC_PDB_2019 0x142ac4720: fCameraCasterBleedOutSize_G. One definition, two functions: its dynamic initializer 0x142ac4720 and its atexit
// destructor 0x142bef410.
SettingT<INISettingCollection> fCameraCasterBleedOutSize_G("fCameraCasterBleedOutSize:Camera", 17.0f);
}   // namespace f4m_142bef410

// @f4 0x142bef450
namespace f4m_142bef450 {
// src: PC_PDB_2019 0x142ac4790: fCameraCasterDialogueSize_G. One definition, two functions: its dynamic initializer 0x142ac4790 and its atexit
// destructor 0x142bef450.
SettingT<INISettingCollection> fCameraCasterDialogueSize_G("fCameraCasterDialogueSize:Camera", 3.0f);
}   // namespace f4m_142bef450

// @f4 0x142bef490
namespace f4m_142bef490 {
// src: PC_PDB_2019 0x142ac4800: fCameraCasterSize_G. One definition, two functions: its dynamic initializer 0x142ac4800 and its atexit
// destructor 0x142bef490.
SettingT<INISettingCollection> fCameraCasterSize_G("fCameraCasterSize:Camera", 15.0f);
}   // namespace f4m_142bef490

// @f4 0x142bef4d0
namespace f4m_142bef4d0 {
// src: PC_PDB_2019 0x142ac4870: fCameraCasterTargetFurnitureSize_G. One definition, two functions: its dynamic initializer 0x142ac4870 and its atexit
// destructor 0x142bef4d0.
SettingT<INISettingCollection> fCameraCasterTargetFurnitureSize_G("fCameraCasterTargetFurnitureSize:Camera", 40.0f);
}   // namespace f4m_142bef4d0

// @f4 0x142bef510
namespace f4m_142bef510 {
// src: PC_PDB_2019 0x142ac48e0: fCameraCasterTargetPASize_G. One definition, two functions: its dynamic initializer 0x142ac48e0 and its atexit
// destructor 0x142bef510.
SettingT<INISettingCollection> fCameraCasterTargetPASize_G("fCameraCasterTargetPASize:Camera", 15.0f);
}   // namespace f4m_142bef510

// @f4 0x142bef550
namespace f4m_142bef550 {
// src: PC_PDB_2019 0x142ac4950: fCameraCasterTargetSize_G. One definition, two functions: its dynamic initializer 0x142ac4950 and its atexit
// destructor 0x142bef550.
SettingT<INISettingCollection> fCameraCasterTargetSize_G("fCameraCasterTargetSize:Camera", 8.0f);
}   // namespace f4m_142bef550

// @f4 0x142bef590
namespace f4m_142bef590 {
// src: PC_PDB_2019 0x142ac49c0: fCharControllerCheckHeightOffset_G. One definition, two functions: its dynamic initializer 0x142ac49c0 and its atexit
// destructor 0x142bef590.
SettingT<INISettingCollection> fCharControllerCheckHeightOffset_G("fCharControllerCheckHeightOffset:Camera", 124.0f);
}   // namespace f4m_142bef590

// @f4 0x142bef5d0
namespace f4m_142bef5d0 {
// src: PC_PDB_2019 0x142ac4a30: fDefaultEyeHeightSC. One definition, two functions: its dynamic initializer 0x142ac4a30 and its atexit
// destructor 0x142bef5d0.
SettingT<INISettingCollection> fDefaultEyeHeightSC("fDefaultEyeHeight:Camera", 120.0f);
}   // namespace f4m_142bef5d0

// @f4 0x142bef610
namespace f4m_142bef610 {
// src: PC_PDB_2019 0x142ac4aa0: fHorseDismountYawCorrection. One definition, two functions: its dynamic initializer 0x142ac4aa0 and its atexit
// destructor 0x142bef610.
SettingT<INISettingCollection> fHorseDismountYawCorrection("fHorseDismountYawCorrection:Camera", 0.32f);
}   // namespace f4m_142bef610

// @f4 0x142bef650
namespace f4m_142bef650 {
// src: PC_PDB_2019 0x142ac4b10: fLookingSpeed_G. One definition, two functions: its dynamic initializer 0x142ac4b10 and its atexit
// destructor 0x142bef650.
SettingT<INISettingCollection> fLookingSpeed_G("fLookingSpeed:Camera", 0.1f);
}   // namespace f4m_142bef650

// @f4 0x142bef690
namespace f4m_142bef690 {
// src: PC_PDB_2019 0x142ac4bc0: fMinTimeInvisible_G. One definition, two functions: its dynamic initializer 0x142ac4bc0 and its atexit
// destructor 0x142bef690.
SettingT<INISettingCollection> fMinTimeInvisible_G("fMinTimeInvisible:Camera", 0.05f);
}   // namespace f4m_142bef690

// @f4 0x142bef6d0
namespace f4m_142bef6d0 {
// src: PC_PDB_2019 0x142ac4c30: fPitchZeroBlendTime_G. One definition, two functions: its dynamic initializer 0x142ac4c30 and its atexit
// destructor 0x142bef6d0.
SettingT<INISettingCollection> fPitchZeroBlendTime_G("fPitchZeroBlendTime:Camera", 0.75f);
}   // namespace f4m_142bef6d0

// @f4 0x142bef710
namespace f4m_142bef710 {
// src: PC_PDB_2019 0x142ac4ce0: iAnimatedTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4ce0 and its atexit
// destructor 0x142bef710.
SettingT<INISettingCollection> iAnimatedTransitionMillis_G("iAnimatedTransitionMillis:Camera", 1000);
}   // namespace f4m_142bef710

// @f4 0x142bef750
namespace f4m_142bef750 {
// src: PC_PDB_2019 0x142ac4d40: iBleedoutTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4d40 and its atexit
// destructor 0x142bef750.
SettingT<INISettingCollection> iBleedoutTransitionMillis_G("iBleedoutTransitionMillis:Camera", 500);
}   // namespace f4m_142bef750

// @f4 0x142bef790
namespace f4m_142bef790 {
// src: PC_PDB_2019 0x142ac4da0: iDialogueTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4da0 and its atexit
// destructor 0x142bef790.
SettingT<INISettingCollection> iDialogueTransitionMillis_G("iDialogueTransitionMillis:Camera", 500);
}   // namespace f4m_142bef790

// @f4 0x142bef7d0
namespace f4m_142bef7d0 {
// src: PC_PDB_2019 0x142ac4e00: iHorseTransitionMillis_G. One definition, two functions: its dynamic initializer 0x142ac4e00 and its atexit
// destructor 0x142bef7d0.
SettingT<INISettingCollection> iHorseTransitionMillis_G("iHorseTransitionMillis:Camera", 500);
}   // namespace f4m_142bef7d0

// @f4 0x142bef8d0
namespace f4m_142bef8d0 {
// src: PC_PDB_2019 0x142ac5010: bApplyCameraNodeAnimations_G. One definition, two functions: its dynamic initializer 0x142ac5010 and its atexit
// destructor 0x142bef8d0.
SettingT<INISettingCollection> bApplyCameraNodeAnimations_G("bApplyCameraNodeAnimations:Camera", true);
}   // namespace f4m_142bef8d0

// @f4 0x142bef910
namespace f4m_142bef910 {
// src: PC_PDB_2019 0x142ac5070: bReturnTo1stPersonFromVanity. One definition, two functions: its dynamic initializer 0x142ac5070 and its atexit
// destructor 0x142bef910.
SettingT<INISettingCollection> bReturnTo1stPersonFromVanity("bReturnTo1stPersonFromVanity:Camera", false);
}   // namespace f4m_142bef910

// @f4 0x142bef960
namespace f4m_142bef960 {
// src: PC_PDB_2019 0x142ac50d0: f3rdPersonAimDist. One definition, two functions: its dynamic initializer 0x142ac50d0 and its atexit
// destructor 0x142bef960.
SettingT<INISettingCollection> f3rdPersonAimDist("f3rdPersonAimDist:Camera", 30.0f);
}   // namespace f4m_142bef960

// @f4 0x142bef9a0
namespace f4m_142bef9a0 {
// src: PC_PDB_2019 0x142ac5140: f3rdPersonAimDollySpeed. One definition, two functions: its dynamic initializer 0x142ac5140 and its atexit
// destructor 0x142bef9a0.
SettingT<INISettingCollection> f3rdPersonAimDollySpeed("f3rdPersonAimDollySpeed:Camera", 6.0f);
}   // namespace f4m_142bef9a0

// @f4 0x142bef9e0
namespace f4m_142bef9e0 {
// src: PC_PDB_2019 0x142ac51b0: f3rdPersonAimFOV. One definition, two functions: its dynamic initializer 0x142ac51b0 and its atexit
// destructor 0x142bef9e0.
SettingT<INISettingCollection> f3rdPersonAimFOV("f3rdPersonAimFOV:Camera", 50.0f);
}   // namespace f4m_142bef9e0

// @f4 0x142befa20
namespace f4m_142befa20 {
// src: PC_PDB_2019 0x142ac5220: f3rdPersonAimFOVAnimateSec. One definition, two functions: its dynamic initializer 0x142ac5220 and its atexit
// destructor 0x142befa20.
SettingT<INISettingCollection> f3rdPersonAimFOVAnimateSec("f3rdPersonAimFOVAnimateSec:Camera", 0.15f);
}   // namespace f4m_142befa20

// @f4 0x142befa60
namespace f4m_142befa60 {
// src: PC_PDB_2019 0x142ac5290: f3rdPersonPowerArmorCameraAdjust. One definition, two functions: its dynamic initializer 0x142ac5290 and its atexit
// destructor 0x142befa60.
SettingT<INISettingCollection> f3rdPersonPowerArmorCameraAdjust("f3rdPersonPowerArmorCameraAdjust:Camera", -6.0f);
}   // namespace f4m_142befa60

// @f4 0x142befaa0
namespace f4m_142befaa0 {
// src: PC_PDB_2019 0x142ac5320: fCameraRecoveryMult_G. One definition, two functions: its dynamic initializer 0x142ac5320 and its atexit
// destructor 0x142befaa0.
SettingT<INISettingCollection> fCameraRecoveryMult_G("fCameraRecoveryMult:Camera", 0.9f);
}   // namespace f4m_142befaa0

// @f4 0x142befae0
namespace f4m_142befae0 {
// src: PC_PDB_2019 0x142ac5390: fChaseCameraMaxAngle_G. One definition, two functions: its dynamic initializer 0x142ac5390 and its atexit
// destructor 0x142befae0.
SettingT<INISettingCollection> fChaseCameraMaxAngle_G("fChaseCameraMaxAngle:Camera", 30.0f);
}   // namespace f4m_142befae0

// @f4 0x142befb20
namespace f4m_142befb20 {
// src: PC_PDB_2019 0x142ac5400: fChaseCameraSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5400 and its atexit
// destructor 0x142befb20.
SettingT<INISettingCollection> fChaseCameraSpeed_G("fChaseCameraSpeed:Camera", 10.0f);
}   // namespace f4m_142befb20

// @f4 0x142befb60
namespace f4m_142befb60 {
// src: PC_PDB_2019 0x142ac5470: fCollisionRecoverySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5470 and its atexit
// destructor 0x142befb60.
SettingT<INISettingCollection> fCollisionRecoverySpeed_G("fCollisionRecoverySpeed:Camera", 3.0f);
}   // namespace f4m_142befb60

// @f4 0x142befba0
namespace f4m_142befba0 {
// src: PC_PDB_2019 0x142ac54e0: fFreeRotationDialogueSpeed_G. One definition, two functions: its dynamic initializer 0x142ac54e0 and its atexit
// destructor 0x142befba0.
SettingT<INISettingCollection> fFreeRotationDialogueSpeed_G("fFreeRotationDialogueSpeed:Camera", 0.1f);
}   // namespace f4m_142befba0

// @f4 0x142befbe0
namespace f4m_142befbe0 {
// src: PC_PDB_2019 0x142ac5550: fFreeRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5550 and its atexit
// destructor 0x142befbe0.
SettingT<INISettingCollection> fFreeRotationSpeed_G("fFreeRotationSpeed:Camera", 3.0f);
}   // namespace f4m_142befbe0

// @f4 0x142befc20
namespace f4m_142befc20 {
// src: PC_PDB_2019 0x142ac5600: fMinCurrentZoom_G. One definition, two functions: its dynamic initializer 0x142ac5600 and its atexit
// destructor 0x142befc20.
SettingT<INISettingCollection> fMinCurrentZoom_G("fMinCurrentZoom:Camera", 0.0f);
}   // namespace f4m_142befc20

// @f4 0x142befc60
namespace f4m_142befc60 {
// src: PC_PDB_2019 0x142ac5670: fMouseWheelZoomIncrement_G. One definition, two functions: its dynamic initializer 0x142ac5670 and its atexit
// destructor 0x142befc60.
SettingT<INISettingCollection> fMouseWheelZoomIncrement_G("fMouseWheelZoomIncrement:Camera", 0.075f);
}   // namespace f4m_142befc60

// @f4 0x142befca0
namespace f4m_142befca0 {
// src: PC_PDB_2019 0x142ac56e0: fMouseWheelZoomMinDelta_G. One definition, two functions: its dynamic initializer 0x142ac56e0 and its atexit
// destructor 0x142befca0.
SettingT<INISettingCollection> fMouseWheelZoomMinDelta_G("fMouseWheelZoomMinDelta:Camera", 0.005f);
}   // namespace f4m_142befca0

// @f4 0x142befce0
namespace f4m_142befce0 {
// src: PC_PDB_2019 0x142ac5750: fMouseWheelZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5750 and its atexit
// destructor 0x142befce0.
SettingT<INISettingCollection> fMouseWheelZoomSpeed_G("fMouseWheelZoomSpeed:Camera", 3.0f);
}   // namespace f4m_142befce0

// @f4 0x142befd20
namespace f4m_142befd20 {
// src: PC_PDB_2019 0x142ac57c0: fOverShoulderCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac57c0 and its atexit
// destructor 0x142befd20.
SettingT<INISettingCollection> fOverShoulderCombatAddY_G("fOverShoulderCombatAddY:Camera", 0.0f);
}   // namespace f4m_142befd20

// @f4 0x142befd60
namespace f4m_142befd60 {
// src: PC_PDB_2019 0x142ac5830: fOverShoulderCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5830 and its atexit
// destructor 0x142befd60.
SettingT<INISettingCollection> fOverShoulderCombatPosX_G("fOverShoulderCombatPosX:Camera", 0.0f);
}   // namespace f4m_142befd60

// @f4 0x142befda0
namespace f4m_142befda0 {
// src: PC_PDB_2019 0x142ac58a0: fOverShoulderCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac58a0 and its atexit
// destructor 0x142befda0.
SettingT<INISettingCollection> fOverShoulderCombatPosZ_G("fOverShoulderCombatPosZ:Camera", 0.0f);
}   // namespace f4m_142befda0

// @f4 0x142befde0
namespace f4m_142befde0 {
// src: PC_PDB_2019 0x142ac5910: fOverShoulderMeleeCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac5910 and its atexit
// destructor 0x142befde0.
SettingT<INISettingCollection> fOverShoulderMeleeCombatAddY_G("fOverShoulderMeleeCombatAddY:Camera", 0.0f);
}   // namespace f4m_142befde0

// @f4 0x142befe20
namespace f4m_142befe20 {
// src: PC_PDB_2019 0x142ac5980: fOverShoulderMeleeCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5980 and its atexit
// destructor 0x142befe20.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosX_G("fOverShoulderMeleeCombatPosX:Camera", 0.0f);
}   // namespace f4m_142befe20

// @f4 0x142befe60
namespace f4m_142befe60 {
// src: PC_PDB_2019 0x142ac59f0: fOverShoulderMeleeCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac59f0 and its atexit
// destructor 0x142befe60.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosZ_G("fOverShoulderMeleeCombatPosZ:Camera", 0.0f);
}   // namespace f4m_142befe60

// @f4 0x142befea0
namespace f4m_142befea0 {
// src: PC_PDB_2019 0x142ac5a60: fOverShoulderOffsetCollisionScalar_G. One definition, two functions: its dynamic initializer 0x142ac5a60 and its atexit
// destructor 0x142befea0.
SettingT<INISettingCollection> fOverShoulderOffsetCollisionScalar_G("fOverShoulderOffsetCollisionScalar:Camera", 0.3f);
}   // namespace f4m_142befea0

// @f4 0x142befee0
namespace f4m_142befee0 {
// src: PC_PDB_2019 0x142ac5ad0: fOverShoulderPosX_G. One definition, two functions: its dynamic initializer 0x142ac5ad0 and its atexit
// destructor 0x142befee0.
SettingT<INISettingCollection> fOverShoulderPosX_G("fOverShoulderPosX:Camera", 0.0f);
}   // namespace f4m_142befee0

// @f4 0x142beff20
namespace f4m_142beff20 {
// src: PC_PDB_2019 0x142ac5b40: fOverShoulderPosZ_G. One definition, two functions: its dynamic initializer 0x142ac5b40 and its atexit
// destructor 0x142beff20.
SettingT<INISettingCollection> fOverShoulderPosZ_G("fOverShoulderPosZ:Camera", 0.0f);
}   // namespace f4m_142beff20

// @f4 0x142beff60
namespace f4m_142beff60 {
// src: PC_PDB_2019 0x142ac5bb0: fPitchZoomOutMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5bb0 and its atexit
// destructor 0x142beff60.
SettingT<INISettingCollection> fPitchZoomOutMaxDist_G("fPitchZoomOutMaxDist:Camera", 100.0f);
}   // namespace f4m_142beff60

// @f4 0x142beffa0
namespace f4m_142beffa0 {
// src: PC_PDB_2019 0x142ac5c20: fShoulderDollySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5c20 and its atexit
// destructor 0x142beffa0.
SettingT<INISettingCollection> fShoulderDollySpeed_G("fShoulderDollySpeed:Camera", 3.0f);
}   // namespace f4m_142beffa0

// @f4 0x142beffe0
namespace f4m_142beffe0 {
// src: PC_PDB_2019 0x142ac5cd0: fThumbstickZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5cd0 and its atexit
// destructor 0x142beffe0.
SettingT<INISettingCollection> fThumbstickZoomSpeed_G("fThumbstickZoomSpeed:Camera", 0.05f);
}   // namespace f4m_142beffe0
