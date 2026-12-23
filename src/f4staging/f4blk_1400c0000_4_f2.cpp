// src/f4staging/f4blk_1400c0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1400c4c50
namespace f4m_1400c4c50 {
// Stand-in for ExtraBendableSplineParams.
struct ExtraBendableSplineParams1400c4c50 {
    void* vftable;       // 00
    void* next;          // 08
    char pad10[8];
    float startRadius;   // 18
    float endRadius;     // 1C
    float waviness;      // 20
    float slack;         // 24
    float thickness;     // 28
    bool detached;       // 2C

    bool FUN_1400c4c50(const ExtraBendableSplineParams1400c4c50* other) const;
};

// src: RTTI - ExtraBendableSplineParams, virtual function slot 1: whether `other` holds different parameters.
bool ExtraBendableSplineParams1400c4c50::FUN_1400c4c50(const ExtraBendableSplineParams1400c4c50* other) const
{
    return startRadius != other->startRadius || endRadius != other->endRadius || waviness != other->waviness ||
           slack != other->slack || thickness != other->thickness || detached != other->detached;
}
}   // namespace f4m_1400c4c50

// @f4 0x1400c4eb0
namespace f4m_1400c4eb0 {
extern float DAT_142c4caf0;
extern float DAT_142c52e94;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Object
{
    uint8_t unknown000[0x18];
    float unknown018;
    float unknown01c;
    float unknown020;
    float unknown024;
    float unknown028;
    uint8_t unknown02c;
};

bool FUN_1400c4eb0(Object* object)
{
    if (fabsf(object->unknown018) <= DAT_142c4caf0 &&
        fabsf(object->unknown01c - DAT_142c52e94) <= DAT_142c4caf0 &&
        DAT_145c08da0 == object->unknown020 &&
        DAT_145c08da4 == object->unknown024 &&
        DAT_145c08da8 == object->unknown028 &&
        object->unknown02c == 0)
        return true;
    return false;
}
}   // namespace f4m_1400c4eb0
