// src/f4staging/f4blk_142a50000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a543f0
namespace f4m_142a543f0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb7660();
extern "C" uint8_t DAT_143734280[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a543f0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143734280);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb7660);
}
}   // namespace f4m_142a543f0

// @f4 0x142a54460
namespace f4m_142a54460 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143734298;

void FUN_140024120();
void DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a54460()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143734298);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen);
}
}   // namespace f4m_142a54460

// @f4 0x142a544d0
namespace f4m_142a544d0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb76e0();
extern "C" uint8_t DAT_1437342b0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a544d0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1437342b0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb76e0);
}
}   // namespace f4m_142a544d0

// @f4 0x142a54540
namespace f4m_142a54540 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* DAT_145edb528;   // the singleton
extern unsigned char DAT_143734250[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fGeneticBlendFactorSkinTone:Facegen" (the key of the setting at DAT_143734250)
void InitINISetting_fGeneticBlendFactorSkinTone_Facegen()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_143734250);
	}
	FUN_142936bcc(DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen);
}
}   // namespace f4m_142a54540

// @f4 0x142a545b0
namespace f4m_142a545b0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143734268;

void FUN_140024120();
void DestroyINISetting_fGeneticBlendFactorWeight_Facegen();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a545b0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143734268);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fGeneticBlendFactorWeight_Facegen);
}
}   // namespace f4m_142a545b0

// @f4 0x142a548b0
namespace f4m_142a548b0 {
// src: PC_PDB_2019 0x142a548b0: fFlutterTurbulentC0. One definition, two functions: its dynamic initializer 0x142a548b0 and its atexit
// destructor 0x142bb78d0.
SettingT<INISettingCollection> fFlutterTurbulentC0("fFlutterTurbulentC0:Trees", 1.0f);
}   // namespace f4m_142a548b0

// @f4 0x142a54920
namespace f4m_142a54920 {
// src: PC_PDB_2019 0x142a54920: fFlutterTurbulentC1. One definition, two functions: its dynamic initializer 0x142a54920 and its atexit
// destructor 0x142bb7910.
SettingT<INISettingCollection> fFlutterTurbulentC1("fFlutterTurbulentC1:Trees", 3.0f);
}   // namespace f4m_142a54920

// @f4 0x142a54990
namespace f4m_142a54990 {
// src: PC_PDB_2019 0x142a54990: fFlutterTurbulentC2. One definition, two functions: its dynamic initializer 0x142a54990 and its atexit
// destructor 0x142bb7950.
SettingT<INISettingCollection> fFlutterTurbulentC2("fFlutterTurbulentC2:Trees", 5.0f);
}   // namespace f4m_142a54990

// @f4 0x142a54a00
namespace f4m_142a54a00 {
// src: PC_PDB_2019 0x142a54a00: fFlutterTurbulentC3. One definition, two functions: its dynamic initializer 0x142a54a00 and its atexit
// destructor 0x142bb7990.
SettingT<INISettingCollection> fFlutterTurbulentC3("fFlutterTurbulentC3:Trees", 7.0f);
}   // namespace f4m_142a54a00

// @f4 0x142a54a70
namespace f4m_142a54a70 {
// src: PC_PDB_2019 0x142a54a70: fFlutterTurbulentSinC0. One definition, two functions: its dynamic initializer 0x142a54a70 and its atexit
// destructor 0x142bb79d0.
SettingT<INISettingCollection> fFlutterTurbulentSinC0("fFlutterTurbulentSinC0:Trees", 25.0f);
}   // namespace f4m_142a54a70

// @f4 0x142a54ae0
namespace f4m_142a54ae0 {
// src: PC_PDB_2019 0x142a54ae0: fFlutterTurbulentSinC1. One definition, two functions: its dynamic initializer 0x142a54ae0 and its atexit
// destructor 0x142bb7a10.
SettingT<INISettingCollection> fFlutterTurbulentSinC1("fFlutterTurbulentSinC1:Trees", -0.1f);
}   // namespace f4m_142a54ae0

