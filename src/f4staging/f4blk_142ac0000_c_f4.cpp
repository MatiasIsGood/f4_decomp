// src/f4staging/f4blk_142ac0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acc320
namespace f4m_142acc320 {
// src: PC_PDB_2019 0x142acc320: fLoadingMenuSceneLightSpotFOV. One definition, two functions: its dynamic initializer 0x142acc320 and its atexit
// destructor 0x142bf3a80.
SettingT<INISettingCollection> fLoadingMenuSceneLightSpotFOV("fLoadingMenuSceneLightSpotFOV:Interface", 10.0f);
}   // namespace f4m_142acc320

// @f4 0x142acc940
namespace f4m_142acc940 {
// src: PC_PDB_2019 0x142acc940: fLoadingModel_ThumbstickAxisMin. One definition, two functions: its dynamic initializer 0x142acc940 and its atexit
// destructor 0x142bf3e00.
SettingT<INISettingCollection> fLoadingModel_ThumbstickAxisMin("fLoadingModel_ThumbstickAxisMin:Interface", 0.35f);
}   // namespace f4m_142acc940

// @f4 0x142acc9b0
namespace f4m_142acc9b0 {
// src: PC_PDB_2019 0x142acc9b0: fLoadingModel_ThumbstickToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc9b0 and its atexit
// destructor 0x142bf3e40.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToPanSpeed("fLoadingModel_ThumbstickToPanSpeed:Interface", 0.2f);
}   // namespace f4m_142acc9b0

// @f4 0x142acca90
namespace f4m_142acca90 {
// src: PC_PDB_2019 0x142acca90: fLoadingModel_TriggerRepeatRate. One definition, two functions: its dynamic initializer 0x142acca90 and its atexit
// destructor 0x142bf3ec0.
SettingT<INISettingCollection> fLoadingModel_TriggerRepeatRate("fLoadingModel_TriggerRepeatRate:Interface", 0.016666f);
}   // namespace f4m_142acca90

// @f4 0x142accb00
namespace f4m_142accb00 {
// src: PC_PDB_2019 0x142accb00: fLoadingModel_TriggerZoomSpeed. One definition, two functions: its dynamic initializer 0x142accb00 and its atexit
// destructor 0x142bf3f00.
SettingT<INISettingCollection> fLoadingModel_TriggerZoomSpeed("fLoadingModel_TriggerZoomSpeed:Interface", 0.02f);
}   // namespace f4m_142accb00

// @f4 0x142accc10
namespace f4m_142accc10 {
// src: PC_PDB_2019 0x142accc10: sForcedLoadScreenEditorID. One definition, two functions: its dynamic initializer 0x142accc10 and its atexit
// destructor 0x142bf3f40.
SettingT<INISettingCollection> sForcedLoadScreenEditorID("sForcedLoadScreenEditorID:Interface", "");
}   // namespace f4m_142accc10

// @f4 0x142accc70
namespace f4m_142accc70 {
// src: PC_PDB_2019 0x142accc70: sLoadScreenLUT. One definition, two functions: its dynamic initializer 0x142accc70 and its atexit
// destructor 0x142bf3f80.
SettingT<INISettingCollection> sLoadScreenLUT("sLoadScreenLUT:Display", "Textures\\Effects\\LUTs\\LoadingMenuColorLUT.dds");
}   // namespace f4m_142accc70

// @f4 0x142accd70
namespace f4m_142accd70 {
// src: PC_PDB_2019 0x142accd70: uLoadingModel_DelayBeforeAutoSpin. One definition, two functions: its dynamic initializer 0x142accd70 and its atexit
// destructor 0x142bf4010.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeAutoSpin("uLoadingModel_DelayBeforeAutoSpin:Interface", 1000u);
}   // namespace f4m_142accd70

// @f4 0x142accdd0
namespace f4m_142accdd0 {
// src: PC_PDB_2019 0x142accdd0: uLoadingModel_DelayBeforeSoundLoopEnds. One definition, two functions: its dynamic initializer 0x142accdd0 and its atexit
// destructor 0x142bf4050.
SettingT<INISettingCollection> uLoadingModel_DelayBeforeSoundLoopEnds("uLoadingModel_DelayBeforeSoundLoopEnds:Interface", 100u);
}   // namespace f4m_142accdd0
