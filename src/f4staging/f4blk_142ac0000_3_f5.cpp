// src/f4staging/f4blk_142ac0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac3040
namespace f4m_142ac3040 {
// src: PC_PDB_2019 0x142ac3040: f1stPitchOffsetMultOnMaxSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3040 and its atexit
// destructor 0x142bee930.
SettingT<INISettingCollection> f1stPitchOffsetMultOnMaxSpeed_G("f1stPitchOffsetMultOnMaxSpeed:Camera", 0.6f);
}   // namespace f4m_142ac3040

// @f4 0x142ac30b0
namespace f4m_142ac30b0 {
// src: PC_PDB_2019 0x142ac30b0: f1stPitchOffsetTarget_G. One definition, two functions: its dynamic initializer 0x142ac30b0 and its atexit
// destructor 0x142bee970.
SettingT<INISettingCollection> f1stPitchOffsetTarget_G("f1stPitchOffsetTarget:Camera", 0.75f);
}   // namespace f4m_142ac30b0

// @f4 0x142ac3120
namespace f4m_142ac3120 {
// src: PC_PDB_2019 0x142ac3120: f1stVertDampeningSpringConstant_G. One definition, two functions: its dynamic initializer 0x142ac3120 and its atexit
// destructor 0x142bee9b0.
SettingT<INISettingCollection> f1stVertDampeningSpringConstant_G("f1stVertDampeningSpringConstant:Camera", 0.001f);
}   // namespace f4m_142ac3120

// @f4 0x142ac3190
namespace f4m_142ac3190 {
// src: PC_PDB_2019 0x142ac3190: f1stVertDampeningVelocityDampening_G. One definition, two functions: its dynamic initializer 0x142ac3190 and its atexit
// destructor 0x142bee9f0.
SettingT<INISettingCollection> f1stVertDampeningVelocityDampening_G("f1stVertDampeningVelocityDampening:Camera", 0.6f);
}   // namespace f4m_142ac3190

// @f4 0x142ac3220
namespace f4m_142ac3220 {
// src: PC_PDB_2019 0x142ac3220: fFirstPersonDisablePOVLerpDPS_G. One definition, two functions: its dynamic initializer 0x142ac3220 and its atexit
// destructor 0x142beea30.
SettingT<INISettingCollection> fFirstPersonDisablePOVLerpDPS_G("fFirstPersonDisablePOVLerpDPS:Camera", 2.0f);
}   // namespace f4m_142ac3220

// @f4 0x142ac3310
namespace f4m_142ac3310 {
// src: PC_PDB_2019 0x142ac3310: fFirstPersonSittingRotationSpeedX_G. One definition, two functions: its dynamic initializer 0x142ac3310 and its atexit
// destructor 0x142beeab0.
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedX_G("fFirstPersonSittingRotationSpeedX:Camera", 0.1f);
}   // namespace f4m_142ac3310

// @f4 0x142ac3380
namespace f4m_142ac3380 {
// src: PC_PDB_2019 0x142ac3380: fFirstPersonSittingRotationSpeedY_G. One definition, two functions: its dynamic initializer 0x142ac3380 and its atexit
// destructor 0x142beeaf0.
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedY_G("fFirstPersonSittingRotationSpeedY:Camera", 0.05f);
}   // namespace f4m_142ac3380

// @f4 0x142ac33f0
namespace f4m_142ac33f0 {
// src: PC_PDB_2019 0x142ac33f0: fIronSightsAnimSec. One definition, two functions: its dynamic initializer 0x142ac33f0 and its atexit
// destructor 0x142beeb30.
SettingT<GameSettingCollection> fIronSightsAnimSec("fIronSightsAnimSec", 0.25f);
}   // namespace f4m_142ac33f0

// @f4 0x142ac34e0
namespace f4m_142ac34e0 {
// src: PC_PDB_2019 0x142ac34e0: fVATS1stPersonOffset. One definition, two functions: its dynamic initializer 0x142ac34e0 and its atexit
// destructor 0x142beeb70.
SettingT<GameSettingCollection> fVATS1stPersonOffset("fVATS1stPersonOffset", -2.0f);
}   // namespace f4m_142ac34e0

// @f4 0x142ac3630
namespace f4m_142ac3630 {
// src: PC_PDB_2019 0x142ac3630: fFreeCameraRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3630 and its atexit
// destructor 0x142beebc0.
SettingT<INISettingCollection> fFreeCameraRotationSpeed_G("fFreeCameraRotationSpeed:Camera", 3.0f);
}   // namespace f4m_142ac3630

// @f4 0x142ac36a0
namespace f4m_142ac36a0 {
// src: PC_PDB_2019 0x142ac36a0: fFreeCameraRunSpeed_G. One definition, two functions: its dynamic initializer 0x142ac36a0 and its atexit
// destructor 0x142beec00.
SettingT<INISettingCollection> fFreeCameraRunSpeed_G("fFreeCameraRunSpeed:Camera", 2.0f);
}   // namespace f4m_142ac36a0

