// src/f4staging/f4blk_1404a0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1404a68a0
namespace f4m_1404a68a0 {
extern "C" float expf(float);

namespace BSSpring {
template<class T>
class SpringState {
    T Position, Velocity;
    float fSpringConstant;
public:
    void Simulate(float afTimeDeltaSec, const T& arTarget);
};
}

template<>
// src: PC_PDB_2019 0x1404a68a0
void BSSpring::SpringState<float>::Simulate(float afTimeDeltaSec, const float& arTarget)
{
    const float delta = Position - arTarget;
    const float omega = sqrtf(fSpringConstant);
    const float decay = expf(-(omega * afTimeDeltaSec));
    const float offset = (delta + (Velocity + omega * delta) * afTimeDeltaSec) * decay;
    Velocity = (Velocity - (Velocity * omega + fSpringConstant * delta) * afTimeDeltaSec) * decay;
    Position = arTarget + offset;
}
}   // namespace f4m_1404a68a0

// @f4 0x1404a6960
namespace f4m_1404a6960 {
extern "C" float expf(float);

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 p = *this;
        p.x -= rhs.x;
        p.y -= rhs.y;
        p.z -= rhs.z;
        return p;
    }
    NiPoint3 operator*(float scale) const {
        NiPoint3 p = *this;
        p.x *= scale;
        p.y *= scale;
        p.z *= scale;
        return p;
    }
};
namespace BSSpring {
template<class T> class SpringState {
public:
    T Position, Velocity;
    float fSpringConstant;
    void Simulate(float afTimeDeltaSec, const T& arTarget);
};

template<>
// src: PC_PDB_2019 0x1404a6960
void SpringState<NiPoint3>::Simulate(float afTimeDeltaSec, const NiPoint3& arTarget) {
    const float omega = sqrtf(fSpringConstant);
    const NiPoint3 delta(Position.x - arTarget.x, Position.y - arTarget.y, Position.z - arTarget.z);
    const float decay = expf(-(omega * afTimeDeltaSec));
    const NiPoint3 offset = (delta + (Velocity + delta * omega) * afTimeDeltaSec) * decay;
    Velocity = (Velocity - (Velocity * omega + delta * fSpringConstant) * afTimeDeltaSec) * decay;
    Position = arTarget + offset;
}
}
}   // namespace f4m_1404a6960
