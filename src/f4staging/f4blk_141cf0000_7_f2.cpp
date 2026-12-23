// src/f4staging/f4blk_141cf0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141cf7ed0
namespace f4m_141cf7ed0 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    float Length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};

struct BezierSample {
    NiPoint3 point;
    float length;
};

struct SampleArray {
    BezierSample* data;
    uint32_t capacity;
    uint32_t size;

    uint32_t FUN_141cf8a00();
};

class BSBezierCurve {
public:
    uint8_t pointsArray[0x18];
    SampleArray samples;

    void AddSamplePoint(const NiPoint3& arPoint);
};

// src: PC_PDB_2019 0x141cf7ed0
void BSBezierCurve::AddSamplePoint(const NiPoint3& arPoint)
{
    uint32_t index = samples.FUN_141cf8a00();
    samples.data[index].point = arPoint;
    samples.data[index].length = (index > 0) ? ((arPoint - samples.data[index - 1].point).Length() + samples.data[index - 1].length) : 0.0f;
}
}   // namespace f4m_141cf7ed0
