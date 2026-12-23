// src/f4staging/f4blk_142ab0000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab1010
namespace f4m_142ab1010 {
// src: PC_PDB_2019 0x142ab1010: fMouseHeadingXScale. One definition, two functions: its dynamic initializer 0x142ab1010 and its atexit
// destructor 0x142be6190.
SettingT<INISettingCollection> fMouseHeadingXScale("fMouseHeadingXScale:Controls", 0.021f);
}   // namespace f4m_142ab1010

// @f4 0x142ab1080
namespace f4m_142ab1080 {
// src: PC_PDB_2019 0x142ab1080: fMouseHeadingYScale. One definition, two functions: its dynamic initializer 0x142ab1080 and its atexit
// destructor 0x142be61d0.
SettingT<INISettingCollection> fMouseHeadingYScale("fMouseHeadingYScale:Controls", 0.021f);
}   // namespace f4m_142ab1080

// @f4 0x142ab10f0
namespace f4m_142ab10f0 {
// src: PC_PDB_2019 0x142ab10f0: fMovementAxisDeadzone_G. One definition, two functions: its dynamic initializer 0x142ab10f0 and its atexit
// destructor 0x142be6210.
SettingT<INISettingCollection> fMovementAxisDeadzone_G("fMovementAxisDeadzone:Controls", 0.0f);
}   // namespace f4m_142ab10f0

// @f4 0x142ab1160
namespace f4m_142ab1160 {
// src: PC_PDB_2019 0x142ab1160: fPowerArmorExitDelay. One definition, two functions: its dynamic initializer 0x142ab1160 and its atexit
// destructor 0x142be6250.
SettingT<INISettingCollection> fPowerArmorExitDelay("fPowerArmorExitDelay:Controls", 0.4f);
}   // namespace f4m_142ab1160

// @f4 0x142ab11d0
namespace f4m_142ab11d0 {
// src: PC_PDB_2019 0x142ab11d0: fReloadReadyDelay. One definition, two functions: its dynamic initializer 0x142ab11d0 and its atexit
// destructor 0x142be6290.
SettingT<INISettingCollection> fReloadReadyDelay("fReloadReadyDelay:Controls", 0.4f);
}   // namespace f4m_142ab11d0

// @f4 0x142ab1240
namespace f4m_142ab1240 {
// src: PC_PDB_2019 0x142ab1240: fReverseDirThreshold_G. One definition, two functions: its dynamic initializer 0x142ab1240 and its atexit
// destructor 0x142be62d0.
SettingT<INISettingCollection> fReverseDirThreshold_G("fReverseDirThreshold:Controls", 0.3f);
}   // namespace f4m_142ab1240

// @f4 0x142ab12f0
namespace f4m_142ab12f0 {
// src: PC_PDB_2019 0x142ab12f0: fSubsequentPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab12f0 and its atexit
// destructor 0x142be6310.
SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G("fSubsequentPowerAttackDelay:Controls", 2.0f);
}   // namespace f4m_142ab12f0

// @f4 0x142ab1360
namespace f4m_142ab1360 {
// src: PC_PDB_2019 0x142ab1360: fSubsequentPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab1360 and its atexit
// destructor 0x142be6350.
SettingT<INISettingCollection> fSubsequentPowerBashDelay_G("fSubsequentPowerBashDelay:Controls", 2.0f);
}   // namespace f4m_142ab1360

// @f4 0x142ab13d0
namespace f4m_142ab13d0 {
// src: PC_PDB_2019 0x142ab13d0: fThrowDelay_G. One definition, two functions: its dynamic initializer 0x142ab13d0 and its atexit
// destructor 0x142be6390.
SettingT<INISettingCollection> fThrowDelay_G("fThrowDelay:Controls", 0.3f);
}   // namespace f4m_142ab13d0

// @f4 0x142ab1440
namespace f4m_142ab1440 {
// src: PC_PDB_2019 0x142ab1440: fTogglePOVDelay. One definition, two functions: its dynamic initializer 0x142ab1440 and its atexit
// destructor 0x142be63d0.
SettingT<INISettingCollection> fTogglePOVDelay("fTogglePOVDelay:Controls", 0.0f);
}   // namespace f4m_142ab1440

// @f4 0x142ab14b0
namespace f4m_142ab14b0 {
// src: PC_PDB_2019 0x142ab14b0: fTriggerLatchEngagePercent. One definition, two functions: its dynamic initializer 0x142ab14b0 and its atexit
// destructor 0x142be6410.
SettingT<INISettingCollection> fTriggerLatchEngagePercent("fTriggerLatchEngagePercent:Controls", 0.33f);
}   // namespace f4m_142ab14b0

// @f4 0x142ab1520
namespace f4m_142ab1520 {
// src: PC_PDB_2019 0x142ab1520: fTriggerLatchReleasePercent. One definition, two functions: its dynamic initializer 0x142ab1520 and its atexit
// destructor 0x142be6450.
SettingT<INISettingCollection> fTriggerLatchReleasePercent("fTriggerLatchReleasePercent:Controls", 0.15f);
}   // namespace f4m_142ab1520

// @f4 0x142ab1590
namespace f4m_142ab1590 {
// src: PC_PDB_2019 0x142ab1590: fZKeyDelay. One definition, two functions: its dynamic initializer 0x142ab1590 and its atexit
// destructor 0x142be6490.
SettingT<INISettingCollection> fZKeyDelay("fZKeyDelay:Controls", 0.2f);
}   // namespace f4m_142ab1590

// @f4 0x142ab16e0
namespace f4m_142ab16e0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be6550();
extern "C" uint8_t DAT_14379ae68[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab16e0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379ae68);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be6550);
}
}   // namespace f4m_142ab16e0
