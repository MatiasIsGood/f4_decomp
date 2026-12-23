// src/f4staging/f4blk_142a60000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a642d0
namespace f4m_142a642d0 {
// src: PC_PDB_2019 0x142a642d0: fWeaponBloodAlphaToRGBScale. One definition, two functions: its dynamic initializer 0x142a642d0 and its atexit
// destructor 0x142bbd5f0.
SettingT<GameSettingCollection> fWeaponBloodAlphaToRGBScale("fWeaponBloodAlphaToRGBScale", 0.85f);
}   // namespace f4m_142a642d0

// @f4 0x142a64340
namespace f4m_142a64340 {
// src: PC_PDB_2019 0x142a64340: fWeaponBloodFadeDuration. One definition, two functions: its dynamic initializer 0x142a64340 and its atexit
// destructor 0x142bbd630.
SettingT<GameSettingCollection> fWeaponBloodFadeDuration("fWeaponBloodFadeDuration", 2.0f);
}   // namespace f4m_142a64340

// @f4 0x142a643b0
namespace f4m_142a643b0 {
// src: PC_PDB_2019 0x142a643b0: fWeaponBloodFalloffThreshold. One definition, two functions: its dynamic initializer 0x142a643b0 and its atexit
// destructor 0x142bbd670.
SettingT<GameSettingCollection> fWeaponBloodFalloffThreshold("fWeaponBloodFalloffThreshold", 0.3f);
}   // namespace f4m_142a643b0

// @f4 0x142a64420
namespace f4m_142a64420 {
// src: PC_PDB_2019 0x142a64420: fWeaponBloodLifetime. One definition, two functions: its dynamic initializer 0x142a64420 and its atexit
// destructor 0x142bbd6b0.
SettingT<GameSettingCollection> fWeaponBloodLifetime("fWeaponBloodLifetime", 10.0f);
}   // namespace f4m_142a64420

// @f4 0x142a64f40
namespace f4m_142a64f40 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1437442f0;

void FUN_140024120();
void DestroyINISetting_fObstacleManagerMinHeight_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a64f40()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1437442f0);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fObstacleManagerMinHeight_Pathfinding);
}
}   // namespace f4m_142a64f40

// @f4 0x142a64fb0
namespace f4m_142a64fb0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bbddf0();
extern "C" uint8_t DAT_143744308[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a64fb0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143744308);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bbddf0);
}
}   // namespace f4m_142a64fb0
