// src/f4staging/f4blk_140800000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x140803da0
namespace f4m_140803da0 {
class NiQuaternion {
public:
  NiQuaternion() {}
  NiQuaternion(const NiQuaternion &q)
      : m_fW(q.m_fW), m_fX(q.m_fX), m_fY(q.m_fY), m_fZ(q.m_fZ) {}
  float m_fW, m_fX, m_fY, m_fZ;
  void FastNormalize();
  static NiQuaternion UnitInverse(const NiQuaternion &);
  NiQuaternion &operator*=(const NiQuaternion &);
  void ToRotation(class NiMatrix3 &) const;
  void FromEulerAnglesXYZ(float, float, float);
};
class NiMatrix3 {
public:
  float m_pEntry[3][3];
  bool ToEulerAnglesZXY(float &, float &, float &) const;
};
template <class T> struct BSTInterpolatorData {
  uintptr_t taggedData;
  unsigned count;
  const T &GetZeroItem() const;
  const T &last() const {
    if (count > static_cast<unsigned char>(
                    (~static_cast<unsigned char>(taggedData)) & 1))
      return reinterpret_cast<const T *>(taggedData & ~uintptr_t(1))[count - 1];
    return GetZeroItem();
  }
};
extern const NiPoint3 &FUN_141610730(const void *);
template <>
inline const NiPoint3 &BSTInterpolatorData<NiPoint3>::GetZeroItem() const {
  return FUN_141610730(this);
}
extern const NiQuaternion &FUN_141610740(const void *);
template <>
inline const NiQuaternion &
BSTInterpolatorData<NiQuaternion>::GetZeroItem() const {
  return FUN_141610740(this);
}
class BoundAnimationData {
public:
  unsigned refCount;
  BSTInterpolatorData<NiPoint3> Translation;
  BSTInterpolatorData<NiQuaternion> Rotation;
  const char *AnimationFilepath;
  float Duration;
  void GetTranslationAtTime(float, NiPoint3 &) const;
  void GetRotationAtTime(float, NiQuaternion &) const;
};
namespace AnimationSystemUtils {
struct ClipControl {
  float timing[3], startTime;
  bool looping, mirrored;
};
struct UtilsClipData {
  ClipControl *clip;
  BoundAnimationData *data;
  float speed, weight;
  void *binding;
  float TimeAt(float t) const {
    return speed > 0 ? speed * t + clip->startTime
                     : speed * t + data->Duration - clip->startTime;
  }
};
} // namespace AnimationSystemUtils
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};
extern const NiPoint3 DAT_145c08da0;
extern const NiQuaternion DAT_143848c00;
// src: PC_PDB_2019 0x140803da0
bool GetAnimationDataAtTime(
    const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData,
    float afTime, NiPoint3 &arTranslate, NiQuaternion &arRotation) {
  bool translated = false;
  arTranslate.x = DAT_145c08da0.x;
  arTranslate.y = DAT_145c08da0.y;
  arTranslate.z = DAT_145c08da0.z;
  arRotation = DAT_143848c00;
  bool rotated = false;
  for (unsigned i = 0; i < arClipData.size; ++i) {
    if (!(arClipData[i].weight > 0) || !arClipData[i].data ||
        !arClipData[i].clip)
      continue;
    float time = arClipData[i].TimeAt(afTime);
    NiPoint3 niptemp;
    arClipData[i].data->GetTranslationAtTime(time, niptemp);
    if (arClipData[i].speed < 0) {
      const NiPoint3 &end = arClipData[i].data->Translation.last();
      niptemp.x -= end.x;
      niptemp.y -= end.y;
      niptemp.z -= end.z;
    }
    float weight = arClipData[i].weight;
    niptemp.x *= weight;
    niptemp.y *= weight;
    niptemp.z *= weight;
    if (arClipData[i].clip->mirrored)
      niptemp.x = -niptemp.x;
    arTranslate.x += niptemp.x;
    arTranslate.y += niptemp.y;
    arTranslate.z += niptemp.z;
    translated = true;
    NiQuaternion niqtemp;
    arClipData[i].data->GetRotationAtTime(time, niqtemp);
    if (arClipData[i].speed < 0) {
      NiQuaternion endq;
      endq = arClipData[i].data->Rotation.last();
      endq.FastNormalize();
      niqtemp *= NiQuaternion::UnitInverse(endq);
    }
    NiMatrix3 tempMatrix;
    NiPoint3 rotation;
    niqtemp.ToRotation(tempMatrix);
    tempMatrix.ToEulerAnglesZXY(rotation.z, rotation.x, rotation.y);
    if (arClipData[i].clip->mirrored) {
      rotation.z = -rotation.z;
      rotation.y = -rotation.y;
    }
    weight = arClipData[i].weight;
    rotation.x *= weight;
    rotation.y *= weight;
    rotation.z *= weight;
    NiQuaternion qweightedRotation;
    qweightedRotation.FromEulerAnglesXYZ(rotation.x, rotation.y, rotation.z);
    arRotation *= qweightedRotation;
    rotated = true;
  }
  return translated && rotated;
}
}   // namespace f4m_140803da0
