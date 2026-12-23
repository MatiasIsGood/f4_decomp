// src/f4staging/f4blk_1424c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424c7180
namespace f4m_1424c7180 {
struct NavPoint2 {
    float x, y;

    NavPoint2& operator-=(const NavPoint2& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    NavPoint2 operator-(const NavPoint2& other) const {
        NavPoint2 copy = *this;
        copy -= other;
        return copy;
    }

    NavPoint2& operator+=(const NavPoint2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    NavPoint2 operator*(float factor) const {
        NavPoint2 scaled = *this;
        scaled.x *= factor;
        scaled.y *= factor;
        return scaled;
    }

    float lengthSquared() const {
        return x * x + y * y;
    }
};

static inline float twiceArea(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

void FUN_1424c7180(const NavPoint2& a, const NavPoint2& b, const NavPoint2& c, const NavPoint2& d, NavPoint2& result)
{
    float sideB = twiceArea(b, c, d);
    float sideA = twiceArea(a, c, d);
    float sideC = twiceArea(c, a, b);
    float sideD = sideC + sideA - sideB;
    float fraction = sideC / (sideC - sideD);
    NavPoint2 intersection(c);
    NavPoint2 delta(d);
    delta -= c;
    intersection += delta * fraction;
    if (sideA * sideB > 0.0f) {
        if (!((intersection - a).lengthSquared() >= (intersection - b).lengthSquared()))
            result = a;
        else
            result = b;
    } else {
        result = intersection;
    }
}
}   // namespace f4m_1424c7180

// @f4 0x1424c7fb0
namespace f4m_1424c7fb0 {

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
};

class BSNavmeshMath
{
public:
    static bool CheckSegmentsOverlap(NiPoint3 const& arSegment1Start, NiPoint3 const& arSegment1End,
                                     NiPoint3 const& arSegment2Start, NiPoint3 const& arSegment2End,
                                     float& arfOverlapStart, float& arfOverlapEnd);
};

// src: PC_PDB_2019 0x1424c7fb0
bool BSNavmeshMath::CheckSegmentsOverlap(NiPoint3 const& arSegment1Start, NiPoint3 const& arSegment1End,
                                         NiPoint3 const& arSegment2Start, NiPoint3 const& arSegment2End,
                                         float& arfOverlapStart, float& arfOverlapEnd)
{
    const NiPoint3 kSegment1 = arSegment1End - arSegment1Start;
    const float fLengthSquared = kSegment1.SqrLength();
    const float fStart = (arSegment2Start - arSegment1Start).Dot(kSegment1);
    if (fStart >= fLengthSquared)
        return false;

    const float fEnd = (arSegment2End - arSegment1Start).Dot(kSegment1);
    if (fEnd > 0.0f)
    {
        const float fInvLengthSquared = 1.0f / fLengthSquared;
        const float fOverlapStart = fInvLengthSquared * fStart;
        arfOverlapStart = fOverlapStart > 0.0f ? fOverlapStart : 0.0f;
        float fOverlapEnd = fInvLengthSquared * fEnd;
        if (fOverlapEnd >= 1.0f)
            fOverlapEnd = 1.0f;
        arfOverlapEnd = fOverlapEnd;
        return true;
    }
    return false;
}
}   // namespace f4m_1424c7fb0
