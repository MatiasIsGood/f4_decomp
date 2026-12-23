// src/f4staging/f4blk_141250000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141256120
namespace f4m_141256120 {
struct NiPoint2 {
  float x, y;
  NiPoint2 operator-(const NiPoint2 &b) const {
    NiPoint2 r = *this;
    r.x -= b.x;
    r.y -= b.y;
    return r;
  }
  NiPoint2 operator*(float factor) const {
    NiPoint2 result(*this);
    result.x *= factor;
    result.y *= factor;
    return result;
  }
  void operator+=(const NiPoint2 &other) {
    x += other.x;
    y += other.y;
  }
  float SqrLength() const { return x * x + y * y; }
  bool operator==(const NiPoint2 &b) const { return x == b.x && y == b.y; }
};
struct NiQuaternion {
  float w, x, y, z;
};
extern float DAT_145b5b6d4, DAT_143805438, DAT_143805450, DAT_143805480;

class TESCameraState {
public:
  void *vtbl;
  char stateData[0x20];
};

class TweenMenuCameraState : public TESCameraState {
public:
  NiQuaternion InitialRotation;
  float fInitialFOV;
  NiPoint2 CurrentAddedRot;
  NiPoint2 TargetAddedRot;
  float fCurrentAddedFOV;
  float fTargetAddedFOV;
  bool bEndingState;

protected:
  void UpdateInterpolation();
};

// src: PC_PDB_2019 0x141256120
void TweenMenuCameraState::UpdateInterpolation() {
  if (!(CurrentAddedRot == TargetAddedRot)) {
    NiPoint2 deltaVec = TargetAddedRot - CurrentAddedRot;
    NiPoint2 step = deltaVec * DAT_145b5b6d4;
    float rate = bEndingState ? DAT_143805450 : DAT_143805438;
    step.x *= rate;
    step.y *= rate;
    if (step.SqrLength() > (TargetAddedRot - CurrentAddedRot).SqrLength())
      CurrentAddedRot = TargetAddedRot;
    else
      CurrentAddedRot += step;
  }
  if (fCurrentAddedFOV != fTargetAddedFOV) {
    float fovStep = DAT_143805480 * DAT_145b5b6d4;
    if (fabsf(fovStep) > fabsf(fTargetAddedFOV - fCurrentAddedFOV))
      fCurrentAddedFOV = fTargetAddedFOV;
    else if (fTargetAddedFOV < fCurrentAddedFOV)
      fCurrentAddedFOV -= fovStep;
    else
      fCurrentAddedFOV += fovStep;
  }
}
}   // namespace f4m_141256120
