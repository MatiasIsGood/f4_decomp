// src/f4staging/f4blk_1408c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cstdint>

// @f4 0x1408c51a0
namespace f4m_1408c51a0 {
void FUN_1408c7c10(void* self, void* arg, float* a, float* b);
void QueryPair_1408c51a0(void* self, void* arg) { float a = 0.0f; float b = 0.0f; FUN_1408c7c10(self, arg, &a, &b); }
}   // namespace f4m_1408c51a0

// @f4 0x1408c5320
namespace f4m_1408c5320 {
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

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool FUN_1408c5320(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return FUN_1408c5e00(capsule->segment, other->point) <= radius * radius;
}
}   // namespace f4m_1408c5320

// @f4 0x1408c5360
namespace f4m_1408c5360 {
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

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool FUN_1408c5360(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return FUN_1408c5e00(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace f4m_1408c5360

// @f4 0x1408c53a0
namespace f4m_1408c53a0 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float FUN_1408c5f50(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1408c53a0(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return FUN_1408c5f50(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace f4m_1408c53a0

// @f4 0x1408c53e0
namespace f4m_1408c53e0 {
struct Object;
struct Arg1;
struct Localm38;

struct Object
{
	char pad00[0x8];
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
};

struct Member4_Arg1
{
	char data[0x1c];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
	float f20;
};

struct Localm38
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	char pad28[0x8];
};

float FUN_1408c61b0(void*, void*);

unsigned char FUN_1408c53e0(Object* apThis, Arg1* apArg1)
{
	Localm38 kLocalm38;
	float v0 = apThis->fc;
	kLocalm38.f0 = apThis->f8;
	float v1 = apThis->f10;
	kLocalm38.f4 = v0;
	float v2 = apThis->f14;
	kLocalm38.f8 = v1;
	float v3 = apThis->f18;
	kLocalm38.fc = v2;
	float v4 = apThis->f1c;
	kLocalm38.f10 = v3;
	float v5 = apThis->f20;
	kLocalm38.f14 = v4;
	float v6 = apThis->f28;
	kLocalm38.f18 = v5;
	float v7 = apThis->f2c;
	kLocalm38.f1c = v6;
	float v8 = apThis->f30;
	kLocalm38.f20 = v7;
	kLocalm38.f24 = v8;
	float r0 = FUN_1408c61b0(&kLocalm38, &apArg1->k4);
	return ((apThis->f24 + apArg1->f20) * (apThis->f24 + apArg1->f20)) >= r0;
}
}   // namespace f4m_1408c53e0

// @f4 0x1408c5490
namespace f4m_1408c5490 {
// src: PC_PDB_2019 (NiPoint3, reduced)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator-(const NiPoint3& arPt) const { return NiPoint3(x - arPt.x, y - arPt.y, z - arPt.z); }
    float Dot(const NiPoint3& arPt) const { return x * arPt.x + y * arPt.y + z * arPt.z; }
    float SqrLength() const { return x * x + y * y + z * z; }

    float x;
    float y;
    float z;
};

namespace CombatMathUtilities
{
    // src: PC_PDB_2019 (CombatMathUtilities::ShapeT<T>, reduced)
    template <class T>
    class ShapeT
    {
    public:
        int iType;   // 00
    };

    // src: PC_PDB_2019 (CombatMathUtilities::LineSegment, reduced)
    class LineSegment
    {
    public:
        NiPoint3 Start;       // 00
        NiPoint3 Direction;   // 0c
        float fLength;        // 18
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Cone)
    class Cone : public ShapeT<Cone>
    {
    public:
        LineSegment Segment;   // 04
        float fRadius1;        // 20
        float fRadius2;        // 24
    };

    // src: PC_PDB_2019 (CombatMathUtilities::Point)
    class Point : public ShapeT<Point>
    {
    public:
        NiPoint3 m_Point;   // 04
    };

    bool CheckIntersection(const Cone& arCone, const Point& arPoint);
}

// src: PC_PDB_2019 0x1408c5490
bool CombatMathUtilities::CheckIntersection(const Cone& arCone, const Point& arPoint)
{
    bool bResult = false;
    NiPoint3 offset = arPoint.m_Point - arCone.Segment.Start;
    float fDist = offset.Dot(arCone.Segment.Direction);
    if (fDist >= 0.0f && !(fDist > arCone.Segment.fLength))
    {
        float fProj = fDist / arCone.Segment.fLength;
        float fRadius = (arCone.fRadius2 - arCone.fRadius1) * fProj + arCone.fRadius1;
        float fDistSq = offset.SqrLength() - fProj * fDist;
        if (fDistSq <= fRadius * fRadius)
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1408c5490

// @f4 0x1408c5550
namespace f4m_1408c5550 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6a40(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1408c5550(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6a40(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1408c5550

// @f4 0x1408c55c0
namespace f4m_1408c55c0 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6df0(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1408c55c0(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return FUN_1408c6df0(shape, sphere->center) <= radius * radius;
}
}   // namespace f4m_1408c55c0

// @f4 0x1408c5650
namespace f4m_1408c5650 {
class NiMatrix3 {
public:
    float entry[3][4];
    NiPoint3 operator*(const NiPoint3& pt) const {
        NiPoint3 kRes;
        kRes.x = entry[0][0] * pt.x + entry[0][1] * pt.y;
        kRes.x += entry[0][2] * pt.z;
        kRes.y = entry[1][0] * pt.x + entry[1][1] * pt.y;
        kRes.y += entry[1][2] * pt.z;
        kRes.z = entry[2][0] * pt.x + entry[2][1] * pt.y;
        kRes.z += entry[2][2] * pt.z;
        return kRes;
    }
};
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 kRes;
    kRes.x = a.x - b.x;
    kRes.y = a.y - b.y;
    kRes.z = a.z - b.z;
    return kRes;
}

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 kRes;
    kRes.x = a.x + b.x;
    kRes.y = a.y + b.y;
    kRes.z = a.z + b.z;
    return kRes;
}
inline NiPoint3 operator*(const NiPoint3& a, float f) {
    NiPoint3 kRes;
    kRes.x = a.x * f;
    kRes.y = a.y * f;
    kRes.z = a.z * f;
    return kRes;
}
inline NiPoint3& operator-=(NiPoint3& a, const NiPoint3& b) {
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    return a;
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
    char pad[4];
};

class Box : public ShapeT<Box> {
public:
    char pad2[12];
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 m_Point;
};

// src: PC_PDB_2019 0x1408c5650
bool CheckIntersection(const Box& arBox, const Point& arPoint) {
    float fX = arPoint.m_Point.x - arBox.Center.x;
    float fY = arPoint.m_Point.y - arBox.Center.y;
    float fZ = arPoint.m_Point.z - arBox.Center.z;
    float fLX = arBox.Orientation.entry[0][0] * fX + arBox.Orientation.entry[0][1] * fY;
    fLX += arBox.Orientation.entry[0][2] * fZ;
    float fLY = arBox.Orientation.entry[1][0] * fX;
    fLY += arBox.Orientation.entry[1][1] * fY;
    fLY += arBox.Orientation.entry[1][2] * fZ;
    float fLZ = arBox.Orientation.entry[2][0] * fX;
    fLZ += arBox.Orientation.entry[2][1] * fY;
    fLZ += arBox.Orientation.entry[2][2] * fZ;
    if (!(fLX >= -arBox.HalfExtents.x) || fLX > arBox.HalfExtents.x)
        return false;
    if (!(fLY >= -arBox.HalfExtents.y) || fLY > arBox.HalfExtents.y)
        return false;
    if (!(fLZ >= -arBox.HalfExtents.z) || fLZ > arBox.HalfExtents.z)
        return false;
    return true;
}
}
}   // namespace f4m_1408c5650

// @f4 0x1408c5730
namespace f4m_1408c5730 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float FUN_1408c6f50(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool FUN_1408c5730(const void* shape, SphereShape* sphere)
{
    float distanceSquared = FUN_1408c6f50(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace f4m_1408c5730

// @f4 0x1408c5e00
namespace f4m_1408c5e00 {
// 0x1408c5e00

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 r; r.x = x - rhs.x; r.y = y - rhs.y; r.z = z - rhs.z; return r;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    float Dot(const NiPoint3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

struct LineSegment {
    NiPoint3 start;
    NiPoint3 delta;
    float lenSq;
};

extern "C" float FUN_1408c5e00(const LineSegment& seg, const NiPoint3& pt) {
    NiPoint3 diff = pt - seg.start;
    float dot = seg.delta.Dot(diff);
    if (!(dot > 0.0f)) {
        return (seg.start - pt).SqrLength();
    }
    if (dot >= seg.lenSq) {
        return ((seg.start + seg.delta) - pt).SqrLength();
    }
    float distSq = diff.SqrLength() - (dot * dot) / seg.lenSq;
    if (!(distSq > 0.0f)) return 0.0f;
    return distSq;
}
}   // namespace f4m_1408c5e00
