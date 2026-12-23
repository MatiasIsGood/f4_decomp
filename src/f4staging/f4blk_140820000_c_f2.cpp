// src/f4staging/f4blk_140820000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14082ca70
namespace f4m_14082ca70 {
extern "C" float expf(float);

struct NiPoint2 {
    float x, y;
    NiPoint2 operator+(const NiPoint2& rhs) const {
        NiPoint2 p = *this;
        p.x += rhs.x;
        p.y += rhs.y;
        return p;
    }
    NiPoint2 operator-(const NiPoint2& rhs) const {
        NiPoint2 p = *this;
        p.x -= rhs.x;
        p.y -= rhs.y;
        return p;
    }
    NiPoint2 operator*(float scale) const {
        NiPoint2 p = *this;
        p.x *= scale;
        p.y *= scale;
        return p;
    }
};
struct DampedSpring2D {
    NiPoint2 position, velocity;
    float stiffness;
    void Update(float elapsed, const NiPoint2& target);
};

// src: reasoned from the critically damped spring solution
void DampedSpring2D::Update(float elapsed, const NiPoint2& target) {
    const float omega = sqrtf(stiffness);
    const NiPoint2 delta = position - target;
    const float decay = expf(-(omega * elapsed));
    NiPoint2 offset = (delta + (velocity + delta * omega) * elapsed) * decay;
    velocity = (velocity - (velocity * omega + delta * stiffness) * elapsed) * decay;
    position = target + offset;
}
}   // namespace f4m_14082ca70
