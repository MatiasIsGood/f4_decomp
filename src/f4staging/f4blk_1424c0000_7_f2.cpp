// src/f4staging/f4blk_1424c0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424c70c0
namespace f4m_1424c70c0 {
bool FUN_1424c70c0(float *argument1,float *argument2,float *argument3,float *argument4)
{
  return ((*argument3 - *argument1) * (argument4[1] - argument1[1]) -
         (*argument4 - *argument1) * (argument3[1] - argument1[1])) *
         ((*argument3 - *argument2) * (argument4[1] - argument2[1]) -
         (*argument4 - *argument2) * (argument3[1] - argument2[1])) <= 0.0;
}
}   // namespace f4m_1424c70c0

// @f4 0x1424c7390
namespace f4m_1424c7390 {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }

    float x;
    float y;
    float z;
};

class BSNavmeshMath {
public:
    static bool LineToLineSegment2DIntersection(const NiPoint3& lineStart, const NiPoint3& lineEnd,
                                                const NiPoint3& segmentStart, const NiPoint3& segmentEnd,
                                                NiPoint3* intersection);
};

// src: PC_PDB_2019 0x1424c7390
bool BSNavmeshMath::LineToLineSegment2DIntersection(const NiPoint3& lineStart, const NiPoint3& lineEnd,
                                                    const NiPoint3& segmentStart, const NiPoint3& segmentEnd,
                                                    NiPoint3* intersection)
{
    const NiPoint3 line = lineEnd - lineStart;
    const NiPoint3 segment = segmentEnd - segmentStart;
    const float determinant = line.x * segment.y - line.y * segment.x;
    if (determinant == 0.0f)
        return false;

    const NiPoint3 offset = segmentStart - lineStart;
    const float inverseDeterminant = 1.0f / determinant;
    const float segmentT = (offset.x * line.y - offset.y * line.x) * inverseDeterminant;
    if (segmentT >= 0.0f && segmentT <= 1.0f) {
        const float lineT = (offset.x * segment.y - offset.y * segment.x) * inverseDeterminant;
        if (intersection) {
            const NiPoint3 point = line * lineT + lineStart;
            intersection->z = point.z;
            intersection->x = point.x;
            intersection->y = point.y;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1424c7390

// @f4 0x1424c75f0
namespace f4m_1424c75f0 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator-=(const NiPoint3& p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 v(x - other.x, y - other.y, z - other.z);
        return v;
    }
};
class BSNavmeshMath
{
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2,
        const NiPoint3& arLine1, const NiPoint3& arLine2, float& arfReturnParameter);
};

// src: PC_PDB_2019 0x1424c75f0
bool BSNavmeshMath::LineSegmentToLine2DIntersection(const NiPoint3& arSegment1, const NiPoint3& arSegment2,
    const NiPoint3& arLine1, const NiPoint3& arLine2, float& arfReturnParameter)
{
    const NiPoint3 line = arLine2 - arLine1;
    NiPoint3 segment = arSegment2;
    segment -= arSegment1;
    const float denominator = line.x * segment.y - line.y * segment.x;
    if (denominator != 0.0f) {
        const NiPoint3 origin = arSegment1 - arLine1;
        arfReturnParameter = (origin.x * line.y - origin.y * line.x) / denominator;
        if (arfReturnParameter >= 0.0f && arfReturnParameter <= 1.0f)
            return true;
    }
    return false;
}
}   // namespace f4m_1424c75f0

// @f4 0x1424c77c0
namespace f4m_1424c77c0 {
struct Point{float x,y,z;Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& b){x=b.x;y=b.y;z=b.z;return *this;}Point operator-(const Point& b)const{Point p(x-b.x,y-b.y,z-b.z);return p;}Point operator+(const Point& b)const{Point p(x+b.x,y+b.y,z+b.z);return p;}Point operator*(float t)const{Point p(x*t,y*t,z*t);return p;}};
bool FUN_1424c77c0(const Point& a,const Point& b,const Point& start,const Point& end,Point& output){
 float fa1=(a.x-end.x)*(b.y-end.y)-(a.y-end.y)*(b.x-end.x);
 float fa2=(a.x-start.x)*(b.y-start.y)-(a.y-start.y)*(b.x-start.x);
 float fa3=(start.x-a.x)*(end.y-a.y)-(start.y-a.y)*(end.x-a.x);
 float fa4=(start.x-b.x)*(end.y-b.y)-(start.y-b.y)*(end.x-b.x);
 if(fa1*fa2<=0&&fa3*fa4<=0&&fa1!=0&&fa4!=0){float t=fa3/(fa3-fa4);output=(b-a)*t+a;return true;}return false;
}
}   // namespace f4m_1424c77c0

