// src/f4staging/f4blk_142a60000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6f0c0
namespace f4m_142a6f0c0 {
// src: PC_PDB_2019 0x142a6f0c0: fDialogueCameraPlayerControlsDelay. One definition, two functions: its dynamic initializer 0x142a6f0c0 and its atexit
// destructor 0x142bc3d70.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsDelay("fDialogueCameraPlayerControlsDelay:Dialogue", 0.13333334f);
}   // namespace f4m_142a6f0c0
