// src/f4staging/f4blk_142aa0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa8380
namespace f4m_142aa8380 {
// src: PC_PDB_2019 0x142aa8380: fDeathForceCleared. One definition, two functions: its dynamic initializer 0x142aa8380 and its atexit
// destructor 0x142bdf6b0.
SettingT<INISettingCollection> fDeathForceCleared("fDeathForceCleared:Combat", 1.0f);
}   // namespace f4m_142aa8380

// @f4 0x142aa8470
namespace f4m_142aa8470 {
// src: PC_PDB_2019 0x142aa8470: fINIDetectDoorsForPathingTime. One definition, two functions: its dynamic initializer 0x142aa8470 and its atexit
// destructor 0x142bdf730.
SettingT<INISettingCollection> fINIDetectDoorsForPathingTime("fINIDetectDoorsForPathingTime:Pathing", 0.5f);
}   // namespace f4m_142aa8470

// @f4 0x142aa8520
namespace f4m_142aa8520 {
// src: PC_PDB_2019 0x142aa8520: fMotionFeedbackMinAngleDelta. One definition, two functions: its dynamic initializer 0x142aa8520 and its atexit
// destructor 0x142bdf770.
SettingT<INISettingCollection> fMotionFeedbackMinAngleDelta("fMotionFeedbackMinAngleDelta:Animation", 20.0f);
}   // namespace f4m_142aa8520

// @f4 0x142aa8590
namespace f4m_142aa8590 {
// src: PC_PDB_2019 0x142aa8590: fMotionFeedbackMinSpeed. One definition, two functions: its dynamic initializer 0x142aa8590 and its atexit
// destructor 0x142bdf7b0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeed("fMotionFeedbackMinSpeed:Animation", 5.0f);
}   // namespace f4m_142aa8590

// @f4 0x142aa8600
namespace f4m_142aa8600 {
// src: PC_PDB_2019 0x142aa8600: fMotionFeedbackMinSpeedDelta. One definition, two functions: its dynamic initializer 0x142aa8600 and its atexit
// destructor 0x142bdf7f0.
SettingT<INISettingCollection> fMotionFeedbackMinSpeedDelta("fMotionFeedbackMinSpeedDelta:Animation", 25.0f);
}   // namespace f4m_142aa8600

// @f4 0x142aa8670
namespace f4m_142aa8670 {
// src: PC_PDB_2019 0x142aa8670: fMotionFeedbackMinTime. One definition, two functions: its dynamic initializer 0x142aa8670 and its atexit
// destructor 0x142bdf830.
SettingT<INISettingCollection> fMotionFeedbackMinTime("fMotionFeedbackMinTime:Animation", 0.5f);
}   // namespace f4m_142aa8670

// @f4 0x142aa8720
namespace f4m_142aa8720 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143794dd8;

void FUN_140024120();
void DestroyINISetting_fSpecialIdlePickTime_Animation();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142aa8720()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143794dd8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fSpecialIdlePickTime_Animation);
}
}   // namespace f4m_142aa8720

// @f4 0x142aa8d00
namespace f4m_142aa8d00 {
// src: PC_PDB_2019 0x142aa8d00: fAimDownDegrees. One definition, two functions: its dynamic initializer 0x142aa8d00 and its atexit
// destructor 0x142bdfc10.
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);
}   // namespace f4m_142aa8d00

// @f4 0x142aa8f50
namespace f4m_142aa8f50 {
// src: PC_PDB_2019 0x142aa8f50: fFurnitureAnimationTimeout. One definition, two functions: its dynamic initializer 0x142aa8f50 and its atexit
// destructor 0x142bdfd50.
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);
}   // namespace f4m_142aa8f50

// @f4 0x142aa8fc0
namespace f4m_142aa8fc0 {
// src: PC_PDB_2019 0x142aa8fc0: fFurnitureWalkingEntryMinAcceptableDistance. One definition, two functions: its dynamic initializer 0x142aa8fc0 and its atexit
// destructor 0x142bdfd90.
SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation", 60.0f);
}   // namespace f4m_142aa8fc0
