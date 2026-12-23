// src/f4staging/f4blk_142a90000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a99bf0
namespace f4m_142a99bf0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143787d50;

void FUN_140024120();
void SettingDestructor_fASFadeOutTime_Audio();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a99bf0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143787d50);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fASFadeOutTime_Audio);
}
}   // namespace f4m_142a99bf0

// @f4 0x142a99c60
namespace f4m_142a99c60 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6b30();
extern "C" uint8_t DAT_143787d80[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99c60() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143787d80);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6b30);
}
}   // namespace f4m_142a99c60

// @f4 0x142a99cd0
namespace f4m_142a99cd0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6b70();
extern "C" uint8_t DAT_143787d68[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99cd0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143787d68);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6b70);
}
}   // namespace f4m_142a99cd0

// @f4 0x142a99d40
namespace f4m_142a99d40 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145b5be58;
extern uint8_t DAT_143787f98;

void FUN_14010a0a0();
void SettingDestructor_fAudioMasterVolume_AudioMenu();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a99d40()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_14010a0a0();
	DAT_145b5be58->Register(&DAT_143787f98);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fAudioMasterVolume_AudioMenu);
}
}   // namespace f4m_142a99d40

// @f4 0x142a99dd0
namespace f4m_142a99dd0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143788088;

void FUN_140024120();
void SettingDestructor_fDialogueDuckingCooldownSecs_Audio();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a99dd0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143788088);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fDialogueDuckingCooldownSecs_Audio);
}
}   // namespace f4m_142a99dd0

// @f4 0x142a99e40
namespace f4m_142a99e40 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6c30();
extern "C" uint8_t DAT_1437880a0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99e40() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1437880a0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6c30);
}
}   // namespace f4m_142a99e40

// @f4 0x142a99eb0
namespace f4m_142a99eb0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6c70();
extern "C" uint8_t DAT_143788040[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99eb0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143788040);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6c70);
}
}   // namespace f4m_142a99eb0

// @f4 0x142a99f40
namespace f4m_142a99f40 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6cb0();
extern "C" uint8_t DAT_143787e10[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99f40() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143787e10);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6cb0);
}
}   // namespace f4m_142a99f40

// @f4 0x142a99fb0
namespace f4m_142a99fb0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bd6cf0();
extern "C" uint8_t DAT_143787df8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99fb0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143787df8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bd6cf0);
}
}   // namespace f4m_142a99fb0
