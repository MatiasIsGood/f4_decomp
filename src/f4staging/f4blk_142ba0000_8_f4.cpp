// src/f4staging/f4blk_142ba0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba8020
namespace f4m_142ba8020 {
// src: PC_PDB_2019 0x142a3a830: fMagicTelekinesisThrowAccelerate. One definition, two functions: its dynamic initializer 0x142a3a830 and its atexit
// destructor 0x142ba8020.
SettingT<GameSettingCollection> fMagicTelekinesisThrowAccelerate("fMagicTelekinesisThrowAccelerate", 10.0f);
}   // namespace f4m_142ba8020

// @f4 0x142ba8060
namespace f4m_142ba8060 {
// src: PC_PDB_2019 0x142a3a8a0: fMagicTelekinesisThrowMax. One definition, two functions: its dynamic initializer 0x142a3a8a0 and its atexit
// destructor 0x142ba8060.
SettingT<GameSettingCollection> fMagicTelekinesisThrowMax("fMagicTelekinesisThrowMax", 30.0f);
}   // namespace f4m_142ba8060

// @f4 0x142ba80a0
namespace f4m_142ba80a0 {
// src: PC_PDB_2019 0x142a3a910: fMagicTrackingLimit. One definition, two functions: its dynamic initializer 0x142a3a910 and its atexit
// destructor 0x142ba80a0.
SettingT<GameSettingCollection> fMagicTrackingLimit("fMagicTrackingLimit", 3.0f);
}   // namespace f4m_142ba80a0

// @f4 0x142ba80e0
namespace f4m_142ba80e0 {
// src: PC_PDB_2019 0x142a3a980: fMagicTrackingLimitComplex. One definition, two functions: its dynamic initializer 0x142a3a980 and its atexit
// destructor 0x142ba80e0.
SettingT<GameSettingCollection> fMagicTrackingLimitComplex("fMagicTrackingLimitComplex", 1.0f);
}   // namespace f4m_142ba80e0

// @f4 0x142ba8120
namespace f4m_142ba8120 {
// src: PC_PDB_2019 0x142a3a9f0: fMagicTrackingMultBall. One definition, two functions: its dynamic initializer 0x142a3a9f0 and its atexit
// destructor 0x142ba8120.
SettingT<GameSettingCollection> fMagicTrackingMultBall("fMagicTrackingMultBall", 1.0f);
}   // namespace f4m_142ba8120

// @f4 0x142ba8160
namespace f4m_142ba8160 {
// src: PC_PDB_2019 0x142a3aa60: fMagicTrackingMultBolt. One definition, two functions: its dynamic initializer 0x142a3aa60 and its atexit
// destructor 0x142ba8160.
SettingT<GameSettingCollection> fMagicTrackingMultBolt("fMagicTrackingMultBolt", 0.5f);
}   // namespace f4m_142ba8160

// @f4 0x142ba81a0
namespace f4m_142ba81a0 {
// src: PC_PDB_2019 0x142a3aad0: fMagicTrackingMultFog. One definition, two functions: its dynamic initializer 0x142a3aad0 and its atexit
// destructor 0x142ba81a0.
SettingT<GameSettingCollection> fMagicTrackingMultFog("fMagicTrackingMultFog", 1.0f);
}   // namespace f4m_142ba81a0

// @f4 0x142ba81e0
namespace f4m_142ba81e0 {
// src: PC_PDB_2019 0x142a3ab40: fMagicUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a3ab40 and its atexit
// destructor 0x142ba81e0.
SettingT<GameSettingCollection> fMagicUnitsPerFoot("fMagicUnitsPerFoot", 22.0f);
}   // namespace f4m_142ba81e0

// @f4 0x142ba8220
namespace f4m_142ba8220 {
// src: PC_PDB_2019 0x142a3abb0: fMagicVACNoPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3abb0 and its atexit
// destructor 0x142ba8220.
SettingT<GameSettingCollection> fMagicVACNoPartTargetedMult("fMagicVACNoPartTargetedMult", 0.1f);
}   // namespace f4m_142ba8220

// @f4 0x142ba8260
namespace f4m_142ba8260 {
// src: PC_PDB_2019 0x142a3ac20: fMagicVACPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3ac20 and its atexit
// destructor 0x142ba8260.
SettingT<GameSettingCollection> fMagicVACPartTargetedMult("fMagicVACPartTargetedMult", 0.1f);
}   // namespace f4m_142ba8260