// @f4 0x142a54b50
namespace f4m_142a54b50 {
// src: PC_PDB_2019 0x142a54b50: fFlutterTurbulentSinC2. One definition, two functions: its dynamic initializer 0x142a54b50 and its atexit
// destructor 0x142bb7a50.
SettingT<INISettingCollection> fFlutterTurbulentSinC2("fFlutterTurbulentSinC2:Trees", 0.0f);
}   // namespace f4m_142a54b50

// @f4 0x142a54bc0
namespace f4m_142a54bc0 {
// src: PC_PDB_2019 0x142a54bc0: fFlutterTurbulentSinC3. One definition, two functions: its dynamic initializer 0x142a54bc0 and its atexit
// destructor 0x142bb7a90.
SettingT<INISettingCollection> fFlutterTurbulentSinC3("fFlutterTurbulentSinC3:Trees", 0.25f);
}   // namespace f4m_142a54bc0

// @f4 0x142a54c30
namespace f4m_142a54c30 {
// src: PC_PDB_2019 0x142a54c30: fUpdateBudget. One definition, two functions: its dynamic initializer 0x142a54c30 and its atexit
// destructor 0x142bb7ad0.
SettingT<INISettingCollection> fUpdateBudget("fUpdateBudget:Trees", 1.5f);
}   // namespace f4m_142a54c30

// @f4 0x142a54d60
namespace f4m_142a54d60 {
// src: PC_PDB_2019 0x142a54d60: fActionPointsAttackMagic. One definition, two functions: its dynamic initializer 0x142a54d60 and its atexit
// destructor 0x142bb7ba0.
SettingT<GameSettingCollection> fActionPointsAttackMagic("fActionPointsAttackMagic", 1.0f);
}   // namespace f4m_142a54d60

// @f4 0x142a54dd0
namespace f4m_142a54dd0 {
// src: PC_PDB_2019 0x142a54dd0: fActionPointsAttackOneHandMelee. One definition, two functions: its dynamic initializer 0x142a54dd0 and its atexit
// destructor 0x142bb7be0.
SettingT<GameSettingCollection> fActionPointsAttackOneHandMelee("fActionPointsAttackOneHandMelee", 1.0f);
}   // namespace f4m_142a54dd0

// @f4 0x142a54e40
namespace f4m_142a54e40 {
// src: PC_PDB_2019 0x142a54e40: fActionPointsAttackRanged. One definition, two functions: its dynamic initializer 0x142a54e40 and its atexit
// destructor 0x142bb7c20.
SettingT<GameSettingCollection> fActionPointsAttackRanged("fActionPointsAttackRanged", 20.0f);
}   // namespace f4m_142a54e40

// @f4 0x142a54eb0
namespace f4m_142a54eb0 {
// src: PC_PDB_2019 0x142a54eb0: fActionPointsAttackTwoHandMelee. One definition, two functions: its dynamic initializer 0x142a54eb0 and its atexit
// destructor 0x142bb7c60.
SettingT<GameSettingCollection> fActionPointsAttackTwoHandMelee("fActionPointsAttackTwoHandMelee", 1.0f);
}   // namespace f4m_142a54eb0

// @f4 0x142a54f20
namespace f4m_142a54f20 {
// src: PC_PDB_2019 0x142a54f20: fActionPointsAttackUnarmed. One definition, two functions: its dynamic initializer 0x142a54f20 and its atexit
// destructor 0x142bb7ca0.
SettingT<GameSettingCollection> fActionPointsAttackUnarmed("fActionPointsAttackUnarmed", 1.0f);
}   // namespace f4m_142a54f20

// @f4 0x142a54f90
namespace f4m_142a54f90 {
// src: PC_PDB_2019 0x142a54f90: fActionPointsHeal. One definition, two functions: its dynamic initializer 0x142a54f90 and its atexit
// destructor 0x142bb7ce0.
SettingT<GameSettingCollection> fActionPointsHeal("fActionPointsHeal", 1.0f);
}   // namespace f4m_142a54f90
