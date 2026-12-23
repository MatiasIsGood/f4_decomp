// src/f4staging/f4blk_142a50000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a51be0
namespace f4m_142a51be0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb62d0();
extern "C" uint8_t DAT_1437334e0[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51be0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_1437334e0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb62d0);
}
}   // namespace f4m_142a51be0

// @f4 0x142a51c70
namespace f4m_142a51c70 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6310();
extern "C" uint8_t DAT_143733450[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51c70() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733450);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6310);
}
}   // namespace f4m_142a51c70

// @f4 0x142a51ce0
namespace f4m_142a51ce0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6350();
extern "C" uint8_t DAT_143733438[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51ce0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733438);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6350);
}
}   // namespace f4m_142a51ce0

// @f4 0x142a51d50
namespace f4m_142a51d50 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_1458e1030;
extern uint8_t DAT_143733420;

void FUN_1400240b0();
void DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a51d50()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_1400240b0();
	DAT_1458e1030->Register(&DAT_143733420);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips);
}
}   // namespace f4m_142a51d50

// @f4 0x142a51dc0
namespace f4m_142a51dc0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_1458e1030;
extern uint8_t DAT_1437334f8;

void FUN_1400240b0();
void DestroyGameSetting_fBlendOutTimeAtEndOfLine();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a51dc0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_1400240b0();
	DAT_1458e1030->Register(&DAT_1437334f8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyGameSetting_fBlendOutTimeAtEndOfLine);
}
}   // namespace f4m_142a51dc0

// @f4 0x142a51e30
namespace f4m_142a51e30 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6410();
extern "C" uint8_t DAT_1437333a8[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51e30() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_1437333a8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6410);
}
}   // namespace f4m_142a51e30

// @f4 0x142a51ea0
namespace f4m_142a51ea0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6450();
extern "C" uint8_t DAT_143733390[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51ea0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733390);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6450);
}
}   // namespace f4m_142a51ea0

// @f4 0x142a51f10
namespace f4m_142a51f10 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6490();
extern "C" uint8_t DAT_143733360[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51f10() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733360);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6490);
}
}   // namespace f4m_142a51f10

// @f4 0x142a51f80
namespace f4m_142a51f80 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb64d0();
extern "C" uint8_t DAT_143733378[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51f80() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733378);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb64d0);
}
}   // namespace f4m_142a51f80

// @f4 0x142a51ff0
namespace f4m_142a51ff0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6510();
extern "C" uint8_t DAT_1437334c8[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51ff0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_1437334c8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6510);
}
}   // namespace f4m_142a51ff0
