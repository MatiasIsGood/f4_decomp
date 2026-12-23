// src/f4staging/f4blk_142530000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142534a00
namespace f4m_142534a00 {
extern float DAT_142c49dd8;
extern float DAT_142c49ddc;
extern float DAT_142c54430;

struct Vec_142534a00 {
    float x, y, z, w;
};

struct Target_142534a00 {
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void GetRotation(Vec_142534a00* out);
};

struct Limits_142534a00 {
    char pad00[0x14];
    float minAngle;             // 0x14
    float maxAngle;             // 0x18

    bool FUN_142534a00(Target_142534a00* target);
};

void FUN_1425346d0(Limits_142534a00* self, Target_142534a00* target, Vec_142534a00* out);

bool Limits_142534a00::FUN_142534a00(Target_142534a00* target) {
    Vec_142534a00 a;
    Vec_142534a00 b;
    FUN_1425346d0(this, target, &a);
    target->GetRotation(&b);
    float d = a.z - b.z;
    if (d > DAT_142c49dd8)
        d = fmodf(d - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
    else if (d < DAT_142c49ddc)
        d = fmodf(d - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
    if (-minAngle > d || d > maxAngle)
        return false;
    return true;
}
}   // namespace f4m_142534a00
