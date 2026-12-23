// src/f4staging/f4blk_142a70000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a744f0
namespace f4m_142a744f0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc6590();
extern "C" uint8_t DAT_143758990[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a744f0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143758990);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc6590);
}
}   // namespace f4m_142a744f0

// @f4 0x142a74560
namespace f4m_142a74560 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* DAT_1458e1030;   // the singleton
extern unsigned char DAT_1437589a8[];         // the setting object
void FUN_1400240b0();                          // creates the singleton on first use
void DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fPowerArmorLimbArmorDmgReductionExp" (the key of the setting at DAT_1437589a8)
void InitGameSetting_fPowerArmorLimbArmorDmgReductionExp()
{
	{
		MemoryContextScope scope(0x63);
		FUN_1400240b0();
		DAT_1458e1030->Add(DAT_1437589a8);
	}
	FUN_142936bcc(DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp);
}
}   // namespace f4m_142a74560

// @f4 0x142a745d0
namespace f4m_142a745d0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc6610();
extern "C" uint8_t DAT_143758978[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a745d0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143758978);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc6610);
}
}   // namespace f4m_142a745d0

// @f4 0x142a74640
namespace f4m_142a74640 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc6650();
extern "C" uint8_t DAT_143758960[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a74640() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143758960);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc6650);
}
}   // namespace f4m_142a74640

// @f4 0x142a746b0
namespace f4m_142a746b0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_1458e1030;
extern uint8_t DAT_143758948;

void FUN_1400240b0();
void DestroyGameSetting_fPowerArmorLimbDamageFactor();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a746b0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_1400240b0();
	DAT_1458e1030->Register(&DAT_143758948);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyGameSetting_fPowerArmorLimbDamageFactor);
}
}   // namespace f4m_142a746b0

// @f4 0x142a74720
namespace f4m_142a74720 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc66d0();
extern "C" uint8_t DAT_1437589d8[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a74720() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_1437589d8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc66d0);
}
}   // namespace f4m_142a74720

// @f4 0x142a74790
namespace f4m_142a74790 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bc6710();
extern "C" uint8_t DAT_1437589c0[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a74790() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_1437589c0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bc6710);
}
}   // namespace f4m_142a74790

// @f4 0x142a74ca0
namespace f4m_142a74ca0 {
// src: PC_PDB_2019 0x142a74ca0: f3rdPersonCameraBoneHeightMult_G. One definition, two functions: its dynamic initializer 0x142a74ca0 and its atexit
// destructor 0x142bc6930.
SettingT<INISettingCollection> f3rdPersonCameraBoneHeightMult_G("f3rdPersonCameraBoneHeightMult:Interface", 3.0f);
}   // namespace f4m_142a74ca0

// @f4 0x142a74d10
namespace f4m_142a74d10 {
// src: PC_PDB_2019 0x142a74d10: f3rdPersonCameraPickBoost_G. One definition, two functions: its dynamic initializer 0x142a74d10 and its atexit
// destructor 0x142bc6970.
SettingT<INISettingCollection> f3rdPersonCameraPickBoost_G("f3rdPersonCameraPickBoost:Interface", 20.0f);
}   // namespace f4m_142a74d10

// @f4 0x142a74d80
namespace f4m_142a74d80 {
// src: PC_PDB_2019 0x142a74d80: fActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74d80 and its atexit
// destructor 0x142bc69b0.
SettingT<INISettingCollection> fActivatePickLength_G("fActivatePickLength:Interface", 180.0f);
}   // namespace f4m_142a74d80

// @f4 0x142a74df0
namespace f4m_142a74df0 {
// src: PC_PDB_2019 0x142a74df0: fActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74df0 and its atexit
// destructor 0x142bc69f0.
SettingT<INISettingCollection> fActivatePickRadius_G("fActivatePickRadius:Interface", 16.0f);
}   // namespace f4m_142a74df0

// @f4 0x142a74e80
namespace f4m_142a74e80 {
// src: PC_PDB_2019 0x142a74e80: fCommandActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74e80 and its atexit
// destructor 0x142bc6a30.
SettingT<INISettingCollection> fCommandActivatePickRadius_G("fCommandActivatePickRadius:Interface", 32.0f);
}   // namespace f4m_142a74e80
