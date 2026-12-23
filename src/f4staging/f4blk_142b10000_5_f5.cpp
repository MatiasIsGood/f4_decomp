// src/f4staging/f4blk_142b10000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b155a0
namespace f4m_142b155a0 {
// src: PC_PDB_2019 0x142b155a0: fDebugFontSize. One definition, two functions: its dynamic initializer 0x142b155a0 and its atexit
// destructor 0x142c01260.
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);
}   // namespace f4m_142b155a0

// @f4 0x142b15610
namespace f4m_142b15610 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c012a0();
extern "C" uint8_t DAT_143866bd8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15610() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143866bd8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c012a0);
}
}   // namespace f4m_142b15610

// @f4 0x142b15680
namespace f4m_142b15680 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c012e0();
extern "C" uint8_t DAT_143866c38[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15680() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143866c38);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c012e0);
}
}   // namespace f4m_142b15680

// @f4 0x142b156f0
namespace f4m_142b156f0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c01320();
extern "C" uint8_t DAT_143866c08[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b156f0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143866c08);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c01320);
}
}   // namespace f4m_142b156f0

// @f4 0x142b15760
namespace f4m_142b15760 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c01360();
extern "C" uint8_t DAT_143866bf0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15760() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143866bf0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c01360);
}
}   // namespace f4m_142b15760

// @f4 0x142b157d0
namespace f4m_142b157d0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c013a0();
extern "C" uint8_t DAT_143866c50[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b157d0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143866c50);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c013a0);
}
}   // namespace f4m_142b157d0

// @f4 0x142b15840
namespace f4m_142b15840 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c013e0();
extern "C" uint8_t DAT_143866c20[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b15840() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143866c20);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c013e0);
}
}   // namespace f4m_142b15840

// @f4 0x142b159c0
namespace f4m_142b159c0 {
// src: PC_PDB_2019 0x142b159c0: fDefaultGamepadCursorSpeed_G. One definition, two functions: its dynamic initializer 0x142b159c0 and its atexit
// destructor 0x142c014a0.
SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);
}   // namespace f4m_142b159c0

// @f4 0x142b15a30
namespace f4m_142b15a30 {
// src: PC_PDB_2019 0x142b15a30: fGamepadCursorDeadzone. One definition, two functions: its dynamic initializer 0x142b15a30 and its atexit
// destructor 0x142c014e0.
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);
}   // namespace f4m_142b15a30
