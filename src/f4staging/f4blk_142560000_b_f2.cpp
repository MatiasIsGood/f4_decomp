// src/f4staging/f4blk_142560000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>

// @f4 0x14256b930
namespace f4m_14256b930 {
struct Vec3
{
    float x, y, z;
};

struct Seg
{
    Vec3 a;
    Vec3 b;
};

float FUN_14256b930(Seg *self)
{
    Vec3 a = self->a;
    Vec3 b = self->b;

    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;

    float sum = dy * dy;
    sum += dx * dx;
    sum += dz * dz;
    return sqrtf(sum);
}
}   // namespace f4m_14256b930

// @f4 0x14256b970
namespace f4m_14256b970 {

struct NiPoint2
{
    float x, y;
    float Dot(const NiPoint2& rhs) const { return x * rhs.x + y * rhs.y; }
    float Length() const { return sqrtf(Dot(*this)); }
    NiPoint2 operator-(const NiPoint2& rhs) const { NiPoint2 difference = {x - rhs.x, y - rhs.y}; return difference; }
};
struct NiPoint3
{
    float x, y, z;
    NiPoint2 XY() const { NiPoint2 point = {x, y}; return point; }
};

struct MovementErrorFrame
{
    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;

    float GetErrorAmountXY() const;
};

// src: PC_PDB_2019 0x14256b970
float MovementErrorFrame::GetErrorAmountXY() const
{
    return (PredictedLocation.XY() - ActualLocation.XY()).Length();
}

}   // namespace f4m_14256b970
