// src/f4staging/f4blk_1418a0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418adea0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418adea0 {
#define g_vectorfConstants DAT_143828450

class hkaAnimation : public hkReferencedObject {
public:
  char m_pad[4];
  float m_duration;
};
class hkaAnimationBinding : public hkReferencedObject {
public:
  hkStringPtr m_originalSkeletonName;
  hkaAnimation *m_animation;
};
class hkaDefaultAnimationControl {
public:
  char m_pad0[0x10];
  float m_localTime;
  char m_pad1[0x24];
  const hkaAnimationBinding *m_binding;
  char m_pad2[0x5c];
  float m_cropStartAmountLocalTime;
  float m_cropEndAmountLocalTime;
};
class hkbClipGenerator {
public:
  void activateInternal();
  float getDurationLocalTime() const;

private:
  float computeStartTime() const;
  void sortTriggers();

  char m_generatorData[0xa4];
  float m_cropStartAmountLocalTime, m_cropEndAmountLocalTime;
  float m_startTime, m_playbackSpeed, m_enforcedDuration, m_userControlledTimeFraction;
  short m_animationBindingIndex;
  signed char m_mode, m_flags;
  char m_animDatas[16];
  hkaDefaultAnimationControl *m_animationControl;
  char m_pad3[0x100 - 0xd8];
  hkQsTransformf m_extractedMotion;
  char m_padMotion[0x10];
  float m_localTime;
  float m_time;
  float m_previousUserControlledTimeFraction;
  char m_pad4[0x150 - 0x14c];
  hkBool m_atEnd;
  hkBool m_ignoreStartTime;
  hkBool m_pingPongBackward;
};

// src: PC_PDB_2019 0x1418adea0
void hkbClipGenerator::activateInternal() {
  float cropStart = m_cropStartAmountLocalTime;
  hkaDefaultAnimationControl *firstControl = m_animationControl;
  firstControl->m_cropStartAmountLocalTime = cropStart;
  if (cropStart > firstControl->m_localTime)
    firstControl->m_localTime = cropStart;

  hkaDefaultAnimationControl *animControl = m_animationControl;
  const hkaAnimationBinding *binding = animControl->m_binding;
  if (binding && binding->m_animation) {
    float cropEnd = m_cropEndAmountLocalTime;
    animControl->m_cropEndAmountLocalTime = cropEnd;
    animControl->m_localTime = hkMath::min2(animControl->m_localTime, binding->m_animation->m_duration - cropEnd);
  }

  if (m_mode == 2) {
    m_localTime = getDurationLocalTime() * m_userControlledTimeFraction + m_cropStartAmountLocalTime;
    m_animationControl->m_localTime = m_localTime;
  } else {
    if (!m_ignoreStartTime) {
      m_localTime = computeStartTime() + m_cropStartAmountLocalTime;
      m_animationControl->m_localTime = m_localTime;
    }
    hkaDefaultAnimationControl *control = m_animationControl;
    float cropStart = control->m_cropStartAmountLocalTime;
    float delta = m_localTime - cropStart;
    float duration = getDurationLocalTime();
    if (m_playbackSpeed < 0.0f) {
      if (delta == 0.0f)
        delta = duration;
    } else {
      if (delta == duration)
        delta = 0.0f;
    }
    cropStart += delta;
    m_localTime = cropStart;
    control->m_localTime = cropStart;
  }

  m_atEnd = false;
  m_extractedMotion.setIdentity();
  m_pingPongBackward = false;
  m_time = 0.0f;
  m_previousUserControlledTimeFraction = m_userControlledTimeFraction;
  sortTriggers();
}
}   // namespace f4m_1418adea0
#pragma pop_macro("g_vectorfConstants")
