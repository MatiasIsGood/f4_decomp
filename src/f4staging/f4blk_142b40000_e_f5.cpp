// src/f4staging/f4blk_142b40000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4e000
namespace f4m_142b4e000 {
// src: PC_PDB_2019 0x142b4e000: fMaxSplashSize. One definition, two functions: its dynamic initializer 0x142b4e000 and its atexit
// destructor 0x142c0acb0.
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);
}   // namespace f4m_142b4e000

// @f4 0x142b4e070
namespace f4m_142b4e070 {
// src: PC_PDB_2019 0x142b4e070: fMinSplashSize. One definition, two functions: its dynamic initializer 0x142b4e070 and its atexit
// destructor 0x142c0acf0.
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);
}   // namespace f4m_142b4e070

// @f4 0x142b4e250
namespace f4m_142b4e250 {
// src: PC_PDB_2019 0x142b4e250: fPipboyScreenGlassDepth_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e250 and its atexit
// destructor 0x142c0ae20.
SettingT<INISettingCollection> fPipboyScreenGlassDepth_PowerArmor("fPipboyScreenGlassDepth_PowerArmor:Display", 0.0f);
}   // namespace f4m_142b4e250

// @f4 0x142b4e2c0
namespace f4m_142b4e2c0 {
// src: PC_PDB_2019 0x142b4e2c0: fPipboyScreenGlassRefractStrength_PowerArmor. One definition, two functions: its dynamic initializer 0x142b4e2c0 and its atexit
// destructor 0x142c0ae60.
SettingT<INISettingCollection> fPipboyScreenGlassRefractStrength_PowerArmor("fPipboyScreenRefractionStrength_PowerArmor:Display", 0.0f);
}   // namespace f4m_142b4e2c0

// @f4 0x142b4e390
namespace f4m_142b4e390 {
// src: PC_PDB_2019 0x142b4e390: fWaterBlurRatio. One definition, two functions: its dynamic initializer 0x142b4e390 and its atexit
// destructor 0x142c0aec0.
SettingT<INISettingCollection> fWaterBlurRatio("fWaterBlurRatio:Sslr", 0.9f);
}   // namespace f4m_142b4e390

// @f4 0x142b4e550
namespace f4m_142b4e550 {
// src: PC_PDB_2019 0x142b4e550: fModMenuEffectColorB. One definition, two functions: its dynamic initializer 0x142b4e550 and its atexit
// destructor 0x142c0afd0.
SettingT<INIPrefSettingCollection> fModMenuEffectColorB("fModMenuEffectColorB:VATS", 0.42f);
}   // namespace f4m_142b4e550

// @f4 0x142b4e5c0
namespace f4m_142b4e5c0 {
// src: PC_PDB_2019 0x142b4e5c0: fModMenuEffectColorG. One definition, two functions: its dynamic initializer 0x142b4e5c0 and its atexit
// destructor 0x142c0b010.
SettingT<INIPrefSettingCollection> fModMenuEffectColorG("fModMenuEffectColorG:VATS", 0.99f);
}   // namespace f4m_142b4e5c0

// @f4 0x142b4e630
namespace f4m_142b4e630 {
// src: PC_PDB_2019 0x142b4e630: fModMenuEffectColorR. One definition, two functions: its dynamic initializer 0x142b4e630 and its atexit
// destructor 0x142c0b050.
SettingT<INIPrefSettingCollection> fModMenuEffectColorR("fModMenuEffectColorR:VATS", 0.49f);
}   // namespace f4m_142b4e630

// @f4 0x142b4e6a0
namespace f4m_142b4e6a0 {
// src: PC_PDB_2019 0x142b4e6a0: fModMenuEffectHighlightColorB. One definition, two functions: its dynamic initializer 0x142b4e6a0 and its atexit
// destructor 0x142c0b090.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorB("fModMenuEffectHighlightColorB:VATS", 0.0824f);
}   // namespace f4m_142b4e6a0

// @f4 0x142b4e710
namespace f4m_142b4e710 {
// src: PC_PDB_2019 0x142b4e710: fModMenuEffectHighlightColorG. One definition, two functions: its dynamic initializer 0x142b4e710 and its atexit
// destructor 0x142c0b0d0.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorG("fModMenuEffectHighlightColorG:VATS", 1.0f);
}   // namespace f4m_142b4e710

// @f4 0x142b4e780
namespace f4m_142b4e780 {
// src: PC_PDB_2019 0x142b4e780: fModMenuEffectHighlightColorR. One definition, two functions: its dynamic initializer 0x142b4e780 and its atexit
// destructor 0x142c0b110.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorR("fModMenuEffectHighlightColorR:VATS", 0.0706f);
}   // namespace f4m_142b4e780

