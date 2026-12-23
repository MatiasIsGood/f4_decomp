// src/f4staging/f4blk_142c00000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c0a050
namespace f4m_142c0a050 {
// src: PC_PDB_2019 0x142b4cc80: fCharGenBoneTintScanTime. One definition, two functions: its dynamic initializer 0x142b4cc80 and its atexit
// destructor 0x142c0a050.
SettingT<INISettingCollection> fCharGenBoneTintScanTime("fCharGenBoneTintScanTime:Interface", 1.0f);
}   // namespace f4m_142c0a050

// @f4 0x142c0a090
namespace f4m_142c0a090 {
// src: PC_PDB_2019 0x142b4ccf0: fLODLandSpecPower. One definition, two functions: its dynamic initializer 0x142b4ccf0 and its atexit
// destructor 0x142c0a090.
SettingT<INISettingCollection> fLODLandSpecPower("fLODLandSpecPower:TerrainManager", 0.22f);
}   // namespace f4m_142c0a090

// @f4 0x142c0a0d0
namespace f4m_142c0a0d0 {
// src: PC_PDB_2019 0x142b4cd60: fLODLandSpecScale. One definition, two functions: its dynamic initializer 0x142b4cd60 and its atexit
// destructor 0x142c0a0d0.
SettingT<INISettingCollection> fLODLandSpecScale("fLODLandSpecScale:TerrainManager", 0.06f);
}   // namespace f4m_142c0a0d0

// @f4 0x142c0a110
namespace f4m_142c0a110 {
// src: PC_PDB_2019 0x142b4cdd0: fPipboyScreenGlassDepth. One definition, two functions: its dynamic initializer 0x142b4cdd0 and its atexit
// destructor 0x142c0a110.
SettingT<INISettingCollection> fPipboyScreenGlassDepth("fPipboyScreenGlassDepth:Display", 0.4f);
}   // namespace f4m_142c0a110

// @f4 0x142c0a150
namespace f4m_142c0a150 {
// src: PC_PDB_2019 0x142b4ce40: fPipboyScreenGlassRefractStrength. One definition, two functions: its dynamic initializer 0x142b4ce40 and its atexit
// destructor 0x142c0a150.
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength("fPipboyScreenRefractionStrength:Display", 0.07f);
}   // namespace f4m_142c0a150

// @f4 0x142c0a190
namespace f4m_142c0a190 {
// src: PC_PDB_2019 0x142b4ceb0: sCharGenBoneTintMaskTexture. One definition, two functions: its dynamic initializer 0x142b4ceb0 and its atexit
// destructor 0x142c0a190.
SettingT<INISettingCollection> sCharGenBoneTintMaskTexture("sCharGenBoneTintMaskTexture:Interface", "Interface/CharacterGen/SelectionTest_d.dds");
}   // namespace f4m_142c0a190

// @f4 0x142c0a1d0
namespace f4m_142c0a1d0 {
// src: PC_PDB_2019 0x142b4cf10: sCharGenBoneTintScanTexture. One definition, two functions: its dynamic initializer 0x142b4cf10 and its atexit
// destructor 0x142c0a1d0.
SettingT<INISettingCollection> sCharGenBoneTintScanTexture("sCharGenBoneTintScanTexture:Interface", "Effects/Gradients/CGScanGrad.dds");
}   // namespace f4m_142c0a1d0

// @f4 0x142c0a270
namespace f4m_142c0a270 {
// src: PC_PDB_2019 0x142b4cfa0: bHDRinCS. One definition, two functions: its dynamic initializer 0x142b4cfa0 and its atexit
// destructor 0x142c0a270.
SettingT<INISettingCollection> bHDRinCS("bHDRinCS:Display", false);
}   // namespace f4m_142c0a270

// @f4 0x142c0a320
namespace f4m_142c0a320 {
// src: PC_PDB_2019 0x142b4d040: fAOBlurSigma. One definition, two functions: its dynamic initializer 0x142b4d040 and its atexit
// destructor 0x142c0a320.
SettingT<INISettingCollection> fAOBlurSigma("fAOBlurSigma:Display", 1.5f);
}   // namespace f4m_142c0a320

