// src/f4staging/f4blk_142c00000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142c08070
namespace f4m_142c08070 {
// src: PC_PDB_2019 0x142b49cd0: bScreenSpaceReflections. One definition, two functions: its dynamic initializer 0x142b49cd0 and its atexit
// destructor 0x142c08070.
SettingT<INIPrefSettingCollection> bScreenSpaceReflections("bScreenSpaceReflections:LightingShader", true);
}   // namespace f4m_142c08070

// @f4 0x142c080b0
namespace f4m_142c080b0 {
// src: PC_PDB_2019 0x142b49d30: bScreenSpaceSubsurfaceScattering. One definition, two functions: its dynamic initializer 0x142b49d30 and its atexit
// destructor 0x142c080b0.
SettingT<INIPrefSettingCollection> bScreenSpaceSubsurfaceScattering("bScreenSpaceSubsurfaceScattering:LightingShader", true);
}   // namespace f4m_142c080b0

// @f4 0x142c080f0
namespace f4m_142c080f0 {
// src: PC_PDB_2019 0x142b49d90: fDefaultDecalLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49d90 and its atexit
// destructor 0x142c080f0.
SettingT<INISettingCollection> fDefaultDecalLODFadeEnd("fDecalLODFadeEnd:LightingShader", 0.06f);
}   // namespace f4m_142c080f0

// @f4 0x142c08130
namespace f4m_142c08130 {
// src: PC_PDB_2019 0x142b49e00: fDefaultDecalLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49e00 and its atexit
// destructor 0x142c08130.
SettingT<INISettingCollection> fDefaultDecalLODFadeStart("fDecalLODFadeStart:LightingShader", 0.05f);
}   // namespace f4m_142c08130

// @f4 0x142c08170
namespace f4m_142c08170 {
// src: PC_PDB_2019 0x142b49e70: fDefaultEnvmapLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49e70 and its atexit
// destructor 0x142c08170.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeEnd("fEnvmapLODFadeEnd:LightingShader", 0.1f);
}   // namespace f4m_142c08170

// @f4 0x142c081b0
namespace f4m_142c081b0 {
// src: PC_PDB_2019 0x142b49ee0: fDefaultEnvmapLODFadeStart. One definition, two functions: its dynamic initializer 0x142b49ee0 and its atexit
// destructor 0x142c081b0.
SettingT<INISettingCollection> fDefaultEnvmapLODFadeStart("fEnvmapLODFadeStart:LightingShader", 0.09f);
}   // namespace f4m_142c081b0

// @f4 0x142c081f0
namespace f4m_142c081f0 {
// src: PC_PDB_2019 0x142b49f50: fDefaultEyeEnvmapLODEnd. One definition, two functions: its dynamic initializer 0x142b49f50 and its atexit
// destructor 0x142c081f0.
SettingT<INISettingCollection> fDefaultEyeEnvmapLODEnd("fEyeEnvmapLODEnd:LightingShader", 0.05f);
}   // namespace f4m_142c081f0

// @f4 0x142c08230
namespace f4m_142c08230 {
// src: PC_PDB_2019 0x142b49fc0: fDefaultRefractionLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b49fc0 and its atexit
// destructor 0x142c08230.
SettingT<INISettingCollection> fDefaultRefractionLODFadeEnd("fRefractionLODFadeEnd:LightingShader", 0.03f);
}   // namespace f4m_142c08230

// @f4 0x142c08270
namespace f4m_142c08270 {
// src: PC_PDB_2019 0x142b4a030: fDefaultRefractionLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a030 and its atexit
// destructor 0x142c08270.
SettingT<INISettingCollection> fDefaultRefractionLODFadeStart("fRefractionLODFadeStart:LightingShader", 0.025f);
}   // namespace f4m_142c08270

