// src/f4staging/f4blk_140880000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140888e40
namespace f4m_140888e40 {
struct Vec3 { float x; float y; float z; };
struct ValueHolder { float value; };
struct RadiusObj {
    void* unk00; int unk08; int unk0c; int unk10; int unk14; int unk18; int unk1c; int unk20; float radius;
};
struct Target { ValueHolder* p00; Vec3* p08; RadiusObj** p10; void* p18; };
void FUN_1410b2710(void* obj, float value, Vec3* out);
void FUN_140889560(void* array, void* ctx, Vec3* out);
int FUN_140888e40(Target* self, void* ctx)
{
    Vec3 pos;
    FUN_1410b2710(ctx, self->p00->value, &pos);
    RadiusObj** holder = self->p10; float px=pos.x, py=pos.y, pz=pos.z;
    RadiusObj* ro = *holder; float r = ro->radius; Vec3* center = self->p08;
    float dx=center->x-px, dy=center->y-py, dz=center->z-pz; float r2=r*r, d2=dx*dx+dy*dy+dz*dz;
    if (d2 < r2) { Vec3 hit; hit.x=px; hit.y=py; hit.z=pz; FUN_140889560(self->p18, ctx, &hit); }

    return 1;
}
}   // namespace f4m_140888e40
