// src/f4staging/f4blk_142bc0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bc4130
namespace f4m_142bc4130 {
// src: PC_PDB_2019 0x142a6f890: fVATSFOVSpring. One definition, two functions: its dynamic initializer 0x142a6f890 and its atexit
// destructor 0x142bc4130.
SettingT<INISettingCollection> fVATSFOVSpring("fVATSFOVSpring:VATS", 50.0f);
}   // namespace f4m_142bc4130

// @f4 0x142bc4170
namespace f4m_142bc4170 {
// src: PC_PDB_2019 0x142a6f900: fVATSLookAtExtentSpring. One definition, two functions: its dynamic initializer 0x142a6f900 and its atexit
// destructor 0x142bc4170.
SettingT<INISettingCollection> fVATSLookAtExtentSpring("fVATSLookAtExtentSpring:VATS", 10.0f);
}   // namespace f4m_142bc4170

// @f4 0x142bc41b0
namespace f4m_142bc41b0 {
// src: PC_PDB_2019 0x142a6f970: fVATSLookAtPositionSpring. One definition, two functions: its dynamic initializer 0x142a6f970 and its atexit
// destructor 0x142bc41b0.
SettingT<INISettingCollection> fVATSLookAtPositionSpring("fVATSLookAtPositionSpring:VATS", 10.0f);
}   // namespace f4m_142bc41b0

// @f4 0x142bc41f0
namespace f4m_142bc41f0 {
// src: PC_PDB_2019 0x142a6f9e0: fVATSRotationSpring. One definition, two functions: its dynamic initializer 0x142a6f9e0 and its atexit
// destructor 0x142bc41f0.
SettingT<INISettingCollection> fVATSRotationSpring("fVATSRotationSpring:VATS", 120.0f);
}   // namespace f4m_142bc41f0

// @f4 0x142bc4230
namespace f4m_142bc4230 {
// src: PC_PDB_2019 0x142a6fa50: fVATSTargetSelectBorder. One definition, two functions: its dynamic initializer 0x142a6fa50 and its atexit
// destructor 0x142bc4230.
SettingT<INISettingCollection> fVATSTargetSelectBorder("fVATSTargetSelectBorder:VATS", 30.0f);
}   // namespace f4m_142bc4230

// @f4 0x142bc4270
namespace f4m_142bc4270 {
// src: PC_PDB_2019 0x142a6fac0: fVATSTargetSelectMinFOVDegrees. One definition, two functions: its dynamic initializer 0x142a6fac0 and its atexit
// destructor 0x142bc4270.
SettingT<INISettingCollection> fVATSTargetSelectMinFOVDegrees("fVATSTargetSelectMinFOVDegrees:VATS", 5.0f);
}   // namespace f4m_142bc4270

// @f4 0x142bc43b0
namespace f4m_142bc43b0 {
// src: PC_PDB_2019 0x142a6fd00: fOverlayNormalSnowStrength. One definition, two functions: its dynamic initializer 0x142a6fd00 and its atexit
// destructor 0x142bc43b0.
SettingT<INISettingCollection> fOverlayNormalSnowStrength("fOverlayNormalSnowStrength:Camera", 0.4f);
}   // namespace f4m_142bc43b0

// @f4 0x142bc43f0
namespace f4m_142bc43f0 {
// src: PC_PDB_2019 0x142a6fd70: fOverlayNormalStrength. One definition, two functions: its dynamic initializer 0x142a6fd70 and its atexit
// destructor 0x142bc43f0.
SettingT<INISettingCollection> fOverlayNormalStrength("fOverlayNormalStrength:Camera", 1.1f);
}   // namespace f4m_142bc43f0

// @f4 0x142bc4430
namespace f4m_142bc4430 {
// src: PC_PDB_2019 0x142a6fde0: fOverlayScale. One definition, two functions: its dynamic initializer 0x142a6fde0 and its atexit
// destructor 0x142bc4430.
SettingT<INISettingCollection> fOverlayScale("fOverlayScale:Camera", 3.5e-05f);
}   // namespace f4m_142bc4430

