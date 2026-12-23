// src/f4staging/f4blk_142b30000_c_f6.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3c310
namespace f4m_142b3c310 {
// src: PC_PDB_2019 0x142b3c310: fPathingFaceTargetLenToSourcePadScaleSC. One definition, two functions: its dynamic initializer 0x142b3c310 and its atexit
// destructor 0x142c03120.
SettingT<INISettingCollection> fPathingFaceTargetLenToSourcePadScaleSC("fPathingFaceTargetLenToSourcePadScale:Pathfinding", 1.25f);
}   // namespace f4m_142b3c310

// @f4 0x142b3cd30
namespace f4m_142b3cd30 {
// src: PC_PDB_2019 0x142b3cd30: bFacePathVectorSC. One definition, two functions: its dynamic initializer 0x142b3cd30 and its atexit
// destructor 0x142c03300.
SettingT<INISettingCollection> bFacePathVectorSC("bFacePathVector:Pathfinding", true);
}   // namespace f4m_142b3cd30
