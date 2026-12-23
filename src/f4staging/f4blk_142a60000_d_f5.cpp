// src/f4staging/f4blk_142a60000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a6d840
namespace f4m_142a6d840 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3100();
extern "C" uint8_t DAT_14374c6f8[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a6d840() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_14374c6f8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3100);
}
}   // namespace f4m_142a6d840

// @f4 0x142a6d8b0
namespace f4m_142a6d8b0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3140();
extern "C" uint8_t DAT_14374c6e0[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a6d8b0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_14374c6e0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3140);
}
}   // namespace f4m_142a6d8b0

// @f4 0x142a6d920
namespace f4m_142a6d920 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3180();
extern "C" uint8_t DAT_14374c6b0[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a6d920() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_14374c6b0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3180);
}
}   // namespace f4m_142a6d920

// @f4 0x142a6d990
namespace f4m_142a6d990 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374c638;

void FUN_140024120();
void SettingDestructor_fSidechainAttackSecs_Audio();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a6d990()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374c638);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fSidechainAttackSecs_Audio);
}
}   // namespace f4m_142a6d990

// @f4 0x142a6da00
namespace f4m_142a6da00 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374c650;

void FUN_140024120();
void SettingDestructor_fSidechainReleaseSecs_Audio();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a6da00()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374c650);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fSidechainReleaseSecs_Audio);
}
}   // namespace f4m_142a6da00

// @f4 0x142a6da70
namespace f4m_142a6da70 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374c680;

void FUN_140024120();
void SettingDestructor_fSidechainThresholdMaxDB_Audio();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a6da70()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374c680);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fSidechainThresholdMaxDB_Audio);
}
}   // namespace f4m_142a6da70

// @f4 0x142a6dae0
namespace f4m_142a6dae0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3280();
extern "C" uint8_t DAT_14374c668[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dae0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374c668);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3280);
}
}   // namespace f4m_142a6dae0

// @f4 0x142a6dca0
namespace f4m_142a6dca0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3380();
extern "C" uint8_t DAT_14374c9d0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dca0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374c9d0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3380);
}
}   // namespace f4m_142a6dca0

// @f4 0x142a6dd10
namespace f4m_142a6dd10 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc33c0();
extern "C" uint8_t DAT_14374c9b8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dd10() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374c9b8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc33c0);
}
}   // namespace f4m_142a6dd10

// @f4 0x142a6dd80
namespace f4m_142a6dd80 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3400();
extern "C" uint8_t DAT_14374ca30[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dd80() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374ca30);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3400);
}
}   // namespace f4m_142a6dd80

// @f4 0x142a6ddf0
namespace f4m_142a6ddf0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3440();
extern "C" uint8_t DAT_14374ca00[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6ddf0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374ca00);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3440);
}
}   // namespace f4m_142a6ddf0

// @f4 0x142a6de60
namespace f4m_142a6de60 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc3480();
extern "C" uint8_t DAT_14374ca18[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6de60() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374ca18);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc3480);
}
}   // namespace f4m_142a6de60
