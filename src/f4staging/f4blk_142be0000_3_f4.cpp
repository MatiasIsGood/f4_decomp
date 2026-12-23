// src/f4staging/f4blk_142be0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be3020
namespace f4m_142be3020 {
// src: PC_PDB_2019 0x142aaac30: fMapMarkerUpdateTime. One definition, two functions: its dynamic initializer 0x142aaac30 and its atexit
// destructor 0x142be3020.
SettingT<INISettingCollection> fMapMarkerUpdateTime("fMapMarkerUpdateTime:GamePlay", 0.05f);
}   // namespace f4m_142be3020

// @f4 0x142be30e0
namespace f4m_142be30e0 {
// src: PC_PDB_2019 0x142aaadc0: fPipboyEffectColorSaturationMesh. One definition, two functions: its dynamic initializer 0x142aaadc0 and its atexit
// destructor 0x142be30e0.
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);
}   // namespace f4m_142be30e0

// @f4 0x142be3120
namespace f4m_142be3120 {
// src: PC_PDB_2019 0x142aaae30: fPipboyEffectColorSaturationOnLight. One definition, two functions: its dynamic initializer 0x142aaae30 and its atexit
// destructor 0x142be3120.
SettingT<INISettingCollection> fPipboyEffectColorSaturationOnLight("fPipboyEffectColorSaturationOnLight:Pipboy", 0.39f);
}   // namespace f4m_142be3120

// @f4 0x142be3160
namespace f4m_142be3160 {
// src: PC_PDB_2019 0x142aaaea0: fPipboyLightShadowDepthBias. One definition, two functions: its dynamic initializer 0x142aaaea0 and its atexit
// destructor 0x142be3160.
SettingT<INISettingCollection> fPipboyLightShadowDepthBias("fPipboyLightShadowDepthBias", 8.0f);
}   // namespace f4m_142be3160

// @f4 0x142be31a0
namespace f4m_142be31a0 {
// src: PC_PDB_2019 0x142aaaf10: fPitchSpeedRatioSC. One definition, two functions: its dynamic initializer 0x142aaaf10 and its atexit
// destructor 0x142be31a0.
SettingT<INISettingCollection> fPitchSpeedRatioSC("fPitchSpeedRatio:Controls", 0.5625f);
}   // namespace f4m_142be31a0

// @f4 0x142be31e0
namespace f4m_142be31e0 {
// src: PC_PDB_2019 0x142aaaf80: fPlayerAutoReloadDelaySec. One definition, two functions: its dynamic initializer 0x142aaaf80 and its atexit
// destructor 0x142be31e0.
SettingT<INISettingCollection> fPlayerAutoReloadDelaySec("fPlayerAutoReloadDelaySec:Controls", 0.66f);
}   // namespace f4m_142be31e0

// @f4 0x142be3220
namespace f4m_142be3220 {
// src: PC_PDB_2019 0x142aaaff0: fPlayerCharacterDrawSheatheTimeoutG. One definition, two functions: its dynamic initializer 0x142aaaff0 and its atexit
// destructor 0x142be3220.
SettingT<INISettingCollection> fPlayerCharacterDrawSheatheTimeoutG("fPlayerCharacterDrawSheatheTimeout:Animation", 3.0f);
}   // namespace f4m_142be3220

// @f4 0x142be35a0
namespace f4m_142be35a0 {
// src: PC_PDB_2019 0x142aab610: fPlayerVelocityCacheTime. One definition, two functions: its dynamic initializer 0x142aab610 and its atexit
// destructor 0x142be35a0.
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);
}   // namespace f4m_142be35a0

// @f4 0x142be35e0
namespace f4m_142be35e0 {
// src: PC_PDB_2019 0x142aab680: fPlayerVelocitySampleInterval. One definition, two functions: its dynamic initializer 0x142aab680 and its atexit
// destructor 0x142be35e0.
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);
}   // namespace f4m_142be35e0

// @f4 0x142be3620
namespace f4m_142be3620 {
// src: PC_PDB_2019 0x142aab6f0: fPlayerVelocitySampleTime. One definition, two functions: its dynamic initializer 0x142aab6f0 and its atexit
// destructor 0x142be3620.
SettingT<GameSettingCollection> fPlayerVelocitySampleTime("fPlayerVelocitySampleTime", 1.0f);
}   // namespace f4m_142be3620

