// src/f4staging/f4blk_142a60000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a676b0
namespace f4m_142a676b0 {
// src: PC_PDB_2019 0x142a676b0: fCameraAboveMaxHeightThreshold. One definition, two functions: its dynamic initializer 0x142a676b0 and its atexit
// destructor 0x142bbee50.
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
}   // namespace f4m_142a676b0

// @f4 0x142a67920
namespace f4m_142a67920 {
// src: PC_PDB_2019 0x142a67920: fBlockLevel0Distance. One definition, two functions: its dynamic initializer 0x142a67920 and its atexit
// destructor 0x142bbef70.
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);
}   // namespace f4m_142a67920

// @f4 0x142a67990
namespace f4m_142a67990 {
// src: PC_PDB_2019 0x142a67990: fBlockLevel1Distance. One definition, two functions: its dynamic initializer 0x142a67990 and its atexit
// destructor 0x142bbefb0.
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);
}   // namespace f4m_142a67990

// @f4 0x142a67a00
namespace f4m_142a67a00 {
// src: PC_PDB_2019 0x142a67a00: fBlockLevel2Distance. One definition, two functions: its dynamic initializer 0x142a67a00 and its atexit
// destructor 0x142bbeff0.
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);
}   // namespace f4m_142a67a00

// @f4 0x142a67a70
namespace f4m_142a67a70 {
// src: PC_PDB_2019 0x142a67a70: fBlockMaximumDistance. One definition, two functions: its dynamic initializer 0x142a67a70 and its atexit
// destructor 0x142bbf030.
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);
}   // namespace f4m_142a67a70

// @f4 0x142a67ae0
namespace f4m_142a67ae0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bbf070();
extern "C" uint8_t DAT_143749958[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a67ae0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143749958);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bbf070);
}
}   // namespace f4m_142a67ae0

// @f4 0x142a67b50
namespace f4m_142a67b50 {
// src: PC_PDB_2019 0x142a67b50: fSplitDistanceMult. One definition, two functions: its dynamic initializer 0x142a67b50 and its atexit
// destructor 0x142bbf0b0.
SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);
}   // namespace f4m_142a67b50

// @f4 0x142a67bc0
namespace f4m_142a67bc0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145b5be58;
extern uint8_t DAT_143749910;

void FUN_14010a0a0();
void SettingDestructor_fTreeLoadDistance_TerrainManager();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a67bc0()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_14010a0a0();
	DAT_145b5be58->Register(&DAT_143749910);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fTreeLoadDistance_TerrainManager);
}
}   // namespace f4m_142a67bc0
