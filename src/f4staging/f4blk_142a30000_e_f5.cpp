// src/f4staging/f4blk_142a30000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3ec80
namespace f4m_142a3ec80 {
// src: PC_PDB_2019 0x142a3ec80: fArbUnits. One definition, two functions: its dynamic initializer 0x142a3ec80 and its atexit
// destructor 0x142ba9b70.
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);
}   // namespace f4m_142a3ec80

// @f4 0x142a3ecf0
namespace f4m_142a3ecf0 {
// src: PC_PDB_2019 0x142a3ecf0: fCookingExpBase. One definition, two functions: its dynamic initializer 0x142a3ecf0 and its atexit
// destructor 0x142ba9bb0.
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);
}   // namespace f4m_142a3ecf0

// @f4 0x142a3ed60
namespace f4m_142a3ed60 {
// src: PC_PDB_2019 0x142a3ed60: fCookingExpMax. One definition, two functions: its dynamic initializer 0x142a3ed60 and its atexit
// destructor 0x142ba9bf0.
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);
}   // namespace f4m_142a3ed60

// @f4 0x142a3edd0
namespace f4m_142a3edd0 {
// src: PC_PDB_2019 0x142a3edd0: fCookingExpMult. One definition, two functions: its dynamic initializer 0x142a3edd0 and its atexit
// destructor 0x142ba9c30.
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);
}   // namespace f4m_142a3edd0

// @f4 0x142a3eeb0
namespace f4m_142a3eeb0 {
// src: PC_PDB_2019 0x142a3eeb0: fDialogFocalDepthRange. One definition, two functions: its dynamic initializer 0x142a3eeb0 and its atexit
// destructor 0x142ba9cb0.
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);
}   // namespace f4m_142a3eeb0

// @f4 0x142a3ef20
namespace f4m_142a3ef20 {
// src: PC_PDB_2019 0x142a3ef20: fDialogFocalDepthStrength. One definition, two functions: its dynamic initializer 0x142a3ef20 and its atexit
// destructor 0x142ba9cf0.
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);
}   // namespace f4m_142a3ef20

// @f4 0x142a3ef90
namespace f4m_142a3ef90 {
// src: PC_PDB_2019 0x142a3ef90: fDialogSpeechDelaySeconds. One definition, two functions: its dynamic initializer 0x142a3ef90 and its atexit
// destructor 0x142ba9d30.
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);
}   // namespace f4m_142a3ef90
