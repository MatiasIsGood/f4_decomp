// src/f4staging/f4blk_140f40000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140f437f0
namespace f4m_140f437f0 {
struct NiPoint2 {
  float x, y;
  void scale(float f) {
    x *= f;
    y *= f;
  }
};
struct LookHandler {
  char handlerState[0x20];
  float thumbstickMaxedSec;
};
struct PlayerControls {
  char controlState[0x5c];
  NiPoint2 previousMotion;
  char handlers[0x184];
  LookHandler *lookHandler;
};
struct InputDeviceManager;
struct CameraState;
extern InputDeviceManager *DAT_145a5f668;
extern CameraState *DAT_145aa4388;
extern bool FUN_141b2bf40(InputDeviceManager *);
extern bool FUN_140024370(CameraState *);
extern void FUN_140f45e90(NiPoint2 *, float);
extern bool DAT_14379a678;
extern float DAT_14379a6a8, DAT_14379a6c0, DAT_14379a6f0, DAT_14379a708,
    DAT_14379a720;
extern float DAT_14379a738, DAT_14379a750, DAT_14379a768, DAT_14379a780,
    DAT_14379a798;
extern float DAT_14379a7b0, DAT_14379a7c8, DAT_14379a7e0, DAT_14379a810,
    DAT_14379a828;
extern float DAT_14379a990, DAT_14379a9a8, DAT_145b5b6d4;
extern NiPoint2 DAT_145c08fd8;
static inline float clamp(float v, float low, float high) {
  return v > high ? high : v < low ? low : v;
}
void FUN_140f437f0(PlayerControls *controls, NiPoint2 &look, NiPoint2 *raw) {
  if (DAT_14379a678)
    look.y *= -1.0f;
  if (FUN_141b2bf40(DAT_145a5f668)) {
    FUN_140f45e90(&look, DAT_14379a9a8);
    if (raw) {
      raw->x = clamp(look.x, -1, 1);
      raw->y = clamp(look.y, -1, 1);
    }
    float length = sqrtf(look.x * look.x + look.y * look.y);
    if (length > 1.e-6f) {
      float inv = 1.f / length;
      look.x *= inv;
      look.y *= inv;
    } else {
      look.x = look.y = 0.0f;
      length = 0.0f;
    }
    float square = length * length;
    float response = DAT_14379a738 * length;
    response += DAT_14379a750 * square;
    response += DAT_14379a768 * length * square;
    response += DAT_14379a780 * square * square;
    look.scale(response);
    if (length > 0)
      look.scale(powf(length, DAT_14379a7e0));
    if (controls->lookHandler &&
        controls->lookHandler->thumbstickMaxedSec > 0.0f) {
      float ratio = DAT_14379a6a8 / DAT_14379a6c0;
      float duration = DAT_14379a798 * ratio;

      {
        float held = controls->lookHandler->thumbstickMaxedSec;
        float elapsed = duration < held ? duration : held;
        float maximum = DAT_14379a7b0 * ratio;
        float factor = maximum >= 1.0f ? maximum : 1.0f;
        look.x *= 1.0f + ((1.0f / duration) * elapsed) * (factor - 1.0f);
      }
      {
        float held = controls->lookHandler->thumbstickMaxedSec;
        float elapsed = duration < held ? duration : held;
        float maximum = DAT_14379a7c8 * ratio;
        float factor = maximum >= 1.0f ? maximum : 1.0f;
        look.y *= 1.0f + ((1.0f / duration) * elapsed) * (factor - 1.0f);
      }
    }
    if (DAT_14379a990 > 0.0f) {
      float t = clamp(
          (1.0f / (1.0f - DAT_14379a990)) * (length - DAT_14379a990), 0, 1);
      look.scale(1.0f + (DAT_14379a6c0 - 1.0f) * t);
    }
  } else {
    if (raw) {
      float inverse = 1.0f / (DAT_14379a810 > 0.0f ? DAT_14379a810 : 1.0f);
      raw->x = clamp(inverse * look.x, -1, 1);
      raw->y = clamp(inverse * look.y, -1, 1);
    }
    if (DAT_145b5b6d4 == 0.0f)
      look = DAT_145c08fd8;
    else {
      look.x *= DAT_14379a6f0 * DAT_14379a708 / DAT_145b5b6d4;
      look.y *= DAT_14379a720 * DAT_14379a6f0 / DAT_145b5b6d4;
    }
    if (FUN_140024370(DAT_145aa4388) &&
        (controls->previousMotion.x != DAT_145c08fd8.x ||
         controls->previousMotion.y != DAT_145c08fd8.y))
      look.scale(DAT_14379a828);
  }
}
}   // namespace f4m_140f437f0