// @f4 0x142c0a360
namespace f4m_142c0a360 {
// src: PC_PDB_2019 0x142b4d0b0: fAOLightingStrength. One definition, two functions: its dynamic initializer 0x142b4d0b0 and its atexit
// destructor 0x142c0a360.
SettingT<INISettingCollection> fAOLightingStrength("fAOLightingStrength:Display", 1.0f);
}   // namespace f4m_142c0a360

// @f4 0x142c0a3a0
namespace f4m_142c0a3a0 {
// src: PC_PDB_2019 0x142b4d120: fAORadius. One definition, two functions: its dynamic initializer 0x142b4d120 and its atexit
// destructor 0x142c0a3a0.
SettingT<INISettingCollection> fAORadius("fAORadius:Display", 20.0f);
}   // namespace f4m_142c0a3a0

// @f4 0x142c0a3e0
namespace f4m_142c0a3e0 {
// src: PC_PDB_2019 0x142b4d190: bUseAsyncComputeAO. One definition, two functions: its dynamic initializer 0x142b4d190 and its atexit
// destructor 0x142c0a3e0.
SettingT<INISettingCollection> bUseAsyncComputeAO("bUseAsyncComputeAO:Display", false);
}   // namespace f4m_142c0a3e0

// @f4 0x142c0a5b0
namespace f4m_142c0a5b0 {
// src: PC_PDB_2019 0x142b4d3e0: bMBEnable. One definition, two functions: its dynamic initializer 0x142b4d3e0 and its atexit
// destructor 0x142c0a5b0.
SettingT<INIPrefSettingCollection> bMBEnable("bMBEnable:Imagespace", true);
}   // namespace f4m_142c0a5b0

// @f4 0x142c0a5f0
namespace f4m_142c0a5f0 {
// src: PC_PDB_2019 0x142b4d440: bSAOEnable. One definition, two functions: its dynamic initializer 0x142b4d440 and its atexit
// destructor 0x142c0a5f0.
SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
}   // namespace f4m_142c0a5f0

// @f4 0x142c0a630
namespace f4m_142c0a630 {
// src: PC_PDB_2019 0x142b4d4a0: fSAOBias. One definition, two functions: its dynamic initializer 0x142b4d4a0 and its atexit
// destructor 0x142c0a630.
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);
}   // namespace f4m_142c0a630

// @f4 0x142c0a670
namespace f4m_142c0a670 {
// src: PC_PDB_2019 0x142b4d510: fSAOIntensity. One definition, two functions: its dynamic initializer 0x142b4d510 and its atexit
// destructor 0x142c0a670.
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
}   // namespace f4m_142c0a670

// @f4 0x142c0a6b0
namespace f4m_142c0a6b0 {
// src: PC_PDB_2019 0x142b4d580: fSAORadius. One definition, two functions: its dynamic initializer 0x142b4d580 and its atexit
// destructor 0x142c0a6b0.
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
}   // namespace f4m_142c0a6b0

// @f4 0x142c0a6f0
namespace f4m_142c0a6f0 {
// src: PC_PDB_2019 0x142b4d5f0: fTAAHighFreq. One definition, two functions: its dynamic initializer 0x142b4d5f0 and its atexit
// destructor 0x142c0a6f0.
SettingT<INISettingCollection> fTAAHighFreq("fTAAHighFreq:Display", 0.8f);
}   // namespace f4m_142c0a6f0

// @f4 0x142c0a730
namespace f4m_142c0a730 {
// src: PC_PDB_2019 0x142b4d660: fTAALowFreq. One definition, two functions: its dynamic initializer 0x142b4d660 and its atexit
// destructor 0x142c0a730.
SettingT<INISettingCollection> fTAALowFreq("fTAALowFreq:Display", 0.5f);
}   // namespace f4m_142c0a730

