// src/f4staging/f4blk_1429b0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b4000
namespace f4m_1429b4000 {
// src: PC_PDB_2019 0x1429b4000: fTimeSpanNightStart. One definition, two functions: its dynamic initializer 0x1429b4000 and its atexit
// destructor 0x142b5b6e0.
SettingT<GameSettingCollection> fTimeSpanNightStart("fTimeSpanNightStart", 21.0f);
}   // namespace f4m_1429b4000

// @f4 0x1429b4070
namespace f4m_1429b4070 {
// src: PC_PDB_2019 0x1429b4070: fTimeSpanSunriseEnd. One definition, two functions: its dynamic initializer 0x1429b4070 and its atexit
// destructor 0x142b5b720.
SettingT<GameSettingCollection> fTimeSpanSunriseEnd("fTimeSpanSunriseEnd", 9.0f);
}   // namespace f4m_1429b4070

// @f4 0x1429b40e0
namespace f4m_1429b40e0 {
// src: PC_PDB_2019 0x1429b40e0: fTimeSpanSunriseStart. One definition, two functions: its dynamic initializer 0x1429b40e0 and its atexit
// destructor 0x142b5b760.
SettingT<GameSettingCollection> fTimeSpanSunriseStart("fTimeSpanSunriseStart", 6.0f);
}   // namespace f4m_1429b40e0

// @f4 0x1429b4150
namespace f4m_1429b4150 {
// src: PC_PDB_2019 0x1429b4150: fTimeSpanSunsetEnd. One definition, two functions: its dynamic initializer 0x1429b4150 and its atexit
// destructor 0x142b5b7a0.
SettingT<GameSettingCollection> fTimeSpanSunsetEnd("fTimeSpanSunsetEnd", 21.0f);
}   // namespace f4m_1429b4150

// @f4 0x1429b41c0
namespace f4m_1429b41c0 {
// src: PC_PDB_2019 0x1429b41c0: fTimeSpanSunsetStart. One definition, two functions: its dynamic initializer 0x1429b41c0 and its atexit
// destructor 0x142b5b7e0.
SettingT<GameSettingCollection> fTimeSpanSunsetStart("fTimeSpanSunsetStart", 18.0f);
}   // namespace f4m_1429b41c0
