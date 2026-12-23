// src/f4staging/f4blk_142aa0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aab060
namespace f4m_142aab060 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be3260();
extern "C" uint8_t DAT_143795d30[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab060() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143795d30);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be3260);
}
}   // namespace f4m_142aab060

// @f4 0x142aab0d0
namespace f4m_142aab0d0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be32a0();
extern "C" uint8_t DAT_143795ea0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab0d0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143795ea0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be32a0);
}
}   // namespace f4m_142aab0d0

// @f4 0x142aab140
namespace f4m_142aab140 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be32e0();
extern "C" uint8_t DAT_143795eb8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab140() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143795eb8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be32e0);
}
}   // namespace f4m_142aab140

// @f4 0x142aab1b0
namespace f4m_142aab1b0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be3320();
extern "C" uint8_t DAT_143795ed0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab1b0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143795ed0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be3320);
}
}   // namespace f4m_142aab1b0

// @f4 0x142aab370
namespace f4m_142aab370 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143796100;

void FUN_140024120();
void DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142aab370()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143796100);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay);
}
}   // namespace f4m_142aab370

// @f4 0x142aab4c0
namespace f4m_142aab4c0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be34e0();
extern "C" uint8_t DAT_143795e58[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab4c0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143795e58);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be34e0);
}
}   // namespace f4m_142aab4c0

// @f4 0x142aab530
namespace f4m_142aab530 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143795e70;

void FUN_140024120();
void DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142aab530()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143795e70);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls);
}
}   // namespace f4m_142aab530

// @f4 0x142aab5a0
namespace f4m_142aab5a0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143795e88;

void FUN_140024120();
void DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142aab5a0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143795e88);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls);
}
}   // namespace f4m_142aab5a0

// @f4 0x142aab610
namespace f4m_142aab610 {
// src: PC_PDB_2019 0x142aab610: fPlayerVelocityCacheTime. One definition, two functions: its dynamic initializer 0x142aab610 and its atexit
// destructor 0x142be35a0.
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);
}   // namespace f4m_142aab610

// @f4 0x142aab680
namespace f4m_142aab680 {
// src: PC_PDB_2019 0x142aab680: fPlayerVelocitySampleInterval. One definition, two functions: its dynamic initializer 0x142aab680 and its atexit
// destructor 0x142be35e0.
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);
}   // namespace f4m_142aab680

// @f4 0x142aab760
namespace f4m_142aab760 {
// src: PC_PDB_2019 0x142aab760: fSecondsToBlendOut1stPersonRotationOffset. One definition, two functions: its dynamic initializer 0x142aab760 and its atexit
// destructor 0x142be3660.
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);
}   // namespace f4m_142aab760

// @f4 0x142aab810
namespace f4m_142aab810 {
// src: PC_PDB_2019 0x142aab810: fSprintStopDirectionThresholdDegrees_G. One definition, two functions: its dynamic initializer 0x142aab810 and its atexit
// destructor 0x142be36a0.
SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);
}   // namespace f4m_142aab810

// @f4 0x142aab880
namespace f4m_142aab880 {
// src: PC_PDB_2019 0x142aab880: fSprintStopSpeedPercentageThreshold_G. One definition, two functions: its dynamic initializer 0x142aab880 and its atexit
// destructor 0x142be36e0.
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);
}   // namespace f4m_142aab880

// @f4 0x142aab8f0
namespace f4m_142aab8f0 {
// src: PC_PDB_2019 0x142aab8f0: fTeleportPreloadDistance. One definition, two functions: its dynamic initializer 0x142aab8f0 and its atexit
// destructor 0x142be3720.
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);
}   // namespace f4m_142aab8f0

// @f4 0x142aab960
namespace f4m_142aab960 {
// src: PC_PDB_2019 0x142aab960: fTooCloseToBorderDistance. One definition, two functions: its dynamic initializer 0x142aab960 and its atexit
// destructor 0x142be3760.
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);
}   // namespace f4m_142aab960

// @f4 0x142aabfa0
namespace f4m_142aabfa0 {
// src: PC_PDB_2019 0x142aabfa0: fDialogueMagnetismFalloffBorder. One definition, two functions: its dynamic initializer 0x142aabfa0 and its atexit
// destructor 0x142be3b80.
SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder("fDialogueMagnetismFalloffBorder:Dialogue", 135.0f);
}   // namespace f4m_142aabfa0
