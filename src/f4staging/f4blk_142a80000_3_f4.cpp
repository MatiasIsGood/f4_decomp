// src/f4staging/f4blk_142a80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a83130
namespace f4m_142a83130 {
// src: PC_PDB_2019 0x142a83130: fUIHUDGlass_TranslateY. One definition, two functions: its dynamic initializer 0x142a83130 and its atexit
// destructor 0x142bcbd50.
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
}   // namespace f4m_142a83130

// @f4 0x142a83210
namespace f4m_142a83210 {
// src: PC_PDB_2019 0x142a83210: sHUDGlassMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a83210 and its atexit
// destructor 0x142bcbdd0.
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");
}   // namespace f4m_142a83210

// @f4 0x142a83270
namespace f4m_142a83270 {
// src: PC_PDB_2019 0x142a83270: sHUDGlassNif. One definition, two functions: its dynamic initializer 0x142a83270 and its atexit
// destructor 0x142bcbe10.
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace f4m_142a83270

// @f4 0x142a83810
namespace f4m_142a83810 {
// src: PC_PDB_2019 0x142a83810: bShowAllModRanks. One definition, two functions: its dynamic initializer 0x142a83810 and its atexit
// destructor 0x142bcc080.
SettingT<INISettingCollection> bShowAllModRanks("bShowAllModRanks:Interface", false);
}   // namespace f4m_142a83810

// @f4 0x142a83ba0
namespace f4m_142a83ba0 {
// src: PC_PDB_2019 0x142a83ba0: fInspectModeThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142a83ba0 and its atexit
// destructor 0x142bcc280.
SettingT<INISettingCollection> fInspectModeThumbstickToPanSpeed("fInspectModeThumbstickToPanSpeed:Interface", 0.5f);
}   // namespace f4m_142a83ba0

// @f4 0x142a83e40
namespace f4m_142a83e40 {
// src: PC_PDB_2019 0x142a83e40: bShowShaderQuads. One definition, two functions: its dynamic initializer 0x142a83e40 and its atexit
// destructor 0x142bcc340.
SettingT<INISettingCollection> bShowShaderQuads("bShowShaderQuads:Interface", false);
}   // namespace f4m_142a83e40
