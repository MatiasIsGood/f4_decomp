// src/f4staging/f4blk_141c60000_c_o2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"

// @f4 0x141c6ce70
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c6ce70 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

namespace BSRandom {
float Float0To1();
}

class NiPSysVolumeEmitter {
protected:
  virtual ~NiPSysVolumeEmitter();
  unsigned char emitterData[112];
};

class NiPSysBoxEmitter : public NiPSysVolumeEmitter {
protected:
  virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform &kEmitterToPSys, NiPoint3 &kPosition,
                                                       NiPoint3 &kVelocity);
  float m_fEmitterWidth, m_fEmitterHeight, m_fEmitterDepth;
};

// src: PC_PDB_2019 0x141c6ce70
void NiPSysBoxEmitter::ComputeVolumeInitialPositionAndVelocity(NiTransform &kEmitterToPSys, NiPoint3 &kPosition,
                                                               NiPoint3 &kVelocity) {
  const float depth = BSRandom::Float0To1();
  const float height = BSRandom::Float0To1();
  const float width = BSRandom::Float0To1();
  const float y = m_fEmitterHeight * (height - 0.5f);
  const float x = m_fEmitterWidth * (width - 0.5f);
  const float z = m_fEmitterDepth * (depth - 0.5f);
  kPosition.y = y;
  kPosition.x = x;
  kPosition.z = z;
  __declspec(align(16)) NiPoint3A translation(kEmitterToPSys.m_Translate);
  const NiPoint3 position(kPosition);
  const float rotatedX = position.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.x +
                         position.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.x +
                         position.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.x;
  const float rotatedY = position.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.y +
                         position.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.y +
                         position.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.y;
  const float rotatedZ = position.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.z +
                         position.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.z +
                         position.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.z;
  __declspec(align(16)) NiPoint3A rotated;
  rotated.x = rotatedX;
  rotated.y = rotatedY;
  rotated.z = rotatedZ;
  const __m128 scaled = _mm_mul_ps(_mm_set1_ps(kEmitterToPSys.m_fScale), _mm_load_ps(&rotated.x));
  translation += scaled;
  kPosition = translation;
  const NiPoint3 &velocity = kVelocity;
  NiPoint3 result;
  result.x = velocity.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.x +
             velocity.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.x +
             velocity.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.x;
  result.y = velocity.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.y;
  result.y += velocity.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.y;
  result.y += velocity.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.y;
  result.z = velocity.x * kEmitterToPSys.m_Rotate.m_pEntry[0].v.z +
             velocity.y * kEmitterToPSys.m_Rotate.m_pEntry[1].v.z +
             velocity.z * kEmitterToPSys.m_Rotate.m_pEntry[2].v.z;
  kVelocity = result;
}
}   // namespace f4m_141c6ce70
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
