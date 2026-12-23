// src/f4staging/f4blk_142a90000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a9bdf0
namespace f4m_142a9bdf0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143789588;

void FUN_140024120();
void SettingDestructor_fRadioMinSignalLevel_General();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a9bdf0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143789588);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fRadioMinSignalLevel_General);
}
}   // namespace f4m_142a9bdf0

// @f4 0x142a9be60
namespace f4m_142a9be60 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd7cb0();
extern "C" uint8_t DAT_1437895b8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9be60() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1437895b8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd7cb0);
}
}   // namespace f4m_142a9be60

// @f4 0x142a9bed0
namespace f4m_142a9bed0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143789540;

void FUN_140024120();
void SettingDestructor_fRadioPathSearchInterval_General();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a9bed0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143789540);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fRadioPathSearchInterval_General);
}
}   // namespace f4m_142a9bed0

// @f4 0x142a9bf40
namespace f4m_142a9bf40 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd7d30();
extern "C" uint8_t DAT_143789558[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9bf40() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143789558);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd7d30);
}
}   // namespace f4m_142a9bf40

// @f4 0x142a9bfb0
namespace f4m_142a9bfb0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd7d70();
extern "C" uint8_t DAT_143789570[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9bfb0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143789570);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd7d70);
}
}   // namespace f4m_142a9bfb0
