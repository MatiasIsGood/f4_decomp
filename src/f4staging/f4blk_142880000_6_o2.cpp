// src/f4staging/f4blk_142880000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428865a0
namespace f4m_1428865a0 {
struct RendererStateBlock
{
    uint32_t dirtyFlags;
    char pad04[0x10];
    uint32_t changeFlags;
    char pad18[0x10];
    bool active;
    char pad29[0x3f7];
    void* boundResource;
};

struct RendererContext
{
    char pad0000[0x1b70];
    RendererStateBlock state;
};

extern __declspec(thread) RendererContext* DAT_146a8cb20;
extern RendererContext* DAT_1461ddc68;

// src: reasoned name (clears the bound resource of the current thread's renderer context and marks it dirty)
void ClearBoundRendererResource()
{
    RendererContext* context = DAT_146a8cb20;
    RendererStateBlock* state = context ? &context->state : &DAT_1461ddc68->state;
    if (state->boundResource) {
        state->changeFlags |= 0x100;
        state->dirtyFlags |= 1;
        state->boundResource = 0;
        state->active = false;
    }
}
}   // namespace f4m_1428865a0
