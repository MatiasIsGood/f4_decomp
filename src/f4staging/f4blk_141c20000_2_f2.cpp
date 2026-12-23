// src/f4staging/f4blk_141c20000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c22f10
namespace f4m_141c22f10 {
struct PathVector {
  float x, y, z;
};
struct PositionData {
  void *objectState[2];
  unsigned count;
  unsigned char *keys;
  int type;
  unsigned char stride;
};
struct AnimationPath {
  void *interpolatorState[5];
  PositionData *data;
  void *percentData;
  float *lengths;
  float totalLength;
};
extern float FUN_141c23380(AnimationPath *, unsigned, unsigned, float);
typedef void (*PathDerivative)(float, const void *, const void *, PathVector &);
extern PathDerivative DAT_145c0adf0[];
void FUN_141c22f10(AnimationPath *path, float fraction, unsigned &first,
                   unsigned &second, float &position) {
  unsigned count = path->data ? path->data->count : 0;
  if (fraction == 0.0f) {
    first = 0;
    second = 1;
    position = 0.0f;
    return;
  }
  if (fraction < 0.0f)
    fraction = fmodf(fraction, 1.0f) + 1.0f;
  if (fraction == 1.0f) {
    first = count - 2;
    second = count - 1;
    position = 1.0f;
    return;
  }
  if (fraction > 1.0f)
    fraction = fmodf(fraction, 1.0f);
  float distance = fraction * path->totalLength;
  float localDistance = 0.0f, t = 0.0f;
  unsigned start = 0, end = 1;
  for (; start < count - 1; ++start, ++end) {
    if (distance <= path->lengths[end]) {
      localDistance = distance - path->lengths[start];
      t = localDistance / (path->lengths[end] - path->lengths[start]);
      break;
    }
  }
  for (int i = 0; i < 32; ++i) {
    float error = FUN_141c23380(path, start, end, t) - localDistance;
    if (fabsf(error) <= 0.0001f)
      break;
    unsigned char *keys = 0;
    int type;
    unsigned char stride;
    if (path->data) {
      type = path->data->type;
      stride = path->data->stride;
      keys = path->data->keys;
    } else {
      type = 0;
      stride = 0;
    }
    PathVector derivative;
    DAT_145c0adf0[type](t, keys + start * stride, keys + end * stride,
                        derivative);
    t -= error /
         sqrtf(derivative.x * derivative.x + derivative.y * derivative.y +
               derivative.z * derivative.z);
  }
  first = start;
  second = end;
  position = t;
}
}   // namespace f4m_141c22f10
