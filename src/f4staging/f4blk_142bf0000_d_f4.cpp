// src/f4staging/f4blk_142bf0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bfd190
namespace f4m_142bfd190 {
// src: PC_PDB_2019 0x142aeca30: fKeepAliveReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aeca30 and its atexit
// destructor 0x142bfd190.
SettingT<INISettingCollection> fKeepAliveReceiveTimeoutMs("fKeepAliveReceiveTimeoutMs:Companion", 10000.0f);
}   // namespace f4m_142bfd190

// @f4 0x142bfd1d0
namespace f4m_142bfd1d0 {
// src: PC_PDB_2019 0x142aecaa0: iKeepAliveSendDelayMs. One definition, two functions: its dynamic initializer 0x142aecaa0 and its atexit
// destructor 0x142bfd1d0.
SettingT<INISettingCollection> iKeepAliveSendDelayMs("iKeepAliveSendDelayMs:Companion", 1000);
}   // namespace f4m_142bfd1d0

// @f4 0x142bfd210
namespace f4m_142bfd210 {
// src: PC_PDB_2019 0x142aecb00: iMaxIncomingMessageSize. One definition, two functions: its dynamic initializer 0x142aecb00 and its atexit
// destructor 0x142bfd210.
SettingT<INISettingCollection> iMaxIncomingMessageSize("iMaxIncomingMessageSize:Companion", 1000000);
}   // namespace f4m_142bfd210

// @f4 0x142bfd250
namespace f4m_142bfd250 {
// src: PC_PDB_2019 0x142aecb60: iReceiveBufferInitialSize. One definition, two functions: its dynamic initializer 0x142aecb60 and its atexit
// destructor 0x142bfd250.
SettingT<INISettingCollection> iReceiveBufferInitialSize("iReceiveBufferInitialSize:Companion", 256);
}   // namespace f4m_142bfd250

