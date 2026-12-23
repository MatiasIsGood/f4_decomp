// src/f4staging/f4blk_142a90000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9e670
namespace f4m_142a9e670 {
// src: PC_PDB_2019 0x142a9e670: fCollisionSoundHeavyThreshold. One definition, two functions: its dynamic initializer 0x142a9e670 and its atexit
// destructor 0x142bd9000.
SettingT<INISettingCollection> fCollisionSoundHeavyThreshold("fCollisionSoundHeavyThreshold:Audio", 200.0f);
}   // namespace f4m_142a9e670

// @f4 0x142a9e800
namespace f4m_142a9e800 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14378a868;

void FUN_140024120();
void SettingDestructor_fChancesToPlayAlternateIntro_General();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a9e800()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14378a868);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fChancesToPlayAlternateIntro_General);
}
}   // namespace f4m_142a9e800
