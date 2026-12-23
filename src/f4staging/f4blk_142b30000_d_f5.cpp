// src/f4staging/f4blk_142b30000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3d2d0
namespace f4m_142b3d2d0 {
// src: PC_PDB_2019 0x142b3d2d0: fFlightBankScaleC. One definition, two functions: its dynamic initializer 0x142b3d2d0 and its atexit
// destructor 0x142c03460.
SettingT<INISettingCollection> fFlightBankScaleC("fFlightBankScale:Pathfinding", 1.0f);
}   // namespace f4m_142b3d2d0

// @f4 0x142b3d340
namespace f4m_142b3d340 {
// src: PC_PDB_2019 0x142b3d340: fFlightDistToStopGoalForEaseInC. One definition, two functions: its dynamic initializer 0x142b3d340 and its atexit
// destructor 0x142c034a0.
SettingT<INISettingCollection> fFlightDistToStopGoalForEaseInC("fFlightDistToStopGoalForEaseIn:Pathfinding", 400.0f);
}   // namespace f4m_142b3d340

// @f4 0x142b3d3b0
namespace f4m_142b3d3b0 {
// src: PC_PDB_2019 0x142b3d3b0: fFlightPathFaceTargetDistScaleC. One definition, two functions: its dynamic initializer 0x142b3d3b0 and its atexit
// destructor 0x142c034e0.
SettingT<INISettingCollection> fFlightPathFaceTargetDistScaleC("fFlightPathFaceTargetDistScale:Pathfinding", 1.5f);
}   // namespace f4m_142b3d3b0

// @f4 0x142b3d420
namespace f4m_142b3d420 {
// src: PC_PDB_2019 0x142b3d420: fFlightSpeedGainC. One definition, two functions: its dynamic initializer 0x142b3d420 and its atexit
// destructor 0x142c03520.
SettingT<INISettingCollection> fFlightSpeedGainC("fFlightSpeedGain:Pathfinding", 0.03f);
}   // namespace f4m_142b3d420

// @f4 0x142b3d490
namespace f4m_142b3d490 {
// src: PC_PDB_2019 0x142b3d490: fFlightStopGoalEaseInGainC. One definition, two functions: its dynamic initializer 0x142b3d490 and its atexit
// destructor 0x142c03560.
SettingT<INISettingCollection> fFlightStopGoalEaseInGainC("fFlightStopGoalEaseInGain:Pathfinding", 0.1f);
}   // namespace f4m_142b3d490

// @f4 0x142b3d500
namespace f4m_142b3d500 {
// src: PC_PDB_2019 0x142b3d500: fFlightStopGoalEaseInScaleC. One definition, two functions: its dynamic initializer 0x142b3d500 and its atexit
// destructor 0x142c035a0.
SettingT<INISettingCollection> fFlightStopGoalEaseInScaleC("fFlightStopGoalEaseInScale:Pathfinding", 0.1f);
}   // namespace f4m_142b3d500

// @f4 0x142b3d570
namespace f4m_142b3d570 {
// src: PC_PDB_2019 0x142b3d570: fFlightTweenGainC. One definition, two functions: its dynamic initializer 0x142b3d570 and its atexit
// destructor 0x142c035e0.
SettingT<INISettingCollection> fFlightTweenGainC("fFlightTweenGain:Pathfinding", 0.1f);
}   // namespace f4m_142b3d570

// @f4 0x142b3da10
namespace f4m_142b3da10 {
// src: PC_PDB_2019 0x142b3da10: fAvoidNodeCostSC. One definition, two functions: its dynamic initializer 0x142b3da10 and its atexit
// destructor 0x142c036c0.
SettingT<INISettingCollection> fAvoidNodeCostSC("fAvoidNodeCost:Pathfinding", 24.0f);
}   // namespace f4m_142b3da10

// @f4 0x142b3daf0
namespace f4m_142b3daf0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438aa3b8;

void FUN_140024120();
void DestroyINISetting_fAvoidanceTimeDelta_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3daf0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438aa3b8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fAvoidanceTimeDelta_Pathfinding);
}
}   // namespace f4m_142b3daf0

// @f4 0x142b3db80
namespace f4m_142b3db80 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438aa3a0;

void FUN_140024120();
void DestroyINISetting_fMaxAvoidanceRadius_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3db80()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438aa3a0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fMaxAvoidanceRadius_Pathfinding);
}
}   // namespace f4m_142b3db80

// @f4 0x142b3dbf0
namespace f4m_142b3dbf0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438aa358;

void FUN_140024120();
void FUN_142c037c0();
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3dbf0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438aa358);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(FUN_142c037c0);
}
}   // namespace f4m_142b3dbf0

// @f4 0x142b3dc60
namespace f4m_142b3dc60 {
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
extern unsigned char DAT_1438aa3e8[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fMaxTimeBlockedByActors:Pathfinding" (the key of the setting at DAT_1438aa3e8)
void InitINISetting_fMaxTimeBlockedByActors_Pathfinding()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_1438aa3e8);
	}
	FUN_142936bcc(DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding);
}
}   // namespace f4m_142b3dc60

// @f4 0x142b3dcd0
namespace f4m_142b3dcd0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c03840();
extern "C" uint8_t DAT_1438aa370[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3dcd0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438aa370);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c03840);
}
}   // namespace f4m_142b3dcd0

// @f4 0x142b3dd40
namespace f4m_142b3dd40 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c03880();
extern "C" uint8_t DAT_1438aa388[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3dd40() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438aa388);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c03880);
}
}   // namespace f4m_142b3dd40

// @f4 0x142b3ddb0
namespace f4m_142b3ddb0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438aa340;

void FUN_140024120();
void FUN_142c038c0();
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3ddb0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438aa340);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(FUN_142c038c0);
}
}   // namespace f4m_142b3ddb0
