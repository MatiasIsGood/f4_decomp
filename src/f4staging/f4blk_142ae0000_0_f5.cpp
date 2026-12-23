// src/f4staging/f4blk_142ae0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ae03b0
namespace f4m_142ae03b0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14382b528;

void FUN_140024120();
void DestroyINISetting_fAnimInterpFarDist_Animation();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ae03b0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14382b528);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fAnimInterpFarDist_Animation);
}
}   // namespace f4m_142ae03b0

// @f4 0x142ae0420
namespace f4m_142ae0420 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfc310();
extern "C" uint8_t DAT_14382b4f8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0420() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14382b4f8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfc310);
}
}   // namespace f4m_142ae0420

// @f4 0x142ae0490
namespace f4m_142ae0490 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfc350();
extern "C" uint8_t DAT_14382b4e0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0490() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14382b4e0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfc350);
}
}   // namespace f4m_142ae0490

// @f4 0x142ae0500
namespace f4m_142ae0500 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfc390();
extern "C" uint8_t DAT_14382b510[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0500() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14382b510);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfc390);
}
}   // namespace f4m_142ae0500

// @f4 0x142ae0570
namespace f4m_142ae0570 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14382b540;

void FUN_140024120();
void DestroyINISetting_fAnimInterpSlop_Animation();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ae0570()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14382b540);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fAnimInterpSlop_Animation);
}
}   // namespace f4m_142ae0570

// @f4 0x142ae0600
namespace f4m_142ae0600 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14382b4c8;

void FUN_140024120();
void FUN_142bfc410();
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ae0600()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14382b4c8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(FUN_142bfc410);
}
}   // namespace f4m_142ae0600

// @f4 0x142ae0dc0
namespace f4m_142ae0dc0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfc780();
extern "C" uint8_t DAT_14382ccb8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0dc0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14382ccb8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfc780);
}
}   // namespace f4m_142ae0dc0

// @f4 0x142ae0f40
namespace f4m_142ae0f40 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bfc800();
extern "C" uint8_t DAT_14382cd10[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0f40() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14382cd10);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bfc800);
}
}   // namespace f4m_142ae0f40
