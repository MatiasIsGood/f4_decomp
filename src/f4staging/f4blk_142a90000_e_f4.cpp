// src/f4staging/f4blk_142a90000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9e740
namespace f4m_142a9e740 {
// src: PC_PDB_2019 0x142a9e740: iCollisionSoundTimeDelta. One definition, two functions: its dynamic initializer 0x142a9e740 and its atexit
// destructor 0x142bd9040.
SettingT<INISettingCollection> iCollisionSoundTimeDelta("iCollisionSoundTimeDelta:Audio", 100);
}   // namespace f4m_142a9e740

// @f4 0x142a9e930
namespace f4m_142a9e930 {
// src: PC_PDB_2019 0x142a9e930: uMovieFadeGameAudioMS. One definition, two functions: its dynamic initializer 0x142a9e930 and its atexit
// destructor 0x142bd9140.
SettingT<INISettingCollection> uMovieFadeGameAudioMS("uMovieFadeGameAudioMS:General", 4000u);
}   // namespace f4m_142a9e930

// @f4 0x142a9ec60
namespace f4m_142a9ec60 {
// src: PC_PDB_2019 0x142a9ec60: bChainExplosionDebug. One definition, two functions: its dynamic initializer 0x142a9ec60 and its atexit
// destructor 0x142bd94a0.
SettingT<INISettingCollection> bChainExplosionDebug("bChainExplosionDebug:Combat", false);
}   // namespace f4m_142a9ec60