// @f4 0x142c082b0
namespace f4m_142c082b0 {
// src: PC_PDB_2019 0x142b4a0a0: fDefaultSpecularLODFadeEnd. One definition, two functions: its dynamic initializer 0x142b4a0a0 and its atexit
// destructor 0x142c082b0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeEnd("fSpecularLODFadeEnd:LightingShader", 0.1f);
}   // namespace f4m_142c082b0

// @f4 0x142c082f0
namespace f4m_142c082f0 {
// src: PC_PDB_2019 0x142b4a110: fDefaultSpecularLODFadeStart. One definition, two functions: its dynamic initializer 0x142b4a110 and its atexit
// destructor 0x142c082f0.
SettingT<INISettingCollection> fDefaultSpecularLODFadeStart("fSpecularLODFadeStart:LightingShader", 0.09f);
}   // namespace f4m_142c082f0

// @f4 0x142c08330
namespace f4m_142c08330 {
// src: PC_PDB_2019 0x142b4a180: fDrySpeed. One definition, two functions: its dynamic initializer 0x142b4a180 and its atexit
// destructor 0x142c08330.
SettingT<INISettingCollection> fDrySpeed("fDrySpeed:LightingShader", 0.02f);
}   // namespace f4m_142c08330

// @f4 0x142c08370
namespace f4m_142c08370 {
// src: PC_PDB_2019 0x142b4a1f0: fHairPrimSpecPow. One definition, two functions: its dynamic initializer 0x142b4a1f0 and its atexit
// destructor 0x142c08370.
SettingT<INISettingCollection> fHairPrimSpecPow("fHairPrimSpecPow:HairLighting", 125.0f);
}   // namespace f4m_142c08370

// @f4 0x142c083b0
namespace f4m_142c083b0 {
// src: PC_PDB_2019 0x142b4a260: fHairPrimSpecScale. One definition, two functions: its dynamic initializer 0x142b4a260 and its atexit
// destructor 0x142c083b0.
SettingT<INISettingCollection> fHairPrimSpecScale("fHairPrimSpecScale:HairLighting", 0.02f);
}   // namespace f4m_142c083b0

// @f4 0x142c083f0
namespace f4m_142c083f0 {
// src: PC_PDB_2019 0x142b4a2d0: fHairPrimSpecShift. One definition, two functions: its dynamic initializer 0x142b4a2d0 and its atexit
// destructor 0x142c083f0.
SettingT<INISettingCollection> fHairPrimSpecShift("fHairPrimSpecShift:HairLighting", 0.36f);
}   // namespace f4m_142c083f0

// @f4 0x142c08430
namespace f4m_142c08430 {
// src: PC_PDB_2019 0x142b4a340: fHairSecSpecPow. One definition, two functions: its dynamic initializer 0x142b4a340 and its atexit
// destructor 0x142c08430.
SettingT<INISettingCollection> fHairSecSpecPow("fHairSecSpecPow:HairLighting", 160.0f);
}   // namespace f4m_142c08430

// @f4 0x142c08470
namespace f4m_142c08470 {
// src: PC_PDB_2019 0x142b4a3b0: fHairSecSpecScale. One definition, two functions: its dynamic initializer 0x142b4a3b0 and its atexit
// destructor 0x142c08470.
SettingT<INISettingCollection> fHairSecSpecScale("fHairSecSpecScale:HairLighting", 1.2f);
}   // namespace f4m_142c08470

// @f4 0x142c084b0
namespace f4m_142c084b0 {
// src: PC_PDB_2019 0x142b4a420: fHairSecSpecShift. One definition, two functions: its dynamic initializer 0x142b4a420 and its atexit
// destructor 0x142c084b0.
SettingT<INISettingCollection> fHairSecSpecShift("fHairSecSpecShift:HairLighting", -0.4f);
}   // namespace f4m_142c084b0

// @f4 0x142c084f0
namespace f4m_142c084f0 {
// src: PC_PDB_2019 0x142b4a490: fWetSpeed. One definition, two functions: its dynamic initializer 0x142b4a490 and its atexit
// destructor 0x142c084f0.
SettingT<INISettingCollection> fWetSpeed("fWetSpeed:LightingShader", 0.03f);
}   // namespace f4m_142c084f0

