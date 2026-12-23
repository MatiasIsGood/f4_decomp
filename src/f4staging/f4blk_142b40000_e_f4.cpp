// src/f4staging/f4blk_142b40000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4e0e0
namespace f4m_142b4e0e0 {
// src: PC_PDB_2019 0x142b4e0e0: uMaxRainSplashPerFrame. One definition, two functions: its dynamic initializer 0x142b4e0e0 and its atexit
// destructor 0x142c0ad30.
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);
}   // namespace f4m_142b4e0e0

// @f4 0x142b4e140
namespace f4m_142b4e140 {
// src: PC_PDB_2019 0x142b4e140: uRainSplashBufferSize. One definition, two functions: its dynamic initializer 0x142b4e140 and its atexit
// destructor 0x142c0ad70.
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
}   // namespace f4m_142b4e140

// @f4 0x142b4eb10
namespace f4m_142b4eb10 {
// src: PC_PDB_2019 0x142b4eb10: fPAEffectColorB. One definition, two functions: its dynamic initializer 0x142b4eb10 and its atexit
// destructor 0x142c0b320.
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);
}   // namespace f4m_142b4eb10

// @f4 0x142b4edc0
namespace f4m_142b4edc0 {
// src: PC_PDB_2019 0x142b4edc0: iShadowMapResolution. One definition, two functions: its dynamic initializer 0x142b4edc0 and its atexit
// destructor 0x142c0b4b0.
SettingT<INIPrefSettingCollection> iShadowMapResolution("iShadowMapResolution:Display", 2048);
}   // namespace f4m_142b4edc0

// @f4 0x142b4ee20
namespace f4m_142b4ee20 {
// src: PC_PDB_2019 0x142b4ee20: uPipboyTargetHeight. One definition, two functions: its dynamic initializer 0x142b4ee20 and its atexit
// destructor 0x142c0b4f0.
SettingT<INIPrefSettingCollection> uPipboyTargetHeight("uPipboyTargetHeight:Display", 700u);
}   // namespace f4m_142b4ee20
