// src/f4staging/f4blk_141bb0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141bb1a90
namespace f4m_141bb1a90 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& other) const {
        NiPoint3 sum(x + other.x, y + other.y, z + other.z);
        return sum;
    }
    NiPoint3 operator*(float factor) const {
        NiPoint3 product(x * factor, y * factor, z * factor);
        return product;
    }
    float DistanceSquared(const NiPoint3& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
};

extern const NiPoint3 DAT_145c08da0;
struct NiBound {
    NiPoint3 center;
    float radius;
    void ComputeFromData(int count, const NiPoint3* points);
};

// src: reasoned from the Gamebryo bounding sphere layout and point-cloud calculation.
void NiBound::ComputeFromData(int count, const NiPoint3* points)
{
    if (count <= 0) {
        center = DAT_145c08da0;
        radius = 0.0f;
        return;
    }
    NiPoint3 low = points[0];
    NiPoint3 high = low;
    for (int i = 1; i < count; ++i) {
        if (low.x > points[i].x) low.x = points[i].x;
        if (low.y > points[i].y) low.y = points[i].y;
        if (low.z > points[i].z) low.z = points[i].z;
        if (high.x < points[i].x) high.x = points[i].x;
        if (high.y < points[i].y) high.y = points[i].y;
        if (high.z < points[i].z) high.z = points[i].z;
    }
    center = (high + low) * 0.5f;
    float maxSquared = 0.0f;
    for (int i = 0; i < count; ++i) {
        const float squared = points[i].DistanceSquared(center);
        if (squared > maxSquared)
            maxSquared = squared;
    }
    radius = sqrtf(maxSquared);
}
}   // namespace f4m_141bb1a90
