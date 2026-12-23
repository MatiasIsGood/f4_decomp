// src/f4staging/f4blk_141c50000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c53550
namespace f4m_141c53550 {
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint &operator=(const CurvePoint &r) {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator*(float s) const { return CurvePoint(x * s, y * s, z * s); }
    CurvePoint operator+(const CurvePoint &r) const {
        return CurvePoint(x + r.x, y + r.y, z + r.z);
    }
    CurvePoint cross(const CurvePoint &r) const {
        return CurvePoint(y * r.z - z * r.y, z * r.x - x * r.z, x * r.y - y * r.x);
    }
    float squaredLength() const { return x * x + y * y + z * z; }
};

struct CubicPositionKey {
    float time;
    CurvePoint position;
    float tension, continuity, bias;
    CurvePoint incoming, outgoing, quadratic, cubic;
};

extern int DAT_14384ab00;
extern float DAT_145c0b888;

float FUN_141c53550(const CubicPositionKey *keys, unsigned count) {
    float maximum = 0.0f;
    for (unsigned i = 0; i < count - 1; ++i) {
        const CubicPositionKey &key = keys[i];
        CurvePoint velocity, acceleration, normal;
        for (int sample = 0; sample <= DAT_14384ab00; ++sample) {
            float t = sample * DAT_145c0b888;
            velocity = key.outgoing + (key.quadratic * 2.0f + key.cubic * (3.0f * t)) * t;
            acceleration = key.quadratic * 2.0f + key.cubic * (6.0f * t);
            normal = velocity.cross(acceleration);
            float speedSquared = velocity.squaredLength();
            float value = sqrtf(normal.squaredLength()) / speedSquared;
            if (value > maximum)
                maximum = value;
        }
    }
    return maximum;
}
}   // namespace f4m_141c53550

// @f4 0x141c53920
namespace f4m_141c53920 {
class Data_141c53920;
bool FUN_141c2e680(const Data_141c53920* a, const Data_141c53920* b) throw();

class Data_141c53920
{
public:
    bool FUN_141c53920(const Data_141c53920* other) const;

    char pad00[0x10];
    float v[15];        // 0x10
};

bool Data_141c53920::FUN_141c53920(const Data_141c53920* other) const
{
    if (!FUN_141c2e680(this, other))
        return false;
    return v[0] == other->v[0] &&
        v[1] == other->v[1] &&
        v[2] == other->v[2] &&
        v[3] == other->v[3] &&
        v[4] == other->v[4] &&
        v[5] == other->v[5] &&
        v[6] == other->v[6] &&
        v[7] == other->v[7] &&
        v[8] == other->v[8] &&
        v[9] == other->v[9] &&
        v[10] == other->v[10] &&
        v[11] == other->v[11] &&
        v[12] == other->v[12] &&
        v[13] == other->v[13] &&
        v[14] == other->v[14];
}
}   // namespace f4m_141c53920
