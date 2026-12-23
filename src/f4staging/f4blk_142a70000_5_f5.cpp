// src/f4staging/f4blk_142a70000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a750f0
namespace f4m_142a750f0 {
// src: PC_PDB_2019 0x142a750f0: fTeammateCommandMenuDegrees. One definition, two functions: its dynamic initializer 0x142a750f0 and its atexit
// destructor 0x142bc6b30.
SettingT<INISettingCollection> fTeammateCommandMenuDegrees("fTeammateCommandMenuDegrees:Combat", 16.0f);
}   // namespace f4m_142a750f0

// @f4 0x142a75550
namespace f4m_142a75550 {
// src: PC_PDB_2019 0x142a75550: fUIBackgroundModel_TranslateX. One definition, two functions: its dynamic initializer 0x142a75550 and its atexit
// destructor 0x142bc6cd0.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateX("fUIBackgroundModel_TranslateX:Interface", 0.0f);
}   // namespace f4m_142a75550

// @f4 0x142a755c0
namespace f4m_142a755c0 {
// src: PC_PDB_2019 0x142a755c0: fUIBackgroundModel_TranslateY. One definition, two functions: its dynamic initializer 0x142a755c0 and its atexit
// destructor 0x142bc6d10.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateY("fUIBackgroundModel_TranslateY:Interface", 475.0f);
}   // namespace f4m_142a755c0

// @f4 0x142a75630
namespace f4m_142a75630 {
// src: PC_PDB_2019 0x142a75630: fUIBackgroundModel_TranslateZ. One definition, two functions: its dynamic initializer 0x142a75630 and its atexit
// destructor 0x142bc6d50.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateZ("fUIBackgroundModel_TranslateZ:Interface", 0.0f);
}   // namespace f4m_142a75630

// @f4 0x142a756f0
namespace f4m_142a756f0 {
// src: PC_PDB_2019 0x142a756f0: fSecsBeforeIdle. One definition, two functions: its dynamic initializer 0x142a756f0 and its atexit
// destructor 0x142bc6d90.
SettingT<INISettingCollection> fSecsBeforeIdle("fSecsBeforeIdle:General", 120.0f);
}   // namespace f4m_142a756f0

// @f4 0x142a75a60
namespace f4m_142a75a60 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143759b20;

void FUN_140024120();
void DestroyINISetting_fBuildABotMouseRotationScalar_Interface();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a75a60()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143759b20);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fBuildABotMouseRotationScalar_Interface);
}
}   // namespace f4m_142a75a60
