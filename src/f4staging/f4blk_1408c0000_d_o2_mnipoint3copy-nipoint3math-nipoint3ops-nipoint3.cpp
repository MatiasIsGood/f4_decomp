// src/f4staging/f4blk_1408c0000_d_o2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include <string.h>
#include <algorithm>

// @f4 0x1408cd290
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408cd290 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern uint32_t DAT_145a5cfb0, DAT_145a5cfb4, DAT_145a5cfb8, DAT_145a5cfbc, DAT_145a5cfc0;
extern uint32_t DAT_145a5cfc4, DAT_145a5cfc8, DAT_145a5cfd0, DAT_145a5cfd8, DAT_145a5cfdc;
extern uint32_t DAT_145a5cfe0, DAT_145a5cfe4, DAT_145a5cfe8;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMax);
float Float0To1();
float Float(float afMin, float afMax);
}

namespace CombatMathUtilities {

class Shape {
public:
  // The shape header contains a one-byte type followed by a signed flag byte.
  // Type and the separate initialization paths are inferred from the compiled code.
  struct Type {
    uint8_t value;
    Type() {}
    Type(uint8_t v) : value(v) {}
  };
  explicit Shape(uint32_t aeType) : usShapeID(0), ucType(static_cast<uint8_t>(aeType)), ucFlags(0) {}
  Shape(uint32_t aeType, char flags) : usShapeID(0), ucFlags(flags) {
    ucType.value = static_cast<uint8_t>(aeType);
  }
  explicit Shape(Type type) : ucType(type), ucFlags(0) {
    // Q14: clear the two bytes of the shape ID independently of the flag byte.
    // An ordinary zero assignment lets MSVC 2012 fold away the subsequent flag mask.
    // This spelling preserves the mask and the byte-wide clear. Original spelling unknown.
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&usShapeID);
    std::fill(bytes, bytes + sizeof(usShapeID), 0);
  }
  void SetSwept(bool abSwept) {
    if (abSwept)
      ucFlags |= 2;
    else
      ucFlags &= ~2;
  }
  uint16_t usShapeID;
  Type ucType;
  char ucFlags;
};

class LineSegment {
public:
  static float SquaredLength(const NiPoint3& v) { const NiPoint3 d(v); return d.y*d.y + d.x*d.x + d.z*d.z; }
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : kStart(arStart), kDirection(arEnd - arStart), fLengthSquared(SquaredLength(kDirection)) {}
  static LineSegment FromEndpoints(const NiPoint3& start, const NiPoint3& end) {
    const NiPoint3 dir = end - start;
    LineSegment seg;
    seg.kStart = start;
    seg.kDirection = dir;
    seg.fLengthSquared = dir.Dot(dir);
    return seg;
  }
  LineSegment() {}
  NiPoint3 kStart;
  NiPoint3 kDirection;
  float fLengthSquared;
};

class Point : public Shape {
public:
  explicit Point(const NiPoint3 &arPoint) : Shape(DAT_145a5cfb0), kPoint(arPoint) {}
  NiPoint3 kPoint;
};

class Sphere : public Shape {
public:
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(DAT_145a5cfb4), kCenter(arCenter), fRadius(afRadius) {}
  NiPoint3 kCenter;
  float fRadius;
};

class Capsule : public Shape {
public:
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(DAT_145a5cfb8), kSegment(arStart, arEnd), fRadius(afRadius) {}
  Capsule(const LineSegment &arSegment, float afRadius) : Shape(DAT_145a5cfb8), kSegment(arSegment), fRadius(afRadius) {}
  LineSegment kSegment;
  float fRadius;
};

class Cone : public Shape {
public:
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afStartRadius, float afEndRadius)
      : Shape(DAT_145a5cfc0), kSegment(arStart, arEnd), fStartRadius(afStartRadius), fEndRadius(afEndRadius) {}
  Cone(const LineSegment &arSegment, float afStartRadius, float afEndRadius) : Shape(DAT_145a5cfc0), kSegment(arSegment), fStartRadius(afStartRadius), fEndRadius(afEndRadius) {}
  LineSegment kSegment;
  float fStartRadius;
  float fEndRadius;
};

