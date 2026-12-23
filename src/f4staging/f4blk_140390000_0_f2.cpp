// src/f4staging/f4blk_140390000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140390a60
namespace f4m_140390a60 {
extern "C" {
    extern float DAT_142c846dc;
}

struct TargetStruct {
    uint8_t unk00[0xf60];
    float value;
};

extern "C" void FUN_140390a60(TargetStruct* self, float val)
{
    float threshold = DAT_142c846dc;
    if (val < threshold)
    {
        self->value = val;
        return;
    }

    self->value = threshold;
}
}   // namespace f4m_140390a60

// @f4 0x140390df0
namespace f4m_140390df0 {
// The distance returned for mismatched parents.  src: reasoned name
extern "C" float DAT_142c48d68;

// The positioned point.  src: reasoned name
struct PositionedPoint {
    float m_fX;            // +0x00
    float m_fY;            // +0x04
    float m_fZ;            // +0x08
    uint8_t m_pad00c[4];
    void* m_pField10;      // +0x10
};

// Returns the distance between two points that share a parent.  src: reasoned name
float FUN_140390df0(PositionedPoint* a, PositionedPoint* b)
{
    if (a->m_pField10 != b->m_pField10)
        return DAT_142c48d68;

    float dx = b->m_fX - a->m_fX;
    float dy = b->m_fY - a->m_fY;
    float dz = b->m_fZ - a->m_fZ;
    return sqrtf(dx*dx + dy*dy + dz*dz);
}
}   // namespace f4m_140390df0

// @f4 0x140390ea0
namespace f4m_140390ea0 {
struct BGSWorldLocation // src: PDB 1.10.155
{
    NiPoint3 Point;
    void* pSpace;
};

extern const float DAT_142c48d68;

// BGSWorldLocation::GetModifiedDistance  // src: PDB 1.10.155
float FUN_140390ea0(BGSWorldLocation* thisLocation,
                    const BGSWorldLocation* arWorldLocation,
                    const NiPoint3* arCoordMult)
{
    if (thisLocation->pSpace != arWorldLocation->pSpace)
        return DAT_142c48d68;

    float dx = (arWorldLocation->Point.x - thisLocation->Point.x) * arCoordMult->x;
    float dy = (arWorldLocation->Point.y - thisLocation->Point.y) * arCoordMult->y;
    float dz = (arWorldLocation->Point.z - thisLocation->Point.z) * arCoordMult->z;

    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;

    return sqrtf(dy2 + dx2 + dz2);
}
}   // namespace f4m_140390ea0
