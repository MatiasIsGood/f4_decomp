// src/f4staging/f4blk_1408c0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408c1a50
namespace f4m_1408c1a50 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char DAT_145a5cfb8;

namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(DAT_145a5cfb8), flags(0) {}
};
inline float ClampRadius(float r) { return r > 0.0001f ? r : 0.0001f; }
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment &operator=(const Segment &s) {
    start = s.start;
    direction = s.direction;
    lengthSquared = s.lengthSquared;
    return *this;
  }
  Segment(const NiPoint3 &from, const NiPoint3 &to) {
    start = from;
    direction = to - from;
    lengthSquared = direction.LengthSquared();
  }
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const NiPoint3 &from, const NiPoint3 &to, float r)
      : axis(from, to), radius(r) {}
};
} // namespace CombatMathUtilities

class CombatState;
struct CombatRanges {
  char state[0x1b0];
  float maximum;
  float rangeState[2];
  float minimum;
};
class CombatController {
public:
  char controllerState[0x48];
  CombatState *state;
  CombatRanges *ranges;
};
class ActorState;
struct ActorStateMethods {
  void *stateMethods[16];
  float (*height)(const ActorState *);
};
class ActorState {
public:
  ActorStateMethods *methods;
  unsigned movement;
  unsigned weaponFlags : 1;
  unsigned weaponState : 3;
};
class Actor {
public:
  char referenceData[0x128];
  ActorState actorState;
  char actorData[0x328 - 0x138];
  CombatController *combatController;
};
class CameraAim {
public:
  char cameraData[0x720];
  NiPoint3 target;
};
extern float DAT_143720198;
extern Actor *DAT_1459d6fd0;
extern CameraAim *DAT_145aa4388;
extern NiPoint3 DAT_145c08da0;
class TESObjectREFR;
extern float FUN_1410b82a0(Actor *, TESObjectREFR *);
extern bool FUN_14089e230(const CombatController *);
extern bool FUN_14108d250(const CombatState *, NiPoint3 &);
extern float FUN_140d86590(const Actor *);
class CombatPositionMap {
protected:
  bool CreateLOF(Actor *, const NiPoint3 &,
                 CombatMathUtilities::Capsule &) const;
};
// src: PC_PDB_2019 0x1408c1a50
bool CombatPositionMap::CreateLOF(Actor *apActor, const NiPoint3 &arLocation,
                                  CombatMathUtilities::Capsule &arLOF) const {
  float range;
  if (apActor == DAT_1459d6fd0)
    range = FUN_1410b82a0(apActor, 0);
  else if (apActor->combatController &&
           FUN_14089e230(apActor->combatController)) {
    CombatRanges *ranges = apActor->combatController->ranges;
    range = ranges->maximum - ranges->minimum;
  } else
    range = 0;
  if (range < DAT_143720198)
    return false;
  NiPoint3 lofLocation;
  lofLocation = DAT_145c08da0;
  if (apActor == DAT_1459d6fd0 &&
      static_cast<int>(apActor->actorState.weaponState) >= 3)
    lofLocation = DAT_145aa4388->target;
  else if (!apActor->combatController ||
           !FUN_14108d250(apActor->combatController->state, lofLocation))
    return false;
  NiPoint3 from;
  from = arLocation;
  from.z += apActor->actorState.methods->height(&apActor->actorState);
  arLOF = CombatMathUtilities::Capsule(from, lofLocation,
                                       FUN_140d86590(apActor) * 0.5f);
  return true;
}
}   // namespace f4m_1408c1a50
