// src/f4staging/f4blk_142a30000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a31450
namespace f4m_142a31450 {
// src: PC_PDB_2019 0x142a31450: fPersBullyPers. One definition, two functions: its dynamic initializer 0x142a31450 and its atexit
// destructor 0x142ba28b0.
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);
}   // namespace f4m_142a31450

// @f4 0x142a314c0
namespace f4m_142a314c0 {
// src: PC_PDB_2019 0x142a314c0: fPersBullyResp. One definition, two functions: its dynamic initializer 0x142a314c0 and its atexit
// destructor 0x142ba28f0.
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);
}   // namespace f4m_142a314c0

// @f4 0x142a31530
namespace f4m_142a31530 {
// src: PC_PDB_2019 0x142a31530: fPersBullyStre. One definition, two functions: its dynamic initializer 0x142a31530 and its atexit
// destructor 0x142ba2930.
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);
}   // namespace f4m_142a31530

// @f4 0x142a315a0
namespace f4m_142a315a0 {
// src: PC_PDB_2019 0x142a315a0: fPersBullyWillp. One definition, two functions: its dynamic initializer 0x142a315a0 and its atexit
// destructor 0x142ba2970.
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);
}   // namespace f4m_142a315a0

// @f4 0x142a31610
namespace f4m_142a31610 {
// src: PC_PDB_2019 0x142a31610: fPersJokeAggr. One definition, two functions: its dynamic initializer 0x142a31610 and its atexit
// destructor 0x142ba29b0.
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);
}   // namespace f4m_142a31610

// @f4 0x142a31680
namespace f4m_142a31680 {
// src: PC_PDB_2019 0x142a31680: fPersJokeConf. One definition, two functions: its dynamic initializer 0x142a31680 and its atexit
// destructor 0x142ba29f0.
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);
}   // namespace f4m_142a31680

// @f4 0x142a318b0
namespace f4m_142a318b0 {
// src: PC_PDB_2019 0x142a318b0: fPersJokeStre. One definition, two functions: its dynamic initializer 0x142a318b0 and its atexit
// destructor 0x142ba2b30.
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);
}   // namespace f4m_142a318b0
