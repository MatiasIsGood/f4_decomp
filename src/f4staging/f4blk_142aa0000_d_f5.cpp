// src/f4staging/f4blk_142aa0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aad7a0
namespace f4m_142aad7a0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be49b0();
extern "C" uint8_t DAT_143797b08[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aad7a0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143797b08);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be49b0);
}
}   // namespace f4m_142aad7a0

// @f4 0x142aad810
namespace f4m_142aad810 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143797b20;

void FUN_140024120();
void DestroyINISetting_fClothTimingBudget_Cloth();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142aad810()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143797b20);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fClothTimingBudget_Cloth);
}
}   // namespace f4m_142aad810

// @f4 0x142aad8c0
namespace f4m_142aad8c0 {
// src: PC_PDB_2019 0x142aad8c0: fProcessListsUpdateHighFrameRate. One definition, two functions: its dynamic initializer 0x142aad8c0 and its atexit
// destructor 0x142be4a30.
SettingT<INISettingCollection> fProcessListsUpdateHighFrameRate("fProcessListsUpdateHighFrameRate:General", 30.0f);
}   // namespace f4m_142aad8c0

// @f4 0x142aad930
namespace f4m_142aad930 {
// src: PC_PDB_2019 0x142aad930: fProcessListsUpdateLowFrameRate. One definition, two functions: its dynamic initializer 0x142aad930 and its atexit
// destructor 0x142be4a70.
SettingT<INISettingCollection> fProcessListsUpdateLowFrameRate("fProcessListsUpdateLowFrameRate:General", 20.0f);
}   // namespace f4m_142aad930

// @f4 0x142aad9a0
namespace f4m_142aad9a0 {
// src: PC_PDB_2019 0x142aad9a0: fProcessListsUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142aad9a0 and its atexit
// destructor 0x142be4ab0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMax("fProcessListsUpdateTimeMax:General", 2.0f);
}   // namespace f4m_142aad9a0

// @f4 0x142aada10
namespace f4m_142aada10 {
// src: PC_PDB_2019 0x142aada10: fProcessListsUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142aada10 and its atexit
// destructor 0x142be4af0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMin("fProcessListsUpdateTimeMin:General", 0.5f);
}   // namespace f4m_142aada10
