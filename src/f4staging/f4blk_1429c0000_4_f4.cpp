// src/f4staging/f4blk_1429c0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c4730
namespace f4m_1429c4730 {
// src: PC_PDB_2019 0x1429c4730: bUseConstant. One definition, two functions: its dynamic initializer 0x1429c4730 and its atexit
// destructor 0x142b645f0.
SettingT<INISettingCollection> bUseConstant("bUseConstant:bLightAttenuation", false);
}   // namespace f4m_1429c4730

// @f4 0x1429c4790
namespace f4m_1429c4790 {
// src: PC_PDB_2019 0x1429c4790: bUseLinear. One definition, two functions: its dynamic initializer 0x1429c4790 and its atexit
// destructor 0x142b64630.
SettingT<INISettingCollection> bUseLinear("bUseLinear:bLightAttenuation", false);
}   // namespace f4m_1429c4790

// @f4 0x1429c47f0
namespace f4m_1429c47f0 {
// src: PC_PDB_2019 0x1429c47f0: bUseQuadratic. One definition, two functions: its dynamic initializer 0x1429c47f0 and its atexit
// destructor 0x142b64670.
SettingT<INISettingCollection> bUseQuadratic("bUseQuadratic:bLightAttenuation", true);
}   // namespace f4m_1429c47f0

// @f4 0x1429c4d90
namespace f4m_1429c4d90 {
// src: PC_PDB_2019 0x1429c4d90: sWaterName. One definition, two functions: its dynamic initializer 0x1429c4d90 and its atexit
// destructor 0x142b648c0.
SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");
}   // namespace f4m_1429c4d90

// @f4 0x1429c4f50
namespace f4m_1429c4f50 {
// src: PC_PDB_2019 0x1429c4f50: bCalculateArmorMeshAndTextureFileCounts. One definition, two functions: its dynamic initializer 0x1429c4f50 and its atexit
// destructor 0x142b649d0.
SettingT<INISettingCollection> bCalculateArmorMeshAndTextureFileCounts("bCalculateArmorMeshAndTextureFileCounts:General", true);
}   // namespace f4m_1429c4f50

// @f4 0x1429c4fb0
namespace f4m_1429c4fb0 {
// src: PC_PDB_2019 0x1429c4fb0: bUseLooseScalingFiles. One definition, two functions: its dynamic initializer 0x1429c4fb0 and its atexit
// destructor 0x142b64a10.
SettingT<INISettingCollection> bUseLooseScalingFiles("bUseLooseScalingFiles:General", false);
}   // namespace f4m_1429c4fb0
