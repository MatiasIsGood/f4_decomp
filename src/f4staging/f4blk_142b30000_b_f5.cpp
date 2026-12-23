// src/f4staging/f4blk_142b30000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3b020
namespace f4m_142b3b020 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a60d0;

void FUN_140024120();
void DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3b020()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a60d0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding);
}
}   // namespace f4m_142b3b020

// @f4 0x142b3b120
namespace f4m_142b3b120 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a60e8;

void FUN_140024120();
void DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3b120()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a60e8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding);
}
}   // namespace f4m_142b3b120

// @f4 0x142b3b2b0
namespace f4m_142b3b2b0 {
// src: PC_PDB_2019 0x142b3b2b0: fTeleportNodeAngleToleranceSC. One definition, two functions: its dynamic initializer 0x142b3b2b0 and its atexit
// destructor 0x142c02a10.
SettingT<INISettingCollection> fTeleportNodeAngleToleranceSC("fTeleportNodeAngleTolerance:Pathfinding", 5.0f);
}   // namespace f4m_142b3b2b0

// @f4 0x142b3b450
namespace f4m_142b3b450 {
// src: PC_PDB_2019 0x142b3b450: fAvoidPreferredTriangleCrossingMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b450 and its atexit
// destructor 0x142c02ab0.
SettingT<INISettingCollection> fAvoidPreferredTriangleCrossingMultiplierSC("fAvoidPreferredTriangleCrossingMultiplier:Pathfinding", 10.0f);
}   // namespace f4m_142b3b450

// @f4 0x142b3b4c0
namespace f4m_142b3b4c0 {
// src: PC_PDB_2019 0x142b3b4c0: fAvoidPreferredTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b4c0 and its atexit
// destructor 0x142c02af0.
SettingT<INISettingCollection> fAvoidPreferredTriangleMultiplierSC("fAvoidPreferredTriangleMultiplier:Pathfinding", 3.0f);
}   // namespace f4m_142b3b4c0

// @f4 0x142b3b530
namespace f4m_142b3b530 {
// src: PC_PDB_2019 0x142b3b530: fBadTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b530 and its atexit
// destructor 0x142c02b30.
SettingT<INISettingCollection> fBadTriangleMultiplierSC("fBadTriangleMultiplier:Pathfinding", 100.0f);
}   // namespace f4m_142b3b530

// @f4 0x142b3b5a0
namespace f4m_142b3b5a0 {
// src: PC_PDB_2019 0x142b3b5a0: fMaxEdgeLengthSC. One definition, two functions: its dynamic initializer 0x142b3b5a0 and its atexit
// destructor 0x142c02b70.
SettingT<INISettingCollection> fMaxEdgeLengthSC("fMaxEdgeLength:Pathfinding", 512.0f);
}   // namespace f4m_142b3b5a0

// @f4 0x142b3b610
namespace f4m_142b3b610 {
// src: PC_PDB_2019 0x142b3b610: fPathingLargeActorRadius. One definition, two functions: its dynamic initializer 0x142b3b610 and its atexit
// destructor 0x142c02bb0.
SettingT<INISettingCollection> fPathingLargeActorRadius("fPathingLargeActorRadius:Pathfinding", 80.0f);
}   // namespace f4m_142b3b610

// @f4 0x142b3b680
namespace f4m_142b3b680 {
// src: PC_PDB_2019 0x142b3b680: fPreferredTriangleMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b680 and its atexit
// destructor 0x142c02bf0.
SettingT<INISettingCollection> fPreferredTriangleMultiplierSC("fPreferredTriangleMultiplier:Pathfinding", 0.01f);
}   // namespace f4m_142b3b680

// @f4 0x142b3b6f0
namespace f4m_142b3b6f0 {
// src: PC_PDB_2019 0x142b3b6f0: fWaterTriangleCostMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b6f0 and its atexit
// destructor 0x142c02c30.
SettingT<INISettingCollection> fWaterTriangleCostMultiplierSC("fWaterTriangleCostMultiplier:Pathfinding", 4.0f);
}   // namespace f4m_142b3b6f0

// @f4 0x142b3b760
namespace f4m_142b3b760 {
// src: PC_PDB_2019 0x142b3b760: fWaterTriangleCrossingCostMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b760 and its atexit
// destructor 0x142c02c70.
SettingT<INISettingCollection> fWaterTriangleCrossingCostMultiplierSC("fWaterTriangleCrossingCostMultiplier:Pathfinding", 5.0f);
}   // namespace f4m_142b3b760

// @f4 0x142b3b830
namespace f4m_142b3b830 {
// src: PC_PDB_2019 0x142b3b830: fMaxFitnessMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3b830 and its atexit
// destructor 0x142c02cb0.
SettingT<INISettingCollection> fMaxFitnessMultiplierSC("fMaxFitnessMultiplier:Pathfinding", 2.0f);
}   // namespace f4m_142b3b830

// @f4 0x142b3be30
namespace f4m_142b3be30 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c02eb0();
extern "C" uint8_t DAT_1438a6f00[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3be30() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438a6f00);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c02eb0);
}
}   // namespace f4m_142b3be30

// @f4 0x142b3bea0
namespace f4m_142b3bea0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a6f18;

void FUN_140024120();
void DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3bea0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a6f18);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding);
}
}   // namespace f4m_142b3bea0

// @f4 0x142b3bf10
namespace f4m_142b3bf10 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a6f30;

void FUN_140024120();
void DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3bf10()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a6f30);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding);
}
}   // namespace f4m_142b3bf10

// @f4 0x142b3bfe0
namespace f4m_142b3bfe0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a6ee8;

void FUN_140024120();
void DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3bfe0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a6ee8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding);
}
}   // namespace f4m_142b3bfe0
