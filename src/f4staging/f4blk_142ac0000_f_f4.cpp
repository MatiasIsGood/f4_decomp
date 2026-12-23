// src/f4staging/f4blk_142ac0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142acf880
namespace f4m_142acf880 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143809fc0;

void FUN_140024120();
void DestroyINISetting_fBookLightDiffuseColorB_Interface();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142acf880()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143809fc0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fBookLightDiffuseColorB_Interface);
}
}   // namespace f4m_142acf880
