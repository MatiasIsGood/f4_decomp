// src/f4staging/f4blk_1429b0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b3740
namespace f4m_1429b3740 {
struct SettingMgr_1429b3740 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429b3740* DAT_1458e1030;
extern uint8_t DAT_1436da718;
void FUN_1400240b0();
void FUN_142b5b220();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429b3740() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436da718);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b5b220);
}
}   // namespace f4m_1429b3740

// @f4 0x1429b3c10
namespace f4m_1429b3c10 {
// src: PC_PDB_2019 0x1429b3c10: fTimeSpanAfternoonEnd. One definition, two functions: its dynamic initializer 0x1429b3c10 and its atexit
// destructor 0x142b5b4a0.
SettingT<GameSettingCollection> fTimeSpanAfternoonEnd("fTimeSpanAfternoonEnd", 16.0f);
}   // namespace f4m_1429b3c10

// @f4 0x1429b3c80
namespace f4m_1429b3c80 {
// src: PC_PDB_2019 0x1429b3c80: fTimeSpanAfternoonStart. One definition, two functions: its dynamic initializer 0x1429b3c80 and its atexit
// destructor 0x142b5b4e0.
SettingT<GameSettingCollection> fTimeSpanAfternoonStart("fTimeSpanAfternoonStart", 12.0f);
}   // namespace f4m_1429b3c80

// @f4 0x1429b3cf0
namespace f4m_1429b3cf0 {
// src: PC_PDB_2019 0x1429b3cf0: fTimeSpanEveningEnd. One definition, two functions: its dynamic initializer 0x1429b3cf0 and its atexit
// destructor 0x142b5b520.
SettingT<GameSettingCollection> fTimeSpanEveningEnd("fTimeSpanEveningEnd", 18.5f);
}   // namespace f4m_1429b3cf0

// @f4 0x1429b3d60
namespace f4m_1429b3d60 {
// src: PC_PDB_2019 0x1429b3d60: fTimeSpanEveningStart. One definition, two functions: its dynamic initializer 0x1429b3d60 and its atexit
// destructor 0x142b5b560.
SettingT<GameSettingCollection> fTimeSpanEveningStart("fTimeSpanEveningStart", 16.0f);
}   // namespace f4m_1429b3d60

// @f4 0x1429b3dd0
namespace f4m_1429b3dd0 {
// src: PC_PDB_2019 0x1429b3dd0: fTimeSpanMidnightEnd. One definition, two functions: its dynamic initializer 0x1429b3dd0 and its atexit
// destructor 0x142b5b5a0.
SettingT<GameSettingCollection> fTimeSpanMidnightEnd("fTimeSpanMidnightEnd", 6.0f);
}   // namespace f4m_1429b3dd0

// @f4 0x1429b3e40
namespace f4m_1429b3e40 {
// src: PC_PDB_2019 0x1429b3e40: fTimeSpanMidnightStart. One definition, two functions: its dynamic initializer 0x1429b3e40 and its atexit
// destructor 0x142b5b5e0.
SettingT<GameSettingCollection> fTimeSpanMidnightStart("fTimeSpanMidnightStart", 0.0f);
}   // namespace f4m_1429b3e40

// @f4 0x1429b3eb0
namespace f4m_1429b3eb0 {
// src: PC_PDB_2019 0x1429b3eb0: fTimeSpanMorningEnd. One definition, two functions: its dynamic initializer 0x1429b3eb0 and its atexit
// destructor 0x142b5b620.
SettingT<GameSettingCollection> fTimeSpanMorningEnd("fTimeSpanMorningEnd", 12.0f);
}   // namespace f4m_1429b3eb0

// @f4 0x1429b3f20
namespace f4m_1429b3f20 {
// src: PC_PDB_2019 0x1429b3f20: fTimeSpanMorningStart. One definition, two functions: its dynamic initializer 0x1429b3f20 and its atexit
// destructor 0x142b5b660.
SettingT<GameSettingCollection> fTimeSpanMorningStart("fTimeSpanMorningStart", 9.0f);
}   // namespace f4m_1429b3f20

// @f4 0x1429b3f90
namespace f4m_1429b3f90 {
// src: PC_PDB_2019 0x1429b3f90: fTimeSpanNightEnd. One definition, two functions: its dynamic initializer 0x1429b3f90 and its atexit
// destructor 0x142b5b6a0.
SettingT<GameSettingCollection> fTimeSpanNightEnd("fTimeSpanNightEnd", 0.0f);
}   // namespace f4m_1429b3f90