// @f4 0x142ac3710
namespace f4m_142ac3710 {
// src: PC_PDB_2019 0x142ac3710: fFreeCameraTranslationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3710 and its atexit
// destructor 0x142beec40.
SettingT<INISettingCollection> fFreeCameraTranslationSpeed_G("fFreeCameraTranslationSpeed:Camera", 20.0f);
}   // namespace f4m_142ac3710

// @f4 0x142ac3780
namespace f4m_142ac3780 {
// src: PC_PDB_2019 0x142ac3780: fFreeCameraTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142ac3780 and its atexit
// destructor 0x142beec80.
SettingT<INISettingCollection> fFreeCameraTriggerDeadzone_G("fFreeCameraTriggerDeadzone:Camera", 0.1f);
}   // namespace f4m_142ac3780

// @f4 0x142ac39e0
namespace f4m_142ac39e0 {
// src: PC_PDB_2019 0x142ac39e0: fFurnitureCameraAngle_G. One definition, two functions: its dynamic initializer 0x142ac39e0 and its atexit
// destructor 0x142beedb0.
SettingT<INISettingCollection> fFurnitureCameraAngle_G("fFurnitureCameraAngle:Camera", 0.3926991f);
}   // namespace f4m_142ac39e0

// @f4 0x142ac3a50
namespace f4m_142ac3a50 {
// src: PC_PDB_2019 0x142ac3a50: fFurnitureCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3a50 and its atexit
// destructor 0x142beedf0.
SettingT<INISettingCollection> fFurnitureCameraZoom_G("fFurnitureCameraZoom:Camera", 250.0f);
}   // namespace f4m_142ac3a50

// @f4 0x142ac3b20
namespace f4m_142ac3b20 {
// src: PC_PDB_2019 0x142ac3b20: fWorkbenchCameraPitch_G. One definition, two functions: its dynamic initializer 0x142ac3b20 and its atexit
// destructor 0x142beee30.
SettingT<INISettingCollection> fWorkbenchCameraPitch_G("fWorkbenchCameraPitch:Camera", 0.5f);
}   // namespace f4m_142ac3b20

// @f4 0x142ac3b90
namespace f4m_142ac3b90 {
// src: PC_PDB_2019 0x142ac3b90: fWorkbenchCameraTranslateX_G. One definition, two functions: its dynamic initializer 0x142ac3b90 and its atexit
// destructor 0x142beee70.
SettingT<INISettingCollection> fWorkbenchCameraTranslateX_G("fWorkbenchCameraTranslateX:Camera", 0.0f);
}   // namespace f4m_142ac3b90

// @f4 0x142ac3c00
namespace f4m_142ac3c00 {
// src: PC_PDB_2019 0x142ac3c00: fWorkbenchCameraTranslateY_G. One definition, two functions: its dynamic initializer 0x142ac3c00 and its atexit
// destructor 0x142beeeb0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateY_G("fWorkbenchCameraTranslateY:Camera", 50.0f);
}   // namespace f4m_142ac3c00

// @f4 0x142ac3c70
namespace f4m_142ac3c70 {
// src: PC_PDB_2019 0x142ac3c70: fWorkbenchCameraTranslateZ_G. One definition, two functions: its dynamic initializer 0x142ac3c70 and its atexit
// destructor 0x142beeef0.
SettingT<INISettingCollection> fWorkbenchCameraTranslateZ_G("fWorkbenchCameraTranslateZ:Camera", -50.0f);
}   // namespace f4m_142ac3c70

// @f4 0x142ac3ce0
namespace f4m_142ac3ce0 {
// src: PC_PDB_2019 0x142ac3ce0: fWorkbenchCameraYaw_G. One definition, two functions: its dynamic initializer 0x142ac3ce0 and its atexit
// destructor 0x142beef30.
SettingT<INISettingCollection> fWorkbenchCameraYaw_G("fWorkbenchCameraYaw:Camera", -1.0f);
}   // namespace f4m_142ac3ce0

// @f4 0x142ac3d50
namespace f4m_142ac3d50 {
// src: PC_PDB_2019 0x142ac3d50: fWorkbenchCameraZoom_G. One definition, two functions: its dynamic initializer 0x142ac3d50 and its atexit
// destructor 0x142beef70.
SettingT<INISettingCollection> fWorkbenchCameraZoom_G("fWorkbenchCameraZoom:Camera", 100.0f);
}   // namespace f4m_142ac3d50

// @f4 0x142ac3f00
namespace f4m_142ac3f00 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bef040();
extern "C" uint8_t DAT_143804b10[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac3f00() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143804b10);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bef040);
}
}   // namespace f4m_142ac3f00

// @f4 0x142ac3f90
namespace f4m_142ac3f90 {
// src: PC_PDB_2019 0x142ac3f90: fHorseMaxUpwardPitch. One definition, two functions: its dynamic initializer 0x142ac3f90 and its atexit
// destructor 0x142bef080.
SettingT<GameSettingCollection> fHorseMaxUpwardPitch("fHorseMaxUpwardPitch", 25.0f);
}   // namespace f4m_142ac3f90