// @f4 0x142bc4470
namespace f4m_142bc4470 {
// src: PC_PDB_2019 0x142a6fe50: fOverlaySnowScale. One definition, two functions: its dynamic initializer 0x142a6fe50 and its atexit
// destructor 0x142bc4470.
SettingT<INISettingCollection> fOverlaySnowScale("fOverlaySnowScale:Camera", 4.5e-05f);
}   // namespace f4m_142bc4470

// @f4 0x142bc44b0
namespace f4m_142bc44b0 {
// src: PC_PDB_2019 0x142a6ff00: fWorldCameraDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a6ff00 and its atexit
// destructor 0x142bc44b0.
SettingT<INISettingCollection> fWorldCameraDepthBlurScale("fWorldCameraDepthBlurScale:Camera", 0.3f);
}   // namespace f4m_142bc44b0

// @f4 0x142bc44f0
namespace f4m_142bc44f0 {
// src: PC_PDB_2019 0x142a6ff70: fWorldCameraFocalDepth. One definition, two functions: its dynamic initializer 0x142a6ff70 and its atexit
// destructor 0x142bc44f0.
SettingT<INISettingCollection> fWorldCameraFocalDepth("fWorldCameraFocalDepth:Camera", 45000.0f);
}   // namespace f4m_142bc44f0

// @f4 0x142bc4530
namespace f4m_142bc4530 {
// src: PC_PDB_2019 0x142a6ffe0: fWorldCameraMaximumDepthBlur. One definition, two functions: its dynamic initializer 0x142a6ffe0 and its atexit
// destructor 0x142bc4530.
SettingT<INISettingCollection> fWorldCameraMaximumDepthBlur("fWorldCameraMaximumDepthBlur:Camera", 0.45f);
}   // namespace f4m_142bc4530

// @f4 0x142bc4570
namespace f4m_142bc4570 {
// src: PC_PDB_2019 0x142a70050: fWorldCameraNearDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a70050 and its atexit
// destructor 0x142bc4570.
SettingT<INISettingCollection> fWorldCameraNearDepthBlurScale("fWorldCameraNearDepthBlurScale:Camera", 4.0f);
}   // namespace f4m_142bc4570

// @f4 0x142bc45b0
namespace f4m_142bc45b0 {
// src: PC_PDB_2019 0x142a700c0: fWorldTransitionHeight. One definition, two functions: its dynamic initializer 0x142a700c0 and its atexit
// destructor 0x142bc45b0.
SettingT<INISettingCollection> fWorldTransitionHeight("fWorldTransitionHeight:Camera", 10000.0f);
}   // namespace f4m_142bc45b0

// @f4 0x142bc45f0
namespace f4m_142bc45f0 {
// src: PC_PDB_2019 0x142a70130: sMapCloudNIF. One definition, two functions: its dynamic initializer 0x142a70130 and its atexit
// destructor 0x142bc45f0.
SettingT<INISettingCollection> sMapCloudNIF("sMapCloudNIF:Camera", "Meshes\\Sky\\SkyrimWorldMapCloudBank.nif");
}   // namespace f4m_142bc45f0

// @f4 0x142bc4630
namespace f4m_142bc4630 {
// src: PC_PDB_2019 0x142a70190: sWorldCameraOverlayNormalSnowTexture. One definition, two functions: its dynamic initializer 0x142a70190 and its atexit
// destructor 0x142bc4630.
SettingT<INISettingCollection> sWorldCameraOverlayNormalSnowTexture("sWorldCameraOverlayNormalSnowTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlaySnow_n.dds");
}   // namespace f4m_142bc4630

// @f4 0x142bc4670
namespace f4m_142bc4670 {
// src: PC_PDB_2019 0x142a701f0: sWorldCameraOverlayNormalTexture. One definition, two functions: its dynamic initializer 0x142a701f0 and its atexit
// destructor 0x142bc4670.
SettingT<INISettingCollection> sWorldCameraOverlayNormalTexture("sWorldCameraOverlayNormalTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlay_n.dds");
}   // namespace f4m_142bc4670

// @f4 0x142bc46b0
namespace f4m_142bc46b0 {
// src: PC_PDB_2019 0x142a70250: sWorldDefaultWorldSpace_G. One definition, two functions: its dynamic initializer 0x142a70250 and its atexit
// destructor 0x142bc46b0.
SettingT<INISettingCollection> sWorldDefaultWorldSpace_G("sWorldDefaultWorldSpace:Camera", "Commonwealth");
}   // namespace f4m_142bc46b0