// @f4 0x142b4e7f0
namespace f4m_142b4e7f0 {
// src: PC_PDB_2019 0x142b4e7f0: fModMenuEffectHighlightPAColorB. One definition, two functions: its dynamic initializer 0x142b4e7f0 and its atexit
// destructor 0x142c0b150.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorB("fModMenuEffectHighlightPAColorB:VATS", 0.41f);
}   // namespace f4m_142b4e7f0

// @f4 0x142b4e860
namespace f4m_142b4e860 {
// src: PC_PDB_2019 0x142b4e860: fModMenuEffectHighlightPAColorG. One definition, two functions: its dynamic initializer 0x142b4e860 and its atexit
// destructor 0x142c0b190.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorG("fModMenuEffectHighlightPAColorG:VATS", 0.82f);
}   // namespace f4m_142b4e860

// @f4 0x142b4e8d0
namespace f4m_142b4e8d0 {
// src: PC_PDB_2019 0x142b4e8d0: fModMenuEffectHighlightPAColorR. One definition, two functions: its dynamic initializer 0x142b4e8d0 and its atexit
// destructor 0x142c0b1d0.
SettingT<INIPrefSettingCollection> fModMenuEffectHighlightPAColorR("fModMenuEffectHighlightPAColorR:VATS", 1.0f);
}   // namespace f4m_142b4e8d0

// @f4 0x142b4e940
namespace f4m_142b4e940 {
// src: PC_PDB_2019 0x142b4e940: fModMenuEffectPAColorB. One definition, two functions: its dynamic initializer 0x142b4e940 and its atexit
// destructor 0x142c0b210.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorB("fModMenuEffectPAColorB:VATS", 0.41f);
}   // namespace f4m_142b4e940

// @f4 0x142b4e9b0
namespace f4m_142b4e9b0 {
// src: PC_PDB_2019 0x142b4e9b0: fModMenuEffectPAColorG. One definition, two functions: its dynamic initializer 0x142b4e9b0 and its atexit
// destructor 0x142c0b250.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorG("fModMenuEffectPAColorG:VATS", 0.82f);
}   // namespace f4m_142b4e9b0

// @f4 0x142b4ea20
namespace f4m_142b4ea20 {
// src: PC_PDB_2019 0x142b4ea20: fModMenuEffectPAColorR. One definition, two functions: its dynamic initializer 0x142b4ea20 and its atexit
// destructor 0x142c0b290.
SettingT<INIPrefSettingCollection> fModMenuEffectPAColorR("fModMenuEffectPAColorR:VATS", 1.0f);
}   // namespace f4m_142b4ea20

// @f4 0x142b4ea90
namespace f4m_142b4ea90 {
// src: PC_PDB_2019 0x142b4ea90: fModMenuEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4ea90 and its atexit
// destructor 0x142c0b2d0.
SettingT<INISettingCollection> fModMenuEffectScanlineFrequency("fModMenuEffectScanlineFrequency:VATS", 180.0f);
}   // namespace f4m_142b4ea90

// @f4 0x142b4eb80
namespace f4m_142b4eb80 {
// src: PC_PDB_2019 0x142b4eb80: fPAEffectColorG. One definition, two functions: its dynamic initializer 0x142b4eb80 and its atexit
// destructor 0x142c0b360.
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);
}   // namespace f4m_142b4eb80

// @f4 0x142b4ebf0
namespace f4m_142b4ebf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // per-thread memory context id

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* DAT_145edb528;
extern char DAT_1438ca480[];

void FUN_140024120();
void DestroyINISetting_fPAEffectColorR_Pipboy();
int FUN_142936bcc(void (*function)());

// Static initializer: registers this INI setting under memory context 0x63, then schedules its exit-time cleanup.
// src: STRING "fPAEffectColorR:Pipboy" (the setting's key, at setting+0x10); collection INISettingCollection
void InitINISetting_fPAEffectColorR_Pipboy()
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(DAT_1438ca480);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(DestroyINISetting_fPAEffectColorR_Pipboy);
}
}   // namespace f4m_142b4ebf0

// @f4 0x142b4ec60
namespace f4m_142b4ec60 {
// src: PC_PDB_2019 0x142b4ec60: fPipboyEffectColorB. One definition, two functions: its dynamic initializer 0x142b4ec60 and its atexit
// destructor 0x142c0b3e0.
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);
}   // namespace f4m_142b4ec60

// @f4 0x142b4ecd0
namespace f4m_142b4ecd0 {
// src: PC_PDB_2019 0x142b4ecd0: fPipboyEffectColorG. One definition, two functions: its dynamic initializer 0x142b4ecd0 and its atexit
// destructor 0x142c0b420.
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);
}   // namespace f4m_142b4ecd0

// @f4 0x142b4ed40
namespace f4m_142b4ed40 {
// src: PC_PDB_2019 0x142b4ed40: fPipboyEffectColorR. One definition, two functions: its dynamic initializer 0x142b4ed40 and its atexit
// destructor 0x142c0b460.
SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
}   // namespace f4m_142b4ed40
