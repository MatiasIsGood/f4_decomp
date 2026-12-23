// src/f4staging/f4blk_1408c0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408c4e60
namespace f4m_1408c4e60 {
struct Ray_1408c4e60
{
    float origin[3];
    float dir[3];
};

struct Box_1408c4e60
{
    float pad0;
    float mn[3];
    float mx[3];
};

extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_142c48d60;

bool FUN_1408c4e60(const Ray_1408c4e60* ray, const Box_1408c4e60* box)
{
    float tmin = DAT_142c4b1f4;
    float tmax = DAT_142c48d68;
    bool ok = true;
    for (uint32_t i = 0; i < 3 && ok; ++i)
    {
        float d = ray->dir[i];
        if (d != 0.0f)
        {
            float inv = DAT_142c48d60 / d;
            float t1 = (box->mn[i] - ray->origin[i]) * inv;
            float t2 = (box->mx[i] - ray->origin[i]) * inv;
            float lo = t1 < t2 ? t1 : t2;
            tmin = tmin > lo ? tmin : lo;
            float hi = t1 > t2 ? t1 : t2;
            tmax = tmax < hi ? tmax : hi;
            ok = tmax >= tmin;
        }
        else
        {
            float o = ray->origin[i];
            if (o < box->mn[i] || o > box->mx[i])
                ok = false;
        }
    }
    return ok;
}
}   // namespace f4m_1408c4e60
