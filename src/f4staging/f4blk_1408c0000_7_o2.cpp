// src/f4staging/f4blk_1408c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408c70a0
namespace f4m_1408c70a0 {
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3 operator-(const NiPoint3& a_rhs) const
	{
		NiPoint3 result;
		result.x = x - a_rhs.x;
		result.y = y - a_rhs.y;
		result.z = z - a_rhs.z;
		return result;
	}

	float SqrLength() const { return x * x + y * y + z * z; }
};

class PositionSource
{
public:
	void FUN_1408c85f0(const NiPoint3& a_reference, NiPoint3& a_position);
	float FUN_1408c70a0(const NiPoint3& a_point);
};

float PositionSource::FUN_1408c70a0(const NiPoint3& a_point)
{
	NiPoint3 position;
	FUN_1408c85f0(a_point, position);
	return (position - a_point).SqrLength();
}
}   // namespace f4m_1408c70a0

// @f4 0x1408c71a0
namespace f4m_1408c71a0 {
namespace CombatMathUtilities {
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

static __forceinline float XYDistSq(const NiPoint3& a, const NiPoint3& b) {
    float fX = a.x - b.x;
    float fY = a.y - b.y;
    return fX * fX + fY * fY;
}

// src: PC_PDB_2019 0x1408c71a0
float CalculateXYDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint) {
    float fDX = arPoint.x - arSegment.Start.x;
    float fDY = arPoint.y - arSegment.Start.y;
    float fDot = fDY * arSegment.Vector.y;
    fDot += fDX * arSegment.Vector.x;
    if (!(fDot > 0.0f))
        return XYDistSq(arSegment.Start, arPoint);
    float fLen = arSegment.Vector.x * arSegment.Vector.x + arSegment.Vector.y * arSegment.Vector.y;
    if (fDot >= fLen) {
        NiPoint3 kEnd;
        kEnd.x = arSegment.Start.x + arSegment.Vector.x;
        kEnd.y = arSegment.Start.y + arSegment.Vector.y;
        kEnd.z = arSegment.Start.z + arSegment.Vector.z;
        return XYDistSq(kEnd, arPoint);
    }
    float fResult = (fDX * fDX + fDY * fDY) - (fDot * fDot) / fLen;
    if (fResult > 0.0f)
        return fResult;
    return 0.0f;
}
}
}   // namespace f4m_1408c71a0

// @f4 0x1408c7580
namespace f4m_1408c7580 {
// FUN_1408c7580: ray / plane intersection, writes the ray parameter on a hit.

struct Point3_1408c7580
{
    float x;
    float y;
    float z;

    float Dot(const Point3_1408c7580& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Plane_1408c7580
{
    Point3_1408c7580 normal;
    float d;
};

struct Ray_1408c7580
{
    Point3_1408c7580 origin;
    Point3_1408c7580 dir;

    bool FUN_1408c7580(const Plane_1408c7580* plane, float* t) const;
};
bool Ray_1408c7580::FUN_1408c7580(const Plane_1408c7580* plane, float* t) const
{
    float denom = plane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        *t = -((plane->normal.Dot(origin) - plane->d) / denom);
        return true;
    }
    return false;
}
}   // namespace f4m_1408c7580

// @f4 0x1408c7610
namespace f4m_1408c7610 {
// FUN_1408c7610: ray / plane intersection, accepts hits before the ray end (t < 1).

struct Point3_1408c7610
{
    float x;
    float y;
    float z;

    float Dot(const Point3_1408c7610& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Plane_1408c7610
{
    Point3_1408c7610 normal;
    float d;
};

struct Ray_1408c7610
{
    Point3_1408c7610 origin;
    Point3_1408c7610 dir;

    bool FUN_1408c7610(const Plane_1408c7610* plane, float* t) const;
};
bool Ray_1408c7610::FUN_1408c7610(const Plane_1408c7610* plane, float* t) const
{
    float denom = plane->normal.Dot(dir);
    if ((denom < 0.0f ? -denom : denom) > 0.0f) {
        float hit = -((plane->normal.Dot(origin) - plane->d) / denom);
        if (!(hit >= 1.0f)) {
            *t = hit;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1408c7610
