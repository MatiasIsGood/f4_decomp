// src/f4staging/f4blk_142ab0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab2b80
namespace f4m_142ab2b80 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14379b6e0;

void FUN_140024120();
void FUN_142be6ee0();
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ab2b80()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14379b6e0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(FUN_142be6ee0);
}
}   // namespace f4m_142ab2b80

// @f4 0x142ab2bf0
namespace f4m_142ab2bf0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be6f20();
extern "C" uint8_t DAT_14379b680[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2bf0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b680);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be6f20);
}
}   // namespace f4m_142ab2bf0

// @f4 0x142ab2c60
namespace f4m_142ab2c60 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14379b6f8;

void FUN_140024120();
void DestroyINISetting_fControllerXOffset_Animation();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ab2c60()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14379b6f8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fControllerXOffset_Animation);
}
}   // namespace f4m_142ab2c60

// @f4 0x142ab2cd0
namespace f4m_142ab2cd0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be6fa0();
extern "C" uint8_t DAT_14379b6b0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2cd0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b6b0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be6fa0);
}
}   // namespace f4m_142ab2cd0

// @f4 0x142ab2d40
namespace f4m_142ab2d40 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be6fe0();
extern "C" uint8_t DAT_14379b698[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2d40() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b698);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be6fe0);
}
}   // namespace f4m_142ab2d40

// @f4 0x142ab2db0
namespace f4m_142ab2db0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14379b710;

void FUN_140024120();
void DestroyINISetting_fControllerYOffset_Animation();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ab2db0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14379b710);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fControllerYOffset_Animation);
}
}   // namespace f4m_142ab2db0

// @f4 0x142ab2e20
namespace f4m_142ab2e20 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be7060();
extern "C" uint8_t DAT_14379b6c8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2e20() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b6c8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be7060);
}
}   // namespace f4m_142ab2e20

// @f4 0x142ab2e90
namespace f4m_142ab2e90 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14379b5a8;

void FUN_140024120();
void DestroyINISetting_fDirectionDeadZone();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ab2e90()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14379b5a8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fDirectionDeadZone);
}
}   // namespace f4m_142ab2e90

// @f4 0x142ab2f00
namespace f4m_142ab2f00 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14379b668;

void FUN_140024120();
void DestroyINISetting_fDirectionSmoothedAcceleration_Animation();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142ab2f00()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14379b668);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fDirectionSmoothedAcceleration_Animation);
}
}   // namespace f4m_142ab2f00

// @f4 0x142ab2f70
namespace f4m_142ab2f70 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be7120();
extern "C" uint8_t DAT_14379b650[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab2f70() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14379b650);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be7120);
}
}   // namespace f4m_142ab2f70
