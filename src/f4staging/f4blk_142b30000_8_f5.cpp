// src/f4staging/f4blk_142b30000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b388f0
namespace f4m_142b388f0 {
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
extern unsigned char DAT_1438a3310[];         // the setting object
void FUN_140024120();                          // creates the singleton on first use
void DestroyINISetting_fFindClosestEdgesRadius_BSPathing();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fFindClosestEdgesRadius:BSPathing" (the key of the setting at DAT_1438a3310)
void InitINISetting_fFindClosestEdgesRadius_BSPathing()
{
	{
		MemoryContextScope scope(0x63);
		FUN_140024120();
		DAT_145edb528->Add(DAT_1438a3310);
	}
	FUN_142936bcc(DestroyINISetting_fFindClosestEdgesRadius_BSPathing);
}
}   // namespace f4m_142b388f0

// @f4 0x142b38960
namespace f4m_142b38960 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a3358;

void FUN_140024120();
void DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b38960()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a3358);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding);
}
}   // namespace f4m_142b38960

// @f4 0x142b389f0
namespace f4m_142b389f0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a3328;

void FUN_140024120();
void DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b389f0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a3328);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing);
}
}   // namespace f4m_142b389f0

// @f4 0x142b38aa0
namespace f4m_142b38aa0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c01f90();
extern "C" uint8_t DAT_1438a3340[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b38aa0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438a3340);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c01f90);
}
}   // namespace f4m_142b38aa0

// @f4 0x142b38b10
namespace f4m_142b38b10 {
// src: PC_PDB_2019 0x142b38b10: fTangentMagnitudeForPathEndpoints. One definition, two functions: its dynamic initializer 0x142b38b10 and its atexit
// destructor 0x142c01fd0.
SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);
}   // namespace f4m_142b38b10

// @f4 0x142b38c10
namespace f4m_142b38c10 {
// src: PC_PDB_2019 0x142b38c10: fFindMaxSpeedMinParamIncrementPercentSC. One definition, two functions: its dynamic initializer 0x142b38c10 and its atexit
// destructor 0x142c02020.
SettingT<INISettingCollection> fFindMaxSpeedMinParamIncrementPercentSC("fFindMaxSpeedMinParamIncrementPercent:Pathfinding", 0.1f);
}   // namespace f4m_142b38c10

// @f4 0x142b38e60
namespace f4m_142b38e60 {
// src: PC_PDB_2019 0x142b38e60: fPathManagerDebugInfoWindowSC. One definition, two functions: its dynamic initializer 0x142b38e60 and its atexit
// destructor 0x142c02120.
SettingT<INISettingCollection> fPathManagerDebugInfoWindowSC("fPathManagerDebugInfoWindow:Pathfinding", 1.0f);
}   // namespace f4m_142b38e60