// @f4 0x142c0a770
namespace f4m_142c0a770 {
// src: PC_PDB_2019 0x142b4d6d0: fTAAPostOverlay. One definition, two functions: its dynamic initializer 0x142b4d6d0 and its atexit
// destructor 0x142c0a770.
SettingT<INISettingCollection> fTAAPostOverlay("fTAAPostOverlay:Display", 0.21f);
}   // namespace f4m_142c0a770

// @f4 0x142c0a7b0
namespace f4m_142c0a7b0 {
// src: PC_PDB_2019 0x142b4d740: fTAAPostSharpen. One definition, two functions: its dynamic initializer 0x142b4d740 and its atexit
// destructor 0x142c0a7b0.
SettingT<INISettingCollection> fTAAPostSharpen("fTAAPostSharpen:Display", 0.21f);
}   // namespace f4m_142c0a7b0

// @f4 0x142c0a7f0
namespace f4m_142c0a7f0 {
// src: PC_PDB_2019 0x142b4d7b0: fTAASharpness. One definition, two functions: its dynamic initializer 0x142b4d7b0 and its atexit
// destructor 0x142c0a7f0.
SettingT<INISettingCollection> fTAASharpness("fTAASharpen:Display", 1.0f);
}   // namespace f4m_142c0a7f0

// @f4 0x142c0a830
namespace f4m_142c0a830 {
// src: PC_PDB_2019 0x142b4d820: bScreenSpaceBokeh. One definition, two functions: its dynamic initializer 0x142b4d820 and its atexit
// destructor 0x142c0a830.
SettingT<INIPrefSettingCollection> bScreenSpaceBokeh("bScreenSpaceBokeh:ImageSpace", true);
}   // namespace f4m_142c0a830

// @f4 0x142c0a880
namespace f4m_142c0a880 {
// src: PC_PDB_2019 0x142b4d890: bSSLRMipmapGeneration. One definition, two functions: its dynamic initializer 0x142b4d890 and its atexit
// destructor 0x142c0a880.
SettingT<INISettingCollection> bSSLRMipmapGeneration("bSSLRMipmapGeneration:SSLR", true);
}   // namespace f4m_142c0a880

// @f4 0x142c0a8c0
namespace f4m_142c0a8c0 {
// src: PC_PDB_2019 0x142b4d8f0: fSSLRAngleThreshold. One definition, two functions: its dynamic initializer 0x142b4d8f0 and its atexit
// destructor 0x142c0a8c0.
SettingT<INISettingCollection> fSSLRAngleThreshold("fSSLRAngleThreshold:SSLR", 0.2f);
}   // namespace f4m_142c0a8c0

// @f4 0x142c0a900
namespace f4m_142c0a900 {
// src: PC_PDB_2019 0x142b4d960: fSSLRBlendingPower. One definition, two functions: its dynamic initializer 0x142b4d960 and its atexit
// destructor 0x142c0a900.
SettingT<INISettingCollection> fSSLRBlendingPower("fSSLRBlendingPower:SSLR", 1.0f);
}   // namespace f4m_142c0a900

// @f4 0x142c0a940
namespace f4m_142c0a940 {
// src: PC_PDB_2019 0x142b4d9d0: fSSLREdgeFadeFactor. One definition, two functions: its dynamic initializer 0x142b4d9d0 and its atexit
// destructor 0x142c0a940.
SettingT<INISettingCollection> fSSLREdgeFadeFactor("fSSLREdgeFadeFactor:SSLR", 0.2f);
}   // namespace f4m_142c0a940

// @f4 0x142c0a980
namespace f4m_142c0a980 {
// src: PC_PDB_2019 0x142b4da40: fSSLRIntensity. One definition, two functions: its dynamic initializer 0x142b4da40 and its atexit
// destructor 0x142c0a980.
SettingT<INISettingCollection> fSSLRIntensity("fSSLRIntensity:SSLR", 1.0f);
}   // namespace f4m_142c0a980

