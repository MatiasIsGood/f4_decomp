// src/f4staging/f4blk_142b30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b3c0c0
namespace f4m_142b3c0c0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a6eb8;

void FUN_140024120();
void DestroyINISetting_fTotalTimeThreshold_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3c0c0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a6eb8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fTotalTimeThreshold_Pathfinding);
}
}   // namespace f4m_142b3c0c0
