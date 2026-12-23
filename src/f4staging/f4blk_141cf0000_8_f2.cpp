// src/f4staging/f4blk_141cf0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x141cf8220
namespace f4m_141cf8220 {
extern "C" {
extern const float DAT_14384f340[];
float FUN_142936d92(float, float);
}

// BSBezierCurve::GetBernsteinValue  // src: PDB 1.10.155
float FUN_141cf8220(void* aSelf, unsigned int auiN, unsigned int auiI, float afTime)
{
    float v4 = 1.0f;
    float v8;
    if (afTime == 0.0f && (float)auiI == 0.0f)
        v8 = 1.0f;
    else
        v8 = FUN_142936d92(afTime, (float)auiI);
    if (auiN != auiI || afTime != 1.0f)
        v4 = FUN_142936d92(1.0f - afTime, (float)(auiN - auiI));
    return DAT_14384f340[auiN] / (DAT_14384f340[auiN - auiI] * DAT_14384f340[auiI]) * v8 * v4;
}
}   // namespace f4m_141cf8220

// @f4 0x141cf8440
namespace f4m_141cf8440 {
struct CurvePoint {
  float x, y, z;
  void assign(const CurvePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distance(const CurvePoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
  }
};
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
struct CurveSample {
  CurvePoint position;
  float length;
};
struct CurvePoints : BSTArrayHeapAllocator, BSTArrayBase {
  CurvePoint &operator[](unsigned i) const {
    return static_cast<CurvePoint *>(data)[i];
  }
};
extern bool FUN_141b10ff0(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool FUN_141b11070(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);
struct Samples : BSTArrayHeapAllocator, BSTArrayBase {
  void FUN_141cf8ac0(unsigned from, unsigned count);
  CurveSample &operator[](unsigned i) {
    return static_cast<CurveSample *>(data)[i];
  }
};
extern bool FUN_141cf82f0(void *, CurvePoints *);
extern float FUN_141cf8220(const CurvePoints *, unsigned, unsigned, float);
void FUN_141cf8440(void *source, unsigned count, const CurvePoints &controls,
                   Samples &samples, CurvePoints &ends) {
  FUN_141cf82f0(source, &ends);
  bool resized = true;
  if (count == 0) {
    if (samples.data)
      samples.size = 0;
  } else if (count != samples.size) {
    if (count > samples.capacity) {
      if (samples.capacity == 0)
        resized = FUN_141b10ff0(&samples, count, sizeof(CurveSample));
      else
        resized = FUN_141b11070(&samples, count, samples.size, 0, 0,
                                sizeof(CurveSample));
      if (resized)
        samples.FUN_141cf8ac0(samples.size, count - samples.size);
    } else if (count >= samples.size) {
      samples.FUN_141cf8ac0(samples.size, count - samples.size);
    }
  }
  if (resized)
    samples.size = count;
  if (samples.size == 1) {
    samples[0].position.assign(ends[ends.size - 1]);
    samples[0].length = samples[0].position.distance(ends[0]);
    return;
  }
  for (unsigned i = 0; i < samples.size; ++i) {
    unsigned n = controls.size;
    unsigned sampleCount = samples.size;
    unsigned j = 0;
    CurvePoint p = {DAT_145c08da0, DAT_145c08da4, DAT_145c08da8};
    if (n) {
      const CurvePoint *point = static_cast<CurvePoint *>(controls.data);
      do {
        float w = FUN_141cf8220(&controls, n - 1, j,
                                float(i) / float(sampleCount - 1));
        CurvePoint weighted = {point->x * w, point->y * w, point->z * w};
        p.x += weighted.x;
        p.y += weighted.y;
        p.z += weighted.z;
        ++j;
        ++point;
      } while (j < n);
    }
    samples[i].position.assign(p);
    if (i)
      samples[i].length = samples[i - 1].length +
                          samples[i].position.distance(samples[i - 1].position);
  }
}
}   // namespace f4m_141cf8440

// @f4 0x141cf86e0
namespace f4m_141cf86e0 {
struct CurvePoint {
  float x, y, z;
  void assign(const CurvePoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  float distance(const CurvePoint &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
  }
};
extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
struct CurveSample {
  CurvePoint position;
  float length;
};
struct CurvePoints : BSTArrayHeapAllocator, BSTArrayBase {
  CurvePoint &operator[](unsigned i) const {
    return static_cast<CurvePoint *>(data)[i];
  }
};
extern bool FUN_141b10ff0(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool FUN_141b11070(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);
struct Samples : BSTArrayHeapAllocator, BSTArrayBase {
  void FUN_141cf8ac0(unsigned from, unsigned count);
  CurveSample &operator[](unsigned i) {
    return static_cast<CurveSample *>(data)[i];
  }
};
extern bool FUN_140797050(void *, CurvePoints *);
extern float FUN_141cf8220(const CurvePoints *, unsigned, unsigned, float);
void FUN_141cf86e0(void *source, unsigned count, const CurvePoints &controls,
                   Samples &samples, CurvePoints &ends) {
  FUN_140797050(source, &ends);
  bool resized = true;
  if (count == 0) {
    if (samples.data)
      samples.size = 0;
  } else if (count != samples.size) {
    if (count > samples.capacity) {
      if (samples.capacity == 0)
        resized = FUN_141b10ff0(&samples, count, sizeof(CurveSample));
      else
        resized = FUN_141b11070(&samples, count, samples.size, 0, 0,
                                sizeof(CurveSample));
      if (resized)
        samples.FUN_141cf8ac0(samples.size, count - samples.size);
    } else if (count >= samples.size) {
      samples.FUN_141cf8ac0(samples.size, count - samples.size);
    }
  }
  if (resized)
    samples.size = count;
  if (samples.size == 1) {
    samples[0].position.assign(ends[ends.size - 1]);
    samples[0].length = samples[0].position.distance(ends[0]);
    return;
  }
  for (unsigned i = 0; i < samples.size; ++i) {
    unsigned n = controls.size;
    unsigned sampleCount = samples.size;
    unsigned j = 0;
    CurvePoint p = {DAT_145c08da0, DAT_145c08da4, DAT_145c08da8};
    if (n) {
      const CurvePoint *point = static_cast<CurvePoint *>(controls.data);
      do {
        float w = FUN_141cf8220(&controls, n - 1, j,
                                float(i) / float(sampleCount - 1));
        CurvePoint weighted = {point->x * w, point->y * w, point->z * w};
        p.x += weighted.x;
        p.y += weighted.y;
        p.z += weighted.z;
        ++j;
        ++point;
      } while (j < n);
    }
    samples[i].position.assign(p);
    if (i)
      samples[i].length = samples[i - 1].length +
                          samples[i].position.distance(samples[i - 1].position);
  }
}
}   // namespace f4m_141cf86e0
