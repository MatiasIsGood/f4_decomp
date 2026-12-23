// src/f4staging/f4blk_1429d0000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429dc560
namespace f4m_1429dc560 {
// src: PC_PDB_2019 0x1429dc560: fAIAwareofPlayerTimer. One definition, two functions: its dynamic initializer 0x1429dc560 and its atexit
// destructor 0x142b71d50.
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 5.0f);
}   // namespace f4m_1429dc560

// @f4 0x1429dc5d0
namespace f4m_1429dc5d0 {
// src: PC_PDB_2019 0x1429dc5d0: fAIBestHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429dc5d0 and its atexit
// destructor 0x142b71d90.
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 500.0f);
}   // namespace f4m_1429dc5d0

// @f4 0x1429dc8e0
namespace f4m_1429dc8e0 {
// src: PC_PDB_2019 0x1429dc8e0: fAIDefaultSpeechMult. One definition, two functions: its dynamic initializer 0x1429dc8e0 and its atexit
// destructor 0x142b71f50.
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);
}   // namespace f4m_1429dc8e0
