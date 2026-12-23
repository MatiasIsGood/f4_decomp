// src/f4staging/f4blk_141c40000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c4b3f0
namespace f4m_141c4b3f0 {
struct Pair_141c4b3f0
{
    char pad00[0x8];
    float a;        // 0x08
    float b;        // 0x0c

    bool FUN_141c2d170(const Pair_141c4b3f0* other) const throw();
    bool FUN_141c4b3f0(const Pair_141c4b3f0* other) const;
};

bool Pair_141c4b3f0::FUN_141c4b3f0(const Pair_141c4b3f0* other) const
{
    if (!FUN_141c2d170(other))
        return false;
    return a == other->a && b == other->b;
}
}   // namespace f4m_141c4b3f0

// @f4 0x141c4bf10
namespace f4m_141c4bf10 {
struct CurveVector {
    float x, y, z;
    CurveVector() {}
    CurveVector& operator=(const CurveVector& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    CurveVector(float x, float y, float z) : x(x), y(y), z(z) {}
    CurveVector operator+(const CurveVector& v) const {
        return CurveVector(x + v.x, y + v.y, z + v.z);
    }
    CurveVector operator*(float scale) const {
        return CurveVector(x * scale, y * scale, z * scale);
    }
    CurveVector cross(const CurveVector& v) const {
        return CurveVector(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float lengthSquared() const { return x * x + y * y + z * z; }
};

struct BezierPositionKey {
    static void firstDerivative(float t, const BezierPositionKey& key, const BezierPositionKey&, CurveVector& out) {
        out = key.outgoing + (key.quadratic * 2.0f + key.cubic * (3.0f * t)) * t;
    }
    static void secondDerivative(float t, const BezierPositionKey& key, const BezierPositionKey&, CurveVector& out) {
        out = key.quadratic * 2.0f + key.cubic * (6.0f * t);
    }
    float time;
    CurveVector value, incoming, outgoing, quadratic, cubic;
};

extern int DAT_14384ab00;
extern float DAT_145c0b888;

// src: reasoned from the angular rate of the tangent sampled across cubic position keys.
float MaxBezierTangentRate(const BezierPositionKey* keys, unsigned count) {
    float maximum = 0.0f;
    for (unsigned segment = 0; segment < count - 1; ++segment) {
        const BezierPositionKey& key = keys[segment];
        for (int sample = 0; sample <= DAT_14384ab00; ++sample) {
            float t = float(sample) * DAT_145c0b888;
            CurveVector velocity, acceleration;
            BezierPositionKey::firstDerivative(t, key, keys[segment + 1], velocity);
            BezierPositionKey::secondDerivative(t, key, keys[segment + 1], acceleration);
            float rate = sqrtf(velocity.cross(acceleration).lengthSquared()) / velocity.lengthSquared();
            if (rate > maximum)
                maximum = rate;
        }
    }
    return maximum;
}
}   // namespace f4m_141c4bf10
