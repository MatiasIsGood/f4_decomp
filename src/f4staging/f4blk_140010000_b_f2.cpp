// src/f4staging/f4blk_140010000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14001b110
namespace f4m_14001b110 {
struct ActorState {
  void *methods;
  unsigned movementFlags, stance;
  float readSpeed() const {
    struct StateMethods {
      void *other[5];
      float (*speed)(const ActorState *);
    };
    return static_cast<const StateMethods *>(methods)->speed(this);
  }
  bool FUN_140e23070(unsigned short mask) const;
  float FUN_1424cbbc0(float speed) const;
};
struct ActorHandle {
  unsigned value;
  ActorHandle(const ActorHandle &h) : value(h.value) {}
};
struct RangeActor {
  char reference[0x128];
  ActorState state;
  char actorData[0x34c];
  unsigned flags;
  ActorHandle FUN_140d89690() const;
};
extern bool FUN_1409cc980(RangeActor *), FUN_140024370(RangeActor *);
struct RangeProfile {
  float maximum, nearMinimum, farMinimum, farMaximum, playerMinimum;
  float nearDistance, middleDistance, farDistance, response, damping;
};
extern RangeProfile DAT_1436cc0e0, DAT_1436cc108;
extern RangeActor *DAT_1459d6fd0;
struct RangeOverride {
  char handleState[12];
  float offset, scale;
};
struct RangeOverrides;
extern RangeOverrides *DAT_1458ceb20;
extern RangeOverride *FUN_14001a300(RangeOverrides *, const ActorHandle &);
inline float larger(float lhs, float rhs) { return lhs > rhs ? lhs : rhs; }
inline float smaller(float lhs, float rhs) { return lhs < rhs ? lhs : rhs; }
inline float interpolate(float from, float to, float factor) {
  return from + (to - from) * factor;
}
inline float clampFraction(float v) {
  if (v > 1.0f)
    return 1.0f;
  if (v < 0.0f)
    return 0.0f;
  return v;
}
float FUN_14001b110(RangeActor *actor, RangeActor *other, float deltaTime,
                    float distance, bool limitPlayer) {
  unsigned kind =
      ((other->state.stance & 0x3800) == 0x800) &&
              (!other->state.FUN_140e23070(0x400) || FUN_1409cc980(other)) &&
              (!FUN_140024370(other))
          ? true
          : false;
  RangeProfile profile = kind ? DAT_1436cc108 : DAT_1436cc0e0;
  float current = actor->state.FUN_1424cbbc0(actor->state.readSpeed());
  float target = actor->state.FUN_1424cbbc0(other->state.readSpeed());
  float desired;
  if (distance > profile.middleDistance) {
    float lowerBound =
        target > 0 ? larger(target, profile.farMinimum) : profile.farMinimum;
    float upperBound = larger(target, lowerBound);
    float t = clampFraction((distance - profile.middleDistance) /
                            (profile.farDistance - profile.nearDistance));
    desired = interpolate(upperBound, profile.farMaximum, t);
  } else {
    RangeOverrides *overrides = DAT_1458ceb20;
    RangeOverride *adjust = FUN_14001a300(overrides, actor->FUN_140d89690());
    float start =
        target > 0.0f
            ? (target > profile.nearMinimum ? target : profile.nearMinimum)
            : 1.0f;
    float end =
        (adjust && (adjust->offset != 0.0f || adjust->scale != 1.0f) ? 3.0f
                                                                     : 1.0f) *
        target;
    end = larger(end, start);
    float t = clampFraction((distance - profile.nearDistance) /
                            (profile.farDistance - profile.nearDistance));
    desired = interpolate(start, end, t);
  }
  float result = current + ((desired - current) * profile.response -
                            profile.damping * current) *
                               deltaTime;
  float bounded = 0.0f;
  if (result >= 0.0f)
    bounded = result;
  result = bounded;
  if (other != DAT_1459d6fd0) {
    result = smaller(result, profile.maximum);
  } else if ((actor->flags & 1)) {
    if (!limitPlayer) {
      result = desired;
    } else {
      result = smaller(result, profile.maximum);
    }
  } else {
    result = larger(desired, profile.playerMinimum);
  }
  return result > 1.0f ? result : 1.0f;
}
}   // namespace f4m_14001b110