// @f4 0x142be3660
namespace f4m_142be3660 {
// src: PC_PDB_2019 0x142aab760: fSecondsToBlendOut1stPersonRotationOffset. One definition, two functions: its dynamic initializer 0x142aab760 and its atexit
// destructor 0x142be3660.
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);
}   // namespace f4m_142be3660

// @f4 0x142be36a0
namespace f4m_142be36a0 {
// src: PC_PDB_2019 0x142aab810: fSprintStopDirectionThresholdDegrees_G. One definition, two functions: its dynamic initializer 0x142aab810 and its atexit
// destructor 0x142be36a0.
SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);
}   // namespace f4m_142be36a0

// @f4 0x142be36e0
namespace f4m_142be36e0 {
// src: PC_PDB_2019 0x142aab880: fSprintStopSpeedPercentageThreshold_G. One definition, two functions: its dynamic initializer 0x142aab880 and its atexit
// destructor 0x142be36e0.
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);
}   // namespace f4m_142be36e0

// @f4 0x142be3720
namespace f4m_142be3720 {
// src: PC_PDB_2019 0x142aab8f0: fTeleportPreloadDistance. One definition, two functions: its dynamic initializer 0x142aab8f0 and its atexit
// destructor 0x142be3720.
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);
}   // namespace f4m_142be3720

// @f4 0x142be3760
namespace f4m_142be3760 {
// src: PC_PDB_2019 0x142aab960: fTooCloseToBorderDistance. One definition, two functions: its dynamic initializer 0x142aab960 and its atexit
// destructor 0x142be3760.
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);
}   // namespace f4m_142be3760

// @f4 0x142be3840
namespace f4m_142be3840 {
// src: PC_PDB_2019 0x142aaba50: iDifficultySetting_G. One definition, two functions: its dynamic initializer 0x142aaba50 and its atexit
// destructor 0x142be3840.
SettingT<INIPrefSettingCollection> iDifficultySetting_G("iDifficulty:GamePlay", 2);
}   // namespace f4m_142be3840

// @f4 0x142be3880
namespace f4m_142be3880 {
// src: PC_PDB_2019 0x142aabab0: iMaxQuestObjectives. One definition, two functions: its dynamic initializer 0x142aabab0 and its atexit
// destructor 0x142be3880.
SettingT<INISettingCollection> iMaxQuestObjectives("iMaxQuestObjectives", 3000);
}   // namespace f4m_142be3880

// @f4 0x142be38c0
namespace f4m_142be38c0 {
// src: PC_PDB_2019 0x142aabb10: iPlayerCharacterImagespaceModifierAnimCount. One definition, two functions: its dynamic initializer 0x142aabb10 and its atexit
// destructor 0x142be38c0.
SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount("iPlayerCharacterImagespaceModifierAnimCount:Animation", 2);
}   // namespace f4m_142be38c0

// @f4 0x142be3900
namespace f4m_142be3900 {
// src: PC_PDB_2019 0x142aabb70: iTerminalLockoutTime. One definition, two functions: its dynamic initializer 0x142aabb70 and its atexit
// destructor 0x142be3900.
SettingT<INISettingCollection> iTerminalLockoutTime("iTerminalLockoutTime:Gameplay", 10);
}   // namespace f4m_142be3900

// @f4 0x142be3940
namespace f4m_142be3940 {
// src: PC_PDB_2019 0x142aabbd0: sTrackProgressPath. One definition, two functions: its dynamic initializer 0x142aabbd0 and its atexit
// destructor 0x142be3940.
SettingT<INISettingCollection> sTrackProgressPath("sTrackProgressPath:GamePlay", "\\\\bgs\\Fallout\\LevelData\\");
}   // namespace f4m_142be3940

// @f4 0x142be39f0
namespace f4m_142be39f0 {
// src: PC_PDB_2019 0x142aabc80: strPipboyScreenGlowEffect. One definition, two functions: its dynamic initializer 0x142aabc80 and its atexit
// destructor 0x142be39f0.
SettingT<INISettingCollection> strPipboyScreenGlowEffect("strPipboyScreenGlowEffect:GamePlay", "ScreenGlowEffect01");
}   // namespace f4m_142be39f0

