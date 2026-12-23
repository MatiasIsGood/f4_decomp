// src/f4staging/f4blk_142c00000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c0b010
namespace f4m_142c0b010 {
// src: PC_PDB_2019 0x142b4e5c0: fModMenuEffectColorG. One definition, two functions: its dynamic initializer 0x142b4e5c0 and its atexit
// destructor 0x142c0b010.
SettingT<INIPrefSettingCollection> fModMenuEffectColorG("fModMenuEffectColorG:VATS", 0.99f);
}   // namespace f4m_142c0b010

// @f4 0x142c0b050
namespace f4m_142c0b050 {
// src: PC_PDB_2019 0x142b4e630: fModMenuEffectColorR. One definition, two functions: its dynamic initializer 0x142b4e630 and its atexit
// destructor 0x142c0b050.
SettingT<INIPrefSettingCollection> fModMenuEffectColorR("fModMenuEffectColorR:VATS", 0.49f);
}   // namespace f4m_142c0b050

// @f4 0x142c0b090
namespace f4m_142c0b090 {
// src: PC_PDB_2019 0x142b4e6a0: fModMenuEffectHighlightColorB. One definition, two functions: its dynamic initializer 0x142b4e6a0 and its atexit
// destructor 0x142c0b090.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorB("fModMenuEffectHighlightColorB:VATS", 0.0824f);
}   // namespace f4m_142c0b090

// @f4 0x142c0b0d0
namespace f4m_142c0b0d0 {
// src: PC_PDB_2019 0x142b4e710: fModMenuEffectHighlightColorG. One definition, two functions: its dynamic initializer 0x142b4e710 and its atexit
// destructor 0x142c0b0d0.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorG("fModMenuEffectHighlightColorG:VATS", 1.0f);
}   // namespace f4m_142c0b0d0

// @f4 0x142c0b110
namespace f4m_142c0b110 {
// src: PC_PDB_2019 0x142b4e780: fModMenuEffectHighlightColorR. One definition, two functions: its dynamic initializer 0x142b4e780 and its atexit
// destructor 0x142c0b110.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorR("fModMenuEffectHighlightColorR:VATS", 0.0706f);
}   // namespace f4m_142c0b110

// @f4 0x142c0b150
namespace f4m_142c0b150 {
// src: PC_PDB_2019 0x142b4e7f0: fModMenuEffectHighlightPAColorB. One definition, two functions: its dynamic initializer 0x142b4e7f0 and its atexit
// destructor 0x142c0b150.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorB("fModMenuEffectHighlightPAColorB:VATS", 0.41f);
}   // namespace f4m_142c0b150

// @f4 0x142c0b190
namespace f4m_142c0b190 {
// src: PC_PDB_2019 0x142b4e860: fModMenuEffectHighlightPAColorG. One definition, two functions: its dynamic initializer 0x142b4e860 and its atexit
// destructor 0x142c0b190.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorG("fModMenuEffectHighlightPAColorG:VATS", 0.82f);
}   // namespace f4m_142c0b190

// @f4 0x142c0b1d0
namespace f4m_142c0b1d0 {
// src: PC_PDB_2019 0x142b4e8d0: fModMenuEffectHighlightPAColorR. One definition, two functions: its dynamic initializer 0x142b4e8d0 and its atexit
// destructor 0x142c0b1d0.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorR("fModMenuEffectHighlightPAColorR:VATS", 1.0f);
}   // namespace f4m_142c0b1d0

// @f4 0x142c0b210
namespace f4m_142c0b210 {
// src: PC_PDB_2019 0x142b4e940: fModMenuEffectPAColorB. One definition, two functions: its dynamic initializer 0x142b4e940 and its atexit
// destructor 0x142c0b210.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorB("fModMenuEffectPAColorB:VATS", 0.41f);
}   // namespace f4m_142c0b210

// @f4 0x142c0b250
namespace f4m_142c0b250 {
// src: PC_PDB_2019 0x142b4e9b0: fModMenuEffectPAColorG. One definition, two functions: its dynamic initializer 0x142b4e9b0 and its atexit
// destructor 0x142c0b250.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorG("fModMenuEffectPAColorG:VATS", 0.82f);
}   // namespace f4m_142c0b250

// @f4 0x142c0b290
namespace f4m_142c0b290 {
// src: PC_PDB_2019 0x142b4ea20: fModMenuEffectPAColorR. One definition, two functions: its dynamic initializer 0x142b4ea20 and its atexit
// destructor 0x142c0b290.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorR("fModMenuEffectPAColorR:VATS", 1.0f);
}   // namespace f4m_142c0b290