// @f4 0x142bc4790
namespace f4m_142bc4790 {
// src: PC_PDB_2019 0x142a703e0: bAimModelCrippledLimbsAffectPlayer. One definition, two functions: its dynamic initializer 0x142a703e0 and its atexit
// destructor 0x142bc4790.
SettingT<GameSettingCollection> bAimModelCrippledLimbsAffectPlayer("bAimModelCrippledLimbsAffectPlayer", true);
}   // namespace f4m_142bc4790

// @f4 0x142bc47d0
namespace f4m_142bc47d0 {
// src: PC_PDB_2019 0x142a70440: fAimModelAIAccuracyConeMaxExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70440 and its atexit
// destructor 0x142bc47d0.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMax("fAimModelAIAccuracyConeMaxExtentOffsetMax", 0.0f);
}   // namespace f4m_142bc47d0

// @f4 0x142bc4810
namespace f4m_142bc4810 {
// src: PC_PDB_2019 0x142a704b0: fAimModelAIAccuracyConeMaxExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a704b0 and its atexit
// destructor 0x142bc4810.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMin("fAimModelAIAccuracyConeMaxExtentOffsetMin", 10.0f);
}   // namespace f4m_142bc4810

// @f4 0x142bc4850
namespace f4m_142bc4850 {
// src: PC_PDB_2019 0x142a70520: fAimModelAIAccuracyConeMinExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70520 and its atexit
// destructor 0x142bc4850.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMax("fAimModelAIAccuracyConeMinExtentOffsetMax", 0.0f);
}   // namespace f4m_142bc4850

// @f4 0x142bc4890
namespace f4m_142bc4890 {
// src: PC_PDB_2019 0x142a70590: fAimModelAIAccuracyConeMinExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a70590 and its atexit
// destructor 0x142bc4890.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMin("fAimModelAIAccuracyConeMinExtentOffsetMin", 5.0f);
}   // namespace f4m_142bc4890

// @f4 0x142bc48d0
namespace f4m_142bc48d0 {
// src: PC_PDB_2019 0x142a70600: fAimModelAIIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a70600 and its atexit
// destructor 0x142bc48d0.
SettingT<GameSettingCollection> fAimModelAIIronSightsConeMult("fAimModelAIIronSightsConeMult", 0.3f);
}   // namespace f4m_142bc48d0

// @f4 0x142bc4910
namespace f4m_142bc4910 {
// src: PC_PDB_2019 0x142a70670: fAimModelFireConeAngleLimitMax. One definition, two functions: its dynamic initializer 0x142a70670 and its atexit
// destructor 0x142bc4910.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMax("fAimModelFireConeAngleLimitMax", 30.0f);
}   // namespace f4m_142bc4910

// @f4 0x142bc4950
namespace f4m_142bc4950 {
// src: PC_PDB_2019 0x142a706e0: fAimModelFireConeAngleLimitMin. One definition, two functions: its dynamic initializer 0x142a706e0 and its atexit
// destructor 0x142bc4950.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMin("fAimModelFireConeAngleLimitMin", 20.0f);
}   // namespace f4m_142bc4950

// @f4 0x142bc4990
namespace f4m_142bc4990 {
// src: PC_PDB_2019 0x142a70750: fAimModelPlayer3rdSightsConeMultMin. One definition, two functions: its dynamic initializer 0x142a70750 and its atexit
// destructor 0x142bc4990.
SettingT<GameSettingCollection> fAimModelPlayer3rdSightsConeMultMin("fAimModelPlayer3rdSightsConeMultMin", 0.2f);
}   // namespace f4m_142bc4990

// @f4 0x142bc49d0
namespace f4m_142bc49d0 {
// src: PC_PDB_2019 0x142a707c0: fAimModelRecoilMaxYawDeg. One definition, two functions: its dynamic initializer 0x142a707c0 and its atexit
// destructor 0x142bc49d0.
SettingT<GameSettingCollection> fAimModelRecoilMaxYawDeg("fAimModelRecoilMaxYawDeg", 5.0f);
}   // namespace f4m_142bc49d0

