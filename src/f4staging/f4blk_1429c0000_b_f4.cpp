// src/f4staging/f4blk_1429c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429cb230
namespace f4m_1429cb230 {
// src: PC_PDB_2019 0x1429cb230: bBackgroundCellLoads. One definition, two functions: its dynamic initializer 0x1429cb230 and its atexit
// destructor 0x142b68770.
SettingT<INISettingCollection> bBackgroundCellLoads("bBackgroundCellLoads:BackgroundLoad", true);
}   // namespace f4m_1429cb230

// @f4 0x1429cb4a0
namespace f4m_1429cb4a0 {
// src: PC_PDB_2019 0x1429cb4a0: bShouldUseDialogueImageSpace. One definition, two functions: its dynamic initializer 0x1429cb4a0 and its atexit
// destructor 0x142b688f0.
SettingT<INISettingCollection> bShouldUseDialogueImageSpace("bShouldUseDialogueImageSpace:Imagespace", true);
}   // namespace f4m_1429cb4a0

// @f4 0x1429cb6f0
namespace f4m_1429cb6f0 {
// src: PC_PDB_2019 0x1429cb6f0: bCurrentCellOnly. One definition, two functions: its dynamic initializer 0x1429cb6f0 and its atexit
// destructor 0x142b68aa0.
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);
}   // namespace f4m_1429cb6f0

// @f4 0x1429cb750
namespace f4m_1429cb750 {
// src: PC_PDB_2019 0x1429cb750: bDisableLandTextureLoad. One definition, two functions: its dynamic initializer 0x1429cb750 and its atexit
// destructor 0x142b68ae0.
SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);
}   // namespace f4m_1429cb750

// @f4 0x1429cb7b0
namespace f4m_1429cb7b0 {
// src: PC_PDB_2019 0x1429cb7b0: bDrawQuadBorders. One definition, two functions: its dynamic initializer 0x1429cb7b0 and its atexit
// destructor 0x142b68b20.
SettingT<INISettingCollection> bDrawQuadBorders("bDrawQuadBorders:Landscape", true);
}   // namespace f4m_1429cb7b0

// @f4 0x1429cb830
namespace f4m_1429cb830 {
// src: PC_PDB_2019 0x1429cb830: fLandBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb830 and its atexit
// destructor 0x142b68b60.
SettingT<INISettingCollection> fLandBorderHeightFt("fLandBorderHeightFt:Landscape", 1.0f);
}   // namespace f4m_1429cb830

// @f4 0x1429cb8a0
namespace f4m_1429cb8a0 {
// src: PC_PDB_2019 0x1429cb8a0: fLandFriction. One definition, two functions: its dynamic initializer 0x1429cb8a0 and its atexit
// destructor 0x142b68ba0.
SettingT<INISettingCollection> fLandFriction("fLandFriction:Landscape", 2.5f);
}   // namespace f4m_1429cb8a0

// @f4 0x1429cb910
namespace f4m_1429cb910 {
// src: PC_PDB_2019 0x1429cb910: fLandTextureTilingMult. One definition, two functions: its dynamic initializer 0x1429cb910 and its atexit
// destructor 0x142b68be0.
SettingT<INISettingCollection> fLandTextureTilingMult("fLandTextureTilingMult:Landscape", 1.5f);
}   // namespace f4m_1429cb910

// @f4 0x1429cb980
namespace f4m_1429cb980 {
// src: PC_PDB_2019 0x1429cb980: fQuadBorderHeightFt. One definition, two functions: its dynamic initializer 0x1429cb980 and its atexit
// destructor 0x142b68c20.
SettingT<INISettingCollection> fQuadBorderHeightFt("fQuadBorderHeightFt:Landscape", 0.5f);
}   // namespace f4m_1429cb980

// @f4 0x1429cb9f0
namespace f4m_1429cb9f0 {
// src: PC_PDB_2019 0x1429cb9f0: fTexturePctThreshold. One definition, two functions: its dynamic initializer 0x1429cb9f0 and its atexit
// destructor 0x142b68c60.
SettingT<INISettingCollection> fTexturePctThreshold("fTexturePctThreshold:Grass", 0.005f);
}   // namespace f4m_1429cb9f0

