// src/f4staging/f4blk_141240000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1412456d0
namespace f4m_1412456d0 {
class BSFixedString {
public:
  const char *pString;
  bool operator==(const BSFixedString &arRHS) const { return pString == arRHS.pString; }
};
namespace UserEvents {
const BSFixedString &QRun();
}
extern const BSFixedString DAT_145adaf48, DAT_145adaf50, DAT_145adaf58, DAT_145adaf60, DAT_145adaf68;

class ButtonEvent {
public:
  virtual ~ButtonEvent();
  virtual void InputEventVirtual1();
  virtual const BSFixedString &QUserEvent() const;
  char pad08[0x24 - 0x08];
  mutable int eHandled;
  char pad28[0x30 - 0x28];
  unsigned idCode;
  char pad34[4];
  float value;
  float heldDownSecs;
  bool QReleased() const { return value == 0.0f && heldDownSecs >= 0.0f; }
};

struct InputManagerState {
  char pad[0x1aa];
  bool bFreeCameraGamepad;
};
extern InputManagerState *DAT_1458ceb28;

template <class T> struct BSTPointDefaultOps {};
template <class T, class Ops> class BSTPoint2 {
public:
  T x, y;
};
class TESCameraState {
public:
  virtual ~TESCameraState();
  char pad08[0x28 - 0x08];
};
class FreeCameraState : public TESCameraState {
public:
  NiPoint3 Translation;
  BSTPoint2<float, BSTPointDefaultOps<float> > Rotation;
  BSTPoint2<float, BSTPointDefaultOps<float> > UpDown;
  BSTPoint2<float, BSTPointDefaultOps<float> > LeftThumbstick;
  BSTPoint2<float, BSTPointDefaultOps<float> > RightThumbstick;
  short iWorldZDirection;
  bool bRunInput;
  bool bLockToZPlane;
  virtual void HandleEvent(const ButtonEvent *apEvent);
};

// src: PC_PDB_2019 0x1412456d0
void FreeCameraState::HandleEvent(const ButtonEvent *apEvent) {
  if (DAT_1458ceb28->bFreeCameraGamepad) {
    switch (apEvent->idCode) {
    case 9:
      UpDown.y = -apEvent->value;
      break;
    case 10:
      UpDown.x = apEvent->value;
      break;
    }
  } else {
    const BSFixedString &userEvent = apEvent->QUserEvent();
    if (userEvent == DAT_145adaf50)
      UpDown.y = -apEvent->value;
    else if (userEvent == DAT_145adaf48)
      UpDown.x = apEvent->value;
    else if (userEvent == UserEvents::QRun())
      bRunInput = !apEvent->QReleased();
    else if (userEvent == DAT_145adaf58)
      iWorldZDirection = !apEvent->QReleased();
    else if (userEvent == DAT_145adaf60)
      iWorldZDirection = apEvent->QReleased() ? 0 : -1;
    else if (userEvent == DAT_145adaf68 && apEvent->QReleased())
      bLockToZPlane = !bLockToZPlane;
  }
  apEvent->eHandled = 2;
}
}   // namespace f4m_1412456d0

