// src/f4staging/f4blk_142b30000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b392c0
namespace f4m_142b392c0 {
// src: PC_PDB_2019 0x142b392c0: fPOVSmootherAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142b392c0 and its atexit
// destructor 0x142c021e0.
SettingT<INISettingCollection> fPOVSmootherAvoidNodeCost("fPOVSmootherAvoidNodeCost:Pathfinding", 7.0f);
}   // namespace f4m_142b392c0

// @f4 0x142b39ba0
namespace f4m_142b39ba0 {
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
extern unsigned char DAT_1438a4940[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fMaxAcceptablePercentDesiredSpeed:Pathfinding" (the key of the setting at DAT_1438a4940)
void InitINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_1438a4940);
	}
	FUN_142936bcc(DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding);
}
}   // namespace f4m_142b39ba0

// @f4 0x142b39c10
namespace f4m_142b39c10 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a4958;

void FUN_140024120();
void DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b39c10()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a4958);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding);
}
}   // namespace f4m_142b39c10

// @f4 0x142b39ca0
namespace f4m_142b39ca0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c023e0();
extern "C" uint8_t DAT_1438a4910[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39ca0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438a4910);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c023e0);
}
}   // namespace f4m_142b39ca0

// @f4 0x142b39d10
namespace f4m_142b39d10 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c02420();
extern "C" uint8_t DAT_1438a4928[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39d10() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438a4928);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c02420);
}
}   // namespace f4m_142b39d10

// @f4 0x142b39da0
namespace f4m_142b39da0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c02460();
extern "C" uint8_t DAT_1438a48f8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39da0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438a48f8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c02460);
}
}   // namespace f4m_142b39da0

// @f4 0x142b39e50
namespace f4m_142b39e50 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c024a0();
extern "C" uint8_t DAT_1438a4988[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39e50() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438a4988);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c024a0);
}
}   // namespace f4m_142b39e50

// @f4 0x142b39ec0
namespace f4m_142b39ec0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c024e0();
extern "C" uint8_t DAT_1438a4970[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b39ec0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438a4970);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c024e0);
}
}   // namespace f4m_142b39ec0

// @f4 0x142b39f30
namespace f4m_142b39f30 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a49a0;

void FUN_140024120();
void DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b39f30()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a49a0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding);
}
}   // namespace f4m_142b39f30

// @f4 0x142b39fa0
namespace f4m_142b39fa0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a49b8;

void FUN_140024120();
void DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b39fa0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a49b8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding);
}
}   // namespace f4m_142b39fa0
