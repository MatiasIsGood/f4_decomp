// src/f4staging/f4blk_141c20000_8_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "NiRefObject.h"
#include "NiPointer.h"

// @f4 0x141c28360
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141c28360 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiObjectNET;

// Both zero initialization and weighting call the four-float constructor out of line.
class NiQuaternion;
extern void FUN_141ba8a70(NiQuaternion *self, float w, float x, float y, float z);

class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion(float fW, float fX, float fY, float fZ) { FUN_141ba8a70(this, fW, fX, fY, fZ); }
  NiQuaternion(const NiQuaternion &q) : m_fW(q.m_fW), m_fX(q.m_fX), m_fY(q.m_fY), m_fZ(q.m_fZ) {}
  NiQuaternion operator-() const;
  NiQuaternion operator*(float fScalar) const {
    return NiQuaternion(m_fW * fScalar, m_fX * fScalar, m_fY * fScalar, m_fZ * fScalar);
  }
  float Dot(const NiQuaternion &q) const {
    return m_fX * q.m_fX + m_fW * q.m_fW + m_fY * q.m_fY + m_fZ * q.m_fZ;
  }
  void operator+=(const NiQuaternion &q) {
    m_fW += q.m_fW;
    m_fX += q.m_fX;
    m_fY += q.m_fY;
    m_fZ += q.m_fZ;
  }
};

extern const NiQuaternion DAT_143848c00;   // NiQuaternion::IDENTITY
extern const NiPoint3 DAT_14384a538;       // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion DAT_145c0a848;   // NiQuatTransform::INVALID_ROTATE
extern const float DAT_142e1ce4c;          // NiQuatTransform::INVALID_SCALE
extern const NiPoint3 DAT_145c08da0;       // NiPoint3::ZERO

class NiQuatTransform {
public:
  NiQuatTransform() : m_kTranslate(DAT_14384a538), m_kRotate(DAT_145c0a848), m_fScale(DAT_142e1ce4c) {}
  NiQuatTransform operator*(const NiQuatTransform &kTransform) const;
  bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
  bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
  bool IsScaleValid() const { return m_fScale != -FLT_MAX; }
  bool IsTransformInvalid() const { return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid(); }

  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
};

// The selected transform starts at byte 4 or 36 of each 128-byte record.
class AccumArrayItem {
public:
  float m_fLastTime;
  NiQuatTransform m_kLastValue;
  NiQuatTransform m_kDeltaValue;
  char remainingState[0x80 - 0x44];
};

class NiInterpolator : public NiRefObject {
public:
  float m_fLastTime;
};

class NiBlendInterpolator : public NiInterpolator {
public:
  struct InterpArrayItem {
    NiPointer<NiInterpolator> m_spInterpolator;
    float m_fWeight;
    float m_fNormalizedWeight;
    char m_cPriority;
    float m_fEaseSpinner;
    float m_fUpdateTime;
  };
  unsigned char m_uFlags;
  unsigned char m_ucArraySize;
  unsigned char m_ucInterpCount;
  unsigned char m_ucSingleIdx;
  char m_cHighPriority;
  char m_cNextHighPriority;
  InterpArrayItem *m_pkInterpArray;
  NiInterpolator *m_pkSingleInterpolator;
  float m_fWeightThreshold;
  float m_fSingleTime;
  float m_fHighSumOfWeights;
  float m_fNextHighSumOfWeights;
  float m_fHighEaseSpinner;
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
protected:
  bool BlendValues(float, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);

  NiQuatTransform m_kAccumulatedTransformValue;
  AccumArrayItem *m_pkAccumArray;
  bool m_bReset;
};

// src: PC_PDB_2019 0x141c28360
bool NiBlendAccumTransformInterpolator::BlendValues(float, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
  float fTotalTransWeight = 1.0f;
  float fTotalScaleWeight = 1.0f;
  NiPoint3 kFinalTranslate = DAT_145c08da0;
  NiQuaternion kFinalRotate(0.0f, 0.0f, 0.0f, 0.0f);
  float fFinalScale = 0.0f;
  bool bTransChanged = false;
  bool bRotChanged = false;
  bool bScaleChanged = false;
  NiQuatTransform &kAccum = m_kAccumulatedTransformValue;
  bool bReset = kAccum.IsTransformInvalid();
  if (bReset) {
    kAccum.m_kTranslate = DAT_145c08da0;
    kAccum.m_kRotate = DAT_143848c00;
    m_kAccumulatedTransformValue.m_fScale = 1.0f;
  }
  bool bFirstRotation = true;
  for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
    InterpArrayItem &kItem = m_pkInterpArray[uc];
    AccumArrayItem &kAccumItem = m_pkAccumArray[uc];
    if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight > 1e-5f) {
      NiQuatTransform kTransform;
      if (bReset)
        kTransform = kAccumItem.m_kLastValue;
      else
        kTransform = kAccumItem.m_kDeltaValue;
      if (kTransform.IsTranslateValid()) {
        kFinalTranslate += kTransform.m_kTranslate * kItem.m_fNormalizedWeight;
        bTransChanged = true;
      } else {
        fTotalTransWeight -= kItem.m_fNormalizedWeight;
      }
      if (kTransform.IsRotateValid()) {
        NiQuaternion kRotValue = kTransform.m_kRotate;
        if (!bFirstRotation) {
          float fCos = kRotValue.Dot(kFinalRotate);
          if (fCos < 0.0f)
            kRotValue = -kRotValue;
        } else {
          bFirstRotation = false;
        }
        kFinalRotate += kRotValue * kItem.m_fNormalizedWeight;
        bRotChanged = true;
      }
      if (kTransform.IsScaleValid()) {
        kTransform.m_fScale *= kItem.m_fNormalizedWeight;
        fFinalScale += kTransform.m_fScale;
        bScaleChanged = true;
      } else {
        fTotalScaleWeight -= kItem.m_fNormalizedWeight;
      }
    }
  }
  if (bTransChanged || bRotChanged || bScaleChanged) {
    NiQuatTransform kFinalTransform;
    if (bTransChanged) {
      float fRecip = 1.0f / fTotalTransWeight;
      kFinalTranslate *= fRecip;
      kFinalTransform.m_kTranslate = kFinalTranslate;
    }
    if (bRotChanged) {
      float fRecip = 1.0f / sqrtf(kFinalRotate.m_fX * kFinalRotate.m_fX + kFinalRotate.m_fW * kFinalRotate.m_fW +
                                  kFinalRotate.m_fY * kFinalRotate.m_fY + kFinalRotate.m_fZ * kFinalRotate.m_fZ);
      kFinalRotate.m_fW *= fRecip;
      kFinalRotate.m_fX *= fRecip;
      kFinalRotate.m_fY *= fRecip;
      kFinalRotate.m_fZ *= fRecip;
      kFinalTransform.m_kRotate = kFinalRotate;
    }
    if (bScaleChanged && fTotalScaleWeight > 1e-5f)
      kFinalTransform.m_fScale = fFinalScale / fTotalScaleWeight;
    m_kAccumulatedTransformValue = m_kAccumulatedTransformValue * kFinalTransform;
    if (!m_kAccumulatedTransformValue.IsTransformInvalid()) {
      kValue = m_kAccumulatedTransformValue;
      return true;
    }
  }
  return false;
}
}   // namespace f4m_141c28360
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
