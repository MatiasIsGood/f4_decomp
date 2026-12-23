// src/f4staging/f4blk_1429c0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429cf5e0
namespace f4m_1429cf5e0 {
// src: PC_PDB_2019 0x1429cf5e0: bDebugCameraPathSelection. One definition, two functions: its dynamic initializer 0x1429cf5e0 and its atexit
// destructor 0x142b6b4f0.
SettingT<INISettingCollection> bDebugCameraPathSelection("bDebugCameraPathSelection:Camera", false);
}   // namespace f4m_1429cf5e0

// @f4 0x1429cf7a0
namespace f4m_1429cf7a0 {
// src: PC_PDB_2019 0x1429cf7a0: bCameraShotAllowDeadzone. One definition, two functions: its dynamic initializer 0x1429cf7a0 and its atexit
// destructor 0x142b6b640.
SettingT<GameSettingCollection> bCameraShotAllowDeadzone("bCameraShotAllowDeadzone", true);
}   // namespace f4m_1429cf7a0

// @f4 0x1429cf820
namespace f4m_1429cf820 {
// src: PC_PDB_2019 0x1429cf820: fCameraShotActorRadiusStrength. One definition, two functions: its dynamic initializer 0x1429cf820 and its atexit
// destructor 0x142b6b680.
SettingT<GameSettingCollection> fCameraShotActorRadiusStrength("fCameraShotActorRadiusStrength", 0.8f);
}   // namespace f4m_1429cf820

// @f4 0x1429cf890
namespace f4m_1429cf890 {
// src: PC_PDB_2019 0x1429cf890: fCameraShotBaseActorRadiusSpring. One definition, two functions: its dynamic initializer 0x1429cf890 and its atexit
// destructor 0x142b6b6c0.
SettingT<GameSettingCollection> fCameraShotBaseActorRadiusSpring("fCameraShotBaseActorRadiusSpring", 1.0f);
}   // namespace f4m_1429cf890

// @f4 0x1429cf900
namespace f4m_1429cf900 {
// src: PC_PDB_2019 0x1429cf900: fCameraShotPitchAdjustDist. One definition, two functions: its dynamic initializer 0x1429cf900 and its atexit
// destructor 0x142b6b700.
SettingT<GameSettingCollection> fCameraShotPitchAdjustDist("fCameraShotPitchAdjustDist", 300.0f);
}   // namespace f4m_1429cf900

// @f4 0x1429cf970
namespace f4m_1429cf970 {
// src: PC_PDB_2019 0x1429cf970: fCameraShotPitchAdjustSpring. One definition, two functions: its dynamic initializer 0x1429cf970 and its atexit
// destructor 0x142b6b740.
SettingT<GameSettingCollection> fCameraShotPitchAdjustSpring("fCameraShotPitchAdjustSpring", 1.0f);
}   // namespace f4m_1429cf970

// @f4 0x1429cf9e0
namespace f4m_1429cf9e0 {
// src: PC_PDB_2019 0x1429cf9e0: fCameraShotRotationOffsetSpring. One definition, two functions: its dynamic initializer 0x1429cf9e0 and its atexit
// destructor 0x142b6b780.
SettingT<GameSettingCollection> fCameraShotRotationOffsetSpring("fCameraShotRotationOffsetSpring", 10.0f);
}   // namespace f4m_1429cf9e0

// @f4 0x1429cfa50
namespace f4m_1429cfa50 {
// src: PC_PDB_2019 0x1429cfa50: fCameraShotTargetReferencePosSpring. One definition, two functions: its dynamic initializer 0x1429cfa50 and its atexit
// destructor 0x142b6b7c0.
SettingT<GameSettingCollection> fCameraShotTargetReferencePosSpring("fCameraShotTargetReferencePosSpring", 10.0f);
}   // namespace f4m_1429cfa50

// @f4 0x1429cfc70
namespace f4m_1429cfc70 {
// src: PC_PDB_2019 0x1429cfc70: sValidMidairFootsteps. One definition, two functions: its dynamic initializer 0x1429cfc70 and its atexit
// destructor 0x142b6b9c0.
SettingT<GameSettingCollection> sValidMidairFootsteps("sValidMidairFootsteps", "JumpDown,JumpFall,JumpUp,PowerArmorHardLanding");
}   // namespace f4m_1429cfc70

// @f4 0x1429cfd00
namespace f4m_1429cfd00 {
// src: PC_PDB_2019 0x1429cfd00: fDefaultFootstepParticleMaxDist. One definition, two functions: its dynamic initializer 0x1429cfd00 and its atexit
// destructor 0x142b6ba30.
SettingT<GameSettingCollection> fDefaultFootstepParticleMaxDist("fDefaultFootstepParticleMaxDist", 800.0f);
}   // namespace f4m_1429cfd00

// @f4 0x1429cff40
namespace f4m_1429cff40 {
// src: PC_PDB_2019 0x1429cff40: iMessageBoxMaxItems. One definition, two functions: its dynamic initializer 0x1429cff40 and its atexit
// destructor 0x142b6bbe0.
SettingT<GameSettingCollection> iMessageBoxMaxItems("iMessageBoxMaxItems", 10);
}   // namespace f4m_1429cff40
