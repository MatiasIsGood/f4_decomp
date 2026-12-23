// src/f4staging/f4blk_141c20000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x141c28120
namespace f4m_141c28120 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct NiQuaternion {
  float w, x, y, z;
};
extern const NiPoint3 DAT_14384a538;
extern const NiQuaternion DAT_145c0a848;
extern const float DAT_142e1ce4c, DAT_142e1ee7c;
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  NiQuatTransform() {
    translation = DAT_14384a538;
    rotation = DAT_145c0a848;
    scale = DAT_142e1ce4c;
  }
  bool invalid() const {
    return scale == -FLT_MAX && rotation.x == -FLT_MAX &&
           translation.x == -FLT_MAX;
  }
  void FUN_141c1bb80(NiQuatTransform &) const;
  NiQuatTransform FUN_141c1bd40(const NiQuatTransform &) const;
};
struct AccumulationEntry {
  float time;
  NiQuatTransform current, previous;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char flags, capacity, activeCount, singleIndex;
  void *items;
  float blendParameters[3];
  float singleTime;
  float blendWeights[4];
  NiQuatTransform accumulated;
  AccumulationEntry *entries;
  bool reset;
  void FUN_141c28b00(float, void *);
  bool FUN_141c28120(float, void *, NiQuatTransform &);
};
bool NiBlendAccumTransformInterpolator::FUN_141c28120(float time, void *target,
                                                      NiQuatTransform &result) {
  if (flags & 1)
    time = singleTime;
  if (time == DAT_142e1ee7c)
    return false;
  FUN_141c28b00(time, target);
  if (reset || accumulated.invalid()) {
    NiQuatTransform inverse;
    entries[singleIndex].current.FUN_141c1bb80(inverse);
    if (accumulated.invalid())
      accumulated = inverse;
    else
      accumulated = accumulated.FUN_141c1bd40(inverse);
    reset = false;
  }
  if (accumulated.invalid())
    return false;
  result = accumulated.FUN_141c1bd40(entries[singleIndex].current);
  return true;
}
}   // namespace f4m_141c28120

// @f4 0x141c28b00
namespace f4m_141c28b00 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
struct NiQuaternion {
  float w, x, y, z;
};
extern const NiPoint3 DAT_14384a538;
extern const NiQuaternion DAT_145c0a848;
extern const float DAT_142e1ce4c;
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  NiQuatTransform() {
    translation = DAT_14384a538;
    rotation = DAT_145c0a848;
    scale = DAT_142e1ce4c;
  }
  bool invalid() const {
    return scale == -FLT_MAX && rotation.x == -FLT_MAX &&
           translation.x == -FLT_MAX;
  }
  void FUN_141c1bb80(NiQuatTransform &) const;
  NiQuatTransform FUN_141c1bd40(const NiQuatTransform &) const;
};
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[40];
  bool (*update)(NiInterpolator *, float, void *, NiQuatTransform &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  void FUN_141c2be10(float &begin, float &end, bool recursive);
  bool Update(float time, void *target, NiQuatTransform &result) {
    return methods->update(this, time, target, result);
  }
};
struct InterpItem {
  NiInterpolator *interpolator;
  float weight, normalizedWeight;
  int priority;
  float easeSpinner, updateTime;
};
struct AccumulationEntry {
  float time;
  NiQuatTransform current, previous;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char flags, capacity, activeCount, singleIndex;
  InterpItem *items;
  float blendParameters[3];
  float singleTime;
  float blendWeights[4];
  NiQuatTransform accumulated;
  AccumulationEntry *entries;
  bool reset;
  void FUN_141c28b00(float, void *);
};

void NiBlendAccumTransformInterpolator::FUN_141c28b00(float time, void *target) {
  NiInterpolator *child = items[singleIndex].interpolator;
  AccumulationEntry &entry = entries[singleIndex];
  if (entry.time != time) {
    if (time < entry.time) {
      if (entry.previous.invalid()) {
        float begin, end;
        child->FUN_141c2be10(begin, end, true);
        NiQuatTransform first;
        child->Update(begin, target, first);
        NiQuatTransform last;
        child->Update(end, target, last);
        NiQuatTransform inverse;
        first.FUN_141c1bb80(inverse);
        entry.previous = last.FUN_141c1bd40(inverse);
      }
      if (!accumulated.invalid())
        accumulated = accumulated.FUN_141c1bd40(entry.previous);
    }
    child->Update(time, target, entry.current);
  }
  entry.time = time;
}
}   // namespace f4m_141c28b00
