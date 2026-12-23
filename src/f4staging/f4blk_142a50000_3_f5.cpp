// src/f4staging/f4blk_142a50000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a53030
namespace f4m_142a53030 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6e10();
extern "C" uint8_t DAT_143733498[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a53030() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733498);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6e10);
}
}   // namespace f4m_142a53030

// @f4 0x142a53680
namespace f4m_142a53680 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143733d08;

void FUN_140024120();
void DestroyINISetting_fLodDistance_LOD();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a53680()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143733d08);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fLodDistance_LOD);
}
}   // namespace f4m_142a53680

// @f4 0x142a536f0
namespace f4m_142a536f0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb7290();
extern "C" uint8_t DAT_143733d20[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a536f0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143733d20);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb7290);
}
}   // namespace f4m_142a536f0
