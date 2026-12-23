// src/f4staging/f4blk_1427a0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427ad1f0
namespace f4m_1427ad1f0 {
extern "C" void FUN_1428a3ce0(void* self, void* out1, void* out2);

struct Vec3_1427ad1f0 {
    float x;
    float y;
    float z;
};

struct Cls_1427ad1f0 {
    uint8_t unk00[8];
    void* ptr08;
};

extern "C" bool FUN_1427ad1f0(Cls_1427ad1f0* self, const Vec3_1427ad1f0* point)
{
    void* p = self->ptr08;
    if (p != nullptr) {
        float minv[4];
        float maxv[4];
        FUN_1428a3ce0(p, minv, maxv);
        float x = point->x;
        if (x > minv[0]) {
            float y = point->y;
            if (y > minv[1]) {
                float z = point->z;
                if (z > minv[2]) {
                    if (x < maxv[0]) {
                        if (y < maxv[1]) {
                            if (z < maxv[2]) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_1427ad1f0
