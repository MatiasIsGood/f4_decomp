// src/f4staging/f4blk_1404a0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1404a51e0
namespace f4m_1404a51e0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float normalize() {
    float len = sqrtf(x * x + y * y + z * z);
    if (len > 1.0e-6f) {
      float inv = 1.0f / len;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
      len = 0;
    }
    return len;
  }
};
extern const NiPoint3 DAT_145c08da0;
struct Rotation {
  float matrix[3][4];
  void FUN_141b926f0(float &, float &, float &) const;
};
struct SceneNode {
  char nodeFields[0xa0];
  NiPoint3 position;
};
struct AlternateView {
  char viewFields[0x70];
  Rotation rotation;
};
struct View {
  char viewFields[0x30];
  Rotation rotation;
  char viewState[0x128 - 0x60];
  AlternateView **views;
  unsigned short capacity, count;
};
struct ShotState {
  char stateFields[0x44];
  NiPoint3 fallback;
  char offsets[0x98 - 0x50];
  float angles[3];
  char tracking[0xd0 - 0xa4];
  SceneNode *origin;
  void *trackingData;
  SceneNode *target;
  char positioning[0xf8 - 0xe8];
  View *view;
  char viewSettings[0x128 - 0x100];
  unsigned char mode;
};
struct PlayerCamera {
  void FUN_14124abe0(float, float, float);
};
extern ShotState *DAT_1436eb8d0;
extern PlayerCamera *DAT_1458ceb28;
extern float DAT_1436eb91c;
struct BGSCameraShot {
  char settings[0x84];
  float targetPercentBetweenActors;
  float nearTargetDistance, locationSpring, targetSpring;
  NiPoint3 FUN_1404a51e0() const;
};
NiPoint3 BGSCameraShot::FUN_1404a51e0() const {
  NiPoint3 position = DAT_145c08da0;
  ShotState *state = DAT_1436eb8d0;
  if (state->target) {
    if (targetPercentBetweenActors > 0) {
      position = state->origin->position;
      NiPoint3 direction = state->target->position - position;
      float length = direction.normalize();
      position += direction * length * targetPercentBetweenActors * 0.01f;
    } else if (targetSpring > 0)
      position = state->fallback;
    else
      position = state->target->position;
  }
  float pitch = 0, roll = 0, yaw = 0;
  if (state->mode == 1 && state->view) {
    View *v = state->view;
    AlternateView *c = v->count > 0 ? v->views[0] : 0;
    if (c)
      c->rotation.FUN_141b926f0(yaw, pitch, roll);
    else
      v->rotation.FUN_141b926f0(yaw, pitch, roll);
  }
  float offsetRadians[3];
  for (int i = 0; i < 3; ++i)
    offsetRadians[i] = DAT_1436eb8d0->angles[i];
  for (int i = 0; i < 3; ++i)
    offsetRadians[i] = offsetRadians[i] * DAT_1436eb91c;
  DAT_1458ceb28->FUN_14124abe0(offsetRadians[0] + pitch,
                               offsetRadians[1] + roll, offsetRadians[2] + yaw);
  return position;
}
}   // namespace f4m_1404a51e0