// @f4 0x142c08650
namespace f4m_142c08650 {
// src: PC_PDB_2019 0x142b4a680: fInteriorMeshLODLevel1FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a680 and its atexit
// destructor 0x142c08650.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel1FadeDefault("fInteriorMeshLODLevel1FadeDist:Display", 2600.0f);
}   // namespace f4m_142c08650

// @f4 0x142c08690
namespace f4m_142c08690 {
// src: PC_PDB_2019 0x142b4a6f0: fInteriorMeshLODLevel2FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a6f0 and its atexit
// destructor 0x142c08690.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel2FadeDefault("fInteriorMeshLODLevel2FadeDist:Display", 1950.0f);
}   // namespace f4m_142c08690

// @f4 0x142c086d0
namespace f4m_142c086d0 {
// src: PC_PDB_2019 0x142b4a790: fMeshLODFadeBoundDefault. One definition, two functions: its dynamic initializer 0x142b4a790 and its atexit
// destructor 0x142c086d0.
SettingT<INIPrefSettingCollection> fMeshLODFadeBoundDefault("fMeshLODFadeBoundDefault:Display", 256.0f);
}   // namespace f4m_142c086d0

// @f4 0x142c08710
namespace f4m_142c08710 {
// src: PC_PDB_2019 0x142b4a800: fMeshLODFadePercentDefault. One definition, two functions: its dynamic initializer 0x142b4a800 and its atexit
// destructor 0x142c08710.
SettingT<INIPrefSettingCollection> fMeshLODFadePercentDefault("fMeshLODFadePercentDefault:Display", 1.2f);
}   // namespace f4m_142c08710

// @f4 0x142c08750
namespace f4m_142c08750 {
// src: PC_PDB_2019 0x142b4a870: fMeshLODFadeScalar. One definition, two functions: its dynamic initializer 0x142b4a870 and its atexit
// destructor 0x142c08750.
SettingT<INIPrefSettingCollection> fMeshLODFadeScalar("fMeshLODFadeScalar:Display", 1.0f);
}   // namespace f4m_142c08750

// @f4 0x142c087d0
namespace f4m_142c087d0 {
// src: PC_PDB_2019 0x142b4a950: fMeshLODLevel1FadeDist. One definition, two functions: its dynamic initializer 0x142b4a950 and its atexit
// destructor 0x142c087d0.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist("fMeshLODLevel1FadeDist:Display", 3500.0f);
}   // namespace f4m_142c087d0

// @f4 0x142c08810
namespace f4m_142c08810 {
// src: PC_PDB_2019 0x142b4a9c0: fMeshLODLevel1FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4a9c0 and its atexit
// destructor 0x142c08810.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeTreeDefault("fMeshLODLevel1FadeTreeDistance:Display", 2844.0f);
}   // namespace f4m_142c08810

// @f4 0x142c08850
namespace f4m_142c08850 {
// src: PC_PDB_2019 0x142b4aa30: fMeshLODLevel2FadeDist. One definition, two functions: its dynamic initializer 0x142b4aa30 and its atexit
// destructor 0x142c08850.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist("fMeshLODLevel2FadeDist:Display", 2000.0f);
}   // namespace f4m_142c08850

// @f4 0x142c08890
namespace f4m_142c08890 {
// src: PC_PDB_2019 0x142b4aaa0: fMeshLODLevel2FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4aaa0 and its atexit
// destructor 0x142c08890.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeTreeDefault("fMeshLODLevel2FadeTreeDistance:Display", 2048.0f);
}   // namespace f4m_142c08890

// @f4 0x142c088d0
namespace f4m_142c088d0 {
// src: PC_PDB_2019 0x142b4ab10: fSkyCellRefFadeDistance. One definition, two functions: its dynamic initializer 0x142b4ab10 and its atexit
// destructor 0x142c088d0.
SettingT<INIPrefSettingCollection> fSkyCellRefFadeDistance("fSkyCellRefFadeDistance", 150000.0f);
}   // namespace f4m_142c088d0

