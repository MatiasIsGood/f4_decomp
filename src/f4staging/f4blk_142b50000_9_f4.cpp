// src/f4staging/f4blk_142b50000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b59010
namespace f4m_142b59010 {
// src: PC_PDB_2019 0x1429ae440: bAllowLoadGrass. One definition, two functions: its dynamic initializer 0x1429ae440 and its atexit
// destructor 0x142b59010.
SettingT<INISettingCollection> bAllowLoadGrass("bAllowLoadGrass:Grass", false);
}   // namespace f4m_142b59010

// @f4 0x142b59050
namespace f4m_142b59050 {
// src: PC_PDB_2019 0x1429ae4a0: bDrawShaderGrass. One definition, two functions: its dynamic initializer 0x1429ae4a0 and its atexit
// destructor 0x142b59050.
SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);
}   // namespace f4m_142b59050

// @f4 0x142b59090
namespace f4m_142b59090 {
// src: PC_PDB_2019 0x1429ae500: bGenerateGrassDataFiles. One definition, two functions: its dynamic initializer 0x1429ae500 and its atexit
// destructor 0x142b59090.
SettingT<INISettingCollection> bGenerateGrassDataFiles("bGenerateGrassDataFiles:Grass", false);
}   // namespace f4m_142b59090

// @f4 0x142b590d0
namespace f4m_142b590d0 {
// src: PC_PDB_2019 0x1429ae560: bGrassPointLighting. One definition, two functions: its dynamic initializer 0x1429ae560 and its atexit
// destructor 0x142b590d0.
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);
}   // namespace f4m_142b590d0

// @f4 0x142b59120
namespace f4m_142b59120 {
// src: PC_PDB_2019 0x1429ae5c0: fGrassDefaultStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae5c0 and its atexit
// destructor 0x142b59120.
SettingT<INISettingCollection> fGrassDefaultStartFadeDistance("fGrassDefaultStartFadeDistance:Grass", 3500.0f);
}   // namespace f4m_142b59120

// @f4 0x142b59160
namespace f4m_142b59160 {
// src: PC_PDB_2019 0x1429ae630: fGrassFadeRange. One definition, two functions: its dynamic initializer 0x1429ae630 and its atexit
// destructor 0x142b59160.
SettingT<INISettingCollection> fGrassFadeRange("fGrassFadeRange:Grass", 1000.0f);
}   // namespace f4m_142b59160

// @f4 0x142b591a0
namespace f4m_142b591a0 {
// src: PC_PDB_2019 0x1429ae6a0: fGrassMaxStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae6a0 and its atexit
// destructor 0x142b591a0.
SettingT<INIPrefSettingCollection> fGrassMaxStartFadeDistance("fGrassMaxStartFadeDistance:Grass", 7000.0f);
}   // namespace f4m_142b591a0

// @f4 0x142b591e0
namespace f4m_142b591e0 {
// src: PC_PDB_2019 0x1429ae710: fGrassMinStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae710 and its atexit
// destructor 0x142b591e0.
SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance("fGrassMinStartFadeDistance:Grass", 1000.0f);
}   // namespace f4m_142b591e0

// @f4 0x142b59260
namespace f4m_142b59260 {
// src: PC_PDB_2019 0x1429ae800: fGrassWindMagnitudeMax. One definition, two functions: its dynamic initializer 0x1429ae800 and its atexit
// destructor 0x142b59260.
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);
}   // namespace f4m_142b59260

// @f4 0x142b592a0
namespace f4m_142b592a0 {
// src: PC_PDB_2019 0x1429ae870: fGrassWindMagnitudeMin. One definition, two functions: its dynamic initializer 0x1429ae870 and its atexit
// destructor 0x142b592a0.
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);
}   // namespace f4m_142b592a0

// @f4 0x142b592e0
namespace f4m_142b592e0 {
// src: PC_PDB_2019 0x1429ae8e0: iGrassCellRadiusINI. One definition, two functions: its dynamic initializer 0x1429ae8e0 and its atexit
// destructor 0x142b592e0.
SettingT<INISettingCollection> iGrassCellRadiusINI("iGrassCellRadius:Grass", 2);
}   // namespace f4m_142b592e0

// @f4 0x142b59320
namespace f4m_142b59320 {
// src: PC_PDB_2019 0x1429ae940: iMinGrassSize. One definition, two functions: its dynamic initializer 0x1429ae940 and its atexit
// destructor 0x142b59320.
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 20);
}   // namespace f4m_142b59320

// @f4 0x142b594a0
namespace f4m_142b594a0 {
// src: PC_PDB_2019 0x1429aecb0: fFurnitureCurbHeightPerc. One definition, two functions: its dynamic initializer 0x1429aecb0 and its atexit
// destructor 0x142b594a0.
SettingT<GameSettingCollection> fFurnitureCurbHeightPerc("fFurnitureCurbHeightPerc", 0.1f);
}   // namespace f4m_142b594a0

// @f4 0x142b594e0
namespace f4m_142b594e0 {
// src: PC_PDB_2019 0x1429aed20: fFurnitureUprightAngle. One definition, two functions: its dynamic initializer 0x1429aed20 and its atexit
// destructor 0x142b594e0.
SettingT<GameSettingCollection> fFurnitureUprightAngle("fFurnitureUprightAngle", 10.0f);
}   // namespace f4m_142b594e0

// @f4 0x142b59950
namespace f4m_142b59950 {
// src: PC_PDB_2019 0x1429af490: fLinePrimitiveWidth. One definition, two functions: its dynamic initializer 0x1429af490 and its atexit
// destructor 0x142b59950.
SettingT<INISettingCollection> fLinePrimitiveWidth("fLinePrimitiveWidth:Display", 8.0f);
}   // namespace f4m_142b59950

// @f4 0x142b59ae0
namespace f4m_142b59ae0 {
// src: PC_PDB_2019 0x1429af720: fBodyMorphWeaponAdjustMult. One definition, two functions: its dynamic initializer 0x1429af720 and its atexit
// destructor 0x142b59ae0.
SettingT<GameSettingCollection> fBodyMorphWeaponAdjustMult("fBodyMorphWeaponAdjustMult", 0.5f);
}   // namespace f4m_142b59ae0

// @f4 0x142b59b20
namespace f4m_142b59b20 {
// src: PC_PDB_2019 0x1429af810: sHandToHandIcon. One definition, two functions: its dynamic initializer 0x1429af810 and its atexit
// destructor 0x142b59b20.
SettingT<GameSettingCollection> sHandToHandIcon("sHandToHandIcon", "Icons\\Weapons\\HandToHand.dds");
}   // namespace f4m_142b59b20

// @f4 0x142b59b80
namespace f4m_142b59b80 {
// src: PC_PDB_2019 0x1429af930: bUseAttachRefController. One definition, two functions: its dynamic initializer 0x1429af930 and its atexit
// destructor 0x142b59b80.
SettingT<INISettingCollection> bUseAttachRefController("bUseAttachRefController:Animation", true);
}   // namespace f4m_142b59b80
