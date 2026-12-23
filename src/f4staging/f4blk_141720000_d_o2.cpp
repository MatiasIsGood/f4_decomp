// src/f4staging/f4blk_141720000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14172d000
namespace f4m_14172d000 {
struct TextureRegion
{
    const char* name;
    void* texture;
    uint32_t flags;
    uint16_t left;
    uint16_t top;
    uint16_t right;
    uint16_t bottom;
};

void FUN_141b41d40(const char** name, const char* text);

TextureRegion* FUN_14172d000(TextureRegion* region, const char* name, void* const* texture,
                             uint32_t flags, uint16_t left, uint16_t top,
                             uint16_t right, uint16_t bottom)
{
    FUN_141b41d40(&region->name, name);
    region->texture = *texture;
    region->flags = flags;
    region->left = left;
    region->top = top;
    region->right = right;
    region->bottom = bottom;
    return region;
}
}   // namespace f4m_14172d000