// @f4 0x142c0a9c0
namespace f4m_142c0a9c0 {
// src: PC_PDB_2019 0x142b4dab0: fSSLRRayStepScale. One definition, two functions: its dynamic initializer 0x142b4dab0 and its atexit
// destructor 0x142c0a9c0.
SettingT<INISettingCollection> fSSLRRayStepScale("fSSLRRayStepScale:SSLR", 5.0f);
}   // namespace f4m_142c0a9c0

// @f4 0x142c0aa00
namespace f4m_142c0aa00 {
// src: PC_PDB_2019 0x142b4db20: fSSLRVerticalAlignmentPower. One definition, two functions: its dynamic initializer 0x142b4db20 and its atexit
// destructor 0x142c0aa00.
SettingT<INISettingCollection> fSSLRVerticalAlignmentPower("fSSLRVerticalAlignmentPower:SSLR", 2.0f);
}   // namespace f4m_142c0aa00

// @f4 0x142c0aa40
namespace f4m_142c0aa40 {
// src: PC_PDB_2019 0x142b4db90: fSSLRVerticalBlurPower. One definition, two functions: its dynamic initializer 0x142b4db90 and its atexit
// destructor 0x142c0aa40.
SettingT<INISettingCollection> fSSLRVerticalBlurPower("fSSLRVerticalBlurPower:SSLR", 10.0f);
}   // namespace f4m_142c0aa40

// @f4 0x142c0aa80
namespace f4m_142c0aa80 {
// src: PC_PDB_2019 0x142b4dc00: fSSLRVerticalStretchingPower. One definition, two functions: its dynamic initializer 0x142b4dc00 and its atexit
// destructor 0x142c0aa80.
SettingT<INISettingCollection> fSSLRVerticalStretchingPower("fSSLRVerticalStretchingPower:SSLR", 1.0f);
}   // namespace f4m_142c0aa80

// @f4 0x142c0aac0
namespace f4m_142c0aac0 {
// src: PC_PDB_2019 0x142b4dc70: fSSSSS1stPersonDepthMultiplier. One definition, two functions: its dynamic initializer 0x142b4dc70 and its atexit
// destructor 0x142c0aac0.
SettingT<INISettingCollection> fSSSSS1stPersonDepthMultiplier("fSSSSS1stPersonDepthMultiplier:SSSSS", 9.0f);
}   // namespace f4m_142c0aac0

// @f4 0x142c0ab00
namespace f4m_142c0ab00 {
// src: PC_PDB_2019 0x142b4dce0: fSSSSSDepthCorrection. One definition, two functions: its dynamic initializer 0x142b4dce0 and its atexit
// destructor 0x142c0ab00.
SettingT<INISettingCollection> fSSSSSDepthCorrection("fSSSSSDepthCorrection:SSSSS", 2.5f);
}   // namespace f4m_142c0ab00

// @f4 0x142c0ab40
namespace f4m_142c0ab40 {
// src: PC_PDB_2019 0x142b4dd50: fSSSSSPower. One definition, two functions: its dynamic initializer 0x142b4dd50 and its atexit
// destructor 0x142c0ab40.
SettingT<INISettingCollection> fSSSSSPower("fSSSSSPower:SSSSS", 4.0f);
}   // namespace f4m_142c0ab40

// @f4 0x142c0ab90
namespace f4m_142c0ab90 {
// src: PC_PDB_2019 0x142b4dde0: bNVGodraysEnable. One definition, two functions: its dynamic initializer 0x142b4dde0 and its atexit
// destructor 0x142c0ab90.
SettingT<INIPrefSettingCollection> bNVGodraysEnable("bVolumetricLightingEnable:Display", true);
}   // namespace f4m_142c0ab90

