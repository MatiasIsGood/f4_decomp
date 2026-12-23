// src/f4staging/f4blk_142af0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af4460
namespace f4m_142af4460 {
// src: PC_PDB_2019 0x142af4460: iPostProcessMilliseconds. One definition, two functions: its dynamic initializer 0x142af4460 and its atexit
// destructor 0x142bfe3e0.
SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);
}   // namespace f4m_142af4460

// @f4 0x142af44c0
namespace f4m_142af44c0 {
// src: PC_PDB_2019 0x142af44c0: iPostProcessMillisecondsEditor. One definition, two functions: its dynamic initializer 0x142af44c0 and its atexit
// destructor 0x142bfe420.
SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
}   // namespace f4m_142af44c0

// @f4 0x142af4520
namespace f4m_142af4520 {
// src: PC_PDB_2019 0x142af4520: iPostProcessMillisecondsLoadingQueuedPriority. One definition, two functions: its dynamic initializer 0x142af4520 and its atexit
// destructor 0x142bfe460.
SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad", 20);
}   // namespace f4m_142af4520

// @f4 0x142af4580
namespace f4m_142af4580 {
// src: PC_PDB_2019 0x142af4580: iPostProcessTaskWarningMilliseconds. One definition, two functions: its dynamic initializer 0x142af4580 and its atexit
// destructor 0x142bfe4a0.
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);
}   // namespace f4m_142af4580
