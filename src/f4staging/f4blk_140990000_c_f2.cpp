// src/f4staging/f4blk_140990000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14099ce70
namespace f4m_14099ce70 {
float FUN_1408c6ea0(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099ce70(const void* shapeA, const void* shapeB)
{
    float distanceSquared = FUN_1408c6ea0(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099ce70

// @f4 0x14099cfc0
namespace f4m_14099cfc0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_14099cfc0(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_14099cfc0

// @f4 0x14099cff0
namespace f4m_14099cff0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_14099cff0(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6df0(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_14099cff0
