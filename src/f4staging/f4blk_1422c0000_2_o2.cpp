// src/f4staging/f4blk_1422c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422c2730
namespace f4m_1422c2730 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581398;
extern void (*DAT_146581390)(uint64_t, void*, Object*, void*);

void FUN_1422c2730(int32_t first, void* second, Object* object, void* value)
{
    DAT_146581390(DAT_146581398 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422c2730

// @f4 0x1422c2750
namespace f4m_1422c2750 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581378;
extern void (*DAT_146581370)(uint64_t, void*, Object*, void*);

void FUN_1422c2750(int32_t first, void* second, Object* object, void* value)
{
    DAT_146581370(DAT_146581378 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422c2750
