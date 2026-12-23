// src/f4staging/f4blk_142a30000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a340c0
namespace f4m_142a340c0 {
// src: PC_PDB_2019 0x142a340c0: fSplashSoundMedium. One definition, two functions: its dynamic initializer 0x142a340c0 and its atexit
// destructor 0x142ba41f0.
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);
}   // namespace f4m_142a340c0

// @f4 0x142a34130
namespace f4m_142a34130 {
// src: PC_PDB_2019 0x142a34130: fSplashSoundOutMult. One definition, two functions: its dynamic initializer 0x142a34130 and its atexit
// destructor 0x142ba4230.
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);
}   // namespace f4m_142a34130

// @f4 0x142a341a0
namespace f4m_142a341a0 {
// src: PC_PDB_2019 0x142a341a0: fSplashSoundTimer. One definition, two functions: its dynamic initializer 0x142a341a0 and its atexit
// destructor 0x142ba4270.
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);
}   // namespace f4m_142a341a0

// @f4 0x142a344b0
namespace f4m_142a344b0 {
// src: PC_PDB_2019 0x142a344b0: fSprintBatteryDrainRate. One definition, two functions: its dynamic initializer 0x142a344b0 and its atexit
// destructor 0x142ba4430.
SettingT<GameSettingCollection> fSprintBatteryDrainRate("fSprintBatteryDrainRate", 15.0f);
}   // namespace f4m_142a344b0

// @f4 0x142a34520
namespace f4m_142a34520 {
// src: PC_PDB_2019 0x142a34520: fSprintEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a34520 and its atexit
// destructor 0x142ba4470.
SettingT<GameSettingCollection> fSprintEncumbranceMult("fSprintEncumbranceMult", 1.0f);
}   // namespace f4m_142a34520

// @f4 0x142a34d70
namespace f4m_142a34d70 {
// src: PC_PDB_2019 0x142a34d70: fTrainingMultCost. One definition, two functions: its dynamic initializer 0x142a34d70 and its atexit
// destructor 0x142ba4930.
SettingT<GameSettingCollection> fTrainingMultCost("fTrainingMultCost", 2.0f);
}   // namespace f4m_142a34d70

// @f4 0x142a34de0
namespace f4m_142a34de0 {
// src: PC_PDB_2019 0x142a34de0: fTryTalkAnimationTimer. One definition, two functions: its dynamic initializer 0x142a34de0 and its atexit
// destructor 0x142ba4970.
SettingT<GameSettingCollection> fTryTalkAnimationTimer("fTryTalkAnimationTimer", 3.0f);
}   // namespace f4m_142a34de0

// @f4 0x142a34e50
namespace f4m_142a34e50 {
// src: PC_PDB_2019 0x142a34e50: fVATSCriticalChargeBase. One definition, two functions: its dynamic initializer 0x142a34e50 and its atexit
// destructor 0x142ba49b0.
SettingT<GameSettingCollection> fVATSCriticalChargeBase("fVATSCriticalChargeBase", 5.0f);
}   // namespace f4m_142a34e50

// @f4 0x142a34ec0
namespace f4m_142a34ec0 {
// src: PC_PDB_2019 0x142a34ec0: fVATSCriticalChargeBonusMult. One definition, two functions: its dynamic initializer 0x142a34ec0 and its atexit
// destructor 0x142ba49f0.
SettingT<GameSettingCollection> fVATSCriticalChargeBonusMult("fVATSCriticalChargeBonusMult", 1.0f);
}   // namespace f4m_142a34ec0

// @f4 0x142a34fa0
namespace f4m_142a34fa0 {
// src: PC_PDB_2019 0x142a34fa0: fVATSSmartCameraCheckHeightMin. One definition, two functions: its dynamic initializer 0x142a34fa0 and its atexit
// destructor 0x142ba4a70.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightMin("fVATSSmartCameraCheckHeightMin", 60.0f);
}   // namespace f4m_142a34fa0
