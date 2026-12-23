// src/f4staging/f4blk_1410a0000_6_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSPointerHandle.h"

// @f4 0x1410a6a90
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410a6a90 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const unsigned char DAT_145a5cfb4;
extern const unsigned char DAT_145a5cfb8;
extern const unsigned char DAT_145a5cfc0;
extern const unsigned char DAT_145a5cfc4;
extern const unsigned char DAT_145a5cfdc;

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  unsigned char Flags;
  Shape() {}
  Shape(const Shape &arShape) { memcpy(this, &arShape, sizeof(Shape)); }
  Shape(unsigned char aucType) : usID(0), ucType(aucType) {}
  Shape(unsigned char aucType, unsigned char aucFlags) : usID(0), ucType(aucType), Flags(aucFlags) {}
};

class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(DAT_145a5cfb4, 0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fRadius;
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(DAT_145a5cfb8, 0), Origin(arStart), Axis(arEnd - arStart), fLengthSquared(Axis.Dot(Axis)), fRadius(afRadius) {}
};

class Cone : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fStartRadius;
  float fEndRadius;
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afStartRadius)
      : Shape(DAT_145a5cfc0, 0), Origin(arStart), Axis(arEnd - arStart), fLengthSquared(Axis.Dot(Axis)), fStartRadius(afStartRadius) {}
  Cone &SetEndRadius(float afEndRadius) {
    fEndRadius = afEndRadius;
    return *this;
  }
};

template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
  SweptShape(unsigned char aucType, const T &arShape, const NiPoint3 &arTranslation)
      : Shape(aucType), mShape(arShape),
        Translation(arTranslation) {
    Flags = 0;
  }
};

class GenericShape {
public:
  Shape Header;
  char cShapeData[156];
  template <class T> GenericShape(const T &arShape) {
    memcpy_s(this, sizeof(*this), &arShape, sizeof(arShape));
  }
};

template <class T>
GenericShape CreateGenericMovingShape(const T &arShape, const NiPoint3 &arTranslation);
} // namespace CombatMathUtilities

extern float DAT_145ac7a08;
extern float DAT_1437233a8;
extern float DAT_145ad8748;
extern const NiPoint3 DAT_1438487b0;

class TESObjectREFR;
class CombatThreat {
  typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
public:
  char combatObject[0x10];
  unsigned int iThreatID;
  RefHandle hThreatRef;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAngle;
  float fRadius;
  float fDamage;
  float fLength;
  float fHeight;
  float fAngle;
  float fGravity;
  AITimeStamp fStartTimeStamp;
  AITimeStamp fEndTimeStamp;
  int Flags;
  RefHandle hOwner;
  RefHandle hTarget;
  NiPoint3 CachedLinearVelocity;
  AITimer CachedLinearVelocityTimer;

protected:
  bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape &arShape) const;
};

// src: PC_PDB_2019 0x1410a6a90
bool CombatThreat::CreateCollisionShape(float afStartTime, float afEndTime,
                                        CombatMathUtilities::GenericShape &arShape) const {
  using namespace CombatMathUtilities;

  float fThreatStart = fStartTimeStamp.fTimeStamp - DAT_145ac7a08;
  float fThreatEnd = fEndTimeStamp.fTimeStamp - DAT_145ac7a08;
  afStartTime = afStartTime > fThreatStart ? afStartTime : fThreatStart;
  afStartTime = afStartTime < fThreatEnd ? afStartTime : fThreatEnd;
  float fDuration = afEndTime - afStartTime;
  fDuration = fDuration < fThreatEnd ? fDuration : fThreatEnd;

  float fLeadTime;
  float fSpeed = CachedLinearVelocity.Dot(CachedLinearVelocity) > 0.0001f ? CachedLinearVelocity.Length() : 0.0f;
  if (fSpeed > 0.0f) {
    fLeadTime = fRadius / fSpeed;
    fLeadTime = fLeadTime < fDuration ? fLeadTime : fDuration;
    fLeadTime = fLeadTime < DAT_1437233a8 ? fLeadTime : DAT_1437233a8;
  } else {
    fLeadTime = 0.0f;
  }
  float fOffset = fLeadTime + afStartTime;
  fDuration -= fLeadTime;
  NiPoint3 start = CachedLinearVelocity * fOffset + ThreatLocation;
  NiPoint3 threatVector = CachedLinearVelocity * fDuration;

  if (fLength > 0.0f || fHeight > 0.0f) {
    NiMatrix3 rotation;
    rotation.FromEulerAnglesZYX(ThreatAngle.z, ThreatAngle.y, ThreatAngle.x);
    NiPoint3 end = rotation * (DAT_1438487b0 * fLength) + ThreatLocation;
    if (fHeight > 0.0f) {
      arShape = fAngle > DAT_145ad8748 * 10.0f
                    ? CreateGenericMovingShape(
                          SweptShape<Cone>(DAT_145a5cfc4,
                                           Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * fLength + fRadius),
                                           NiPoint3(0.0f, 0.0f, fHeight)),
                          threatVector)
                    : CreateGenericMovingShape(
                          SweptShape<Capsule>(DAT_145a5cfdc, Capsule(start, end, fRadius),
                                              NiPoint3(0.0f, 0.0f, fHeight)),
                          threatVector);
    } else {
      arShape = fAngle > DAT_145ad8748 * 10.0f
                    ? CreateGenericMovingShape(Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * fLength + fRadius), threatVector)
                    : CreateGenericMovingShape(Capsule(start, end, fRadius), threatVector);
    }
  } else if (threatVector.Dot(threatVector) > 0.0001f && fAngle > 0.0f) {
    NiPoint3 end = start + threatVector;
    arShape = fAngle > DAT_145ad8748 * 10.0f
                  ? GenericShape(Cone(start, end, fRadius).SetEndRadius(sinf(fAngle) * sqrtf(threatVector.Dot(threatVector)) + fRadius))
                  : GenericShape(Capsule(start, end, fRadius));
  } else {
    arShape = CreateGenericMovingShape(Sphere(start, fRadius), threatVector);
  }
  return true;
}
}   // namespace f4m_1410a6a90
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