// @f4 0x142bfd290
namespace f4m_142bfd290 {
// src: PC_PDB_2019 0x142aecbc0: iSmartglassReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecbc0 and its atexit
// destructor 0x142bfd290.
SettingT<INISettingCollection> iSmartglassReceiveTimeoutMs("iSmartglassReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142bfd290

// @f4 0x142bfd2d0
namespace f4m_142bfd2d0 {
// src: PC_PDB_2019 0x142aecc20: iSocketAcceptTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc20 and its atexit
// destructor 0x142bfd2d0.
SettingT<INISettingCollection> iSocketAcceptTimeoutMs("iSocketAcceptTimeoutMs:Companion", 800);
}   // namespace f4m_142bfd2d0

// @f4 0x142bfd310
namespace f4m_142bfd310 {
// src: PC_PDB_2019 0x142aecc80: iSocketReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc80 and its atexit
// destructor 0x142bfd310.
SettingT<INISettingCollection> iSocketReceiveTimeoutMs("iSocketReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142bfd310

// @f4 0x142bfd350
namespace f4m_142bfd350 {
// src: PC_PDB_2019 0x142aecce0: iSocketSendTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecce0 and its atexit
// destructor 0x142bfd350.
SettingT<INISettingCollection> iSocketSendTimeoutMs("iSocketSendTimeoutMs:Companion", 5000);
}   // namespace f4m_142bfd350

// @f4 0x142bfd730
namespace f4m_142bfd730 {
// src: PC_PDB_2019 0x142aed2e0: bGamepadEnable_G. One definition, two functions: its dynamic initializer 0x142aed2e0 and its atexit
// destructor 0x142bfd730.
SettingT<INIPrefSettingCollection> bGamepadEnable_G("bGamepadEnable:General", true);
}   // namespace f4m_142bfd730

// @f4 0x142bfd770
namespace f4m_142bfd770 {
// src: PC_PDB_2019 0x142aed340: bUseDebugGamepad. One definition, two functions: its dynamic initializer 0x142aed340 and its atexit
// destructor 0x142bfd770.
SettingT<INISettingCollection> bUseDebugGamepad("bUseDebugGamepad:General", false);
}   // namespace f4m_142bfd770

// @f4 0x142bfd7b0
namespace f4m_142bfd7b0 {
// src: PC_PDB_2019 0x142aed3a0: iGamepadLight_PipboyLightB. One definition, two functions: its dynamic initializer 0x142aed3a0 and its atexit
// destructor 0x142bfd7b0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightB("uiPipboyLightB:GamepadLight", 0u);
}   // namespace f4m_142bfd7b0

// @f4 0x142bfd7f0
namespace f4m_142bfd7f0 {
// src: PC_PDB_2019 0x142aed400: iGamepadLight_PipboyLightG. One definition, two functions: its dynamic initializer 0x142aed400 and its atexit
// destructor 0x142bfd7f0.
SettingT<INISettingCollection> iGamepadLight_PipboyLightG("uiPipboyLightG:GamepadLight", 255u);
}   // namespace f4m_142bfd7f0

// @f4 0x142bfd830
namespace f4m_142bfd830 {
// src: PC_PDB_2019 0x142aed460: iGamepadLight_PipboyLightR. One definition, two functions: its dynamic initializer 0x142aed460 and its atexit
// destructor 0x142bfd830.
SettingT<INISettingCollection> iGamepadLight_PipboyLightR("uiPipboyLightR:GamepadLight", 0u);
}   // namespace f4m_142bfd830

// @f4 0x142bfd870
namespace f4m_142bfd870 {
// src: PC_PDB_2019 0x142aed4c0: iGamepadLight_PowerArmorB. One definition, two functions: its dynamic initializer 0x142aed4c0 and its atexit
// destructor 0x142bfd870.
SettingT<INISettingCollection> iGamepadLight_PowerArmorB("uiPowerArmorB:GamepadLight", 0u);
}   // namespace f4m_142bfd870

// @f4 0x142bfd8b0
namespace f4m_142bfd8b0 {
// src: PC_PDB_2019 0x142aed520: iGamepadLight_PowerArmorG. One definition, two functions: its dynamic initializer 0x142aed520 and its atexit
// destructor 0x142bfd8b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorG("uiPowerArmorG:GamepadLight", 173u);
}   // namespace f4m_142bfd8b0

// @f4 0x142bfd8f0
namespace f4m_142bfd8f0 {
// src: PC_PDB_2019 0x142aed580: iGamepadLight_PowerArmorLightB. One definition, two functions: its dynamic initializer 0x142aed580 and its atexit
// destructor 0x142bfd8f0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightB("uiPowerArmorLightB:GamepadLight", 255u);
}   // namespace f4m_142bfd8f0

// @f4 0x142bfd930
namespace f4m_142bfd930 {
// src: PC_PDB_2019 0x142aed5e0: iGamepadLight_PowerArmorLightG. One definition, two functions: its dynamic initializer 0x142aed5e0 and its atexit
// destructor 0x142bfd930.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightG("uiPowerArmorLightG:GamepadLight", 255u);
}   // namespace f4m_142bfd930

// @f4 0x142bfd970
namespace f4m_142bfd970 {
// src: PC_PDB_2019 0x142aed640: iGamepadLight_PowerArmorLightR. One definition, two functions: its dynamic initializer 0x142aed640 and its atexit
// destructor 0x142bfd970.
SettingT<INISettingCollection> iGamepadLight_PowerArmorLightR("uiPowerArmorLightR:GamepadLight", 255u);
}   // namespace f4m_142bfd970

// @f4 0x142bfd9b0
namespace f4m_142bfd9b0 {
// src: PC_PDB_2019 0x142aed6a0: iGamepadLight_PowerArmorR. One definition, two functions: its dynamic initializer 0x142aed6a0 and its atexit
// destructor 0x142bfd9b0.
SettingT<INISettingCollection> iGamepadLight_PowerArmorR("uiPowerArmorR:GamepadLight", 255u);
}   // namespace f4m_142bfd9b0

// @f4 0x142bfda10
namespace f4m_142bfda10 {
// src: PC_PDB_2019 0x142aed760: fDirectionalDeadzone. One definition, two functions: its dynamic initializer 0x142aed760 and its atexit
// destructor 0x142bfda10.
SettingT<INISettingCollection> fDirectionalDeadzone("fDirectionalDeadzone:Controls", 0.5f);
}   // namespace f4m_142bfda10

// @f4 0x142bfda50
namespace f4m_142bfda50 {
// src: PC_PDB_2019 0x142aed7d0: fLThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed7d0 and its atexit
// destructor 0x142bfda50.
SettingT<INISettingCollection> fLThumbDeadzoneMax_G("fLThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142bfda50

// @f4 0x142bfda90
namespace f4m_142bfda90 {
// src: PC_PDB_2019 0x142aed840: fLThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed840 and its atexit
// destructor 0x142bfda90.
SettingT<INISettingCollection> fLThumbDeadzone_G("fLThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142bfda90

// @f4 0x142bfdad0
namespace f4m_142bfdad0 {
// src: PC_PDB_2019 0x142aed8b0: fRThumbDeadzoneMax_G. One definition, two functions: its dynamic initializer 0x142aed8b0 and its atexit
// destructor 0x142bfdad0.
SettingT<INISettingCollection> fRThumbDeadzoneMax_G("fRThumbDeadzoneMax:Controls", 0.94f);
}   // namespace f4m_142bfdad0

// @f4 0x142bfdb10
namespace f4m_142bfdb10 {
// src: PC_PDB_2019 0x142aed920: fRThumbDeadzone_G. One definition, two functions: its dynamic initializer 0x142aed920 and its atexit
// destructor 0x142bfdb10.
SettingT<INISettingCollection> fRThumbDeadzone_G("fRThumbDeadzone:Controls", 0.25f);
}   // namespace f4m_142bfdb10

// @f4 0x142bfdb50
namespace f4m_142bfdb50 {
// src: PC_PDB_2019 0x142aed990: fThumbstickRepeatLong. One definition, two functions: its dynamic initializer 0x142aed990 and its atexit
// destructor 0x142bfdb50.
SettingT<INISettingCollection> fThumbstickRepeatLong("fThumbstickRepeatLong:Controls", 0.5f);
}   // namespace f4m_142bfdb50

// @f4 0x142bfdb90
namespace f4m_142bfdb90 {
// src: PC_PDB_2019 0x142aeda00: fThumbstickRepeatShort. One definition, two functions: its dynamic initializer 0x142aeda00 and its atexit
// destructor 0x142bfdb90.
SettingT<INISettingCollection> fThumbstickRepeatShort("fThumbstickRepeatShort:Controls", 0.1f);
}   // namespace f4m_142bfdb90

// @f4 0x142bfdbd0
namespace f4m_142bfdbd0 {
// src: PC_PDB_2019 0x142aeda70: fTriggerDeadzone_G. One definition, two functions: its dynamic initializer 0x142aeda70 and its atexit
// destructor 0x142bfdbd0.
SettingT<INISettingCollection> fTriggerDeadzone_G("fTriggerDeadzone:Controls", 0.05f);
}   // namespace f4m_142bfdbd0

// @f4 0x142bfdc10
namespace f4m_142bfdc10 {
// src: PC_PDB_2019 0x142aedae0: uRepeatsUntilShort. One definition, two functions: its dynamic initializer 0x142aedae0 and its atexit
// destructor 0x142bfdc10.
SettingT<INISettingCollection> uRepeatsUntilShort("uRepeatsUntilShort:Controls", 1u);
}   // namespace f4m_142bfdc10

// @f4 0x142bfdc50
namespace f4m_142bfdc50 {
// src: PC_PDB_2019 0x142aedb40: bBackgroundMouse_G. One definition, two functions: its dynamic initializer 0x142aedb40 and its atexit
// destructor 0x142bfdc50.
SettingT<INISettingCollection> bBackgroundMouse_G("bBackgroundMouse:Controls", false);
}   // namespace f4m_142bfdc50

// @f4 0x142bfdff0
namespace f4m_142bfdff0 {
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
}   // namespace f4m_142bfdff0
