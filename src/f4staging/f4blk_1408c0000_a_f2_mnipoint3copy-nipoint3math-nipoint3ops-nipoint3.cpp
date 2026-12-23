// src/f4staging/f4blk_1408c0000_a_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408ca4b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408ca4b0 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern uint32_t DAT_145a5cfb4, DAT_145a5cfb8, DAT_145a5cfbc, DAT_145a5cfc0, DAT_145a5cfdc;

namespace BSRandom {
float Float(float afMin, float afMax);
}

namespace CombatMathUtilities {

class Shape {
public:
  Shape() {}
  Shape(uint32_t aeType, uint8_t aucFlags) : usUnk00(0), ucType(static_cast<uint8_t>(aeType)), ucFlags(aucFlags) {}
  uint16_t usUnk00;
  uint8_t ucType;
  uint8_t ucFlags;
};

class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Vector(arEnd - arStart), fSquaredLength(Vector.x * Vector.x + Vector.y * Vector.y + Vector.z * Vector.z) {}
  NiPoint3 Start;
  NiPoint3 Vector;
  float fSquaredLength;
};

class Sphere : public Shape {
public:
  Sphere(const NiPoint3 &arCenter, float afRadius)
      : Shape(DAT_145a5cfb4, 0), Center(arCenter), fRadius(afRadius) {}
  NiPoint3 Center;
  float fRadius;
};

class Capsule : public Shape {
public:
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(DAT_145a5cfb8, 0), Segment(arStart, arEnd), fRadius(afRadius) {}
  LineSegment Segment;
  float fRadius;
};

class Cone : public Shape {
public:
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius1, float afRadius2)
      : Shape(DAT_145a5cfc0, 0), Segment(arStart, arEnd), fRadius1(afRadius1), fRadius2(afRadius2) {}
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

template <class T> class SweptShape : public Shape {
public:
  SweptShape(const T &arShape, const NiPoint3 &arTranslation);
  T kShape;
  NiPoint3 Translation;
};

template <> inline SweptShape<Sphere>::SweptShape(const Sphere &arShape, const NiPoint3 &arTranslation)
      : Shape(DAT_145a5cfbc, 2), kShape(arShape), Translation(arTranslation) {}

template <> inline SweptShape<Capsule>::SweptShape(const Capsule &arShape, const NiPoint3 &arTranslation)
      : Shape(DAT_145a5cfdc, 2), kShape(arShape), Translation(arTranslation) {}

class Parallelogram {
public:
  Parallelogram(const LineSegment &arSegment, const NiPoint3 &arVector) : Segment(arSegment), Vector(arVector) {}
  LineSegment Segment;
  NiPoint3 Vector;
};

class GenericShape : public Shape {
public:
  GenericShape() { ucType = 0xff; }
  unsigned char pBuffer[156];  // Q14: raw storage for any concrete shape; the object is 160 bytes in the listing
};

typedef bool (*IntersectionFunction)(const Shape &, const Shape &);
typedef float (*DistanceFunction)(const Shape &, const Shape &);
extern IntersectionFunction **DAT_145a5cf50;
extern DistanceFunction **DAT_145a5cf58;

template <class T, class U> bool CheckIntersection(const T &arShapeA, const U &arShapeB);
float CalculateDistanceSquared(const Parallelogram &arParallelogram, const LineSegment &arSegment);
float CalculateDistanceSquared(const Cone &arCone, const NiPoint3 &arPoint);
void CreateRandomShape(GenericShape &arShape);

// Q14: the dispatch through the function tables, written as the <Shape, Shape> specialisation (name is a guess)
template <> inline bool CheckIntersection<Shape, Shape>(const Shape &arShapeA, const Shape &arShapeB) {
  return DAT_145a5cf50[arShapeA.ucType][arShapeB.ucType](arShapeA, arShapeB);
}
inline float CalculateDistanceSquared(const Shape &arShapeA, const Shape &arShapeB) {
  return DAT_145a5cf58[arShapeA.ucType][arShapeB.ucType](arShapeA, arShapeB);
}

// Q14: own helper; the copied start followed by an in-place addition gives the listing's operand order
inline NiPoint3 PointAlong(const NiPoint3 &arStart, const NiPoint3 &arOffset) {
  NiPoint3 kPoint(arStart);
  kPoint += arOffset;
  return kPoint;
}