// @f4 0x142bc4a10
namespace f4m_142bc4a10 {
// src: PC_PDB_2019 0x142a70830: fAimModelRecoilRunawayExp. One definition, two functions: its dynamic initializer 0x142a70830 and its atexit
// destructor 0x142bc4a10.
SettingT<GameSettingCollection> fAimModelRecoilRunawayExp("fAimModelRecoilRunawayExp", 3.0f);
}   // namespace f4m_142bc4a10

// @f4 0x142bc4a50
namespace f4m_142bc4a50 {
// src: PC_PDB_2019 0x142a708a0: fAimModelRecoilSpringForce. One definition, two functions: its dynamic initializer 0x142a708a0 and its atexit
// destructor 0x142bc4a50.
SettingT<GameSettingCollection> fAimModelRecoilSpringForce("fAimModelRecoilSpringForce", 3000.0f);
}   // namespace f4m_142bc4a50

// @f4 0x142bc4a90
namespace f4m_142bc4a90 {
// src: PC_PDB_2019 0x142a709b0: uAimModelContinuousShotBreakMs. One definition, two functions: its dynamic initializer 0x142a709b0 and its atexit
// destructor 0x142bc4a90.
SettingT<GameSettingCollection> uAimModelContinuousShotBreakMs("uAimModelContinuousShotBreakMs", 200u);
}   // namespace f4m_142bc4a90

// @f4 0x142bc4ad0
namespace f4m_142bc4ad0 {
// src: PC_PDB_2019 0x142a70a10: uAimModelRecoilDecreaseDelayMs. One definition, two functions: its dynamic initializer 0x142a70a10 and its atexit
// destructor 0x142bc4ad0.
SettingT<GameSettingCollection> uAimModelRecoilDecreaseDelayMs("uAimModelRecoilDecreaseDelayMs", 200u);
}   // namespace f4m_142bc4ad0

// @f4 0x142bc4bd0
namespace f4m_142bc4bd0 {
// src: PC_PDB_2019 0x142a70bc0: fAimModelPlayerSnapCapsuleRadius. One definition, two functions: its dynamic initializer 0x142a70bc0 and its atexit
// destructor 0x142bc4bd0.
SettingT<INISettingCollection> fAimModelPlayerSnapCapsuleRadius("fAimModelPlayerSnapCapsuleRadius:Combat", 85.0f);
}   // namespace f4m_142bc4bd0

// @f4 0x142bc4c10
namespace f4m_142bc4c10 {
// src: PC_PDB_2019 0x142a70c30: fAimModelPlayerSnapHeightPercent. One definition, two functions: its dynamic initializer 0x142a70c30 and its atexit
// destructor 0x142bc4c10.
SettingT<INISettingCollection> fAimModelPlayerSnapHeightPercent("fAimModelPlayerSnapHeightPercent:Combat", 0.7f);
}   // namespace f4m_142bc4c10

// @f4 0x142bc4c50
namespace f4m_142bc4c50 {
// src: PC_PDB_2019 0x142a70ca0: fAimModelPlayerSnapMaxDist. One definition, two functions: its dynamic initializer 0x142a70ca0 and its atexit
// destructor 0x142bc4c50.
SettingT<INISettingCollection> fAimModelPlayerSnapMaxDist("fAimModelPlayerSnapMaxDist:Combat", 2000.0f);
}   // namespace f4m_142bc4c50

// @f4 0x142bc4c90
namespace f4m_142bc4c90 {
// src: PC_PDB_2019 0x142a70d10: fAimModelPlayerSnapSpeedDeg. One definition, two functions: its dynamic initializer 0x142a70d10 and its atexit
// destructor 0x142bc4c90.
SettingT<INISettingCollection> fAimModelPlayerSnapSpeedDeg("fAimModelPlayerSnapSpeedDeg:Combat", 80.0f);
}   // namespace f4m_142bc4c90

// @f4 0x142bc4cd0
namespace f4m_142bc4cd0 {
// src: PC_PDB_2019 0x142a70d80: fAimModelPlayerSnapTimeSec. One definition, two functions: its dynamic initializer 0x142a70d80 and its atexit
// destructor 0x142bc4cd0.
SettingT<INISettingCollection> fAimModelPlayerSnapTimeSec("fAimModelPlayerSnapTimeSec:Combat", 0.4f);
}   // namespace f4m_142bc4cd0