// @f4 0x1424c7980
namespace f4m_1424c7980 {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3(const NavPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NavPoint3 operator-(const NavPoint3& q) const { return NavPoint3(x - q.x, y - q.y, z - q.z); }
    NavPoint3& operator+=(const NavPoint3& q) {
        x += q.x;
        y += q.y;
        z += q.z;
        return *this;
    }
    NavPoint3 operator*(float q) const { return NavPoint3(x * q, y * q, z * q); }
    float lengthSquared() const { return x * x + y * y + z * z; }
};

static inline float signedArea2D(const NavPoint3& origin, const NavPoint3& a, const NavPoint3& b) {
    return (a.x - origin.x) * (b.y - origin.y) - (a.y - origin.y) * (b.x - origin.x);
}

// src: reasoned from the planar signed areas and interpolation along the 3D segment.
void IntersectNavSegmentWithLine2D(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                   const NavPoint3& d, NavPoint3& result) {
    if (a.x == b.x && a.y == b.y && a.z == b.z) {
        result = a;
        return;
    }
    float sideB = signedArea2D(b, c, d);
    float sideA = signedArea2D(a, c, d);
    float fraction = sideA / (sideA - sideB);
    NavPoint3 hit(a);
    hit += (b - a) * fraction;
    if (sideA * sideB > 0.0f) {
        float distanceA = (hit - a).lengthSquared();
        float distanceB = (hit - b).lengthSquared();
        if (!(distanceA >= distanceB))
            result = a;
        else
            result = b;
    } else {
        result = hit;
    }
}
}   // namespace f4m_1424c7980

// @f4 0x1424c7ba0
namespace f4m_1424c7ba0 {
struct NavPoint3 {
    float x, y, z;
    NavPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NavPoint3& operator=(const NavPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }

    NavPoint3 operator-(const NavPoint3& rhs) const {
        return NavPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NavPoint3 operator+(const NavPoint3& rhs) const {
        return NavPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NavPoint3 operator*(float scale) const {
        return NavPoint3(x * scale, y * scale, z * scale);
    }

    float Dot(const NavPoint3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// src: reasoned from the closest-point equations and clamped segment parameters
void ClosestPointsOnNavSegments(const NavPoint3& a, const NavPoint3& b, const NavPoint3& c,
                             const NavPoint3& d, float& s, NavPoint3& firstPoint, float& t, NavPoint3& secondPoint)
{
    NavPoint3 u = b - a;
    NavPoint3 v = d - c;
    NavPoint3 w = a - c;
    float uu = u.Dot(u);
    float uv = u.Dot(v);
    float vv = v.Dot(v);
    float uw = u.Dot(w);
    float vw = v.Dot(w);
    float determinant = uu * vv - uv * uv;
    if (determinant < 0.001f) {
        s = 0.0f;
        t = uv > vv ? uw / uv : vw / vv;
    } else {
        float inverse = 1.0f / determinant;
        s = (uv * vw - vv * uw) * inverse;
        t = (uu * vw - uv * uw) * inverse;
    }
    if (s > 1.0f) s = 1.0f;
    else if (s < 0.0f) s = 0.0f;
    if (t > 1.0f) t = 1.0f;
    else if (t < 0.0f) t = 0.0f;
    firstPoint = a + u * s;
    secondPoint = c + v * t;
}
}   // namespace f4m_1424c7ba0

// @f4 0x1424c7ee0
namespace f4m_1424c7ee0 {
class BSNavmeshMath
{
public:
    static bool CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                     const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End);
};

// src: PC_PDB_2019 0x1424c7ee0
bool BSNavmeshMath::CheckSegmentsOverlap(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End,
                                         const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End)
{
    const NiPoint3 direction = {arSegment1End.x - arSegment1Start.x, arSegment1End.y - arSegment1Start.y,
                                arSegment1End.z - arSegment1Start.z};
    const NiPoint3 start = {arSegment2Start.x - arSegment1Start.x, arSegment2Start.y - arSegment1Start.y,
                            arSegment2Start.z - arSegment1Start.z};
    const float startProjection = start.x * direction.x + start.y * direction.y + start.z * direction.z;
    const float lengthSquared = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;

    // Q14: Accumulate the overlap result rather than returning from each comparison.
    bool overlap = false;
    if (startProjection < lengthSquared)
    {
        const NiPoint3 end = {arSegment2End.x - arSegment1Start.x, arSegment2End.y - arSegment1Start.y,
                              arSegment2End.z - arSegment1Start.z};
        overlap = end.x * direction.x + end.y * direction.y + end.z * direction.z > 0.0f;
    }
    return overlap;
}
}   // namespace f4m_1424c7ee0
