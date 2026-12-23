// src/f4staging/f4blk_1424c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424c9220
namespace f4m_1424c9220 {
namespace BSRandom {
float Float0To1();
}

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const { return NiPoint3(x - point.x, y - point.y, z - point.z); }
    NiPoint3 operator+(const NiPoint3& point) const { return NiPoint3(x + point.x, y + point.y, z + point.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    NiPoint3& operator+=(const NiPoint3& point)
    {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }
};

class BSNavmeshMath {
public:
    static void RandomPointOnTriangle(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third,
                                      NiPoint3& result);
};

// src: PC_PDB_2019 0x1424c9220
void BSNavmeshMath::RandomPointOnTriangle(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third,
                                         NiPoint3& result)
{
    const NiPoint3 firstEdge = second - first;
    const NiPoint3 secondEdge = third - first;
    float firstWeight = BSRandom::Float0To1();
    float secondWeight = BSRandom::Float0To1();

    if (secondWeight + firstWeight >= 1.0f) {
        firstWeight = 1.0f - firstWeight;
        secondWeight = 1.0f - secondWeight;
    }

    result = first;
    result += firstEdge * firstWeight + secondEdge * secondWeight;
}
}   // namespace f4m_1424c9220

// @f4 0x1424c9680
namespace f4m_1424c9680 {
float FUN_1424c9680(uint64_t arg1, uint64_t arg2, float arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg2 + 0x8);
    const float value2 = *reinterpret_cast<const float*>(arg1 + 0x8);
    if (!(value2 >= (value1 - arg3))) {
        const float value3 = *reinterpret_cast<const float*>(arg2);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value6 = *reinterpret_cast<const float*>(arg1);
        return ((((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6))) + (((value1 - arg3) - value2) * ((value1 - arg3) - value2)));
    }
    if (!(!(value2 > (value1 + arg3)))) {
        const float value3 = *reinterpret_cast<const float*>(arg2);
        const float value4 = *reinterpret_cast<const float*>(arg2 + 0x4);
        const float value5 = *reinterpret_cast<const float*>(arg1 + 0x4);
        const float value6 = *reinterpret_cast<const float*>(arg1);
        return ((((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6))) + (((value1 + arg3) - value2) * ((value1 + arg3) - value2)));
    }
    const float value3 = *reinterpret_cast<const float*>(arg1);
    const float value4 = *reinterpret_cast<const float*>(arg1 + 0x4);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float value6 = *reinterpret_cast<const float*>(arg2);
    return (((value4 - value5) * (value4 - value5)) + ((value3 - value6) * (value3 - value6)));
}
}   // namespace f4m_1424c9680
