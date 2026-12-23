// src/f4staging/f4blk_1429c0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c69c0
namespace f4m_1429c69c0 {
struct SettingMgr_1429c69c0 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c69c0* DAT_145edb528;
extern uint8_t DAT_1436e5778;
void FUN_140024120();
void FUN_142b65850();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c69c0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1436e5778);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b65850);
}
}   // namespace f4m_1429c69c0

// @f4 0x1429c6c80
namespace f4m_1429c6c80 {
// src: PC_PDB_2019 0x1429c6c80: fCombatSneak2HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6c80 and its atexit
// destructor 0x142b659d0.
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
}   // namespace f4m_1429c6c80

// @f4 0x1429c6cf0
namespace f4m_1429c6cf0 {
// src: PC_PDB_2019 0x1429c6cf0: fCombatSneakBowMult. One definition, two functions: its dynamic initializer 0x1429c6cf0 and its atexit
// destructor 0x142b65a10.
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
}   // namespace f4m_1429c6cf0

// @f4 0x1429c6fd0
namespace f4m_1429c6fd0 {
struct SettingMgr_1429c6fd0 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c6fd0* DAT_1458e1030;
extern uint8_t DAT_1436e61e0;
void FUN_1400240b0();
void FUN_142b65b90();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c6fd0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e61e0);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b65b90);
}
}   // namespace f4m_1429c6fd0
