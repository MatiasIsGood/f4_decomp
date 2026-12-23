// src/f4staging/f4blk_142a60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6d0e0
namespace f4m_142a6d0e0 {
// src: PC_PDB_2019 0x142a6d0e0: sCameraShakeFilename_G. One definition, two functions: its dynamic initializer 0x142a6d0e0 and its atexit
// destructor 0x142bc2e70.
SettingT<GameSettingCollection> sCameraShakeFilename_G("sCameraShakeFilename_G", "%s\\Actors\\Character\\CameraShake.nif");
}   // namespace f4m_142a6d0e0
