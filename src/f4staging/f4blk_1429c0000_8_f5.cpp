// src/f4staging/f4blk_1429c0000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c8690
namespace f4m_1429c8690 {
struct SettingMgr_1429c8690 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c8690* DAT_1458e1030;
extern uint8_t DAT_1436e60d8;
void FUN_1400240b0();
void FUN_142b66890();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c8690() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e60d8);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b66890);
}
}   // namespace f4m_1429c8690

// @f4 0x1429c8850
namespace f4m_1429c8850 {
struct SettingMgr_1429c8850 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c8850* DAT_1458e1030;
extern uint8_t DAT_1436e5ad8;
void FUN_1400240b0();
void FUN_142b66990();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c8850() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e5ad8);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b66990);
}
}   // namespace f4m_1429c8850