// @f4 0x142c0b2d0
namespace f4m_142c0b2d0 {
// src: PC_PDB_2019 0x142b4ea90: fModMenuEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4ea90 and its atexit
// destructor 0x142c0b2d0.
SettingT<INISettingCollection> fModMenuEffectScanlineFrequency("fModMenuEffectScanlineFrequency:VATS", 180.0f);
}   // namespace f4m_142c0b2d0

// @f4 0x142c0b320
namespace f4m_142c0b320 {
// src: PC_PDB_2019 0x142b4eb10: fPAEffectColorB. One definition, two functions: its dynamic initializer 0x142b4eb10 and its atexit
// destructor 0x142c0b320.
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);
}   // namespace f4m_142c0b320

// @f4 0x142c0b360
namespace f4m_142c0b360 {
// src: PC_PDB_2019 0x142b4eb80: fPAEffectColorG. One definition, two functions: its dynamic initializer 0x142b4eb80 and its atexit
// destructor 0x142c0b360.
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);
}   // namespace f4m_142c0b360

// @f4 0x142c0b3e0
namespace f4m_142c0b3e0 {
// src: PC_PDB_2019 0x142b4ec60: fPipboyEffectColorB. One definition, two functions: its dynamic initializer 0x142b4ec60 and its atexit
// destructor 0x142c0b3e0.
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);
}   // namespace f4m_142c0b3e0

// @f4 0x142c0b420
namespace f4m_142c0b420 {
// src: PC_PDB_2019 0x142b4ecd0: fPipboyEffectColorG. One definition, two functions: its dynamic initializer 0x142b4ecd0 and its atexit
// destructor 0x142c0b420.
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);
}   // namespace f4m_142c0b420

// @f4 0x142c0b460
namespace f4m_142c0b460 {
// src: PC_PDB_2019 0x142b4ed40: fPipboyEffectColorR. One definition, two functions: its dynamic initializer 0x142b4ed40 and its atexit
// destructor 0x142c0b460.
SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
}   // namespace f4m_142c0b460

// @f4 0x142c0b4b0
namespace f4m_142c0b4b0 {
// src: PC_PDB_2019 0x142b4edc0: iShadowMapResolution. One definition, two functions: its dynamic initializer 0x142b4edc0 and its atexit
// destructor 0x142c0b4b0.
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);
}   // namespace f4m_142c0b4b0

// @f4 0x142c0b4f0
namespace f4m_142c0b4f0 {
// src: PC_PDB_2019 0x142b4ee20: uPipboyTargetHeight. One definition, two functions: its dynamic initializer 0x142b4ee20 and its atexit
// destructor 0x142c0b4f0.
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
}   // namespace f4m_142c0b4f0

// @f4 0x142c0b570
namespace f4m_142c0b570 {
// src: PC_PDB_2019 0x142b4f420: bDoRadialBlur. One definition, two functions: its dynamic initializer 0x142b4f420 and its atexit
// destructor 0x142c0b570.
SettingT<INISettingCollection> bDoRadialBlur("bDoRadialBlur:Imagespace", true);
}   // namespace f4m_142c0b570

// @f4 0x142c0b5b0
namespace f4m_142c0b5b0 {
// src: PC_PDB_2019 0x142b4f480: iRadialBlurLevel. One definition, two functions: its dynamic initializer 0x142b4f480 and its atexit
// destructor 0x142c0b5b0.
SettingT<INISettingCollection> iRadialBlurLevel("iRadialBlurLevel:Imagespace", 0);
}   // namespace f4m_142c0b5b0

// @f4 0x142c0b610
namespace f4m_142c0b610 {
// src: PC_PDB_2019 0x142b4f540: bAllowResourceReloading. One definition, two functions: its dynamic initializer 0x142b4f540 and its atexit
// destructor 0x142c0b610.
SettingT<INISettingCollection> bAllowResourceReloading("bAllowResourceReloading:General", true);
}   // namespace f4m_142c0b610

// @f4 0x142c0b730
namespace f4m_142c0b730 {
// src: PC_PDB_2019 0x142b4f970: bCompileOnRender. One definition, two functions: its dynamic initializer 0x142b4f970 and its atexit
// destructor 0x142c0b730.
SettingT<INISettingCollection> bCompileOnRender("bCompileOnRender:Display", true);
}   // namespace f4m_142c0b730