// @f4 0x142be3b00
namespace f4m_142be3b00 {
// src: PC_PDB_2019 0x142aabec0: bIronSightsZoomEnable. One definition, two functions: its dynamic initializer 0x142aabec0 and its atexit
// destructor 0x142be3b00.
SettingT<INISettingCollection> bIronSightsZoomEnable("bIronSightsZoomEnable:Combat", true);
}   // namespace f4m_142be3b00

// @f4 0x142be3b40
namespace f4m_142be3b40 {
// src: PC_PDB_2019 0x142aabf20: bShowGunTarget. One definition, two functions: its dynamic initializer 0x142aabf20 and its atexit
// destructor 0x142be3b40.
SettingT<INISettingCollection> bShowGunTarget("bShowGunTarget:General", false);
}   // namespace f4m_142be3b40

// @f4 0x142be3b80
namespace f4m_142be3b80 {
// src: PC_PDB_2019 0x142aabfa0: fDialogueMagnetismFalloffBorder. One definition, two functions: its dynamic initializer 0x142aabfa0 and its atexit
// destructor 0x142be3b80.
SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder("fDialogueMagnetismFalloffBorder:Dialogue", 135.0f);
}   // namespace f4m_142be3b80

// @f4 0x142be3bc0
namespace f4m_142be3bc0 {
// src: PC_PDB_2019 0x142aac010: fDialogueMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac010 and its atexit
// destructor 0x142be3bc0.
SettingT<INISettingCollection> fDialogueMagnetismInputMovementLimit("fDialogueMagnetismInputMovementLimit:Dialogue", 0.5f);
}   // namespace f4m_142be3bc0

// @f4 0x142be3c00
namespace f4m_142be3c00 {
// src: PC_PDB_2019 0x142aac080: fDialogueMagnetismInputRotationLimit. One definition, two functions: its dynamic initializer 0x142aac080 and its atexit
// destructor 0x142be3c00.
SettingT<INISettingCollection> fDialogueMagnetismInputRotationLimit("fDialogueMagnetismInputRotationLimit:Dialogue", 0.5f);
}   // namespace f4m_142be3c00

// @f4 0x142be3c40
namespace f4m_142be3c40 {
// src: PC_PDB_2019 0x142aac0f0: fIronSightsZoomDefault. One definition, two functions: its dynamic initializer 0x142aac0f0 and its atexit
// destructor 0x142be3c40.
SettingT<INISettingCollection> fIronSightsZoomDefault("fIronSightsZoomDefault:Combat", 50.0f);
}   // namespace f4m_142be3c40

// @f4 0x142be3c80
namespace f4m_142be3c80 {
// src: PC_PDB_2019 0x142aac160: fMagnetismFalloffBorderHeight. One definition, two functions: its dynamic initializer 0x142aac160 and its atexit
// destructor 0x142be3c80.
SettingT<INISettingCollection> fMagnetismFalloffBorderHeight("fMagnetismFalloffBorderHeight:Combat", 50.0f);
}   // namespace f4m_142be3c80

// @f4 0x142be3cc0
namespace f4m_142be3cc0 {
// src: PC_PDB_2019 0x142aac1d0: fMagnetismFalloffBorderMaxMult. One definition, two functions: its dynamic initializer 0x142aac1d0 and its atexit
// destructor 0x142be3cc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxMult("fMagnetismFalloffBorderMaxMult:Combat", 15.0f);
}   // namespace f4m_142be3cc0

// @f4 0x142be3d00
namespace f4m_142be3d00 {
// src: PC_PDB_2019 0x142aac240: fMagnetismFalloffBorderMaxRange. One definition, two functions: its dynamic initializer 0x142aac240 and its atexit
// destructor 0x142be3d00.
SettingT<INISettingCollection> fMagnetismFalloffBorderMaxRange("fMagnetismFalloffBorderMaxRange:Combat", 6000.0f);
}   // namespace f4m_142be3d00

// @f4 0x142be3d40
namespace f4m_142be3d40 {
// src: PC_PDB_2019 0x142aac2b0: fMagnetismFalloffBorderMinMult. One definition, two functions: its dynamic initializer 0x142aac2b0 and its atexit
// destructor 0x142be3d40.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinMult("fMagnetismFalloffBorderMinMult:Combat", 0.05f);
}   // namespace f4m_142be3d40

