// src/f4staging/f4blk_141250000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141253590
namespace f4m_141253590 {
struct HandleBase;
struct HandleMethods {
  void *destructor;
  void (*release)(HandleBase *);
};
struct HandleBase {
  HandleMethods *methods;
  long references;
  void release() {
    if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0)
      methods->release(this);
  }
};
struct CameraActor;
struct ActorMethods {
  void *beforeCameraCheck[277];
  bool (*shouldPivotToFaceCamera)(CameraActor *);
};
struct CameraActor {
  ActorMethods *methods;
  char formState[24];
  HandleBase handle;
};
struct Camera;
extern CameraActor *DAT_1459d6fd0;
extern float DAT_143805190, DAT_143805178, DAT_145b5b6d4, DAT_143792ac0,
    DAT_1438050b4, DAT_143792aa8, DAT_143805340;
bool FUN_14124d2e0(Camera *, CameraActor **);
bool FUN_14124e7f0(Camera *, unsigned);
void FUN_1400d8970(float *, float, float);
float FUN_140d98240(CameraActor *);
void FUN_140d984a0(CameraActor *, float);
struct NiPoint2 {
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
  NiPoint2 operator*(float factor) const {
    NiPoint2 result(*this);
    result.x *= factor;
    result.y *= factor;
    return result;
  }
  void operator+=(const NiPoint2 &other) {
    x += other.x;
    y += other.y;
  }
};
struct ThirdPersonState {
  char stateHeader[0x18];
  Camera *camera;
  char targetState[0xa0];
  NiPoint2 freeRotation;
  char distanceState[0x38];
  float pitchZoomOffset;
  char interpolation[0x24];
  bool freeRotationEnabled;
  void HandleLookInput(const NiPoint2 &input);
};
// src: ThirdPersonState RTTI slot 21 and public modding headers
void ThirdPersonState::HandleLookInput(const NiPoint2 &input) {
  const float pi = 3.141592654f;
  CameraActor *actor = 0;
  if (FUN_14124d2e0(camera, &actor)) {
    if (freeRotationEnabled) {
      if (actor->methods->shouldPivotToFaceCamera(actor))
        freeRotation.x = 0;
      if (actor == DAT_1459d6fd0) {
        if (FUN_14124e7f0(camera, 12)) {
          freeRotation +=
              NiPoint2(input.x, -input.y) * DAT_143805190 * DAT_145b5b6d4;
        } else {
          freeRotation += input * DAT_143805178 * DAT_145b5b6d4;
          FUN_1400d8970(&freeRotation.x, -pi, pi);
          float base = FUN_140d98240(actor);
          float high = base + pi * 0.5f, low = base - pi * 0.5f;
          if (freeRotation.y > high)
            freeRotation.y = high;
          else if (!(freeRotation.y >= low))
            freeRotation.y = low;
          FUN_140d984a0(actor, -freeRotation.y);
          freeRotation.y = 0;
        }
      } else {
        freeRotation +=
            NiPoint2(input.x, -input.y) * DAT_143805178 * DAT_145b5b6d4;
        float high = -(DAT_1438050b4 * DAT_143792ac0),
              low = -(DAT_1438050b4 * DAT_143792aa8);
        if (freeRotation.y > high)
          freeRotation.y = high;
        else if (!(freeRotation.y >= low))
          freeRotation.y = low;
      }
    }
    float pitch = -FUN_140d98240(actor);
    if (actor != DAT_1459d6fd0)
      pitch = freeRotation.y;
    if (!(pitch >= 0))
      pitchZoomOffset = pitch * (-2.0f / pi) * DAT_143805340;
  }
  if (actor)
    actor->handle.release();
}
}   // namespace f4m_141253590

// @f4 0x1412538e0
namespace f4m_1412538e0 {
// FUN_1412538e0: applies a look/zoom input to a camera state.

struct Input_1412538e0
{
    float x;
    float y;
};

struct Settings_1412538e0
{
    char pad00[0x8a];
    bool enabled;           // 0x8a
};

struct State_1412538e0
{
    char pad00[0xc0];
    float yaw;              // 0xc0
    char pad0c4[0xe8 - 0xc4];
    float zoom;             // 0xe8
    float lastZoom;         // 0xec
    char pad0f0[0x104 - 0xf0];
    float zoomTravel;       // 0x104

    void FUN_1412538e0(const Input_1412538e0* input);
};

extern Settings_1412538e0* DAT_1459da218;
extern bool DAT_14379a678;
extern float DAT_1438051a8;
extern float DAT_143805130;
extern float DAT_143805178;
extern float DAT_145b5b6d4;

void State_1412538e0::FUN_1412538e0(const Input_1412538e0* input)
{
    if (DAT_1459da218->enabled) {
        float delta = DAT_1438051a8 * input->y;
        if (DAT_14379a678)
            delta *= -1.0f;
        zoom -= delta;
        if (zoom > 1.0f)
            zoom = 1.0f;
        else if (!(zoom >= DAT_143805130))
            zoom = DAT_143805130;
        float change = zoom - lastZoom;
        zoomTravel += change < 0.0f ? -change : change;
        lastZoom = zoom;
    }
    yaw += DAT_143805178 * input->x * DAT_145b5b6d4;
}
}   // namespace f4m_1412538e0

// @f4 0x1412539b0
namespace f4m_1412539b0 {
typedef int (*GetPlayerMode)(void* component);
typedef float (*GetPlayerAngle)(void* player);

extern unsigned char* DAT_145aa4388;
extern void* DAT_1458ceb28;
extern float DAT_145adb0d8;
extern float DAT_145adb0e0;

float FUN_140d98240(void* player);
void FUN_140d982c0(void* player, float angle);
void FUN_14124a360(void* camera, float relativeAngle, float otherAngle);
bool FUN_14124e7f0(void* camera, uint32_t state);

// src: REASONED wraps the relative player angle before applying it to the current camera state.
void ApplyWrappedPlayerCameraAngle(const unsigned char* state) {
    void* modeComponent = DAT_145aa4388 + 0x128;
    auto modeMethods = *static_cast<GetPlayerMode**>(modeComponent);
    if (modeMethods[36](modeComponent) != 3 || !FUN_14124e7f0(DAT_1458ceb28, 0)) {
        return;
    }
    auto playerMethods = *reinterpret_cast<GetPlayerAngle**>(DAT_145aa4388);
    const float playerAngle = playerMethods[199](DAT_145aa4388);
    float relativeAngle = *reinterpret_cast<const float*>(state + 0xC0) - playerAngle;
    const float otherAngle = FUN_140d98240(DAT_145aa4388);
    const float limit = DAT_145adb0e0;
    if (relativeAngle > limit) {
        relativeAngle -= DAT_145adb0d8;
    } else if (!(relativeAngle >= -limit)) {
        relativeAngle += DAT_145adb0d8;
    }
    FUN_14124a360(DAT_1458ceb28, relativeAngle, otherAngle);
    FUN_140d982c0(DAT_145aa4388, 0.0f);
}
}   // namespace f4m_1412539b0
