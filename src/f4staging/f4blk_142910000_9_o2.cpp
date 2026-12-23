// src/f4staging/f4blk_142910000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142919450
namespace f4m_142919450 {
struct FrustumPoint {
    float x, y, z;
    FrustumPoint(const FrustumPoint &v) : x(v.x), y(v.y), z(v.z) {}
    FrustumPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
    FrustumPoint cross(FrustumPoint rhs) const {
        return FrustumPoint(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
    float dot(const FrustumPoint &rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    FrustumPoint operator*(float scale) const {
        return FrustumPoint(x * scale, y * scale, z * scale);
    }
    FrustumPoint operator+(const FrustumPoint &rhs) const {
        return FrustumPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    FrustumPoint operator/(float divisor) const {
        return *this * (1.0f / divisor);
    }
    FrustumPoint operator-() const {
        return FrustumPoint(-x, -y, -z);
    }
};

struct FrustumPlane {
    float x, y, z, constant;
    FrustumPlane(const FrustumPlane &v) : x(v.x), y(v.y), z(v.z), constant(v.constant) {}
    FrustumPoint normal() const {
        return FrustumPoint(x, y, z);
    }
};

static void swapCorners(FrustumPoint &left, FrustumPoint &right) {
    const FrustumPoint saved = left;
    left = right;
    right = saved;
}

// src: reasoned from the intersections of the six frustum planes
void ComputeFrustumCorners(FrustumPoint *corners, const FrustumPlane *planes) {
    for (int corner = 0; corner < 8; ++corner) {
        const FrustumPlane a = planes[corner >> 2];
        const FrustumPlane b = planes[2 + ((corner >> 1) & 1)];
        const FrustumPlane c = planes[4 + (corner & 1)];
        const FrustumPoint bc = b.normal().cross(c.normal());
        const FrustumPoint ca = c.normal().cross(a.normal());
        const FrustumPoint ab = a.normal().cross(b.normal());
        const FrustumPoint weightedAB = ab * c.constant;
        corners[corner] = -(weightedAB + (bc * a.constant + ca * b.constant))
            / a.normal().dot(bc);
    }
    swapCorners(corners[0], corners[1]);
    swapCorners(corners[4], corners[5]);
}
}   // namespace f4m_142919450
