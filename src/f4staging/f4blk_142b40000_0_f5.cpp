// src/f4staging/f4blk_142b40000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40050
namespace f4m_142b40050 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438ad190;

void FUN_140024120();
void DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b40050()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438ad190);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding);
}
}   // namespace f4m_142b40050

// @f4 0x142b40100
namespace f4m_142b40100 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c03f40();
extern "C" uint8_t DAT_1438ad1a8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b40100() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438ad1a8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c03f40);
}
}   // namespace f4m_142b40100

// @f4 0x142b402d0
namespace f4m_142b402d0 {
// src: PC_PDB_2019 0x142b402d0: fMaxHeightFromNavmeshToObstacleBoxBottomC. One definition, two functions: its dynamic initializer 0x142b402d0 and its atexit
// destructor 0x142c03f80.
SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);
}   // namespace f4m_142b402d0

// @f4 0x142b40340
namespace f4m_142b40340 {
// src: PC_PDB_2019 0x142b40340: fMaxHeightFromObstacleBoxTopToNavmeshC. One definition, two functions: its dynamic initializer 0x142b40340 and its atexit
// destructor 0x142c03fc0.
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);
}   // namespace f4m_142b40340

// @f4 0x142b40410
namespace f4m_142b40410 {
// InitINISetting_fDefaultPreferredFactor_Pathfinding: start-up: registers the INI setting fDefaultPreferredFactor_Pathfinding with its collection and queues its exit handler.
// src: reasoned (its exit handler is the registry's DestroyINISetting_fDefaultPreferredFactor_Pathfinding; the registry names its siblings InitINISetting_*)

struct Setting_142b40410;

struct SettingCollection_142b40410
{
	virtual void Unk00();
	virtual void AddSetting(Setting_142b40410* a_setting);  // 08
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // per-thread memory context id
extern SettingCollection_142b40410* DAT_145edb528;  // the setting collection
extern Setting_142b40410 DAT_1438ad440;          // the setting

void FUN_140024120();
int FUN_142936bcc(void (*a_func)());  // atexit
void DestroyINISetting_fDefaultPreferredFactor_Pathfinding();

void InitINISetting_fDefaultPreferredFactor_Pathfinding()
{
	uint32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x63;
	FUN_140024120();
	DAT_145edb528->AddSetting(&DAT_1438ad440);
	DAT_146a8c9c0 = saved;
	FUN_142936bcc(DestroyINISetting_fDefaultPreferredFactor_Pathfinding);
}
}   // namespace f4m_142b40410

// @f4 0x142b40480
namespace f4m_142b40480 {
// src: PC_PDB_2019 0x142b40480: fDefaultTangentSmoothingFactorC. One definition, two functions: its dynamic initializer 0x142b40480 and its atexit
// destructor 0x142c04040.
SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC("fDefaultTangentSmoothingFactor:Pathfinding", 1.0f);
}   // namespace f4m_142b40480

// @f4 0x142b40810
namespace f4m_142b40810 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c04100();
extern "C" uint8_t DAT_1438ad660[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b40810() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438ad660);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c04100);
}
}   // namespace f4m_142b40810