// @f4 0x142ba82a0
namespace f4m_142ba82a0 {
// src: PC_PDB_2019 0x142a3ac90: fMagicWardPowerMaxBase. One definition, two functions: its dynamic initializer 0x142a3ac90 and its atexit
// destructor 0x142ba82a0.
SettingT<GameSettingCollection> fMagicWardPowerMaxBase("fMagicWardPowerMaxBase", 0.5f);
}   // namespace f4m_142ba82a0

// @f4 0x142ba82e0
namespace f4m_142ba82e0 {
// src: PC_PDB_2019 0x142a3ad00: fMagicWardPowerMaxMult. One definition, two functions: its dynamic initializer 0x142a3ad00 and its atexit
// destructor 0x142ba82e0.
SettingT<GameSettingCollection> fMagicWardPowerMaxMult("fMagicWardPowerMaxMult", 0.0f);
}   // namespace f4m_142ba82e0

// @f4 0x142ba8320
namespace f4m_142ba8320 {
// src: PC_PDB_2019 0x142a3ad70: fMagickaReturnBase. One definition, two functions: its dynamic initializer 0x142a3ad70 and its atexit
// destructor 0x142ba8320.
SettingT<GameSettingCollection> fMagickaReturnBase("fMagickaReturnBase", 0.75f);
}   // namespace f4m_142ba8320

// @f4 0x142ba8360
namespace f4m_142ba8360 {
// src: PC_PDB_2019 0x142a3ade0: fMagickaReturnMult. One definition, two functions: its dynamic initializer 0x142a3ade0 and its atexit
// destructor 0x142ba8360.
SettingT<GameSettingCollection> fMagickaReturnMult("fMagickaReturnMult", 0.02f);
}   // namespace f4m_142ba8360

// @f4 0x142ba83a0
namespace f4m_142ba83a0 {
// src: PC_PDB_2019 0x142a3ae70: fModelReferenceEffectMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a3ae70 and its atexit
// destructor 0x142ba83a0.
SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime("fModelReferenceEffectMaxWaitTime", 3.0f);
}   // namespace f4m_142ba83a0

// @f4 0x142ba83e0
namespace f4m_142ba83e0 {
// src: PC_PDB_2019 0x142a3aee0: fReflectedAbsorbChanceReduction. One definition, two functions: its dynamic initializer 0x142a3aee0 and its atexit
// destructor 0x142ba83e0.
SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction("fReflectedAbsorbChanceReduction", 0.5f);
}   // namespace f4m_142ba83e0

// @f4 0x142ba8420
namespace f4m_142ba8420 {
// src: PC_PDB_2019 0x142a3af50: fScrollCostMult. One definition, two functions: its dynamic initializer 0x142a3af50 and its atexit
// destructor 0x142ba8420.
SettingT<GameSettingCollection> fScrollCostMult("fScrollCostMult", 0.5f);
}   // namespace f4m_142ba8420

// @f4 0x142ba8460
namespace f4m_142ba8460 {
// src: PC_PDB_2019 0x142a3afc0: fShockBoltGrowWidth. One definition, two functions: its dynamic initializer 0x142a3afc0 and its atexit
// destructor 0x142ba8460.
SettingT<GameSettingCollection> fShockBoltGrowWidth("fShockBoltGrowWidth", 1.0f);
}   // namespace f4m_142ba8460

// @f4 0x142ba84a0
namespace f4m_142ba84a0 {
// src: PC_PDB_2019 0x142a3b030: fShockBoltSmallWidth. One definition, two functions: its dynamic initializer 0x142a3b030 and its atexit
// destructor 0x142ba84a0.
SettingT<GameSettingCollection> fShockBoltSmallWidth("fShockBoltSmallWidth", 3.0f);
}   // namespace f4m_142ba84a0

// @f4 0x142ba84e0
namespace f4m_142ba84e0 {
// src: PC_PDB_2019 0x142a3b0a0: fShockBoltsLength. One definition, two functions: its dynamic initializer 0x142a3b0a0 and its atexit
// destructor 0x142ba84e0.
SettingT<GameSettingCollection> fShockBoltsLength("fShockBoltsLength", 1024.0f);
}   // namespace f4m_142ba84e0

// @f4 0x142ba8520
namespace f4m_142ba8520 {
// src: PC_PDB_2019 0x142a3b110: fShockBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b110 and its atexit
// destructor 0x142ba8520.
SettingT<GameSettingCollection> fShockBoltsRadius("fShockBoltsRadius", 48.0f);
}   // namespace f4m_142ba8520

