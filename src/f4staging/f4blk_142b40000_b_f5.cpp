// src/f4staging/f4blk_142b40000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4b070
namespace f4m_142b4b070 {
// src: PC_PDB_2019 0x142b4b070: fMipBias. One definition, two functions: its dynamic initializer 0x142b4b070 and its atexit
// destructor 0x142c08ca0.
SettingT<INISettingCollection> fMipBias("fMipBias:Display", 0.0f);
}   // namespace f4m_142b4b070

// @f4 0x142b4b0e0
namespace f4m_142b4b0e0 {
// src: PC_PDB_2019 0x142b4b0e0: fTessFactorMaxDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b0e0 and its atexit
// destructor 0x142c08ce0.
SettingT<INIPrefSettingCollection> fTessFactorMaxDistanceScale("fTessFactorMaxDistanceScale:Display", 500.0f);
}   // namespace f4m_142b4b0e0

// @f4 0x142b4b150
namespace f4m_142b4b150 {
// src: PC_PDB_2019 0x142b4b150: fTessFactorMinDistanceScale. One definition, two functions: its dynamic initializer 0x142b4b150 and its atexit
// destructor 0x142c08d20.
SettingT<INIPrefSettingCollection> fTessFactorMinDistanceScale("fTessFactorMaxDistanceScale:Display", 100.0f);
}   // namespace f4m_142b4b150

// @f4 0x142b4b710
namespace f4m_142b4b710 {
// src: PC_PDB_2019 0x142b4b710: fLensFlareFalloffRange. One definition, two functions: its dynamic initializer 0x142b4b710 and its atexit
// destructor 0x142c090d0.
SettingT<INISettingCollection> fLensFlareFalloffRange("fLensFlareFalloffRange:ImageSpace", 256.0f);
}   // namespace f4m_142b4b710

// @f4 0x142b4b7e0
namespace f4m_142b4b7e0 {
// src: PC_PDB_2019 0x142b4b7e0: fDefaultFOV. One definition, two functions: its dynamic initializer 0x142b4b7e0 and its atexit
// destructor 0x142c09160.
SettingT<INISettingCollection> fDefaultFOV("fDefaultFOV:Display", 80.0f);
}   // namespace f4m_142b4b7e0

// @f4 0x142b4b900
namespace f4m_142b4b900 {
// src: PC_PDB_2019 0x142b4b900: fDefaultLandscape_WetnessControl_EnvMapScale. One definition, two functions: its dynamic initializer 0x142b4b900 and its atexit
// destructor 0x142c09210.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_EnvMapScale("fDefaultLandscape_WetnessControl_EnvMapScale", 1.5f);
}   // namespace f4m_142b4b900

// @f4 0x142b4b970
namespace f4m_142b4b970 {
// src: PC_PDB_2019 0x142b4b970: fDefaultLandscape_WetnessControl_FresnelPower. One definition, two functions: its dynamic initializer 0x142b4b970 and its atexit
// destructor 0x142c09250.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_FresnelPower("fDefaultLandscape_WetnessControl_FresnelPower", 0.65f);
}   // namespace f4m_142b4b970

// @f4 0x142b4b9e0
namespace f4m_142b4b9e0 {
// src: PC_PDB_2019 0x142b4b9e0: fDefaultLandscape_WetnessControl_Metalness. One definition, two functions: its dynamic initializer 0x142b4b9e0 and its atexit
// destructor 0x142c09290.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_Metalness("fDefaultLandscape_WetnessControl_Metalness", 0.35f);
}   // namespace f4m_142b4b9e0

// @f4 0x142b4ba50
namespace f4m_142b4ba50 {
// src: PC_PDB_2019 0x142b4ba50: fDefaultLandscape_WetnessControl_SpecMin. One definition, two functions: its dynamic initializer 0x142b4ba50 and its atexit
// destructor 0x142c092d0.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecMin("fDefaultLandscape_WetnessControl_SpecMin", 0.3f);
}   // namespace f4m_142b4ba50

// @f4 0x142b4bac0
namespace f4m_142b4bac0 {
// src: PC_PDB_2019 0x142b4bac0: fDefaultLandscape_WetnessControl_SpecPowerScale. One definition, two functions: its dynamic initializer 0x142b4bac0 and its atexit
// destructor 0x142c09310.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecPowerScale("fDefaultLandscape_WetnessControl_SpecPowerScale", 2.75f);
}   // namespace f4m_142b4bac0

// @f4 0x142b4bb30
namespace f4m_142b4bb30 {
// src: PC_PDB_2019 0x142b4bb30: fDefaultLandscape_WetnessControl_SpecScale. One definition, two functions: its dynamic initializer 0x142b4bb30 and its atexit
// destructor 0x142c09350.
SettingT<INISettingCollection> fDefaultLandscape_WetnessControl_SpecScale("fDefaultLandscape_WetnessControl_SpecScale", 0.5f);
}   // namespace f4m_142b4bb30

// @f4 0x142b4bcf0
namespace f4m_142b4bcf0 {
// src: PC_PDB_2019 0x142b4bcf0: fVatsEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4bcf0 and its atexit
// destructor 0x142c09430.
SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);
}   // namespace f4m_142b4bcf0
