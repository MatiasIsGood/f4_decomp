// src/f4staging/f4blk_142ac0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acf180
namespace f4m_142acf180 {
// src: PC_PDB_2019 0x142acf180: fMaxSubtitleDistance_G. One definition, two functions: its dynamic initializer 0x142acf180 and its atexit
// destructor 0x142bf5660.
SettingT<INISettingCollection> fMaxSubtitleDistance_G("fMaxSubtitleDistance:Interface", 1500.0f);
}   // namespace f4m_142acf180

// @f4 0x142acf500
namespace f4m_142acf500 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14380a080;

void FUN_140024120();
void DestroyINISetting_fBookLight2DiffuseColorB_Interface();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142acf500()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14380a080);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fBookLight2DiffuseColorB_Interface);
}
}   // namespace f4m_142acf500

// @f4 0x142acf570
namespace f4m_142acf570 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf5800();
extern "C" uint8_t DAT_14380a068[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf570() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14380a068);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf5800);
}
}   // namespace f4m_142acf570

// @f4 0x142acf5e0
namespace f4m_142acf5e0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf5840();
extern "C" uint8_t DAT_14380a050[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf5e0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14380a050);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf5840);
}
}   // namespace f4m_142acf5e0

// @f4 0x142acf650
namespace f4m_142acf650 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14380a0b0;

void FUN_140024120();
void DestroyINISetting_fBookLight2DimmerValue_Interface();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142acf650()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14380a0b0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fBookLight2DimmerValue_Interface);
}
}   // namespace f4m_142acf650

// @f4 0x142acf6c0
namespace f4m_142acf6c0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf58c0();
extern "C" uint8_t DAT_14380a098[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf6c0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14380a098);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf58c0);
}
}   // namespace f4m_142acf6c0

// @f4 0x142acf730
namespace f4m_142acf730 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14380a008;

void FUN_140024120();
void DestroyINISetting_fBookLight2X_Interface();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142acf730()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14380a008);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fBookLight2X_Interface);
}
}   // namespace f4m_142acf730

// @f4 0x142acf7a0
namespace f4m_142acf7a0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf5940();
extern "C" uint8_t DAT_14380a020[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf7a0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14380a020);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf5940);
}
}   // namespace f4m_142acf7a0

// @f4 0x142acf810
namespace f4m_142acf810 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14380a038;

void FUN_140024120();
void DestroyINISetting_fBookLight2Z_Interface();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142acf810()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14380a038);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fBookLight2Z_Interface);
}
}   // namespace f4m_142acf810

// @f4 0x142acf8f0
namespace f4m_142acf8f0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf5a00();
extern "C" uint8_t DAT_143809fa8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf8f0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143809fa8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf5a00);
}
}   // namespace f4m_142acf8f0

// @f4 0x142acf960
namespace f4m_142acf960 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf5a40();
extern "C" uint8_t DAT_143809f90[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142acf960() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143809f90);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf5a40);
}
}   // namespace f4m_142acf960

// @f4 0x142acfc00
namespace f4m_142acfc00 {
// src: PC_PDB_2019 0x142acfc00: fBackgroundScreenLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acfc00 and its atexit
// destructor 0x142bf5bc0.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorB("fBackgroundScreenLight2DiffuseColorB:Interface", 0.8f);
}   // namespace f4m_142acfc00

// @f4 0x142acfc70
namespace f4m_142acfc70 {
// src: PC_PDB_2019 0x142acfc70: fBackgroundScreenLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfc70 and its atexit
// destructor 0x142bf5c00.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorG("fBackgroundScreenLight2DiffuseColorG:Interface", 0.81f);
}   // namespace f4m_142acfc70

// @f4 0x142acfce0
namespace f4m_142acfce0 {
// src: PC_PDB_2019 0x142acfce0: fBackgroundScreenLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acfce0 and its atexit
// destructor 0x142bf5c40.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorR("fBackgroundScreenLight2DiffuseColorR:Interface", 0.7f);
}   // namespace f4m_142acfce0

// @f4 0x142acfd50
namespace f4m_142acfd50 {
// src: PC_PDB_2019 0x142acfd50: fBackgroundScreenLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acfd50 and its atexit
// destructor 0x142bf5c80.
SettingT<INISettingCollection> fBackgroundScreenLight2DimmerValue("fBackgroundScreenLight2DimmerValue:Interface", 3.0f);
}   // namespace f4m_142acfd50

// @f4 0x142acfdc0
namespace f4m_142acfdc0 {
// src: PC_PDB_2019 0x142acfdc0: fBackgroundScreenLight2Radius. One definition, two functions: its dynamic initializer 0x142acfdc0 and its atexit
// destructor 0x142bf5cc0.
SettingT<INISettingCollection> fBackgroundScreenLight2Radius("fBackgroundScreenLight2Radius:Interface", 1024.0f);
}   // namespace f4m_142acfdc0

// @f4 0x142acfe30
namespace f4m_142acfe30 {
// src: PC_PDB_2019 0x142acfe30: fBackgroundScreenLight2X. One definition, two functions: its dynamic initializer 0x142acfe30 and its atexit
// destructor 0x142bf5d00.
SettingT<INISettingCollection> fBackgroundScreenLight2X("fBackgroundScreenLight2X:Interface", 160.0f);
}   // namespace f4m_142acfe30

// @f4 0x142acfea0
namespace f4m_142acfea0 {
// src: PC_PDB_2019 0x142acfea0: fBackgroundScreenLight2Y. One definition, two functions: its dynamic initializer 0x142acfea0 and its atexit
// destructor 0x142bf5d40.
SettingT<INISettingCollection> fBackgroundScreenLight2Y("fBackgroundScreenLight2Y:Interface", 96.0f);
}   // namespace f4m_142acfea0

// @f4 0x142acff10
namespace f4m_142acff10 {
// src: PC_PDB_2019 0x142acff10: fBackgroundScreenLight2Z. One definition, two functions: its dynamic initializer 0x142acff10 and its atexit
// destructor 0x142bf5d80.
SettingT<INISettingCollection> fBackgroundScreenLight2Z("fBackgroundScreenLight2Z:Interface", 160.0f);
}   // namespace f4m_142acff10

// @f4 0x142acff80
namespace f4m_142acff80 {
// src: PC_PDB_2019 0x142acff80: fBackgroundScreenLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acff80 and its atexit
// destructor 0x142bf5dc0.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorB("fBackgroundScreenLight3DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142acff80

// @f4 0x142acfff0
namespace f4m_142acfff0 {
// src: PC_PDB_2019 0x142acfff0: fBackgroundScreenLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfff0 and its atexit
// destructor 0x142bf5e00.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorG("fBackgroundScreenLight3DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142acfff0
