// src/f4staging/f4blk_1428a0000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428ad7c0
namespace f4m_1428ad7c0 {
struct WorkContext {
    uint8_t pad00[0x598];
    uint8_t initialized;
};

struct WorkConfig {
    uint32_t width;
    uint32_t height;
    uint32_t depth;
    uint32_t stride;
};

int FUN_1428ffaa0(void* ctx, void* arg2, const WorkConfig* cfg);

// src: reasoned (aligned context validation and default config dispatch)
int FUN_1428ad7c0(void* ctx, void* arg2, const WorkConfig* cfg) {
    if (ctx) {
        ctx = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(ctx) + 15) & ~static_cast<uintptr_t>(15));
    }
    if (!arg2) {
        return 4;
    }
    if (!static_cast<WorkContext*>(ctx)->initialized) {
        return 5;
    }

    WorkConfig defaultCfg;
    if (!cfg || cfg->stride == 0) {
        defaultCfg.width = 0x40;
        defaultCfg.height = 0x40;
        defaultCfg.stride = 8;
        defaultCfg.depth = 0x40;
        cfg = &defaultCfg;
    }

    return FUN_1428ffaa0(ctx, arg2, cfg);
}
}   // namespace f4m_1428ad7c0
