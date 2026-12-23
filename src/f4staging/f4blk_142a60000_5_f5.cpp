// src/f4staging/f4blk_142a60000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a65020
namespace f4m_142a65020 {
// src: PC_PDB_2019 0x142a65020: fObstacleUpdateDeltaWhenMoving. One definition, two functions: its dynamic initializer 0x142a65020 and its atexit
// destructor 0x142bbde30.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
}   // namespace f4m_142a65020

// @f4 0x142a65090
namespace f4m_142a65090 {
// src: PC_PDB_2019 0x142a65090: fObstacleUpdateDeltaWhenUnknown. One definition, two functions: its dynamic initializer 0x142a65090 and its atexit
// destructor 0x142bbde70.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
}   // namespace f4m_142a65090

// @f4 0x142a65680
namespace f4m_142a65680 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bbe110();
extern "C" uint8_t DAT_143744d08[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a65680() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143744d08);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bbe110);
}
}   // namespace f4m_142a65680