// A swept cylinder reads the segment start at +4, the direction at +16 and the radius at +32.
// The non-swept shape is a cone with the same radius at both ends.
class Cylinder : public Cone {
public:
  Cylinder(const LineSegment& s, float r) : Cone(s, r, r) {}
  Cylinder(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Cone(arStart, arEnd, afRadius, afRadius) {}
};

class AABB : public Shape {
public:
  AABB(const NiPoint3 &arMin, const NiPoint3 &arMax) : Shape(DAT_145a5cfc8), kMin(arMin), kMax(arMax) {}
  NiPoint3 kMin;
  NiPoint3 kMax;
};

class Box : public Shape {
public:
  Box(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afWidth, float afHeight);
  NiMatrix3 kAxes;
  NiPoint3 kCenter;
  NiPoint3 kExtents;
};

class Plane {
public:
  Plane(const NiPoint3 &arPoint, const NiPoint3 &arNormal) : kNormal(arNormal) {
    kNormal.Unitize();
    fConstant = arPoint.Dot(kNormal);
  }
  NiPoint3 kNormal;
  float fConstant;
};

class HalfSpace : public Shape {
public:
  HalfSpace(const NiPoint3 &arPoint, const NiPoint3 &arNormal)
      : Shape(DAT_145a5cfd0), kPlane(arPoint, arNormal), kPoint(arPoint) {}
  Plane kPlane;
  NiPoint3 kPoint;
};

template <class T> struct SweptShapeType;
template <> struct SweptShapeType<Point> { static uint32_t Get() { return DAT_145a5cfe0; } };
template <> struct SweptShapeType<Sphere> { static uint32_t Get() { return DAT_145a5cfbc; } };
template <> struct SweptShapeType<Capsule> { static uint32_t Get() { return DAT_145a5cfdc; } };
template <> struct SweptShapeType<Cone> { static uint32_t Get() { return DAT_145a5cfc4; } };
template <> struct SweptShapeType<AABB> { static uint32_t Get() { return DAT_145a5cfe4; } };
template <> struct SweptShapeType<Box> { static uint32_t Get() { return DAT_145a5cfd8; } };
template <> struct SweptShapeType<HalfSpace> { static uint32_t Get() { return DAT_145a5cfe8; } };

template <class T> class SweptShape : public Shape {
public:
  SweptShape(const T &arShape, const NiPoint3 &arSweep, bool abFlag)
      : Shape(SweptShapeType<T>::Get(), 0), kShape(arShape), kSweep(arSweep) {
    SetSwept(abFlag);
  }
  T kShape;
  NiPoint3 kSweep;
};

// Swept boxes clear the swept flag in both this function and distance dispatch.
// The box path initializes the type and flag before clearing the shape identifier.
template <> class SweptShape<Box> : public Shape {
public:
  SweptShape(const Box& arShape, const NiPoint3& arSweep, bool abFlag)
    : Shape(Type(static_cast<uint8_t>(SweptShapeType<Box>::Get()))), kShape(arShape), kSweep(arSweep) {
    SetSwept(abFlag);
  }
  Box kShape;
  NiPoint3 kSweep;
};

// A swept cylinder is stored as a swept cone with equal radii.
template <> class SweptShape<Cylinder> : public SweptShape<Cone> {
public:
  SweptShape(const Cylinder &arShape, const NiPoint3 &arSweep, bool abFlag)
      : SweptShape<Cone>(Cone(arShape.kSegment.kStart, arShape.kSegment.kDirection + arShape.kSegment.kStart, arShape.fStartRadius, arShape.fStartRadius),
                         arSweep, abFlag) {}
};

class GenericShape {
public:
  template <class T> GenericShape(const T &arShape) { memcpy_s(pBuffer, sizeof(pBuffer), &arShape, sizeof(T)); }
  unsigned char pBuffer[160];
};

void CreateRandomShape(GenericShape &arShape);

}

