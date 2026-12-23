// src/f4staging/f4blk_1429d0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429df190
namespace f4m_1429df190 {
// src: PC_PDB_2019 0x1429df190: fAISpectatorCommentTimer. One definition, two functions: its dynamic initializer 0x1429df190 and its atexit
// destructor 0x142b73690.
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 20.0f);
}   // namespace f4m_1429df190

// @f4 0x1429df820
namespace f4m_1429df820 {
// src: PC_PDB_2019 0x1429df820: fAIUseWeaponAnimationTimeoutSeconds. One definition, two functions: its dynamic initializer 0x1429df820 and its atexit
// destructor 0x142b73a50.
SettingT<GameSettingCollection> fAIUseWeaponAnimationTimeoutSeconds("fAIUseWeaponAnimationTimeoutSeconds", 10.0f);
}   // namespace f4m_1429df820

// @f4 0x1429df9e0
namespace f4m_1429df9e0 {
// src: PC_PDB_2019 0x1429df9e0: fAIWalkAwayTimerForConversation. One definition, two functions: its dynamic initializer 0x1429df9e0 and its atexit
// destructor 0x142b73b50.
SettingT<GameSettingCollection> fAIWalkAwayTimerForConversation("fAIWalkAwayTimerForConversation", 2.0f);
}   // namespace f4m_1429df9e0
