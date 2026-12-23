// src/f4staging/f4blk_142be0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142be7480
namespace f4m_142be7480 {
// src: PC_PDB_2019 0x142ab3570: fKnockdownTargetMagnitude. One definition, two functions: its dynamic initializer 0x142ab3570 and its atexit
// destructor 0x142be7480.
SettingT<INISettingCollection> fKnockdownTargetMagnitude("fKnockdownTargetMagnitude:Gameplay", 100.0f);
}   // namespace f4m_142be7480

// @f4 0x142be7d10
namespace f4m_142be7d10 {
// src: PC_PDB_2019 0x142ab3660: sDragonCrashEffectModel. One definition, two functions: its dynamic initializer 0x142ab3660 and its atexit
// destructor 0x142be7d10.
SettingT<GameSettingCollection> sDragonCrashEffectModel("sDragonCrashEffectModel", "effects/dragoncrash/fxdragoncrashfurrow01.nif");
}   // namespace f4m_142be7d10
