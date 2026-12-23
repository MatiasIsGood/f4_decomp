// src/f4staging/f4blk_1429c0000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429c7190
namespace f4m_1429c7190 {
struct SettingMgr_1429c7190 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c7190* DAT_1458e1030;
extern uint8_t DAT_1436e62d0;
void FUN_1400240b0();
void FUN_142b65c90();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c7190() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e62d0);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b65c90);
}
}   // namespace f4m_1429c7190

// @f4 0x1429c7510
namespace f4m_1429c7510 {
struct SettingMgr_1429c7510 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c7510* DAT_1458e1030;
extern uint8_t DAT_1436e5b38;
void FUN_1400240b0();
void FUN_142b65e90();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c7510() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e5b38);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b65e90);
}
}   // namespace f4m_1429c7510

// @f4 0x1429c7b30
namespace f4m_1429c7b30 {
struct SettingMgr_1429c7b30 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c7b30* DAT_1458e1030;
extern uint8_t DAT_1436e58f8;
void FUN_1400240b0();
void FUN_142b66210();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c7b30() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e58f8);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b66210);
}
}   // namespace f4m_1429c7b30

// @f4 0x1429c7f90
namespace f4m_1429c7f90 {
struct SettingMgr_1429c7f90 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429c7f90* DAT_1458e1030;
extern uint8_t DAT_1436e5958;
void FUN_1400240b0();
void FUN_142b66490();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429c7f90() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(&DAT_1436e5958);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b66490);
}
}   // namespace f4m_1429c7f90
