// src/f4staging/f4blk_140320000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140325170
namespace f4m_140325170 {
struct Object
{
    uint8_t unknown000[0x20];
    uint16_t unknown020;
    uint16_t unknown022;
    uint16_t unknown024;
    uint16_t unknown026;
    uint16_t unknown028;
    uint16_t unknown02a;
};

extern float DAT_142c4b1a0;

float FUN_140325170(const Object* object)
{
    int16_t deltaX = object->unknown020 - object->unknown026;
    int16_t deltaY = object->unknown022 - object->unknown028;
    int16_t deltaZ = object->unknown024 - object->unknown02a;
    int squaredDistance = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
    return sqrtf((float)squaredDistance) * DAT_142c4b1a0;
}
}   // namespace f4m_140325170

// @f4 0x1403251c0
namespace f4m_1403251c0 {
extern "C" float DAT_142c4b1a0;

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[0x20];
    uint16_t m_uField20;  // 0x20
    uint16_t m_uField22;  // 0x22
    uint16_t m_uField24;  // 0x24
    uint16_t m_uField26;  // 0x26
    uint16_t m_uField28;  // 0x28
};

// src: reasoned name — the length of the 2-D difference, scaled.
float FUN_1403251c0(Self* self)
{
    int16_t dx = (int16_t)(self->m_uField20 - self->m_uField26);
    int16_t dy = (int16_t)(self->m_uField22 - self->m_uField28);
    int d2 = dx * dx + dy * dy;
    return sqrtf((float)d2) * DAT_142c4b1a0;
}
}   // namespace f4m_1403251c0
