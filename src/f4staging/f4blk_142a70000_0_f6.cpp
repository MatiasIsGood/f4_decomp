// src/f4staging/f4blk_142a70000_0_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a70130
namespace f4m_142a70130 {
// src: PC_PDB_2019 0x142a70130: sMapCloudNIF. One definition, two functions: its dynamic initializer 0x142a70130 and its atexit
// destructor 0x142bc45f0.
SettingT<INISettingCollection> sMapCloudNIF("sMapCloudNIF:Camera", "Meshes\\Sky\\SkyrimWorldMapCloudBank.nif");
}   // namespace f4m_142a70130

// @f4 0x142a70190
namespace f4m_142a70190 {
// src: PC_PDB_2019 0x142a70190: sWorldCameraOverlayNormalSnowTexture. One definition, two functions: its dynamic initializer 0x142a70190 and its atexit
// destructor 0x142bc4630.
SettingT<INISettingCollection> sWorldCameraOverlayNormalSnowTexture("sWorldCameraOverlayNormalSnowTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlaySnow_n.dds");
}   // namespace f4m_142a70190

// @f4 0x142a701f0
namespace f4m_142a701f0 {
// src: PC_PDB_2019 0x142a701f0: sWorldCameraOverlayNormalTexture. One definition, two functions: its dynamic initializer 0x142a701f0 and its atexit
// destructor 0x142bc4670.
SettingT<INISettingCollection> sWorldCameraOverlayNormalTexture("sWorldCameraOverlayNormalTexture:Camera", "Data\\Textures\\Terrain\\WorldMapOverlay_n.dds");
}   // namespace f4m_142a701f0

// @f4 0x142a70250
namespace f4m_142a70250 {
// src: PC_PDB_2019 0x142a70250: sWorldDefaultWorldSpace_G. One definition, two functions: its dynamic initializer 0x142a70250 and its atexit
// destructor 0x142bc46b0.
SettingT<INISettingCollection> sWorldDefaultWorldSpace_G("sWorldDefaultWorldSpace:Camera", "Commonwealth");
}   // namespace f4m_142a70250

// @f4 0x142a703e0
namespace f4m_142a703e0 {
// src: PC_PDB_2019 0x142a703e0: bAimModelCrippledLimbsAffectPlayer. One definition, two functions: its dynamic initializer 0x142a703e0 and its atexit
// destructor 0x142bc4790.
SettingT<GameSettingCollection> bAimModelCrippledLimbsAffectPlayer("bAimModelCrippledLimbsAffectPlayer", true);
}   // namespace f4m_142a703e0

// @f4 0x142a706e0
namespace f4m_142a706e0 {
// src: PC_PDB_2019 0x142a706e0: fAimModelFireConeAngleLimitMin. One definition, two functions: its dynamic initializer 0x142a706e0 and its atexit
// destructor 0x142bc4950.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMin("fAimModelFireConeAngleLimitMin", 20.0f);
}   // namespace f4m_142a706e0

// @f4 0x142a709b0
namespace f4m_142a709b0 {
// src: PC_PDB_2019 0x142a709b0: uAimModelContinuousShotBreakMs. One definition, two functions: its dynamic initializer 0x142a709b0 and its atexit
// destructor 0x142bc4a90.
SettingT<GameSettingCollection> uAimModelContinuousShotBreakMs("uAimModelContinuousShotBreakMs", 200u);
}   // namespace f4m_142a709b0

// @f4 0x142a70a10
namespace f4m_142a70a10 {
// src: PC_PDB_2019 0x142a70a10: uAimModelRecoilDecreaseDelayMs. One definition, two functions: its dynamic initializer 0x142a70a10 and its atexit
// destructor 0x142bc4ad0.
SettingT<GameSettingCollection> uAimModelRecoilDecreaseDelayMs("uAimModelRecoilDecreaseDelayMs", 200u);
}   // namespace f4m_142a70a10
