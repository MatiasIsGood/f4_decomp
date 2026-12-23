// src/f4staging/f4blk_142be0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bee4e0
namespace f4m_142bee4e0 {
// src: PC_PDB_2019 0x142ac2710: fAutoVanityIncrement_G. One definition, two functions: its dynamic initializer 0x142ac2710 and its atexit
// destructor 0x142bee4e0.
SettingT<INISettingCollection> fAutoVanityIncrement_G("fAutoVanityIncrement:Camera", 0.3f);
}   // namespace f4m_142bee4e0

// @f4 0x142bee520
namespace f4m_142bee520 {
// src: PC_PDB_2019 0x142ac27a0: fDefaultAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac27a0 and its atexit
// destructor 0x142bee520.
SettingT<INISettingCollection> fDefaultAutoVanityZoom_G("fDefaultAutoVanityZoom:Camera", 300.0f);
}   // namespace f4m_142bee520

// @f4 0x142bee560
namespace f4m_142bee560 {
// src: PC_PDB_2019 0x142ac2870: fVertibirdAutoVanityZoom_G. One definition, two functions: its dynamic initializer 0x142ac2870 and its atexit
// destructor 0x142bee560.
SettingT<INISettingCollection> fVertibirdAutoVanityZoom_G("fVertibirdAutoVanityZoom:Camera", 975.0f);
}   // namespace f4m_142bee560

// @f4 0x142bee630
namespace f4m_142bee630 {
// src: PC_PDB_2019 0x142ac2aa0: sDeathCameraEffect. One definition, two functions: its dynamic initializer 0x142ac2aa0 and its atexit
// destructor 0x142bee630.
SettingT<INISettingCollection> sDeathCameraEffect("sDeathCameraEffect:Audio", "MAGShoutSlowTimeActiveLP");
}   // namespace f4m_142bee630

// @f4 0x142bee730
namespace f4m_142bee730 {
// src: PC_PDB_2019 0x142ac2cc0: f1st3rdSwitchDelay_G. One definition, two functions: its dynamic initializer 0x142ac2cc0 and its atexit
// destructor 0x142bee730.
SettingT<INISettingCollection> f1st3rdSwitchDelay_G("f1st3rdSwitchDelay:Camera", 0.25f);
}   // namespace f4m_142bee730

// @f4 0x142bee770
namespace f4m_142bee770 {
// src: PC_PDB_2019 0x142ac2d30: f1stHorzDampeningSpringConstant_G. One definition, two functions: its dynamic initializer 0x142ac2d30 and its atexit
// destructor 0x142bee770.
SettingT<INISettingCollection> f1stHorzDampeningSpringConstant_G("f1stHorzDampeningSpringConstant:Camera", 0.0001f);
}   // namespace f4m_142bee770

// @f4 0x142bee7b0
namespace f4m_142bee7b0 {
// src: PC_PDB_2019 0x142ac2da0: f1stHorzDampeningVelocityDampening_G. One definition, two functions: its dynamic initializer 0x142ac2da0 and its atexit
// destructor 0x142bee7b0.
SettingT<INISettingCollection> f1stHorzDampeningVelocityDampening_G("f1stHorzDampeningVelocityDampening:Camera", 0.4f);
}   // namespace f4m_142bee7b0

// @f4 0x142bee7f0
namespace f4m_142bee7f0 {
// src: PC_PDB_2019 0x142ac2e10: f1stPitchOffsetMouseFollowSpeed. One definition, two functions: its dynamic initializer 0x142ac2e10 and its atexit
// destructor 0x142bee7f0.
SettingT<INISettingCollection> f1stPitchOffsetMouseFollowSpeed("f1stPitchOffsetMouseFollowSpeed:Camera", 15.0f);
}   // namespace f4m_142bee7f0

// @f4 0x142bee830
namespace f4m_142bee830 {
// src: PC_PDB_2019 0x142ac2e80: f1stPitchOffsetMouseMaxLag. One definition, two functions: its dynamic initializer 0x142ac2e80 and its atexit
// destructor 0x142bee830.
SettingT<INISettingCollection> f1stPitchOffsetMouseMaxLag("f1stPitchOffsetMouseMaxLag:Camera", 4.0f);
}   // namespace f4m_142bee830

// @f4 0x142bee870
namespace f4m_142bee870 {
// src: PC_PDB_2019 0x142ac2ef0: f1stPitchOffsetMultOffAccel_G. One definition, two functions: its dynamic initializer 0x142ac2ef0 and its atexit
// destructor 0x142bee870.
SettingT<INISettingCollection> f1stPitchOffsetMultOffAccel_G("f1stPitchOffsetMultOffAccel:Camera", 1.0f);
}   // namespace f4m_142bee870

