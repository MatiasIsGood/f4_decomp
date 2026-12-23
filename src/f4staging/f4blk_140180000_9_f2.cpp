// src/f4staging/f4blk_140180000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401893d0
namespace f4m_1401893d0 {
// src: RTTI (`anonymous namespace'::BSTempEffectScreenSpaceDecal)
struct BSTempEffectScreenSpaceDecal {
    char gap_00[0x10];
    float startTime;
    char gap_14[0x0c];
    float endTime;
    char gap_24[0x14];
    void* decal;
};

struct ScreenSpaceDecalState {
    char gap_00[0xc0];
    float lifetimeFraction;
};

extern float DAT_142c48d60;

bool FUN_14072e620(BSTempEffectScreenSpaceDecal* self);

bool FUN_1401893d0(BSTempEffectScreenSpaceDecal* self)
{
    if (self->decal == nullptr)
        return false;

    bool result = FUN_14072e620(self);
    if (!result) {
        float elapsed = self->endTime - self->startTime;
        if (elapsed >= 0.0f && elapsed <= DAT_142c48d60) {
            static_cast<ScreenSpaceDecalState*>(self->decal)->lifetimeFraction = DAT_142c48d60 - elapsed;
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1401893d0
