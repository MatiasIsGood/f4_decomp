// src/f4staging/f4blk_141c40000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c41e90
namespace f4m_141c41e90 {
struct NiPoint3 {
  float x, y, z;
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct NiPosData {
  char object[0x10];
  unsigned count;
  unsigned char *keys;
  int type;
  unsigned char stride;
};
typedef void (*Derivative)(float, const void *, const void *, NiPoint3 &);
extern Derivative DAT_145c0adf0[];
struct NiPathController {
  char controller[0x58];
  NiPosData *path;
  void *percentageData;
  float *lengths;
  float totalLength;
  unsigned count() const { return path ? path->count : 0; }
  float FUN_141c42300(unsigned first, unsigned next, float t);
};
void FUN_141c41e90(NiPathController *controller, float progress,
                   unsigned &first, unsigned &next, float &parameter) {
  unsigned count = controller->count();
  if (progress == 0.0f) {
    first = 0;
    next = 1;
    parameter = 0.0f;
    return;
  }
  if (progress < 0.0f)
    progress = fmodf(progress, 1.0f) + 1.0f;
  if (progress == 1.0f) {
    first = count - 2;
    next = count - 1;
    parameter = 1.0f;
    return;
  }
  if (progress > 1.0f)
    progress = fmodf(progress, 1.0f);
  float distance = progress * controller->totalLength;
  float localDistance = 0.0f, t = 0.0f;
  unsigned lower = 0, upper = 1;
  for (; lower < count - 1; ++lower, ++upper) {
    if (distance <= controller->lengths[upper]) {
      localDistance = distance - controller->lengths[lower];
      t = localDistance /
          (controller->lengths[upper] - controller->lengths[lower]);
      break;
    }
  }
  for (int iteration = 0; iteration < 32; ++iteration) {
    float error = controller->FUN_141c42300(lower, upper, t) - localDistance;
    if (fabsf(error) <= 0.0001f)
      break;
    NiPosData *path = controller->path;
    unsigned char *keys;
    int type;
    unsigned char stride;
    if (path) {
      type = path->type;
      stride = path->stride;
      keys = path->keys;
    } else {
      type = 0;
      keys = 0;
      stride = 0;
    }
    NiPoint3 velocity;
    DAT_145c0adf0[type](t, keys + lower * stride, keys + upper * stride,
                        velocity);
    t -= error / velocity.length();
  }
  first = lower;
  next = upper;
  parameter = t;
}
}   // namespace f4m_141c41e90