// @f4 0x142bee8b0
namespace f4m_142bee8b0 {
// src: PC_PDB_2019 0x142ac2f60: f1stPitchOffsetMultOffMaxSpeed_G. One definition, two functions: its dynamic initializer 0x142ac2f60 and its atexit
// destructor 0x142bee8b0.
SettingT<INISettingCollection> f1stPitchOffsetMultOffMaxSpeed_G("f1stPitchOffsetMultOffMaxSpeed:Camera", 1.0f);
}   // namespace f4m_142bee8b0

// @f4 0x142bee8f0
namespace f4m_142bee8f0 {
// src: PC_PDB_2019 0x142ac2fd0: f1stPitchOffsetMultOnAccel_G. One definition, two functions: its dynamic initializer 0x142ac2fd0 and its atexit
// destructor 0x142bee8f0.
SettingT<INISettingCollection> f1stPitchOffsetMultOnAccel_G("f1stPitchOffsetMultOnAccel:Camera", 0.5f);
}   // namespace f4m_142bee8f0

// @f4 0x142bee930
namespace f4m_142bee930 {
// src: PC_PDB_2019 0x142ac3040: f1stPitchOffsetMultOnMaxSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3040 and its atexit
// destructor 0x142bee930.
SettingT<INISettingCollection> f1stPitchOffsetMultOnMaxSpeed_G("f1stPitchOffsetMultOnMaxSpeed:Camera", 0.6f);
}   // namespace f4m_142bee930

// @f4 0x142bee970
namespace f4m_142bee970 {
// src: PC_PDB_2019 0x142ac30b0: f1stPitchOffsetTarget_G. One definition, two functions: its dynamic initializer 0x142ac30b0 and its atexit
// destructor 0x142bee970.
SettingT<INISettingCollection> f1stPitchOffsetTarget_G("f1stPitchOffsetTarget:Camera", 0.75f);
}   // namespace f4m_142bee970

// @f4 0x142bee9b0
namespace f4m_142bee9b0 {
// src: PC_PDB_2019 0x142ac3120: f1stVertDampeningSpringConstant_G. One definition, two functions: its dynamic initializer 0x142ac3120 and its atexit
// destructor 0x142bee9b0.
SettingT<INISettingCollection> f1stVertDampeningSpringConstant_G("f1stVertDampeningSpringConstant:Camera", 0.001f);
}   // namespace f4m_142bee9b0

// @f4 0x142bee9f0
namespace f4m_142bee9f0 {
// src: PC_PDB_2019 0x142ac3190: f1stVertDampeningVelocityDampening_G. One definition, two functions: its dynamic initializer 0x142ac3190 and its atexit
// destructor 0x142bee9f0.
SettingT<INISettingCollection> f1stVertDampeningVelocityDampening_G("f1stVertDampeningVelocityDampening:Camera", 0.6f);
}   // namespace f4m_142bee9f0

// @f4 0x142beea30
namespace f4m_142beea30 {
// src: PC_PDB_2019 0x142ac3220: fFirstPersonDisablePOVLerpDPS_G. One definition, two functions: its dynamic initializer 0x142ac3220 and its atexit
// destructor 0x142beea30.
SettingT<INISettingCollection> fFirstPersonDisablePOVLerpDPS_G("fFirstPersonDisablePOVLerpDPS:Camera", 2.0f);
}   // namespace f4m_142beea30

// @f4 0x142beeab0
namespace f4m_142beeab0 {
// src: PC_PDB_2019 0x142ac3310: fFirstPersonSittingRotationSpeedX_G. One definition, two functions: its dynamic initializer 0x142ac3310 and its atexit
// destructor 0x142beeab0.
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedX_G("fFirstPersonSittingRotationSpeedX:Camera", 0.1f);
}   // namespace f4m_142beeab0

// @f4 0x142beeaf0
namespace f4m_142beeaf0 {
// src: PC_PDB_2019 0x142ac3380: fFirstPersonSittingRotationSpeedY_G. One definition, two functions: its dynamic initializer 0x142ac3380 and its atexit
// destructor 0x142beeaf0.
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedY_G("fFirstPersonSittingRotationSpeedY:Camera", 0.05f);
}   // namespace f4m_142beeaf0

// @f4 0x142beeb30
namespace f4m_142beeb30 {
// src: PC_PDB_2019 0x142ac33f0: fIronSightsAnimSec. One definition, two functions: its dynamic initializer 0x142ac33f0 and its atexit
// destructor 0x142beeb30.
SettingT<GameSettingCollection> fIronSightsAnimSec("fIronSightsAnimSec", 0.25f);
}   // namespace f4m_142beeb30

// @f4 0x142beeb70
namespace f4m_142beeb70 {
// src: PC_PDB_2019 0x142ac34e0: fVATS1stPersonOffset. One definition, two functions: its dynamic initializer 0x142ac34e0 and its atexit
// destructor 0x142beeb70.
SettingT<GameSettingCollection> fVATS1stPersonOffset("fVATS1stPersonOffset", -2.0f);
}   // namespace f4m_142beeb70