// @f4 0x142c0abd0
namespace f4m_142c0abd0 {
// src: PC_PDB_2019 0x142b4de40: iNVGodraysQuality. One definition, two functions: its dynamic initializer 0x142b4de40 and its atexit
// destructor 0x142c0abd0.
SettingT<INIPrefSettingCollection> iNVGodraysQuality("iVolumetricLightingQuality:Display", 0);
}   // namespace f4m_142c0abd0

// @f4 0x142c0ac30
namespace f4m_142c0ac30 {
// src: PC_PDB_2019 0x142b4df30: bRainSplash. One definition, two functions: its dynamic initializer 0x142b4df30 and its atexit
// destructor 0x142c0ac30.
SettingT<INISettingCollection> bRainSplash("bRainSplash", false);
}   // namespace f4m_142c0ac30

// @f4 0x142c0ac70
namespace f4m_142c0ac70 {
// src: PC_PDB_2019 0x142b4df90: fDensityDistModifier. One definition, two functions: its dynamic initializer 0x142b4df90 and its atexit
// destructor 0x142c0ac70.
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);
}   // namespace f4m_142c0ac70

// @f4 0x142c0acb0
namespace f4m_142c0acb0 {
// src: PC_PDB_2019 0x142b4e000: fMaxSplashSize. One definition, two functions: its dynamic initializer 0x142b4e000 and its atexit
// destructor 0x142c0acb0.
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);
}   // namespace f4m_142c0acb0

// @f4 0x142c0acf0
namespace f4m_142c0acf0 {
// src: PC_PDB_2019 0x142b4e070: fMinSplashSize. One definition, two functions: its dynamic initializer 0x142b4e070 and its atexit
// destructor 0x142c0acf0.
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);
}   // namespace f4m_142c0acf0

// @f4 0x142c0ad30
namespace f4m_142c0ad30 {
// src: PC_PDB_2019 0x142b4e0e0: uMaxRainSplashPerFrame. One definition, two functions: its dynamic initializer 0x142b4e0e0 and its atexit
// destructor 0x142c0ad30.
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);
}   // namespace f4m_142c0ad30

// @f4 0x142c0ad70
namespace f4m_142c0ad70 {
// src: PC_PDB_2019 0x142b4e140: uRainSplashBufferSize. One definition, two functions: its dynamic initializer 0x142b4e140 and its atexit
// destructor 0x142c0ad70.
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
}   // namespace f4m_142c0ad70

// @f4 0x142c0ae20
namespace f4m_142c0ae20 {
// src: PC_PDB_2019 0x142b4e250: fPipboyScreenGlassDepth_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e250 and its atexit
// destructor 0x142c0ae20.
SettingT<INISettingCollection> fPipboyScreenGlassDepth_PowerArmor("fPipboyScreenGlassDepth_PowerArmor:Display", 0.0f);
}   // namespace f4m_142c0ae20

// @f4 0x142c0ae60
namespace f4m_142c0ae60 {
// src: PC_PDB_2019 0x142b4e2c0: fPipboyScreenGlassRefractStrength_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e2c0 and its atexit
// destructor 0x142c0ae60.
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength_PowerArmor("fPipboyScreenRefractionStrength_PowerArmor:Display", 0.0f);
}   // namespace f4m_142c0ae60

// @f4 0x142c0aec0
namespace f4m_142c0aec0 {
// src: PC_PDB_2019 0x142b4e390: fWaterBlurRatio. One definition, two functions: its dynamic initializer 0x142b4e390 and its atexit
// destructor 0x142c0aec0.
SettingT<INISettingCollection> fWaterBlurRatio("fWaterBlurRatio:Sslr", 0.9f);
}   // namespace f4m_142c0aec0

// @f4 0x142c0afd0
namespace f4m_142c0afd0 {
// src: PC_PDB_2019 0x142b4e550: fModMenuEffectColorB. One definition, two functions: its dynamic initializer 0x142b4e550 and its atexit
// destructor 0x142c0afd0.
SettingT<INIPrefSettingCollection> fModMenuEffectColorB("fModMenuEffectColorB:VATS", 0.42f);
}   // namespace f4m_142c0afd0
