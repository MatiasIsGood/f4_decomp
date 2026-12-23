// src/f4staging/f4blk_1424b0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424b1cd0
namespace f4m_1424b1cd0 {
extern float DAT_142c48d68;

struct Vec3_1424b1cd0 {
    float x;
    float y;
    float z;
};

struct Source_1424b1cd0 {
    uint8_t unk00[0xd0];
    uint32_t flag;          
    uint8_t unkD4[0x08];
    Vec3_1424b1cd0 position;          
    Vec3_1424b1cd0 rotation;          
};

bool FUN_1424b1cd0(Source_1424b1cd0* src, Vec3_1424b1cd0* outPos, Vec3_1424b1cd0* outRot)
{
    outPos->x = src->position.x;
    outPos->y = src->position.y;
    outPos->z = src->position.z;
    outRot->x = src->rotation.x;
    outRot->y = src->rotation.y;
    outRot->z = src->rotation.z;

    if (src->flag == 0 && DAT_142c48d68 == src->position.x)
        return false;

    return true;
}
}   // namespace f4m_1424b1cd0
