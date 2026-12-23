// src/f4staging/f4blk_142b30000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3c640
namespace f4m_142b3c640 {
// src: PC_PDB_2019 0x142b3c640: fTweeningMaxPercentSpeedDeltaSC. One definition, two functions: its dynamic initializer 0x142b3c640 and its atexit
// destructor 0x142c031a0.
SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC("fTweeningMaxPercentSpeedDelta:Pathfinding", 0.2f);
}   // namespace f4m_142b3c640

// @f4 0x142b3c7f0
namespace f4m_142b3c7f0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438a8d98;

void FUN_140024120();
void DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3c7f0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438a8d98);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding);
}
}   // namespace f4m_142b3c7f0

// @f4 0x142b3cdb0
namespace f4m_142b3cdb0 {
// src: PC_PDB_2019 0x142b3cdb0: fMaxCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3cdb0 and its atexit
// destructor 0x142c03340.
SettingT<INISettingCollection> fMaxCollisionTimeSC("fMaxCollisionTime:Pathfinding", 1.0f);
}   // namespace f4m_142b3cdb0

// @f4 0x142b3ce20
namespace f4m_142b3ce20 {
// src: PC_PDB_2019 0x142b3ce20: fMinCollisionTimeSC. One definition, two functions: its dynamic initializer 0x142b3ce20 and its atexit
// destructor 0x142c03380.
SettingT<INISettingCollection> fMinCollisionTimeSC("fMinCollisionTime:Pathfinding", 0.25f);
}   // namespace f4m_142b3ce20

// @f4 0x142b3ce90
namespace f4m_142b3ce90 {
// src: PC_PDB_2019 0x142b3ce90: fSlowDownMultiplierSC. One definition, two functions: its dynamic initializer 0x142b3ce90 and its atexit
// destructor 0x142c033c0.
SettingT<INISettingCollection> fSlowDownMultiplierSC("fSlowDownMultiplier:Pathfinding", 0.5f);
}   // namespace f4m_142b3ce90
