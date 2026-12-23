// src/f4staging/f4blk_1429a0000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a0e50
namespace f4m_1429a0e50 {
struct SettingMgr_1429a0e50 {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern SettingMgr_1429a0e50* DAT_145edb528;
extern uint8_t DAT_1436cc478;
void FUN_140024120();
void FUN_142b51e00();
int FUN_142936bcc(void (*fn)());
}

// Initializes and registers the fMinDistToJog:Pathing INI setting under TLS context 0x63.
// src: reasoned name
int FUN_1429a0e50() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1436cc478);
    DAT_146a8c9c0 = prev;
    return FUN_142936bcc(FUN_142b51e00);
}
}   // namespace f4m_1429a0e50
