// src/f4staging/f4blk_142a30000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3b030
namespace f4m_142a3b030 {
// src: PC_PDB_2019 0x142a3b030: fShockBoltSmallWidth. One definition, two functions: its dynamic initializer 0x142a3b030 and its atexit
// destructor 0x142ba84a0.
SettingT<GameSettingCollection> fShockBoltSmallWidth("fShockBoltSmallWidth", 3.0f);
}   // namespace f4m_142a3b030

// @f4 0x142a3b0a0
namespace f4m_142a3b0a0 {
// src: PC_PDB_2019 0x142a3b0a0: fShockBoltsLength. One definition, two functions: its dynamic initializer 0x142a3b0a0 and its atexit
// destructor 0x142ba84e0.
SettingT<GameSettingCollection> fShockBoltsLength("fShockBoltsLength", 1024.0f);
}   // namespace f4m_142a3b0a0

// @f4 0x142a3b110
namespace f4m_142a3b110 {
// src: PC_PDB_2019 0x142a3b110: fShockBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b110 and its atexit
// destructor 0x142ba8520.
SettingT<GameSettingCollection> fShockBoltsRadius("fShockBoltsRadius", 48.0f);
}   // namespace f4m_142a3b110

// @f4 0x142a3b180
namespace f4m_142a3b180 {
// src: PC_PDB_2019 0x142a3b180: fShockBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b180 and its atexit
// destructor 0x142ba8560.
SettingT<GameSettingCollection> fShockBoltsRadiusStrength("fShockBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142a3b180

// @f4 0x142a3b1f0
namespace f4m_142a3b1f0 {
// src: PC_PDB_2019 0x142a3b1f0: fShockBranchBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b1f0 and its atexit
// destructor 0x142ba85a0.
SettingT<GameSettingCollection> fShockBranchBoltsRadius("fShockBranchBoltsRadius", 24.0f);
}   // namespace f4m_142a3b1f0

// @f4 0x142a3b260
namespace f4m_142a3b260 {
// src: PC_PDB_2019 0x142a3b260: fShockBranchBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b260 and its atexit
// destructor 0x142ba85e0.
SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength("fShockBranchBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142a3b260

// @f4 0x142a3b2d0
namespace f4m_142a3b2d0 {
// src: PC_PDB_2019 0x142a3b2d0: fShockBranchLifetime. One definition, two functions: its dynamic initializer 0x142a3b2d0 and its atexit
// destructor 0x142ba8620.
SettingT<GameSettingCollection> fShockBranchLifetime("fShockBranchLifetime", 1.0f);
}   // namespace f4m_142a3b2d0

// @f4 0x142a3b340
namespace f4m_142a3b340 {
// src: PC_PDB_2019 0x142a3b340: fShockBranchSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b340 and its atexit
// destructor 0x142ba8660.
SettingT<GameSettingCollection> fShockBranchSegmentLength("fShockBranchSegmentLength", 32.0f);
}   // namespace f4m_142a3b340

// @f4 0x142a3b3b0
namespace f4m_142a3b3b0 {
// src: PC_PDB_2019 0x142a3b3b0: fShockBranchSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b3b0 and its atexit
// destructor 0x142ba86a0.
SettingT<GameSettingCollection> fShockBranchSegmentVariance("fShockBranchSegmentVariance", 20.0f);
}   // namespace f4m_142a3b3b0

// @f4 0x142a3b420
namespace f4m_142a3b420 {
// src: PC_PDB_2019 0x142a3b420: fShockBranchSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b420 and its atexit
// destructor 0x142ba86e0.
SettingT<GameSettingCollection> fShockBranchSubSegmentVariance("fSubSegmentVariance", 0.0f);
}   // namespace f4m_142a3b420

// @f4 0x142a3b500
namespace f4m_142a3b500 {
// src: PC_PDB_2019 0x142a3b500: fShockCoreColorB. One definition, two functions: its dynamic initializer 0x142a3b500 and its atexit
// destructor 0x142ba8760.
SettingT<GameSettingCollection> fShockCoreColorB("fShockCoreColorB", 1.0f);
}   // namespace f4m_142a3b500

// @f4 0x142a3b570
namespace f4m_142a3b570 {
// src: PC_PDB_2019 0x142a3b570: fShockCoreColorG. One definition, two functions: its dynamic initializer 0x142a3b570 and its atexit
// destructor 0x142ba87a0.
SettingT<GameSettingCollection> fShockCoreColorG("fShockCoreColorG", 1.0f);
}   // namespace f4m_142a3b570

// @f4 0x142a3b5e0
namespace f4m_142a3b5e0 {
// src: PC_PDB_2019 0x142a3b5e0: fShockCoreColorR. One definition, two functions: its dynamic initializer 0x142a3b5e0 and its atexit
// destructor 0x142ba87e0.
SettingT<GameSettingCollection> fShockCoreColorR("fShockCoreColorR", 1.0f);
}   // namespace f4m_142a3b5e0

// @f4 0x142a3b650
namespace f4m_142a3b650 {
// src: PC_PDB_2019 0x142a3b650: fShockGlowColorB. One definition, two functions: its dynamic initializer 0x142a3b650 and its atexit
// destructor 0x142ba8820.
SettingT<GameSettingCollection> fShockGlowColorB("fShockGlowColorB", 1.0f);
}   // namespace f4m_142a3b650

// @f4 0x142a3b6c0
namespace f4m_142a3b6c0 {
// src: PC_PDB_2019 0x142a3b6c0: fShockGlowColorG. One definition, two functions: its dynamic initializer 0x142a3b6c0 and its atexit
// destructor 0x142ba8860.
SettingT<GameSettingCollection> fShockGlowColorG("fShockGlowColorG", 0.6f);
}   // namespace f4m_142a3b6c0

// @f4 0x142a3b730
namespace f4m_142a3b730 {
// src: PC_PDB_2019 0x142a3b730: fShockGlowColorR. One definition, two functions: its dynamic initializer 0x142a3b730 and its atexit
// destructor 0x142ba88a0.
SettingT<GameSettingCollection> fShockGlowColorR("fShockGlowColorR", 0.0f);
}   // namespace f4m_142a3b730

// @f4 0x142a3b7a0
namespace f4m_142a3b7a0 {
// src: PC_PDB_2019 0x142a3b7a0: fShockSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b7a0 and its atexit
// destructor 0x142ba88e0.
SettingT<GameSettingCollection> fShockSegmentLength("fShockSegmentLength", 32.0f);
}   // namespace f4m_142a3b7a0

// @f4 0x142a3b810
namespace f4m_142a3b810 {
// src: PC_PDB_2019 0x142a3b810: fShockSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b810 and its atexit
// destructor 0x142ba8920.
SettingT<GameSettingCollection> fShockSegmentVariance("fShockSegmentVariance", 20.0f);
}   // namespace f4m_142a3b810

// @f4 0x142a3b880
namespace f4m_142a3b880 {
// src: PC_PDB_2019 0x142a3b880: fShockSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b880 and its atexit
// destructor 0x142ba8960.
SettingT<GameSettingCollection> fShockSubSegmentVariance("fShockSubSegmentVariance", 0.0f);
}   // namespace f4m_142a3b880

// @f4 0x142a3b8f0
namespace f4m_142a3b8f0 {
// src: PC_PDB_2019 0x142a3b8f0: fShoutTime1. One definition, two functions: its dynamic initializer 0x142a3b8f0 and its atexit
// destructor 0x142ba89a0.
SettingT<GameSettingCollection> fShoutTime1("fShoutTime1", 0.2f);
}   // namespace f4m_142a3b8f0

// @f4 0x142a3b960
namespace f4m_142a3b960 {
// src: PC_PDB_2019 0x142a3b960: fShoutTime2. One definition, two functions: its dynamic initializer 0x142a3b960 and its atexit
// destructor 0x142ba89e0.
SettingT<GameSettingCollection> fShoutTime2("fShoutTime2", 0.9f);
}   // namespace f4m_142a3b960

// @f4 0x142a3b9d0
namespace f4m_142a3b9d0 {
// src: PC_PDB_2019 0x142a3b9d0: fShoutTimeout. One definition, two functions: its dynamic initializer 0x142a3b9d0 and its atexit
// destructor 0x142ba8a20.
SettingT<GameSettingCollection> fShoutTimeout("fShoutTimeout", 8.0f);
}   // namespace f4m_142a3b9d0

// @f4 0x142a3ba80
namespace f4m_142a3ba80 {
// src: PC_PDB_2019 0x142a3ba80: fSpellmakingGoldMult. One definition, two functions: its dynamic initializer 0x142a3ba80 and its atexit
// destructor 0x142ba8a60.
SettingT<GameSettingCollection> fSpellmakingGoldMult("fSpellmakingGoldMult", 1.0f);
}   // namespace f4m_142a3ba80

// @f4 0x142a3baf0
namespace f4m_142a3baf0 {
// src: PC_PDB_2019 0x142a3baf0: fSummonDistanceCheckThreshold. One definition, two functions: its dynamic initializer 0x142a3baf0 and its atexit
// destructor 0x142ba8aa0.
SettingT<GameSettingCollection> fSummonDistanceCheckThreshold("fSummonDistanceCheckThreshold", 750.0f);
}   // namespace f4m_142a3baf0

// @f4 0x142a3bb60
namespace f4m_142a3bb60 {
// src: PC_PDB_2019 0x142a3bb60: fSummonedCreatureSearchRadius. One definition, two functions: its dynamic initializer 0x142a3bb60 and its atexit
// destructor 0x142ba8ae0.
SettingT<GameSettingCollection> fSummonedCreatureSearchRadius("fSummonedCreatureSearchRadius", 512.0f);
}   // namespace f4m_142a3bb60

// @f4 0x142a3bbd0
namespace f4m_142a3bbd0 {
// src: PC_PDB_2019 0x142a3bbd0: fVANSButtonHeldThreshold. One definition, two functions: its dynamic initializer 0x142a3bbd0 and its atexit
// destructor 0x142ba8b20.
SettingT<GameSettingCollection> fVANSButtonHeldThreshold("fVANSButtonHeldThreshold", 0.25f);
}   // namespace f4m_142a3bbd0

// @f4 0x142a3bc40
namespace f4m_142a3bc40 {
// src: PC_PDB_2019 0x142a3bc40: fWardAngleForExplosions. One definition, two functions: its dynamic initializer 0x142a3bc40 and its atexit
// destructor 0x142ba8b60.
SettingT<GameSettingCollection> fWardAngleForExplosions("fWardAngleForExplosions", 90.0f);
}   // namespace f4m_142a3bc40

// @f4 0x142a3bcb0
namespace f4m_142a3bcb0 {
// src: PC_PDB_2019 0x142a3bcb0: fWortAlchmult. One definition, two functions: its dynamic initializer 0x142a3bcb0 and its atexit
// destructor 0x142ba8ba0.
SettingT<GameSettingCollection> fWortAlchmult("fWortalchmult", 1.0f);
}   // namespace f4m_142a3bcb0

// @f4 0x142a3bd20
namespace f4m_142a3bd20 {
// src: PC_PDB_2019 0x142a3bd20: fWortFailSkillUseMagnitude. One definition, two functions: its dynamic initializer 0x142a3bd20 and its atexit
// destructor 0x142ba8be0.
SettingT<GameSettingCollection> fWortFailSkillUseMagnitude("fWortFailSkillUseMagnitude", 1.0f);
}   // namespace f4m_142a3bd20

// @f4 0x142a3bd90
namespace f4m_142a3bd90 {
// src: PC_PDB_2019 0x142a3bd90: fWortStrMult. One definition, two functions: its dynamic initializer 0x142a3bd90 and its atexit
// destructor 0x142ba8c20.
SettingT<GameSettingCollection> fWortStrMult("fWortStrMult", 0.2f);
}   // namespace f4m_142a3bd90

// @f4 0x142a3be00
namespace f4m_142a3be00 {
// src: PC_PDB_2019 0x142a3be00: fWortcraftChanceIntDenom. One definition, two functions: its dynamic initializer 0x142a3be00 and its atexit
// destructor 0x142ba8c60.
SettingT<GameSettingCollection> fWortcraftChanceIntDenom("fWortcraftChanceIntDenom", 5.0f);
}   // namespace f4m_142a3be00

// @f4 0x142a3be70
namespace f4m_142a3be70 {
// src: PC_PDB_2019 0x142a3be70: fWortcraftChanceLuckDenom. One definition, two functions: its dynamic initializer 0x142a3be70 and its atexit
// destructor 0x142ba8ca0.
SettingT<GameSettingCollection> fWortcraftChanceLuckDenom("fWortcraftChanceLuckDenom", 10.0f);
}   // namespace f4m_142a3be70

// @f4 0x142a3bee0
namespace f4m_142a3bee0 {
// src: PC_PDB_2019 0x142a3bee0: fWortcraftStrChanceDenom. One definition, two functions: its dynamic initializer 0x142a3bee0 and its atexit
// destructor 0x142ba8ce0.
SettingT<GameSettingCollection> fWortcraftStrChanceDenom("fWortcraftStrChanceDenom", 4.0f);
}   // namespace f4m_142a3bee0

// @f4 0x142a3bf50
namespace f4m_142a3bf50 {
// src: PC_PDB_2019 0x142a3bf50: fWortcraftStrCostDenom. One definition, two functions: its dynamic initializer 0x142a3bf50 and its atexit
// destructor 0x142ba8d20.
SettingT<GameSettingCollection> fWortcraftStrCostDenom("fWortcraftStrCostDenom", 10.0f);
}   // namespace f4m_142a3bf50