// @f4 0x141245bb0
namespace f4m_141245bb0 {
struct CameraVector2 {
    float x, y;
    void scale(float factor) {
        x *= factor;
        y *= factor;
    }
    CameraVector2() {}
    CameraVector2(float a, float b) : x(a), y(b) {}
};
struct CameraPoint {
    float x, y, z;
    CameraPoint &operator*=(float factor) {
        x *= factor;
        y *= factor;
        z *= factor;
        return *this;
    }
    CameraPoint &operator+=(const CameraPoint &delta) {
        x += delta.x;
        y += delta.y;
        z += delta.z;
        return *this;
    }
};
struct CameraControls {
    unsigned char controlState[0x44];
    CameraVector2 left, right;
};
struct CameraInput {
    unsigned char inputState[0x1aa];
    bool usingController;
};
extern CameraInput *DAT_1458ceb28;
extern CameraControls *DAT_1459da218;
struct CameraSetting {
    void *dispatch;
    union {
        float number;
        unsigned word;
    } value;
    const char *name;
};
extern CameraSetting DAT_1438048e8, DAT_143804918, DAT_143804900;
extern float DAT_145b5b6d4, DAT_1438048e0;
extern void FUN_14018a1b0(float *sine, float *cosine, float radians);
extern const __m128 DAT_142c5aeb0, DAT_142c5af30, DAT_142c86a60;
struct RotationMatrix {
    __m128 x, y, z, w;
    static RotationMatrix aroundZ(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        FUN_14018a1b0(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        matrix.x = _mm_unpacklo_ps(c, s);
        matrix.y = _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DAT_142c5af30);
        matrix.z = _mm_setr_ps(0, 0, 1, 0);
        matrix.w = _mm_set_ps(1, 0, 0, 0);
        return matrix;
    }
    static RotationMatrix aroundX(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        FUN_14018a1b0(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        matrix.x = DAT_142c5aeb0;
        matrix.y = _mm_shuffle_ps(c, s, 0xc3);
        matrix.z = _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DAT_142c86a60);
        matrix.w = _mm_set_ps(1, 0, 0, 0);
        return matrix;
    }
};

struct PackedRow {
    __m128 lanes;
    PackedRow() {}
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const {
        return _mm_mul_ps(lanes, v.lanes);
    }
    PackedRow &operator+=(PackedRow v) {
        lanes = _mm_add_ps(lanes, v.lanes);
        return *this;
    }
    template <int N> PackedRow splat() const {
        return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
    }
};

struct CameraMatrix {
    PackedRow x, y, z;
    void set(const RotationMatrix &basis) {
        x = basis.x;
        y = basis.y;
        z = basis.z;
    }
    CameraPoint operator*(const CameraPoint &v) const {
        CameraPoint result = {
            x.lanes.m128_f32[0] * v.x + y.lanes.m128_f32[0] * v.y + z.lanes.m128_f32[0] * v.z,
            x.lanes.m128_f32[1] * v.x + y.lanes.m128_f32[1] * v.y + z.lanes.m128_f32[1] * v.z,
            x.lanes.m128_f32[2] * v.x + y.lanes.m128_f32[2] * v.y + z.lanes.m128_f32[2] * v.z};
        return result;
    }
    CameraMatrix operator*(const CameraMatrix &other) const {
        CameraMatrix result;
        result.x = other.transform(x);
        result.y = other.transform(y);
        result.z = other.transform(z);
        return result;
    }
    PackedRow transform(PackedRow v) const {
        PackedRow a = x * v.splat<0>();
        PackedRow b = y * v.splat<1>();
        PackedRow c = z * v.splat<2>();
        PackedRow sum = a;
        sum += b;
        sum += c;
        return sum;
    }
};
extern const CameraMatrix DAT_143848810;

struct FreeCameraState {
    unsigned char state[0x28];
    CameraPoint translation;
    CameraVector2 rotation, upDown, leftThumbstick, rightThumbstick;
    short worldZDirection;
    bool runInput, lockToZPlane;
    void UpdateMovement();
};
static inline void wrapAngle(float &angle, float period) {
    if (period >= 0.0f) {
        if (angle > period)
            angle = fmodf(angle, period);
        else if (angle < 0.0f)
            angle = fmodf(angle, period) + period;
    }
}

// src: FreeCameraState layout and call from its update method
void FreeCameraState::UpdateMovement() {
    float speed = DAT_1438048e8.value.number;
    if (runInput)
        speed *= DAT_143804918.value.number;
    CameraPoint movement;
    movement.z = upDown.x + upDown.y;
    CameraVector2 look;
    if (DAT_1458ceb28->usingController) {
        movement.x = leftThumbstick.x;
        movement.y = leftThumbstick.y;
        look = CameraVector2(rightThumbstick.x, rightThumbstick.y);
    } else {
        movement.x = DAT_1459da218->left.x;
        movement.y = DAT_1459da218->left.y;
        look = DAT_1459da218->right;
    }
    float period = DAT_1438048e0;
    float sensitivity = DAT_145b5b6d4 * DAT_143804900.value.number;
    look.scale(sensitivity);
    rotation.y += look.x;
    rotation.x -= look.y;
    wrapAngle(rotation.x, period);
    wrapAngle(rotation.y, period);

    movement *= speed;
    CameraMatrix yaw, pitch = DAT_143848810;
    CameraMatrix turn = pitch;
    yaw.set(RotationMatrix::aroundZ(-rotation.y));
    if (!lockToZPlane) {
        turn.set(RotationMatrix::aroundX(-rotation.x));
        pitch = turn;
    }
    CameraMatrix view = pitch * yaw;
    CameraPoint delta = view * movement;
    if (worldZDirection) {
        delta.z = worldZDirection * DAT_1438048e8.value.number;
        if (runInput)
            delta.z *= DAT_143804918.value.number;
    }
    translation += delta;
}
}   // namespace f4m_141245bb0
