// src/f4staging/f4blk_142560000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>

// @f4 0x142569550
namespace f4m_142569550 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 &operator*=(float a) {
    x *= a;
    y *= a;
    z *= a;
    return *this;
  }
  float length() const { return sqrtf(x * x + y * y + z * z); }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) PathVector : NiPoint3 {
  PathVector() {}
  PathVector(float a, float b, float c) : NiPoint3(a, b, c) {}
  PathVector operator+(const PathVector &p) const {
    PathVector sum;
    _mm_store_ps(&sum.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
    return sum;
  }
  PathVector &operator=(const PathVector &p) {
    _mm_store_ps(&x, _mm_load_ps(&p.x));
    return *this;
  }
};
struct MovementParameters {
  virtual ~MovementParameters();
  virtual float speed() const;
  long refCount;
};
struct ParameterRef {
  MovementParameters *value;
  ParameterRef(const ParameterRef &rhs) : value(rhs.value) {
    if (value)
      _InterlockedIncrement(&value->refCount);
  }
  void reset() {
    if (value) {
      MovementParameters *old = value;
      value = 0;
      if (!_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
  ParameterRef &operator=(const ParameterRef &p) {
    MovementParameters *old = value;
    if (p.value != old) {
      if (p.value)
        _InterlockedIncrement(&p.value->refCount);
      value = p.value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
};
struct MovementRequest {
  char requestData[0x83];
  unsigned char mode;
  char pathOptions[0x7c];
  ParameterRef parameters;
};
struct PathKnot {
  NiPoint3 position;
  char pathData[60];
};
struct MovementPath {
  char pathState[0x90];
  PathKnot *knots;
};
struct FollowerInput {
  PathVector position, rotation;
  MovementRequest *request;
  MovementPath *path;
};
struct Motion {
  PathVector angles;
  float speed;
};
struct WeightedMotion {
  float weight;
  Motion motion;
};
struct WeightedParameters {
  float weight;
  ParameterRef parameters;
  WeightedParameters(const ParameterRef &p, float w)
      : weight(w), parameters(p) {}
};
struct FollowerOutput {
  WeightedMotion movement;
  float targetWeight;
  NiPoint3 target;
  WeightedParameters motionParameters;
  char timing[0x10];
  float distance, stopDistance;
  char movementState[8];
  bool steer, specialMode;
};
extern const float DAT_142c48d60;
extern float DAT_1438ad780;
extern const NiPoint3 DAT_1438487e0;
struct PathFollowerStateShortcut {
  virtual ~PathFollowerStateShortcut();
  char followerState[0x10];
  float time;
  unsigned first, selected;
  bool shortcut;
  virtual int FUN_142569550(const FollowerInput &, FollowerOutput &);
};
extern bool FUN_1425698e0(PathFollowerStateShortcut *, const FollowerInput &);
// src: RTTI identifies PathFollowerStateShortcut.
int PathFollowerStateShortcut::FUN_142569550(const FollowerInput &input,
                                             FollowerOutput &out) {
  enum StateUpdate { Continue, Handled };
  StateUpdate handled = Continue;
  FUN_1425698e0(this, input);
  const PathVector origin = input.position + PathVector(0, 0, 128);
  const PathKnot *knot = input.path->knots + selected;
  if (knot) {
    NiPoint3 direction = (knot->position + NiPoint3(0, 0, 128)) - origin;
    float distance = direction.length();
    if (distance > 0.f) {
      direction *= 1.f / distance;
      float speed = input.request->parameters.value->speed();
      if (shortcut) {
        if (distance <= DAT_1438ad780) {
          handled = Handled;
          shortcut = false;
        }
        out.distance = distance;
        out.stopDistance = 0;
        const bool specialMode = (input.request->mode & 3) == 1;
        out.steer = true;
        out.specialMode = specialMode;
      } else {
        speed = 0;
        handled = Handled;
        out.steer = false;
      }
      Motion desired;
      desired.speed = speed;
      desired.angles.x = -atan2f(direction.z, sqrtf(direction.x * direction.x +
                                                    direction.y * direction.y));
      desired.angles.y = 0;
      desired.angles.z = atan2f(direction.x, direction.y);
      WeightedMotion command;
      command.weight = DAT_142c48d60;
      command.motion = desired;
      out.movement = command;
    }
  }
  WeightedParameters weighted(input.request->parameters, 1.f);
  out.motionParameters.weight = weighted.weight;
  out.motionParameters.parameters = weighted.parameters;
  weighted.parameters.reset();
  NiPoint3 target = DAT_1438487e0;
  out.targetWeight = .5f;
  out.target = target;
  return handled;
}
}   // namespace f4m_142569550
