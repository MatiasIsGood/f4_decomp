// src/f4staging/f4blk_140990000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140990060
namespace f4m_140990060 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A line segment: start, direction (end - start) and the direction's squared length.
struct SegmentShape
{
	NiPoint3 m_start;
	NiPoint3 m_direction;
	float m_lengthSquared;

	SegmentShape(const NiPoint3& a_start, const NiPoint3& a_end)
	{
		m_direction = a_end - a_start;
		m_lengthSquared = m_direction.SqrLength();
		m_start = a_start;
	}
};

extern bool DAT_145a5cfb8;

// A shape header: kind, a flag from a global setting.
struct ShapeHeader
{
	unsigned short m_kind;
	bool m_flag;
	bool m_unk03;

	ShapeHeader() : m_kind(0), m_flag(DAT_145a5cfb8), m_unk03(false) {}
};

// A capsule built on the stack: the header, the segment and the radius.
struct CapsuleShape : ShapeHeader
{
	SegmentShape m_segment;
	float m_radius;

	CapsuleShape(const NiPoint3& a_start, const NiPoint3& a_end, float a_radius) :
		m_segment(a_start, a_end), m_radius(a_radius)
	{
	}
};

float FUN_1408c5f50(const NiPoint3* a_point, const SegmentShape* a_segment);

// The capsule given as input: start at +8, radius at +0x14, the vector to the end at +0x18.
struct CapsuleInput
{
	void* m_unk00;
	NiPoint3 m_start;
	float m_radius;
	NiPoint3 m_toEnd;
};

// A sphere: centre at +4, radius at +0x20.
struct SphereShape
{
	int m_unk00;
	NiPoint3 m_centre;
	float m_unk10;
	float m_unk14;
	float m_unk18;
	float m_unk1C;
	float m_radius;

	float FUN_140990060(const CapsuleInput* a_capsule);
};

// The distance between the surfaces of this sphere and a capsule; 0 when they touch or overlap.
float SphereShape::FUN_140990060(const CapsuleInput* a_capsule)
{
	float capsuleRadius = a_capsule->m_radius;
	NiPoint3 start = a_capsule->m_start;
	CapsuleShape capsule(start, start + a_capsule->m_toEnd, capsuleRadius);
	float distanceSquared = FUN_1408c5f50(&m_centre, &capsule.m_segment);
	float radius = capsuleRadius + m_radius;
	if (distanceSquared <= radius * radius)
		return 0.0f;
	return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990060

// @f4 0x140990190
namespace f4m_140990190 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float FUN_140990190(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990190

// @f4 0x1409901d0
namespace f4m_1409901d0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float FUN_1409901d0(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1409901d0

// @f4 0x140990400
namespace f4m_140990400 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_140990400(const void* shape, PointShape* other)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_140990400

// @f4 0x140990430
namespace f4m_140990430 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float FUN_140990430(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990430

// @f4 0x1409907b0
namespace f4m_1409907b0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float FUN_1408c5e00(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x1409907b0
float CalculateDistanceDispatcher3<Point, SweptShape<Sphere> >::CalculateDistance(
    const Point& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape2.baseShape, arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = FUN_1408c5e00(capsule.axis, arShape1.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace f4m_1409907b0

// @f4 0x140990890
namespace f4m_140990890 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_140990890(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6df0(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_140990890

// @f4 0x1409908c0
namespace f4m_1409908c0 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_1409908c0(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6f50(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_1409908c0

// @f4 0x1409908f0
namespace f4m_1409908f0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float FUN_1409908f0(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_1409908f0

// @f4 0x140990930
namespace f4m_140990930 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float FUN_140990930(PointShape* other, const void* shape)
{
    float distanceSquared = FUN_1408c6a40(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace f4m_140990930

// @f4 0x140990a50
namespace f4m_140990a50 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6df0(const void* bound, const float* point);

float FUN_140990a50(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6df0(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_140990a50

// @f4 0x140990a90
namespace f4m_140990a90 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6f50(const void* bound, const float* point);

float FUN_140990a90(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6f50(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_140990a90

// @f4 0x140990ad0
namespace f4m_140990ad0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c5e00(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float FUN_140990ad0(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = FUN_1408c5e00(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace f4m_140990ad0

// @f4 0x140990b30
namespace f4m_140990b30 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float FUN_1408c6a40(const void* bound, const float* point);

float FUN_140990b30(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = FUN_1408c6a40(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace f4m_140990b30
