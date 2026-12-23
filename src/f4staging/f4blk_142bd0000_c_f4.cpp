// src/f4staging/f4blk_142bd0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bdc000
namespace f4m_142bdc000 {
// src: PC_PDB_2019 0x142aa30f0: uESMPageCacheMaxPageCount. One definition, two functions: its dynamic initializer 0x142aa30f0 and its atexit
// destructor 0x142bdc000.
SettingT<INISettingCollection> uESMPageCacheMaxPageCount("uESMPageCacheMaxPageCount:General", 5000u);
}   // namespace f4m_142bdc000

// @f4 0x142bdc040
namespace f4m_142bdc040 {
// src: PC_PDB_2019 0x142aa3150: uMaxSizeForCachedSound. One definition, two functions: its dynamic initializer 0x142aa3150 and its atexit
// destructor 0x142bdc040.
SettingT<INISettingCollection> uMaxSizeForCachedSound("uMaxSizeForCachedSound:Audio", 262144u);
}   // namespace f4m_142bdc040

// @f4 0x142bdc080
namespace f4m_142bdc080 {
// src: PC_PDB_2019 0x142aa31b0: uStreamingThreshold. One definition, two functions: its dynamic initializer 0x142aa31b0 and its atexit
// destructor 0x142bdc080.
SettingT<INISettingCollection> uStreamingThreshold("uStreamingThreshold:Audio", 4194304u);
}   // namespace f4m_142bdc080

// @f4 0x142bdc0c0
namespace f4m_142bdc0c0 {
// src: PC_PDB_2019 0x142aa3210: uiAudioHWThread. One definition, two functions: its dynamic initializer 0x142aa3210 and its atexit
// destructor 0x142bdc0c0.
SettingT<INISettingCollection> uiAudioHWThread("uiAudioHWThread:Audio", 2u);
}   // namespace f4m_142bdc0c0

// @f4 0x142bdc100
namespace f4m_142bdc100 {
// src: PC_PDB_2019 0x142aa3270: uiInitialCacheSize. One definition, two functions: its dynamic initializer 0x142aa3270 and its atexit
// destructor 0x142bdc100.
SettingT<INISettingCollection> uiInitialCacheSize("uiInitialCacheSize:Audio", 1048576u);
}   // namespace f4m_142bdc100

// @f4 0x142bdc140
namespace f4m_142bdc140 {
// src: PC_PDB_2019 0x142aa32d0: uiMaxAudioCacheSize. One definition, two functions: its dynamic initializer 0x142aa32d0 and its atexit
// destructor 0x142bdc140.
SettingT<INISettingCollection> uiMaxAudioCacheSize("uiMaxAudioCacheSize:Audio", 2097152u);
}   // namespace f4m_142bdc140

// @f4 0x142bdc230
namespace f4m_142bdc230 {
// src: PC_PDB_2019 0x142aa3450: bShowCheckMemoryOutput. One definition, two functions: its dynamic initializer 0x142aa3450 and its atexit
// destructor 0x142bdc230.
SettingT<INISettingCollection> bShowCheckMemoryOutput("bShowCheckMemoryOutput:General", false);
}   // namespace f4m_142bdc230

// @f4 0x142bdc270
namespace f4m_142bdc270 {
// src: PC_PDB_2019 0x142aa34d0: uiMemoryLevelBufferSize. One definition, two functions: its dynamic initializer 0x142aa34d0 and its atexit
// destructor 0x142bdc270.
SettingT<INISettingCollection> uiMemoryLevelBufferSize("uiMemoryLevelBufferSize:General", 10485760u);
}   // namespace f4m_142bdc270

// @f4 0x142bdc2b0
namespace f4m_142bdc2b0 {
// src: PC_PDB_2019 0x142aa3530: uiMemoryLevelIdle. One definition, two functions: its dynamic initializer 0x142aa3530 and its atexit
// destructor 0x142bdc2b0.
SettingT<INISettingCollection> uiMemoryLevelIdle("uiMemoryLevelIdle:General", 104857600u);
}   // namespace f4m_142bdc2b0

// @f4 0x142bdc2f0
namespace f4m_142bdc2f0 {
// src: PC_PDB_2019 0x142aa3590: uiMemoryLevelIdleCritical. One definition, two functions: its dynamic initializer 0x142aa3590 and its atexit
// destructor 0x142bdc2f0.
SettingT<INISettingCollection> uiMemoryLevelIdleCritical("uiMemoryLevelIdleCritical:General", 26214400u);
}   // namespace f4m_142bdc2f0

// @f4 0x142bdc330
namespace f4m_142bdc330 {
// src: PC_PDB_2019 0x142aa35f0: uiMemoryLevelLoading. One definition, two functions: its dynamic initializer 0x142aa35f0 and its atexit
// destructor 0x142bdc330.
SettingT<INISettingCollection> uiMemoryLevelLoading("uiMemoryLevelLoading:General", 419430400u);
}   // namespace f4m_142bdc330

// @f4 0x142bdc370
namespace f4m_142bdc370 {
// src: PC_PDB_2019 0x142aa3650: uiMemoryLevelNumPasses. One definition, two functions: its dynamic initializer 0x142aa3650 and its atexit
// destructor 0x142bdc370.
SettingT<INISettingCollection> uiMemoryLevelNumPasses("uiMemoryLevelNumPasses:General", 3u);
}   // namespace f4m_142bdc370

// @f4 0x142bdc620
namespace f4m_142bdc620 {
// src: PC_PDB_2019 0x142aa3b40: iNumBitsForFullySeen. One definition, two functions: its dynamic initializer 0x142aa3b40 and its atexit
// destructor 0x142bdc620.
SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);
}   // namespace f4m_142bdc620
