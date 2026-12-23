// src/f4staging/f4blk_142a70000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a779f0
namespace f4m_142a779f0 {
// src: PC_PDB_2019 0x142a779f0: sFlatModelMaterial. One definition, two functions: its dynamic initializer 0x142a779f0 and its atexit
// destructor 0x142bc7c30.
SettingT<INISettingCollection> sFlatModelMaterial("sFlatModelMaterial:Interface", "Materials\\Interface\\HUDGlassFlat.BGEM");
}   // namespace f4m_142a779f0

// @f4 0x142a77a50
namespace f4m_142a77a50 {
// src: PC_PDB_2019 0x142a77a50: sFlatModelMaterial_Shadow. One definition, two functions: its dynamic initializer 0x142a77a50 and its atexit
// destructor 0x142bc7c70.
SettingT<INISettingCollection> sFlatModelMaterial_Shadow("sFlatModelMaterial_Shadow:Interface", "Materials\\Interface\\ModMenuShadow.BGEM");
}   // namespace f4m_142a77a50

// @f4 0x142a77ab0
namespace f4m_142a77ab0 {
// src: PC_PDB_2019 0x142a77ab0: sFlatModelMesh. One definition, two functions: its dynamic initializer 0x142a77ab0 and its atexit
// destructor 0x142bc7cb0.
SettingT<INISettingCollection> sFlatModelMesh("sFlatModelMesh:Interface", "HUDGlassFlat");
}   // namespace f4m_142a77ab0

// @f4 0x142a77b10
namespace f4m_142a77b10 {
// src: PC_PDB_2019 0x142a77b10: sFlatModelMesh_Shadow. One definition, two functions: its dynamic initializer 0x142a77b10 and its atexit
// destructor 0x142bc7cf0.
SettingT<INISettingCollection> sFlatModelMesh_Shadow("sFlatModelMesh_Shadow:Interface", "HUDShadowFlat");
}   // namespace f4m_142a77b10

// @f4 0x142a77b70
namespace f4m_142a77b70 {
// src: PC_PDB_2019 0x142a77b70: sFlatModelNif16x10. One definition, two functions: its dynamic initializer 0x142a77b70 and its atexit
// destructor 0x142bc7d30.
SettingT<INISettingCollection> sFlatModelNif16x10("sFlatModelNif16x10:Interface", "Interface/Objects/HUDGlassFlat16x10.nif");
}   // namespace f4m_142a77b70

// @f4 0x142a77bd0
namespace f4m_142a77bd0 {
// src: PC_PDB_2019 0x142a77bd0: sFlatModelNif. One definition, two functions: its dynamic initializer 0x142a77bd0 and its atexit
// destructor 0x142bc7d70.
SettingT<INISettingCollection> sFlatModelNif("sFlatModelNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
}   // namespace f4m_142a77bd0
