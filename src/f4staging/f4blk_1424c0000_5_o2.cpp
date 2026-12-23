// src/f4staging/f4blk_1424c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424c5010
namespace f4m_1424c5010 {
struct Vec2
{
    float x;
    float y;

    Vec2() {}
    Vec2(float ax, float ay) : x(ax), y(ay) {}
};

inline Vec2 Sub(Vec2 a, const Vec2& b)
{
    Vec2 d;
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    return d;
}

// Counter-clockwise perpendicular.
inline Vec2 Perp(const Vec2& a)
{
    return Vec2(-a.y, a.x);
}

inline float Dot(const Vec2& a, const Vec2& b)
{
    return a.x * b.x + a.y * b.y;
}

// True when r lies strictly to the left of the directed line p -> q.
inline bool IsLeft(const Vec2& p, const Vec2& q, const Vec2& r)
{
    Vec2 n = Perp(Sub(q, p));
    return Dot(n, Sub(r, p)) > 0.0f;
}

// Orientation test on copies of the three points.
bool FUN_1424c5010(const Vec2& p, const Vec2& q, const Vec2& r)
{
    return IsLeft(Vec2(p.x, p.y), Vec2(q.x, q.y), Vec2(r.x, r.y));
}
}   // namespace f4m_1424c5010

// @f4 0x1424c50a0
namespace f4m_1424c50a0 {
class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2 operator-(const NiPoint2& other) const
    {
        NiPoint2 difference = *this;
        difference.x -= other.x;
        difference.y -= other.y;
        return difference;
    }

    float Dot(const NiPoint2& other) const
    {
        return x * other.x + y * other.y;
    }
};

class BSNavmeshMath
{
public:
    static bool IsPointLeft(const NiPoint2& start, const NiPoint2& end, const NiPoint2& point);
};

// src: PC_PDB_2019 0x1424c50a0
bool BSNavmeshMath::IsPointLeft(const NiPoint2& start, const NiPoint2& end, const NiPoint2& point)
{
    const NiPoint2 edge = end - start;
    const NiPoint2 normal = {-edge.y, edge.x};
    const NiPoint2 offset = point - start;
    return offset.Dot(normal) > 0.0f;
}
}   // namespace f4m_1424c50a0

// @f4 0x1424c5470
namespace f4m_1424c5470 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        z -= other.z;
        y -= other.y;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSNavmeshMath {
public:
    static void ProjectPointOntoSegment(const NiPoint3& point, const NiPoint3& start,
                                       const NiPoint3& end, NiPoint3& result);
};

// src: PC_PDB_2019 0x1424c5470
void BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& point, const NiPoint3& start,
                                          const NiPoint3& end, NiPoint3& result)
{
    NiPoint3 edge = end - start;
    NiPoint3 offset = point;
    offset -= start;
    const float projection = offset.Dot(edge);
    if (!(projection > 0.0f)) {
        result = start;
        return;
    }

    const float lengthSquared = edge.y * edge.y + edge.x * edge.x + edge.z * edge.z;
    if (projection >= lengthSquared) {
        result = end;
        return;
    }

    edge *= projection / lengthSquared;
    edge += start;
    result.x = edge.x;
    result.y = edge.y;
    result.z = edge.z;
}
}   // namespace f4m_1424c5470
