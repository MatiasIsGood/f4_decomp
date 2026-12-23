// src/f4staging/f4blk_142970000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1429777b0
namespace f4m_1429777b0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

struct NiBound {
    NiPoint3 center;
    float radius;
};

struct NiPlane {
    NiPoint3 normal;
    float constant;

    float Distance(const NiPoint3& point) const { return normal.Dot(point) - constant; }
};

class BSParabolicCullingProcess {
public:
    bool FUN_1429777b0(const NiBound& bound);

    uint8_t unk000[0x1a8];
    void* unk1A8;
    NiPlane plane;
    NiBound sphere;
};

// src: RTTI
bool BSParabolicCullingProcess::FUN_1429777b0(const NiBound& bound) {
    float sphereDistance = (bound.center - sphere.center).Length();
    float planeDistance = plane.Distance(bound.center);
    if (sphereDistance - bound.radius - sphere.radius < 0.0f) {
        if (planeDistance - bound.radius < 0.0f)
            return true;
        int side = planeDistance < 0.0f ? 2 : (planeDistance > 0.0f ? 1 : 0);
        if (unk1A8 || side == 1)
            return true;
    }
    return false;
}
}   // namespace f4m_1429777b0

// @f4 0x142977af0
namespace f4m_142977af0 {
// Classifies a value: 0 for zero, 1 for positive, 2 for negative.
int FUN_142977af0(float value)
{
    if (value < 0.0f)
        return 2;
    return value > 0.0f ? 1 : 0;
}
}   // namespace f4m_142977af0
