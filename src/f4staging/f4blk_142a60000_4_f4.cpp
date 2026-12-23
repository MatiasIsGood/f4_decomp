// src/f4staging/f4blk_142a60000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a64720
namespace f4m_142a64720 {
// src: PC_PDB_2019 0x142a64720: bFixPortalEdgeindices. One definition, two functions: its dynamic initializer 0x142a64720 and its atexit
// destructor 0x142bbd880.
SettingT<INISettingCollection> bFixPortalEdgeindices("bFixPortalEdgeindices:NavMeshGeneration", false);
}   // namespace f4m_142a64720

// @f4 0x142a649a0
namespace f4m_142a649a0 {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace f4m_142a649a0

// @f4 0x142a64a00
namespace f4m_142a64a00 {
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
}   // namespace f4m_142a64a00

// @f4 0x142a64e40
namespace f4m_142a64e40 {
// src: PC_PDB_2019 0x142a64e40: bBackgroundNavmeshUpdate. One definition, two functions: its dynamic initializer 0x142a64e40 and its atexit
// destructor 0x142bbdd30.
SettingT<INISettingCollection> bBackgroundNavmeshUpdate("bBackgroundNavmeshUpdate:Pathfinding", true);
}   // namespace f4m_142a64e40

// @f4 0x142a64ea0
namespace f4m_142a64ea0 {
// src: PC_PDB_2019 0x142a64ea0: bCutDoors. One definition, two functions: its dynamic initializer 0x142a64ea0 and its atexit
// destructor 0x142bbdd70.
SettingT<INISettingCollection> bCutDoors("bCutDoors:Pathfinding", true);
}   // namespace f4m_142a64ea0