// @f4 0x142c08910
namespace f4m_142c08910 {
// src: PC_PDB_2019 0x142b4aba0: fDefaultLeafAmplitudeRef. One definition, two functions: its dynamic initializer 0x142b4aba0 and its atexit
// destructor 0x142c08910.
SettingT<INISettingCollection> fDefaultLeafAmplitudeRef("fDefaultLeafAmplitudeRef:Graphics", 10.0f);
}   // namespace f4m_142c08910

// @f4 0x142c08950
namespace f4m_142c08950 {
// src: PC_PDB_2019 0x142b4ac10: fDefaultLeafFrequency. One definition, two functions: its dynamic initializer 0x142b4ac10 and its atexit
// destructor 0x142c08950.
SettingT<INISettingCollection> fDefaultLeafFrequency("fDefaultLeafFrequency:Graphics", 4.0f);
}   // namespace f4m_142c08950

// @f4 0x142c08be0
namespace f4m_142c08be0 {
// src: PC_PDB_2019 0x142b4af50: bDo30VFog. One definition, two functions: its dynamic initializer 0x142b4af50 and its atexit
// destructor 0x142c08be0.
SettingT<INISettingCollection> bDo30VFog("bDo30VFog:Display", true);
}   // namespace f4m_142c08be0

// @f4 0x142c08c20
namespace f4m_142c08c20 {
// src: PC_PDB_2019 0x142b4afb0: bDoTestHDR. One definition, two functions: its dynamic initializer 0x142b4afb0 and its atexit
// destructor 0x142c08c20.
SettingT<INISettingCollection> bDoTestHDR("bDoTestHDR:Display", false);
}   // namespace f4m_142c08c20

// @f4 0x142c08c60
namespace f4m_142c08c60 {
// src: PC_PDB_2019 0x142b4b010: bImageSpace. One definition, two functions: its dynamic initializer 0x142b4b010 and its atexit
// destructor 0x142c08c60.
SettingT<INISettingCollection> bImageSpace("bImageSpaceEffects:Display", true);
}   // namespace f4m_142c08c60

// @f4 0x142c08ca0
namespace f4m_142c08ca0 {
// src: PC_PDB_2019 0x142b4b070: fMipBias. One definition, two functions: its dynamic initializer 0x142b4b070 and its atexit
// destructor 0x142c08ca0.
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);
}   // namespace f4m_142c08ca0

// @f4 0x142c08ce0
namespace f4m_142c08ce0 {
// src: PC_PDB_2019 0x142b4b0e0: fTessFactorMaxDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b0e0 and its atexit
// destructor 0x142c08ce0.
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);
}   // namespace f4m_142c08ce0

// @f4 0x142c08d20
namespace f4m_142c08d20 {
// src: PC_PDB_2019 0x142b4b150: fTessFactorMinDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b150 and its atexit
// destructor 0x142c08d20.
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
}   // namespace f4m_142c08d20

// @f4 0x142c08da0
namespace f4m_142c08da0 {
// src: PC_PDB_2019 0x142b4b220: sAntiAliasing. One definition, two functions: its dynamic initializer 0x142b4b220 and its atexit
// destructor 0x142c08da0.
SettingT<INIPrefSettingCollection> sAntiAliasing("sAntiAliasing:Display", "TAA");
}   // namespace f4m_142c08da0

// @f4 0x142c08fb0
namespace f4m_142c08fb0 {
// src: PC_PDB_2019 0x142b4b5c0: bEnableWetnessMaterials. One definition, two functions: its dynamic initializer 0x142b4b5c0 and its atexit
// destructor 0x142c08fb0.
SettingT<INIPrefSettingCollection> bEnableWetnessMaterials("bEnableWetnessMaterials:Display", true);
}   // namespace f4m_142c08fb0
