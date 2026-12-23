// src/f4staging/f4blk_142bf0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bfe3e0
namespace f4m_142bfe3e0 {
// src: PC_PDB_2019 0x142af4460: iPostProcessMilliseconds. One definition, two functions: its dynamic initializer 0x142af4460 and its atexit
// destructor 0x142bfe3e0.
SettingT<INISettingCollection> iPostProcessMilliseconds("iPostProcessMilliseconds:BackgroundLoad", 5);
}   // namespace f4m_142bfe3e0

// @f4 0x142bfe420
namespace f4m_142bfe420 {
// src: PC_PDB_2019 0x142af44c0: iPostProcessMillisecondsEditor. One definition, two functions: its dynamic initializer 0x142af44c0 and its atexit
// destructor 0x142bfe420.
SettingT<INISettingCollection> iPostProcessMillisecondsEditor("iPostProcessMillisecondsEditor:BackgroundLoad", 50);
}   // namespace f4m_142bfe420

// @f4 0x142bfe460
namespace f4m_142bfe460 {
// src: PC_PDB_2019 0x142af4520: iPostProcessMillisecondsLoadingQueuedPriority. One definition, two functions: its dynamic initializer 0x142af4520 and its atexit
// destructor 0x142bfe460.
SettingT<INISettingCollection> iPostProcessMillisecondsLoadingQueuedPriority("iPostProcessMillisecondsLoadingQueuedPriority:BackgroundLoad", 20);
}   // namespace f4m_142bfe460

// @f4 0x142bfe4a0
namespace f4m_142bfe4a0 {
// src: PC_PDB_2019 0x142af4580: iPostProcessTaskWarningMilliseconds. One definition, two functions: its dynamic initializer 0x142af4580 and its atexit
// destructor 0x142bfe4a0.
SettingT<INISettingCollection> iPostProcessTaskWarningMilliseconds("iPostProcessTaskWarningMilliseconds:BackgroundLoad", 20);
}   // namespace f4m_142bfe4a0

// @f4 0x142bfe9a0
namespace f4m_142bfe9a0 {
// src: PC_PDB_2019 0x142af5280: bAutoViewDistance. One definition, two functions: its dynamic initializer 0x142af5280 and its atexit
// destructor 0x142bfe9a0.
SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
}   // namespace f4m_142bfe9a0

// @f4 0x142bfe9e0
namespace f4m_142bfe9e0 {
// src: PC_PDB_2019 0x142af52e0: iAutoViewHiFrameRate. One definition, two functions: its dynamic initializer 0x142af52e0 and its atexit
// destructor 0x142bfe9e0.
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
}   // namespace f4m_142bfe9e0

// @f4 0x142bfea20
namespace f4m_142bfea20 {
// src: PC_PDB_2019 0x142af5340: iAutoViewLowFrameRate. One definition, two functions: its dynamic initializer 0x142af5340 and its atexit
// destructor 0x142bfea20.
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
}   // namespace f4m_142bfea20

// @f4 0x142bfea60
namespace f4m_142bfea60 {
// src: PC_PDB_2019 0x142af53a0: iAutoViewMinDistance. One definition, two functions: its dynamic initializer 0x142af53a0 and its atexit
// destructor 0x142bfea60.
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);
}   // namespace f4m_142bfea60
