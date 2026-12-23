// src/f4staging/f4blk_142ab0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab4da0
namespace f4m_142ab4da0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be8620();
extern "C" uint8_t DAT_1437b2ba0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab4da0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1437b2ba0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be8620);
}
}   // namespace f4m_142ab4da0

// @f4 0x142ab4e50
namespace f4m_142ab4e50 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1437b2bc0;

void FUN_140024120();
void DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ab4e50()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1437b2bc0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion);
}
}   // namespace f4m_142ab4e50
