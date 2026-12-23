// src/f4staging/f4blk_140c80000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c83230
namespace f4m_140c83230 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_140c7eb90(void* effect, void* caster, void* spell, void* item);
extern unsigned char DAT_142d32258[];
extern unsigned char DAT_142d32338[];
extern char* DAT_1458d0898;
void* FUN_1405d12a0(void* source, void* sink);

struct MenuSink {
    void* vtbl;
};

struct ActiveEffect {
    void* vtbl;
    uint8_t pad8[0xa0];
    MenuSink menuSink;
    uint32_t activeSound;
    uint8_t soundLevel;
    uint8_t soundLevel_hi;
    uint8_t padb6[0x2];
    uint32_t updateStatus;
    bool shouldBlockEffect;
};

struct ContextGuard {
    uint32_t saved;
    ContextGuard(uint32_t value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

ActiveEffect* FUN_140c83230(void* apCaster, void* apSpell, void* apEffect)
{
    ContextGuard guard(0x5c);
    ActiveEffect* effect = (ActiveEffect*)MemoryManager::Instance().Allocate(0xc0, 0, false);
    if (effect) {
        FUN_140c7eb90(effect, apCaster, apSpell, apEffect);
        effect->vtbl = DAT_142d32258;
        MenuSink* sub = &effect->menuSink;
        sub->vtbl = DAT_142d32338;
        effect->activeSound = 0xffffffff;
        effect->soundLevel = 0;
        effect->soundLevel_hi = 0;
        effect->updateStatus = 0;
        effect->shouldBlockEffect = false;
        FUN_1405d12a0(DAT_1458d0898 + 0x18, sub);
    }
    return effect;
}
}   // namespace f4m_140c83230
