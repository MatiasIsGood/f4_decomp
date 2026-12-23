// src/f4staging/f4blk_142ac0000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac7990
namespace f4m_142ac7990 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bf0fd0();
extern "C" uint8_t DAT_143805cb0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac7990() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143805cb0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bf0fd0);
}
}   // namespace f4m_142ac7990

// @f4 0x142ac7f50
namespace f4m_142ac7f50 {
// src: PC_PDB_2019 0x142ac7f50: fDialogueMaxCursorLookSpeed. One definition, two functions: its dynamic initializer 0x142ac7f50 and its atexit
// destructor 0x142bf1250.
SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed("fDialogueMaxCursorLookSpeed:Dialogue", 10.0f);
}   // namespace f4m_142ac7f50