// @f4 0x142ba8560
namespace f4m_142ba8560 {
// src: PC_PDB_2019 0x142a3b180: fShockBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b180 and its atexit
// destructor 0x142ba8560.
SettingT<GameSettingCollection> fShockBoltsRadiusStrength("fShockBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142ba8560

// @f4 0x142ba85a0
namespace f4m_142ba85a0 {
// src: PC_PDB_2019 0x142a3b1f0: fShockBranchBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b1f0 and its atexit
// destructor 0x142ba85a0.
SettingT<GameSettingCollection> fShockBranchBoltsRadius("fShockBranchBoltsRadius", 24.0f);
}   // namespace f4m_142ba85a0

// @f4 0x142ba85e0
namespace f4m_142ba85e0 {
// src: PC_PDB_2019 0x142a3b260: fShockBranchBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b260 and its atexit
// destructor 0x142ba85e0.
SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength("fShockBranchBoltsRadiusStrength", 3.0f);
}   // namespace f4m_142ba85e0

// @f4 0x142ba8620
namespace f4m_142ba8620 {
// src: PC_PDB_2019 0x142a3b2d0: fShockBranchLifetime. One definition, two functions: its dynamic initializer 0x142a3b2d0 and its atexit
// destructor 0x142ba8620.
SettingT<GameSettingCollection> fShockBranchLifetime("fShockBranchLifetime", 1.0f);
}   // namespace f4m_142ba8620

// @f4 0x142ba8660
namespace f4m_142ba8660 {
// src: PC_PDB_2019 0x142a3b340: fShockBranchSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b340 and its atexit
// destructor 0x142ba8660.
SettingT<GameSettingCollection> fShockBranchSegmentLength("fShockBranchSegmentLength", 32.0f);
}   // namespace f4m_142ba8660

// @f4 0x142ba86a0
namespace f4m_142ba86a0 {
// src: PC_PDB_2019 0x142a3b3b0: fShockBranchSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b3b0 and its atexit
// destructor 0x142ba86a0.
SettingT<GameSettingCollection> fShockBranchSegmentVariance("fShockBranchSegmentVariance", 20.0f);
}   // namespace f4m_142ba86a0

// @f4 0x142ba86e0
namespace f4m_142ba86e0 {
// src: PC_PDB_2019 0x142a3b420: fShockBranchSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b420 and its atexit
// destructor 0x142ba86e0.
SettingT<GameSettingCollection> fShockBranchSubSegmentVariance("fSubSegmentVariance", 0.0f);
}   // namespace f4m_142ba86e0

// @f4 0x142ba8720
namespace f4m_142ba8720 {
// src: PC_PDB_2019 0x142a3b490: fShockCastVOffset. One definition, two functions: its dynamic initializer 0x142a3b490 and its atexit
// destructor 0x142ba8720.
SettingT<GameSettingCollection> fShockCastVOffset("fShockCastVOffset", -5.0f);
}   // namespace f4m_142ba8720

// @f4 0x142ba8760
namespace f4m_142ba8760 {
// src: PC_PDB_2019 0x142a3b500: fShockCoreColorB. One definition, two functions: its dynamic initializer 0x142a3b500 and its atexit
// destructor 0x142ba8760.
SettingT<GameSettingCollection> fShockCoreColorB("fShockCoreColorB", 1.0f);
}   // namespace f4m_142ba8760

// @f4 0x142ba87a0
namespace f4m_142ba87a0 {
// src: PC_PDB_2019 0x142a3b570: fShockCoreColorG. One definition, two functions: its dynamic initializer 0x142a3b570 and its atexit
// destructor 0x142ba87a0.
SettingT<GameSettingCollection> fShockCoreColorG("fShockCoreColorG", 1.0f);
}   // namespace f4m_142ba87a0

// @f4 0x142ba87e0
namespace f4m_142ba87e0 {
// src: PC_PDB_2019 0x142a3b5e0: fShockCoreColorR. One definition, two functions: its dynamic initializer 0x142a3b5e0 and its atexit
// destructor 0x142ba87e0.
SettingT<GameSettingCollection> fShockCoreColorR("fShockCoreColorR", 1.0f);
}   // namespace f4m_142ba87e0

// @f4 0x142ba8820
namespace f4m_142ba8820 {
// src: PC_PDB_2019 0x142a3b650: fShockGlowColorB. One definition, two functions: its dynamic initializer 0x142a3b650 and its atexit
// destructor 0x142ba8820.
SettingT<GameSettingCollection> fShockGlowColorB("fShockGlowColorB", 1.0f);
}   // namespace f4m_142ba8820

// @f4 0x142ba8860
namespace f4m_142ba8860 {
// src: PC_PDB_2019 0x142a3b6c0: fShockGlowColorG. One definition, two functions: its dynamic initializer 0x142a3b6c0 and its atexit
// destructor 0x142ba8860.
SettingT<GameSettingCollection> fShockGlowColorG("fShockGlowColorG", 0.6f);
}   // namespace f4m_142ba8860

// @f4 0x142ba88a0
namespace f4m_142ba88a0 {
// src: PC_PDB_2019 0x142a3b730: fShockGlowColorR. One definition, two functions: its dynamic initializer 0x142a3b730 and its atexit
// destructor 0x142ba88a0.
SettingT<GameSettingCollection> fShockGlowColorR("fShockGlowColorR", 0.0f);
}   // namespace f4m_142ba88a0

// @f4 0x142ba88e0
namespace f4m_142ba88e0 {
// src: PC_PDB_2019 0x142a3b7a0: fShockSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b7a0 and its atexit
// destructor 0x142ba88e0.
SettingT<GameSettingCollection> fShockSegmentLength("fShockSegmentLength", 32.0f);
}   // namespace f4m_142ba88e0

// @f4 0x142ba8920
namespace f4m_142ba8920 {
// src: PC_PDB_2019 0x142a3b810: fShockSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b810 and its atexit
// destructor 0x142ba8920.
SettingT<GameSettingCollection> fShockSegmentVariance("fShockSegmentVariance", 20.0f);
}   // namespace f4m_142ba8920

// @f4 0x142ba8960
namespace f4m_142ba8960 {
// src: PC_PDB_2019 0x142a3b880: fShockSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b880 and its atexit
// destructor 0x142ba8960.
SettingT<GameSettingCollection> fShockSubSegmentVariance("fShockSubSegmentVariance", 0.0f);
}   // namespace f4m_142ba8960

// @f4 0x142ba89a0
namespace f4m_142ba89a0 {
// src: PC_PDB_2019 0x142a3b8f0: fShoutTime1. One definition, two functions: its dynamic initializer 0x142a3b8f0 and its atexit
// destructor 0x142ba89a0.
SettingT<GameSettingCollection> fShoutTime1("fShoutTime1", 0.2f);
}   // namespace f4m_142ba89a0

// @f4 0x142ba89e0
namespace f4m_142ba89e0 {
// src: PC_PDB_2019 0x142a3b960: fShoutTime2. One definition, two functions: its dynamic initializer 0x142a3b960 and its atexit
// destructor 0x142ba89e0.
SettingT<GameSettingCollection> fShoutTime2("fShoutTime2", 0.9f);
}   // namespace f4m_142ba89e0

// @f4 0x142ba8a20
namespace f4m_142ba8a20 {
// src: PC_PDB_2019 0x142a3b9d0: fShoutTimeout. One definition, two functions: its dynamic initializer 0x142a3b9d0 and its atexit
// destructor 0x142ba8a20.
SettingT<GameSettingCollection> fShoutTimeout("fShoutTimeout", 8.0f);
}   // namespace f4m_142ba8a20

// @f4 0x142ba8a60
namespace f4m_142ba8a60 {
// src: PC_PDB_2019 0x142a3ba80: fSpellmakingGoldMult. One definition, two functions: its dynamic initializer 0x142a3ba80 and its atexit
// destructor 0x142ba8a60.
SettingT<GameSettingCollection> fSpellmakingGoldMult("fSpellmakingGoldMult", 1.0f);
}   // namespace f4m_142ba8a60

// @f4 0x142ba8aa0
namespace f4m_142ba8aa0 {
// src: PC_PDB_2019 0x142a3baf0: fSummonDistanceCheckThreshold. One definition, two functions: its dynamic initializer 0x142a3baf0 and its atexit
// destructor 0x142ba8aa0.
SettingT<GameSettingCollection> fSummonDistanceCheckThreshold("fSummonDistanceCheckThreshold", 750.0f);
}   // namespace f4m_142ba8aa0

// @f4 0x142ba8ae0
namespace f4m_142ba8ae0 {
// src: PC_PDB_2019 0x142a3bb60: fSummonedCreatureSearchRadius. One definition, two functions: its dynamic initializer 0x142a3bb60 and its atexit
// destructor 0x142ba8ae0.
SettingT<GameSettingCollection> fSummonedCreatureSearchRadius("fSummonedCreatureSearchRadius", 512.0f);
}   // namespace f4m_142ba8ae0

// @f4 0x142ba8b20
namespace f4m_142ba8b20 {
// src: PC_PDB_2019 0x142a3bbd0: fVANSButtonHeldThreshold. One definition, two functions: its dynamic initializer 0x142a3bbd0 and its atexit
// destructor 0x142ba8b20.
SettingT<GameSettingCollection> fVANSButtonHeldThreshold("fVANSButtonHeldThreshold", 0.25f);
}   // namespace f4m_142ba8b20

// @f4 0x142ba8b60
namespace f4m_142ba8b60 {
// src: PC_PDB_2019 0x142a3bc40: fWardAngleForExplosions. One definition, two functions: its dynamic initializer 0x142a3bc40 and its atexit
// destructor 0x142ba8b60.
SettingT<GameSettingCollection> fWardAngleForExplosions("fWardAngleForExplosions", 90.0f);
}   // namespace f4m_142ba8b60

// @f4 0x142ba8ba0
namespace f4m_142ba8ba0 {
// src: PC_PDB_2019 0x142a3bcb0: fWortAlchmult. One definition, two functions: its dynamic initializer 0x142a3bcb0 and its atexit
// destructor 0x142ba8ba0.
SettingT<GameSettingCollection> fWortAlchmult("fWortalchmult", 1.0f);
}   // namespace f4m_142ba8ba0

// @f4 0x142ba8be0
namespace f4m_142ba8be0 {
// src: PC_PDB_2019 0x142a3bd20: fWortFailSkillUseMagnitude. One definition, two functions: its dynamic initializer 0x142a3bd20 and its atexit
// destructor 0x142ba8be0.
SettingT<GameSettingCollection> fWortFailSkillUseMagnitude("fWortFailSkillUseMagnitude", 1.0f);
}   // namespace f4m_142ba8be0

// @f4 0x142ba8c20
namespace f4m_142ba8c20 {
// src: PC_PDB_2019 0x142a3bd90: fWortStrMult. One definition, two functions: its dynamic initializer 0x142a3bd90 and its atexit
// destructor 0x142ba8c20.
SettingT<GameSettingCollection> fWortStrMult("fWortStrMult", 0.2f);
}   // namespace f4m_142ba8c20

// @f4 0x142ba8c60
namespace f4m_142ba8c60 {
// src: PC_PDB_2019 0x142a3be00: fWortcraftChanceIntDenom. One definition, two functions: its dynamic initializer 0x142a3be00 and its atexit
// destructor 0x142ba8c60.
SettingT<GameSettingCollection> fWortcraftChanceIntDenom("fWortcraftChanceIntDenom", 5.0f);
}   // namespace f4m_142ba8c60

// @f4 0x142ba8ca0
namespace f4m_142ba8ca0 {
// src: PC_PDB_2019 0x142a3be70: fWortcraftChanceLuckDenom. One definition, two functions: its dynamic initializer 0x142a3be70 and its atexit
// destructor 0x142ba8ca0.
SettingT<GameSettingCollection> fWortcraftChanceLuckDenom("fWortcraftChanceLuckDenom", 10.0f);
}   // namespace f4m_142ba8ca0

// @f4 0x142ba8ce0
namespace f4m_142ba8ce0 {
// src: PC_PDB_2019 0x142a3bee0: fWortcraftStrChanceDenom. One definition, two functions: its dynamic initializer 0x142a3bee0 and its atexit
// destructor 0x142ba8ce0.
SettingT<GameSettingCollection> fWortcraftStrChanceDenom("fWortcraftStrChanceDenom", 4.0f);
}   // namespace f4m_142ba8ce0

// @f4 0x142ba8d20
namespace f4m_142ba8d20 {
// src: PC_PDB_2019 0x142a3bf50: fWortcraftStrCostDenom. One definition, two functions: its dynamic initializer 0x142a3bf50 and its atexit
// destructor 0x142ba8d20.
SettingT<GameSettingCollection> fWortcraftStrCostDenom("fWortcraftStrCostDenom", 10.0f);
}   // namespace f4m_142ba8d20

// @f4 0x142ba8d60
namespace f4m_142ba8d60 {
// src: PC_PDB_2019 0x142a3bfc0: iCommonSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3bfc0 and its atexit
// destructor 0x142ba8d60.
SettingT<GameSettingCollection> iCommonSoulActorLevel("iCommonSoulActorLevel", 8);
}   // namespace f4m_142ba8d60

// @f4 0x142ba8da0
namespace f4m_142ba8da0 {
// src: PC_PDB_2019 0x142a3c020: iGrandSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c020 and its atexit
// destructor 0x142ba8da0.
SettingT<GameSettingCollection> iGrandSoulActorLevel("iGrandSoulActorLevel", 19);
}   // namespace f4m_142ba8da0

// @f4 0x142ba8de0
namespace f4m_142ba8de0 {
// src: PC_PDB_2019 0x142a3c080: iGreaterSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c080 and its atexit
// destructor 0x142ba8de0.
SettingT<GameSettingCollection> iGreaterSoulActorLevel("iGreaterSoulActorLevel", 14);
}   // namespace f4m_142ba8de0

// @f4 0x142ba8e20
namespace f4m_142ba8e20 {
// src: PC_PDB_2019 0x142a3c0e0: iLesserSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c0e0 and its atexit
// destructor 0x142ba8e20.
SettingT<GameSettingCollection> iLesserSoulActorLevel("iLesserSoulActorLevel", 2);
}   // namespace f4m_142ba8e20

// @f4 0x142ba8e60
namespace f4m_142ba8e60 {
// src: PC_PDB_2019 0x142a3c140: iMagicGuideWaypoints. One definition, two functions: its dynamic initializer 0x142a3c140 and its atexit
// destructor 0x142ba8e60.
SettingT<GameSettingCollection> iMagicGuideWaypoints("iMagicGuideWaypoints", 10);
}   // namespace f4m_142ba8e60

// @f4 0x142ba8ea0
namespace f4m_142ba8ea0 {
// src: PC_PDB_2019 0x142a3c1a0: iMagicLightMaxCount. One definition, two functions: its dynamic initializer 0x142a3c1a0 and its atexit
// destructor 0x142ba8ea0.
SettingT<GameSettingCollection> iMagicLightMaxCount("iMagicLightMaxCount", 4);
}   // namespace f4m_142ba8ea0

// @f4 0x142ba8ee0
namespace f4m_142ba8ee0 {
// src: PC_PDB_2019 0x142a3c200: iMaxPlayerRunes. One definition, two functions: its dynamic initializer 0x142a3c200 and its atexit
// destructor 0x142ba8ee0.
SettingT<GameSettingCollection> iMaxPlayerRunes("iMaxPlayerRunes", 6);
}   // namespace f4m_142ba8ee0

// @f4 0x142ba8f20
namespace f4m_142ba8f20 {
// src: PC_PDB_2019 0x142a3c260: iMaxSummonedCreatures. One definition, two functions: its dynamic initializer 0x142a3c260 and its atexit
// destructor 0x142ba8f20.
SettingT<GameSettingCollection> iMaxSummonedCreatures("iMaxSummonedCreatures", 1);
}   // namespace f4m_142ba8f20

// @f4 0x142ba8f60
namespace f4m_142ba8f60 {
// src: PC_PDB_2019 0x142a3c2c0: iShockBranchNumBolts. One definition, two functions: its dynamic initializer 0x142a3c2c0 and its atexit
// destructor 0x142ba8f60.
SettingT<GameSettingCollection> iShockBranchNumBolts("iShockBranchNumBolts", 3);
}   // namespace f4m_142ba8f60

// @f4 0x142ba8fa0
namespace f4m_142ba8fa0 {
// src: PC_PDB_2019 0x142a3c320: iShockBranchSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c320 and its atexit
// destructor 0x142ba8fa0.
SettingT<GameSettingCollection> iShockBranchSegmentsPerBolt("iShockBranchSegmentsPerBolt", 50);
}   // namespace f4m_142ba8fa0

// @f4 0x142ba8fe0
namespace f4m_142ba8fe0 {
// src: PC_PDB_2019 0x142a3c380: iShockDebug. One definition, two functions: its dynamic initializer 0x142a3c380 and its atexit
// destructor 0x142ba8fe0.
SettingT<GameSettingCollection> iShockDebug("iShockDebug", 0);
}   // namespace f4m_142ba8fe0