// src: PC_PDB_2019 0x1408cd290
void CombatMathUtilities::CreateRandomShape(CombatMathUtilities::GenericShape &arShape) {
  unsigned int uiType = BSRandom::UnsignedInt(8);
  bool bSwept = !(BSRandom::Float0To1() > 0.5f);
  // The box constructor takes references to the endpoints.
  const NiPoint3 kStart(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
  NiPoint3 randomPoint1(kStart);
  const NiPoint3 kEnd(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
  NiPoint3 randomPoint2(kEnd);
  NiPoint3 kSweep(BSRandom::Float(-50.0f, 50.0f), BSRandom::Float(-50.0f, 50.0f), BSRandom::Float(-50.0f, 50.0f));
  float fRadius1 = BSRandom::Float(1.0f, 33.0f);
  float fRadius2 = BSRandom::Float(0.0f, 33.0f);
  switch (uiType) {
  case 1:
    arShape = bSwept ? GenericShape(SweptShape<Sphere>(Sphere(kStart, fRadius1), kSweep, false))
                     : GenericShape(Sphere(kStart, fRadius1));
    break;
  case 2:
    arShape = bSwept ? GenericShape(SweptShape<Capsule>(Capsule(LineSegment::FromEndpoints(kStart, kEnd), fRadius1), kSweep, false))
                     : GenericShape(Capsule(kStart, kEnd, fRadius1));
    break;
  case 3:
    arShape = bSwept ? GenericShape(SweptShape<Cone>(Cone(LineSegment(kStart, kEnd), fRadius1, fRadius2), kSweep, false))
                     : GenericShape(Cone(kStart, kEnd, fRadius1, fRadius2));
    break;
  case 4:
    arShape = bSwept ? GenericShape(SweptShape<Cylinder>(Cylinder(LineSegment::FromEndpoints(kStart, kEnd), fRadius1), kSweep, false))
                     : GenericShape(Cone(kStart, kEnd, fRadius1, fRadius1));
    break;
  case 5:
    arShape = bSwept ? GenericShape(SweptShape<AABB>(AABB(NiPoint3(!(kStart.x >= kEnd.x) ? kStart.x : kEnd.x, !(kStart.y >= kEnd.y) ? kStart.y : kEnd.y, !(kStart.z >= kEnd.z) ? kStart.z : kEnd.z), NiPoint3(kStart.x > kEnd.x ? kStart.x : kEnd.x, kStart.y > kEnd.y ? kStart.y : kEnd.y, kStart.z > kEnd.z ? kStart.z : kEnd.z)), kSweep, false))
                     : GenericShape(AABB(NiPoint3(!(kStart.x >= kEnd.x) ? kStart.x : kEnd.x, !(kStart.y >= kEnd.y) ? kStart.y : kEnd.y, !(kStart.z >= kEnd.z) ? kStart.z : kEnd.z), NiPoint3(kStart.x > kEnd.x ? kStart.x : kEnd.x, kStart.y > kEnd.y ? kStart.y : kEnd.y, kStart.z > kEnd.z ? kStart.z : kEnd.z)));
    break;
  case 6:
    arShape = bSwept ? GenericShape(SweptShape<Box>(Box(randomPoint1, randomPoint2, fRadius1, fRadius2), kSweep, false))
                     : GenericShape(Box(randomPoint1, randomPoint2, fRadius1, fRadius2));
    break;
  case 7: {
    const NiPoint3 point(kStart), normal(kEnd), sweep(kSweep);
    arShape = bSwept ? GenericShape(SweptShape<HalfSpace>(HalfSpace(point, normal), sweep, false))
                     : GenericShape(HalfSpace(point, normal));
    break;
  }
  default:
    arShape = bSwept ? GenericShape(SweptShape<Point>(Point(kStart), kSweep, false)) : GenericShape(Point(kStart));
    break;
  }
}
}   // namespace f4m_1408cd290
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
