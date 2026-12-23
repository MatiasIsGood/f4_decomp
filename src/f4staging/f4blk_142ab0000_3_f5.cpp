// src/f4staging/f4blk_142ab0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab3020
namespace f4m_142ab3020 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be7160();
extern "C" uint8_t DAT_14379b638[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab3020() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b638);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be7160);
}
}   // namespace f4m_142ab3020

// @f4 0x142ab3100
namespace f4m_142ab3100 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be71e0();
extern "C" uint8_t DAT_14379b608[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab3100() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b608);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be71e0);
}
}   // namespace f4m_142ab3100

// @f4 0x142ab3170
namespace f4m_142ab3170 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be7220();
extern "C" uint8_t DAT_14379b5f0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab3170() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b5f0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be7220);
}
}   // namespace f4m_142ab3170

// @f4 0x142ab3250
namespace f4m_142ab3250 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14379b5c0;

void FUN_140024120();
void DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ab3250()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14379b5c0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fRotationSpeedDeltaSmoothedMaxSpeed_Animation);
}
}   // namespace f4m_142ab3250

// @f4 0x142ab3570
namespace f4m_142ab3570 {
// src: PC_PDB_2019 0x142ab3570: fKnockdownTargetMagnitude. One definition, two functions: its dynamic initializer 0x142ab3570 and its atexit
// destructor 0x142be7480.
SettingT<INISettingCollection> fKnockdownTargetMagnitude("fKnockdownTargetMagnitude:Gameplay", 100.0f);
}   // namespace f4m_142ab3570
