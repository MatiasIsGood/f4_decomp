// src/f4staging/f4blk_1410a0000_f_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410af320
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1410af320 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
extern int DAT_143727800;
extern const float DAT_145ad87f0;

// The five scalar arguments occupy the same slots as the static member.
// @f4-second-body 0x1410afa50
float FUN_1410afa50(float afDeltaXY, float afDeltaZ, float afSpeed, float afGravity, bool abLargeRoot) {
  const float speedSquared = afSpeed * afSpeed;
  const float denominator = afGravity * afDeltaXY;
  const float discriminant =
      speedSquared * speedSquared -
      afGravity * (afGravity * afDeltaXY * afDeltaXY + 2.0f * afDeltaZ * speedSquared);
  if (discriminant > 0.0f) {
    const float root = sqrtf(discriminant);
    const float first = (speedSquared - root) / denominator;
    const float second = (speedSquared + root) / denominator;
    float selected;
    if (abLargeRoot)
      selected = first > second ? first : second;
    else
      selected = first < second ? first : second;
    return atanf(selected);
  }
  return DAT_145ad87f0;
}

class CombatUtilities {
public:
  static NiPoint3 GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                             NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                             float afProjectileGravity, bool abHighArc);
};

// src: PC_PDB_2019 0x1410af320
NiPoint3 CombatUtilities::GetProjectedPointForTarget(NiPoint3 aStartLocation, NiPoint3 aTargetLocation,
                                                     NiPoint3 aTargetVelocity, float afProjectileSpeed,
                                                     float afProjectileGravity, bool abHighArc) {
  int iNumIterations = DAT_143727800;
  if (aTargetVelocity.x == 0.0f && aTargetVelocity.y == 0.0f && aTargetVelocity.z == 0.0f)
    iNumIterations = 1;
  NiPoint3 kResult = aTargetLocation;
  if (afProjectileGravity == 0.0f) {
    for (int i = 0; i < iNumIterations; ++i) {
      float fDistance = (kResult - aStartLocation).Length();
      if (fDistance < 1.0f || fDistance > 8192.0f)
        break;
      float fTime = fDistance / afProjectileSpeed;
      kResult = aTargetLocation + aTargetVelocity * fTime;
    }
    return kResult;
  }
  float fAngle = 0.0f;
  for (int i = 0; i < iNumIterations; ++i) {
    NiPoint3 kDelta = kResult - aStartLocation;
    float fDeltaXY = kDelta.XYLength();
    float fDeltaZ = kDelta.z;
    if (fDeltaZ > 8192.0f || fDeltaXY < 1.0f || fDeltaXY > 8192.0f)
      break;
    fAngle = FUN_1410afa50(fDeltaXY, fDeltaZ, afProjectileSpeed, afProjectileGravity, abHighArc);
    float fTime = fDeltaXY / (cosf(fAngle) * afProjectileSpeed);
    kResult = aTargetLocation + aTargetVelocity * fTime;
  }
  float fDeltaXY = (kResult - aStartLocation).XYLength();
  kResult.z = aStartLocation.z + fDeltaXY * tanf(fAngle);
  return kResult;
}
}   // namespace f4m_1410af320
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