// @f4 0x1429cba60
namespace f4m_1429cba60 {
// src: PC_PDB_2019 0x1429cba60: iLandBorder1B. One definition, two functions: its dynamic initializer 0x1429cba60 and its atexit
// destructor 0x142b68ca0.
SettingT<INISettingCollection> iLandBorder1B("iLandBorder1B:Landscape", 0);
}   // namespace f4m_1429cba60

// @f4 0x1429cbac0
namespace f4m_1429cbac0 {
// src: PC_PDB_2019 0x1429cbac0: iLandBorder1G. One definition, two functions: its dynamic initializer 0x1429cbac0 and its atexit
// destructor 0x142b68ce0.
SettingT<INISettingCollection> iLandBorder1G("iLandBorder1G:Landscape", 255);
}   // namespace f4m_1429cbac0

// @f4 0x1429cbb20
namespace f4m_1429cbb20 {
// src: PC_PDB_2019 0x1429cbb20: iLandBorder1R. One definition, two functions: its dynamic initializer 0x1429cbb20 and its atexit
// destructor 0x142b68d20.
SettingT<INISettingCollection> iLandBorder1R("iLandBorder1R:Landscape", 255);
}   // namespace f4m_1429cbb20

// @f4 0x1429cbb80
namespace f4m_1429cbb80 {
// src: PC_PDB_2019 0x1429cbb80: iLandBorder2B. One definition, two functions: its dynamic initializer 0x1429cbb80 and its atexit
// destructor 0x142b68d60.
SettingT<INISettingCollection> iLandBorder2B("iLandBorder2B:Landscape", 0);
}   // namespace f4m_1429cbb80

// @f4 0x1429cbbe0
namespace f4m_1429cbbe0 {
// src: PC_PDB_2019 0x1429cbbe0: iLandBorder2G. One definition, two functions: its dynamic initializer 0x1429cbbe0 and its atexit
// destructor 0x142b68da0.
SettingT<INISettingCollection> iLandBorder2G("iLandBorder2G:Landscape", 0);
}   // namespace f4m_1429cbbe0

// @f4 0x1429cbc40
namespace f4m_1429cbc40 {
// src: PC_PDB_2019 0x1429cbc40: iLandBorder2R. One definition, two functions: its dynamic initializer 0x1429cbc40 and its atexit
// destructor 0x142b68de0.
SettingT<INISettingCollection> iLandBorder2R("iLandBorder2R:Landscape", 0);
}   // namespace f4m_1429cbc40

// @f4 0x1429cbca0
namespace f4m_1429cbca0 {
// src: PC_PDB_2019 0x1429cbca0: iMaxGrassTypesPerTexture. One definition, two functions: its dynamic initializer 0x1429cbca0 and its atexit
// destructor 0x142b68e20.
SettingT<INISettingCollection> iMaxGrassTypesPerTexture("iMaxGrassTypesPerTexure:Grass", 2);
}   // namespace f4m_1429cbca0

// @f4 0x1429cbd00
namespace f4m_1429cbd00 {
// src: PC_PDB_2019 0x1429cbd00: iQuadBorderB. One definition, two functions: its dynamic initializer 0x1429cbd00 and its atexit
// destructor 0x142b68e60.
SettingT<INISettingCollection> iQuadBorderB("iQuadBorderB:Landscape", 255);
}   // namespace f4m_1429cbd00

// @f4 0x1429cbd60
namespace f4m_1429cbd60 {
// src: PC_PDB_2019 0x1429cbd60: iQuadBorderG. One definition, two functions: its dynamic initializer 0x1429cbd60 and its atexit
// destructor 0x142b68ea0.
SettingT<INISettingCollection> iQuadBorderG("iQuadBorderG:Landscape", 255);
}   // namespace f4m_1429cbd60

// @f4 0x1429cbdc0
namespace f4m_1429cbdc0 {
// src: PC_PDB_2019 0x1429cbdc0: iQuadBorderR. One definition, two functions: its dynamic initializer 0x1429cbdc0 and its atexit
// destructor 0x142b68ee0.
SettingT<INISettingCollection> iQuadBorderR("iQuadBorderR:Landscape", 0);
}   // namespace f4m_1429cbdc0