// @f4 0x142beebc0
namespace f4m_142beebc0 {
// src: PC_PDB_2019 0x142ac3630: fFreeCameraRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3630 and its atexit
// destructor 0x142beebc0.
SettingT<INISettingCollection> fFreeCameraRotationSpeed_G("fFreeCameraRotationSpeed:Camera", 3.0f);
}   // namespace f4m_142beebc0

// @f4 0x142beec00
namespace f4m_142beec00 {
// src: PC_PDB_2019 0x142ac36a0: fFreeCameraRunSpeed_G. One definition, two functions: its dynamic initializer 0x142ac36a0 and its atexit
// destructor 0x142beec00.
SettingT<INISettingCollection> fFreeCameraRunSpeed_G("fFreeCameraRunSpeed:Camera", 2.0f);
}   // namespace f4m_142beec00

// @f4 0x142beec40
namespace f4m_142beec40 {
// src: PC_PDB_2019 0x142ac3710: fFreeCameraTranslationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3710 and its atexit
// destructor 0x142beec40.
SettingT<INISettingCollection> fFreeCameraTranslationSpeed_G("fFreeCameraTranslationSpeed:Camera", 20.0f);
}   // namespace f4m_142beec40

// @f4 0x142beec80
namespace f4m_142beec80 {
// src: PC_PDB_2019 0x142ac3780: fFreeCameraTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142ac3780 and its atexit
// destructor 0x142beec80.
SettingT<INISettingCollection> fFreeCameraTriggerDeadzone_G("fFreeCameraTriggerDeadzone:Camera", 0.1f);
}   // namespace f4m_142beec80

// @f4 0x142beedb0
namespace f4m_142beedb0 {
// src: PC_PDB_2019 0x142ac39e0: fFurnitureCameraAngle_G. One definition, two functions: its dynamic initializer 0x142ac39e0 and its atexit
// destructor 0x142beedb0.
SettingT<INISettingCollection> fFurnitureCameraAngle_G("fFurnitureCameraAngle:Camera", 0.3926991f);
}   // namespace f4m_142beedb0

// @f4 0x142beedf0
namespace f4m_142beedf0 {
// src: PC_PDB_2019 0x142ac3a50: fFurnitureCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3a50 and its atexit
// destructor 0x142beedf0.
SettingT<INISettingCollection> fFurnitureCameraZoom_G("fFurnitureCameraZoom:Camera", 250.0f);
}   // namespace f4m_142beedf0

// @f4 0x142beee30
namespace f4m_142beee30 {
// src: PC_PDB_2019 0x142ac3b20: fWorkbenchCameraPitch_G. One definition, two functions: its dynamic initializer 0x142ac3b20 and its atexit
// destructor 0x142beee30.
SettingT<INISettingCollection> fWorkbenchCameraPitch_G("fWorkbenchCameraPitch:Camera", 0.5f);
}   // namespace f4m_142beee30

// @f4 0x142beee70
namespace f4m_142beee70 {
// src: PC_PDB_2019 0x142ac3b90: fWorkbenchCameraTranslateX_G. One definition, two functions: its dynamic initializer 0x142ac3b90 and its atexit
// destructor 0x142beee70.
SettingT<INISettingCollection> fWorkbenchCameraTranslateX_G("fWorkbenchCameraTranslateX:Camera", 0.0f);
}   // namespace f4m_142beee70

// @f4 0x142beeeb0
namespace f4m_142beeeb0 {
// src: PC_PDB_2019 0x142ac3c00: fWorkbenchCameraTranslateY_G. One definition, two functions: its dynamic initializer 0x142ac3c00 and its atexit
// destructor 0x142beeeb0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateY_G("fWorkbenchCameraTranslateY:Camera", 50.0f);
}   // namespace f4m_142beeeb0

// @f4 0x142beeef0
namespace f4m_142beeef0 {
// src: PC_PDB_2019 0x142ac3c70: fWorkbenchCameraTranslateZ_G. One definition, two functions: its dynamic initializer 0x142ac3c70 and its atexit
// destructor 0x142beeef0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateZ_G("fWorkbenchCameraTranslateZ:Camera", -50.0f);
}   // namespace f4m_142beeef0

// @f4 0x142beef30
namespace f4m_142beef30 {
// src: PC_PDB_2019 0x142ac3ce0: fWorkbenchCameraYaw_G. One definition, two functions: its dynamic initializer 0x142ac3ce0 and its atexit
// destructor 0x142beef30.
SettingT<INISettingCollection> fWorkbenchCameraYaw_G("fWorkbenchCameraYaw:Camera", -1.0f);
}   // namespace f4m_142beef30

// @f4 0x142beef70
namespace f4m_142beef70 {
// src: PC_PDB_2019 0x142ac3d50: fWorkbenchCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3d50 and its atexit
// destructor 0x142beef70.
SettingT<INISettingCollection> fWorkbenchCameraZoom_G("fWorkbenchCameraZoom:Camera", 100.0f);
}   // namespace f4m_142beef70