// @f4 0x142c0b770
namespace f4m_142c0b770 {
// src: PC_PDB_2019 0x142b4f9d0: bSimpleLightingMode. One definition, two functions: its dynamic initializer 0x142b4f9d0 and its atexit
// destructor 0x142c0b770.
SettingT<INISettingCollection> bSimpleLightingMode("bSimpleLighting:Display", false);
}   // namespace f4m_142c0b770

// @f4 0x142c0b7d0
namespace f4m_142c0b7d0 {
// src: PC_PDB_2019 0x142b4fa90: uiOrthoShadowFilter. One definition, two functions: its dynamic initializer 0x142b4fa90 and its atexit
// destructor 0x142c0b7d0.
SettingT<INIPrefSettingCollection> uiOrthoShadowFilter("uiOrthoShadowFilter:Display", 3u);
}   // namespace f4m_142c0b7d0

// @f4 0x142c0b810
namespace f4m_142c0b810 {
// src: PC_PDB_2019 0x142b4faf0: uiShadowFilter. One definition, two functions: its dynamic initializer 0x142b4faf0 and its atexit
// destructor 0x142c0b810.
SettingT<INIPrefSettingCollection> uiShadowFilter("uiShadowFilter:Display", 3u);
}   // namespace f4m_142c0b810

// @f4 0x142c0b8b0
namespace f4m_142c0b8b0 {
// src: PC_PDB_2019 0x142b4fcc0: fDirShadowDistance. One definition, two functions: its dynamic initializer 0x142b4fcc0 and its atexit
// destructor 0x142c0b8b0.
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);
}   // namespace f4m_142c0b8b0

// @f4 0x142c0b8f0
namespace f4m_142c0b8f0 {
// src: PC_PDB_2019 0x142b4fd30: fShadowBiasScale. One definition, two functions: its dynamic initializer 0x142b4fd30 and its atexit
// destructor 0x142c0b8f0.
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);
}   // namespace f4m_142c0b8f0

// @f4 0x142c0b970
namespace f4m_142c0b970 {
// src: PC_PDB_2019 0x142b4fe10: fSunShadowUpdateTime. One definition, two functions: its dynamic initializer 0x142b4fe10 and its atexit
// destructor 0x142c0b970.
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);
}   // namespace f4m_142c0b970

// @f4 0x142c0b9f0
namespace f4m_142c0b9f0 {
// src: PC_PDB_2019 0x142b4ff70: bDoDepthOfField. One definition, two functions: its dynamic initializer 0x142b4ff70 and its atexit
// destructor 0x142c0b9f0.
SettingT<INIPrefSettingCollection> bDoDepthOfField("bDoDepthOfField:Imagespace", true);
}   // namespace f4m_142c0b9f0

// @f4 0x142c0ba30
namespace f4m_142c0ba30 {
// src: PC_PDB_2019 0x142b4ffd0: fRenderDepthMaxDepth. One definition, two functions: its dynamic initializer 0x142b4ffd0 and its atexit
// destructor 0x142c0ba30.
SettingT<INISettingCollection> fRenderDepthMaxDepth("fRenderDepthMaxDepth:Imagespace", 10000.0f);
}   // namespace f4m_142c0ba30

// @f4 0x142c0bb80
namespace f4m_142c0bb80 {
// src: PC_PDB_2019 0x142b501c0: focusShadowMapDoubleEveryXUnit. One definition, two functions: its dynamic initializer 0x142b501c0 and its atexit
// destructor 0x142c0bb80.
SettingT<INIPrefSettingCollection> focusShadowMapDoubleEveryXUnit("focusShadowMapDoubleEveryXUnit:Display", 450.0f);
}   // namespace f4m_142c0bb80

// @f4 0x142c0bbd0
namespace f4m_142c0bbd0 {
// src: PC_PDB_2019 0x142b50240: flocalShadowMapHalveEveryXUnit. One definition, two functions: its dynamic initializer 0x142b50240 and its atexit
// destructor 0x142c0bbd0.
SettingT<INIPrefSettingCollection> flocalShadowMapHalveEveryXUnit("flocalShadowMapHalveEveryXUnit:Display", 750.0f);
}   // namespace f4m_142c0bbd0

// @f4 0x142c0bd60
namespace f4m_142c0bd60 {
// src: PC_PDB_2019 0x142b50850: iWarningMinimumDiskSpaceSize. One definition, two functions: its dynamic initializer 0x142b50850 and its atexit
// destructor 0x142c0bd60.
SettingT<INISettingCollection> iWarningMinimumDiskSpaceSize("iWarningMinimumDiskSpaceSize:SaveGame", 26214400);
}   // namespace f4m_142c0bd60