// Q14: stand-in body of the unit's segment-to-point distance 0x1408c5e00, not verified at its own address (same instruction count;
// the operand order of two products differs). The caller keeps values across the calls only when it sees this body.
float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint) {
  NiPoint3 kToPoint = arPoint - arSegment.Start;
  float fProjection = arSegment.Vector.Dot(kToPoint);
  if (fProjection <= 0.0f) {
    NiPoint3 kDelta = arSegment.Start - arPoint;
    return kDelta.Dot(kDelta);
  }
  if (fProjection >= arSegment.fSquaredLength) {
    NiPoint3 kDelta = (arSegment.Vector + arSegment.Start) - arPoint;
    return kDelta.Dot(kDelta);
  }
  float fDistance = kToPoint.Dot(kToPoint) - fProjection * fProjection / arSegment.fSquaredLength;
  if (fDistance > 0.0f)
    return fDistance;
  return 0.0f;
}

// Q14: own helper of the stand-in body below
inline float Clamp01(float afValue) {
  if (afValue > 1.0f)
    return 1.0f;
  if (afValue < 0.0f)
    return 0.0f;
  return afValue;
}

// Q14: stand-in body of the unit's segment-to-segment distance 0x1408c5f50, not verified at its own address; visible
// for the same reason as the point version
float CalculateDistanceSquared(const LineSegment &arSegment1, const LineSegment &arSegment2) {
  NiPoint3 kOffset = arSegment1.Start - arSegment2.Start;
  float fDirectionsDot = arSegment2.Vector.Dot(arSegment1.Vector);
  float fDenominator = arSegment1.fSquaredLength * arSegment2.fSquaredLength - fDirectionsDot * fDirectionsDot;
  float fOffset1 = kOffset.Dot(arSegment1.Vector);
  float fOffset2 = arSegment2.Vector.Dot(kOffset);
  float fS = 0.0f;
  if (fDenominator > 0.0001f)
    fS = Clamp01((fDirectionsDot * fOffset2 - fOffset1 * arSegment2.fSquaredLength) / fDenominator);
  float fT = fDirectionsDot * fS + fOffset2;
  if (fT < 0.0f) {
    fT = 0.0f;
    fS = Clamp01(-fOffset1 / arSegment1.fSquaredLength);
  } else if (fT > arSegment2.fSquaredLength) {
    fT = 1.0f;
    fS = Clamp01((fDirectionsDot - fOffset1) / arSegment1.fSquaredLength);
  } else
    fT = fT / arSegment2.fSquaredLength;
  NiPoint3 kPoint1 = arSegment1.Start + arSegment1.Vector * fS;
  NiPoint3 kPoint2 = arSegment2.Start + arSegment2.Vector * fT;
  NiPoint3 kDifference = kPoint1 - kPoint2;
  return kDifference.Dot(kDifference);
}

void UnitTest();

}

