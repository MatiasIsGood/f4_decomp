// src/f4staging/f4blk_1429a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ae3e0
namespace f4m_1429ae3e0 {
// src: PC_PDB_2019 0x1429ae3e0: bAllowCreateGrass. One definition, two functions: its dynamic initializer 0x1429ae3e0 and its atexit
// destructor 0x142b58fd0.
SettingT<INISettingCollection> bAllowCreateGrass("bAllowCreateGrass:Grass", true);
}   // namespace f4m_1429ae3e0

// @f4 0x1429ae440
namespace f4m_1429ae440 {
// src: PC_PDB_2019 0x1429ae440: bAllowLoadGrass. One definition, two functions: its dynamic initializer 0x1429ae440 and its atexit
// destructor 0x142b59010.
SettingT<INISettingCollection> bAllowLoadGrass("bAllowLoadGrass:Grass", false);
}   // namespace f4m_1429ae440

// @f4 0x1429ae4a0
namespace f4m_1429ae4a0 {
// src: PC_PDB_2019 0x1429ae4a0: bDrawShaderGrass. One definition, two functions: its dynamic initializer 0x1429ae4a0 and its atexit
// destructor 0x142b59050.
SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);
}   // namespace f4m_1429ae4a0

// @f4 0x1429ae500
namespace f4m_1429ae500 {
// src: PC_PDB_2019 0x1429ae500: bGenerateGrassDataFiles. One definition, two functions: its dynamic initializer 0x1429ae500 and its atexit
// destructor 0x142b59090.
SettingT<INISettingCollection> bGenerateGrassDataFiles("bGenerateGrassDataFiles:Grass", false);
}   // namespace f4m_1429ae500

// @f4 0x1429ae560
namespace f4m_1429ae560 {
// src: PC_PDB_2019 0x1429ae560: bGrassPointLighting. One definition, two functions: its dynamic initializer 0x1429ae560 and its atexit
// destructor 0x142b590d0.
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);
}   // namespace f4m_1429ae560

// @f4 0x1429ae5c0
namespace f4m_1429ae5c0 {
// src: PC_PDB_2019 0x1429ae5c0: fGrassDefaultStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae5c0 and its atexit
// destructor 0x142b59120.
SettingT<INISettingCollection> fGrassDefaultStartFadeDistance("fGrassDefaultStartFadeDistance:Grass", 3500.0f);
}   // namespace f4m_1429ae5c0

// @f4 0x1429ae630
namespace f4m_1429ae630 {
// src: PC_PDB_2019 0x1429ae630: fGrassFadeRange. One definition, two functions: its dynamic initializer 0x1429ae630 and its atexit
// destructor 0x142b59160.
SettingT<INISettingCollection> fGrassFadeRange("fGrassFadeRange:Grass", 1000.0f);
}   // namespace f4m_1429ae630

// @f4 0x1429ae6a0
namespace f4m_1429ae6a0 {
// src: PC_PDB_2019 0x1429ae6a0: fGrassMaxStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae6a0 and its atexit
// destructor 0x142b591a0.
SettingT<INIPrefSettingCollection> fGrassMaxStartFadeDistance("fGrassMaxStartFadeDistance:Grass", 7000.0f);
}   // namespace f4m_1429ae6a0

// @f4 0x1429ae710
namespace f4m_1429ae710 {
// src: PC_PDB_2019 0x1429ae710: fGrassMinStartFadeDistance. One definition, two functions: its dynamic initializer 0x1429ae710 and its atexit
// destructor 0x142b591e0.
SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance("fGrassMinStartFadeDistance:Grass", 1000.0f);
}   // namespace f4m_1429ae710

// @f4 0x1429ae800
namespace f4m_1429ae800 {
// src: PC_PDB_2019 0x1429ae800: fGrassWindMagnitudeMax. One definition, two functions: its dynamic initializer 0x1429ae800 and its atexit
// destructor 0x142b59260.
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);
}   // namespace f4m_1429ae800

// @f4 0x1429ae870
namespace f4m_1429ae870 {
// src: PC_PDB_2019 0x1429ae870: fGrassWindMagnitudeMin. One definition, two functions: its dynamic initializer 0x1429ae870 and its atexit
// destructor 0x142b592a0.
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);
}   // namespace f4m_1429ae870

// @f4 0x1429ae8e0
namespace f4m_1429ae8e0 {
// src: PC_PDB_2019 0x1429ae8e0: iGrassCellRadiusINI. One definition, two functions: its dynamic initializer 0x1429ae8e0 and its atexit
// destructor 0x142b592e0.
SettingT<INISettingCollection> iGrassCellRadiusINI("iGrassCellRadius:Grass", 2);
}   // namespace f4m_1429ae8e0

// @f4 0x1429ae940
namespace f4m_1429ae940 {
// src: PC_PDB_2019 0x1429ae940: iMinGrassSize. One definition, two functions: its dynamic initializer 0x1429ae940 and its atexit
// destructor 0x142b59320.
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 20);
}   // namespace f4m_1429ae940