// @f4 0x142be3d80
namespace f4m_142be3d80 {
// src: PC_PDB_2019 0x142aac320: fMagnetismFalloffBorderMinRange. One definition, two functions: its dynamic initializer 0x142aac320 and its atexit
// destructor 0x142be3d80.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinRange("fMagnetismFalloffBorderMinRange:Combat", 0.01f);
}   // namespace f4m_142be3d80

// @f4 0x142be3dc0
namespace f4m_142be3dc0 {
// src: PC_PDB_2019 0x142aac390: fMagnetismFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac390 and its atexit
// destructor 0x142be3dc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderWidth("fMagnetismFalloffBorderWidth:Combat", 100.0f);
}   // namespace f4m_142be3dc0

// @f4 0x142be3e00
namespace f4m_142be3e00 {
// src: PC_PDB_2019 0x142aac400: fMagnetismFalloffExponent. One definition, two functions: its dynamic initializer 0x142aac400 and its atexit
// destructor 0x142be3e00.
SettingT<INISettingCollection> fMagnetismFalloffExponent("fMagnetismFalloffExponent:Combat", 0.7f);
}   // namespace f4m_142be3e00

// @f4 0x142be3e40
namespace f4m_142be3e40 {
// src: PC_PDB_2019 0x142aac470: fMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac470 and its atexit
// destructor 0x142be3e40.
SettingT<INISettingCollection> fMagnetismInputMovementLimit("fMagnetismInputMovementLimit:Combat", 0.45f);
}   // namespace f4m_142be3e40

// @f4 0x142be3e80
namespace f4m_142be3e80 {
// src: PC_PDB_2019 0x142aac4e0: fMagnetismInputRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac4e0 and its atexit
// destructor 0x142be3e80.
SettingT<INISettingCollection> fMagnetismInputRotationPitchLimit("fMagnetismInputRotationPitchLimit:Combat", 0.3f);
}   // namespace f4m_142be3e80

// @f4 0x142be3ec0
namespace f4m_142be3ec0 {
// src: PC_PDB_2019 0x142aac550: fMagnetismInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aac550 and its atexit
// destructor 0x142be3ec0.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYaw("fMagnetismInputRotationTargetMoveYaw:Combat", 0.4f);
}   // namespace f4m_142be3ec0

// @f4 0x142be3f00
namespace f4m_142be3f00 {
// src: PC_PDB_2019 0x142aac5c0: fMagnetismInputRotationTargetMoveYawLimit. One definition, two functions: its dynamic initializer 0x142aac5c0 and its atexit
// destructor 0x142be3f00.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYawLimit("fMagnetismInputRotationTargetMoveYawLimit:Combat", 0.1f);
}   // namespace f4m_142be3f00

// @f4 0x142be3f40
namespace f4m_142be3f40 {
// src: PC_PDB_2019 0x142aac630: fMagnetismInputRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac630 and its atexit
// destructor 0x142be3f40.
SettingT<INISettingCollection> fMagnetismInputRotationYawLimit("fMagnetismInputRotationYawLimit:Combat", 0.6f);
}   // namespace f4m_142be3f40

// @f4 0x142be3f80
namespace f4m_142be3f80 {
// src: PC_PDB_2019 0x142aac6a0: fMagnetismMaxActorDistance. One definition, two functions: its dynamic initializer 0x142aac6a0 and its atexit
// destructor 0x142be3f80.
SettingT<INISettingCollection> fMagnetismMaxActorDistance("fMagnetismMaxActorDistance:Combat", 6000.0f);
}   // namespace f4m_142be3f80

// @f4 0x142be3fc0
namespace f4m_142be3fc0 {
// src: PC_PDB_2019 0x142aac710: fMagnetismMeleeMovementLimit. One definition, two functions: its dynamic initializer 0x142aac710 and its atexit
// destructor 0x142be3fc0.
SettingT<INISettingCollection> fMagnetismMeleeMovementLimit("fMagnetismMeleeMovementLimit:Combat", 0.45f);
}   // namespace f4m_142be3fc0