// src: PC_PDB_2019 0x1408ca4b0
void CombatMathUtilities::UnitTest() {
  for (unsigned int uiTest = 0; uiTest < 1000000; ++uiTest) {
    NiPoint3 kStart1(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kStart2(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kVector1(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kVector2(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kSweepStart(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kSweep(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kConeStart(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kConeVector(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    kVector1 -= kStart1;
    kVector2 -= kStart2;
    kSweep -= kSweepStart;
    kConeVector -= kConeStart;
    float fRadius1 = BSRandom::Float(1.0f, 50.0f);
    float fRadius2 = BSRandom::Float(1.0f, 50.0f);
    float fConeRadius1 = BSRandom::Float(0.0f, 50.0f);
    float fConeRadius2 = BSRandom::Float(1.0f, 50.0f);

    Sphere sphere1(kStart1, fRadius1);
    Sphere sphere2(kStart2, fRadius2);
    // Q14: the end points are built component by component from the sphere centres; the point operators give another
    // operand order in these additions
    Capsule capsule1(sphere1.Center, NiPoint3(sphere1.Center.x + kVector1.x, sphere1.Center.y + kVector1.y, sphere1.Center.z + kVector1.z), fRadius1);
    Capsule capsule2(sphere2.Center, NiPoint3(sphere2.Center.x + kVector2.x, sphere2.Center.y + kVector2.y, sphere2.Center.z + kVector2.z), fRadius2);
    Cone cone(kConeStart, NiPoint3(kConeStart.x + kConeVector.x, kConeStart.y + kConeVector.y, kConeStart.z + kConeVector.z), fConeRadius1, fConeRadius2);
    SweptShape<Capsule> sweptCapsule1(capsule1, kSweep);

    CheckIntersection<Shape, Shape>(sphere1, sphere2);
    CheckIntersection(sphere1, sphere2);
    CheckIntersection<Shape, Shape>(capsule1, sphere2);
    CheckIntersection(capsule1, sphere2);
    CheckIntersection<Shape, Shape>(SweptShape<Sphere>(sphere1, kVector1), sphere2);
    CheckIntersection(SweptShape<Sphere>(sphere1, kVector1), sphere2);

    for (unsigned int i = 0; i < 1001; ++i) {
      // Q14: division here and 0.001f in the later loops; the two spellings order the products differently
      NiPoint3 kDelta(PointAlong(kStart1, kVector1 / 1000.0f * static_cast<float>(i)));
      kDelta -= sphere2.Center;
      float fRadii = fRadius1 + sphere2.fRadius;
      if (kDelta.Dot(kDelta) <= fRadii * fRadii)
        break;
    }

    CheckIntersection<Shape, Shape>(capsule1, capsule2);
    CheckIntersection(capsule1, capsule2);
    CheckIntersection<Shape, Shape>(capsule1, SweptShape<Sphere>(sphere2, kVector2));
    CheckIntersection(capsule1, SweptShape<Sphere>(sphere2, kVector2));

    for (unsigned int i = 0; i < 1001; ++i) {
      Sphere testSphere(kStart2 + kVector2 * 0.001f * static_cast<float>(i), fRadius2);
      float fRadii = capsule1.fRadius + testSphere.fRadius;
      if (CalculateDistanceSquared(capsule1.Segment, testSphere.Center) <= fRadii * fRadii)
        break;
    }

    CalculateDistanceSquared(Parallelogram(sweptCapsule1.kShape.Segment, sweptCapsule1.Translation), capsule2.Segment);
    CheckIntersection<Shape, Shape>(sweptCapsule1, capsule2);
    CheckIntersection(sweptCapsule1, capsule2);

    for (unsigned int i = 0; i < 1001; ++i) {
      // Q14: counter-first product and named points
      NiPoint3 kOffset = static_cast<float>(i) * (kSweep * 0.001f);
      NiPoint3 kTestStart(kStart1 + kOffset);
      NiPoint3 kTestEnd = kTestStart + kVector1;
      Capsule testCapsule(kTestStart, kTestEnd, fRadius1);
      float fRadii = capsule2.fRadius + testCapsule.fRadius;
      if (CalculateDistanceSquared(testCapsule.Segment, capsule2.Segment) <= fRadii * fRadii)
        break;
    }

    CalculateDistanceSquared(cone, sphere1.Center);
    CheckIntersection<Shape, Shape>(cone, sphere1);
    CheckIntersection(cone, sphere1);
    CheckIntersection(cone, capsule2);
    CheckIntersection<Shape, Shape>(cone, capsule2);

    for (unsigned int i = 0; i < 1001; ++i) {
      // Q14: copy of the start, then the addition
      NiPoint3 kPoint(kStart2);
      kPoint += kVector2 * 0.001f * static_cast<float>(i);
      Sphere testSphere(kPoint, fRadius2);
      if (CheckIntersection(cone, testSphere))
        break;
    }

    CheckIntersection(sweptCapsule1, cone);
    CheckIntersection<Shape, Shape>(sweptCapsule1, cone);

    for (unsigned int i = 0; i < 1001; ++i) {
      NiPoint3 kTestStart = PointAlong(kStart1, kSweep * 0.001f * static_cast<float>(i));
      Capsule testCapsule(kTestStart, kTestStart + kVector1, fRadius1);
      if (CheckIntersection(testCapsule, cone))
        break;
    }

    GenericShape shape1;
    GenericShape shape2;
    CreateRandomShape(shape1);
    CreateRandomShape(shape2);
    CheckIntersection<Shape, Shape>(shape1, shape2);
    CalculateDistanceSquared(static_cast<const Shape &>(shape1), static_cast<const Shape &>(shape2));
  }
}
}   // namespace f4m_1408ca4b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
