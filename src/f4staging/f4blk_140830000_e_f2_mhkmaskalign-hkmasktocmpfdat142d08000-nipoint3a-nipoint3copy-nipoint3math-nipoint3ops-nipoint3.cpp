// src/f4staging/f4blk_140830000_e_f2_mhkmaskalign-hkmasktocmpfdat142d08000-nipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d08000
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include "NiMatrix3.h"
#include "NiPointer.h"

// @f4 0x14083e560
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14083e560 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d08000

class bhkNPCollisionObject;
extern bhkNPCollisionObject *FUN_140e78eb0(const AIProcess *self);
extern bool FUN_141d810c0(const bhkNPCollisionObject *self, hkAabb &arAabbOut);
extern const __m128 DAT_142c68f70;

struct ReferenceBoundsSlots {
  void *formAndReferenceMethods[147];
  // Both virtual queries return a point through the second argument.
  NiPoint3 *(*GetBoundMin)(const TESObjectREFR *, NiPoint3 *);
  NiPoint3 *(*GetBoundMax)(const TESObjectREFR *, NiPoint3 *);
};

static inline const ReferenceBoundsSlots &boundsMethods(const TESObjectREFR &ref) {
  return **reinterpret_cast<const ReferenceBoundsSlots *const *>(&ref);
}

static inline AIProcess *getProcess(const Actor &actor) { return actor.pCurrentProcess; }

namespace VATSCamera {
// src: PC_PDB_2019 0x14083fac0
// @f4-second-body 0x14083fac0
bool GetBoundValues(const TESObjectREFR &arRefr, NiPoint3 &arCenter, float &arMaxExtent) {
  const float unitsPerMeter = 69.99125f;
  const float margin = 30.0f;
  const Actor *actor = arRefr.cFormType == 0x41 ? static_cast<const Actor *>(&arRefr) : 0;
  AIProcess *process = actor ? getProcess(*actor) : 0;
  if (process) {
    bhkNPCollisionObject *poseBound = FUN_140e78eb0(process);
    hkAabb aabb;
    if (poseBound && FUN_141d810c0(poseBound, aabb)) {
      hkVector4f extents, center;
      aabb.getExtents(extents);
      aabb.getCenter(center);
      arMaxExtent = extents.horizontalMax<3>().getReal() * unitsPerMeter + margin;
      arCenter.x = center.getComponent(0).getReal() * unitsPerMeter;
      arCenter.y = center.getComponent(1).getReal() * unitsPerMeter;
      arCenter.z = center.getComponent(2).getReal() * unitsPerMeter;
      return true;
    }
    return false;
  }

  NiPoint3 result;
  __declspec(align(16)) const NiPoint3A boundMin(*boundsMethods(arRefr).GetBoundMin(&arRefr, &result));
  __declspec(align(16)) const NiPoint3A boundMax(*boundsMethods(arRefr).GetBoundMax(&arRefr, &result));
  arCenter = NiPoint3A(
      _mm_mul_ps(_mm_add_ps(_mm_load_ps(&boundMin.x), _mm_load_ps(&boundMax.x)), DAT_142c68f70));
  arCenter += arRefr.data.Location;
  __declspec(align(16)) NiPoint3A extents(
      _mm_sub_ps(_mm_load_ps(&boundMax.x), _mm_load_ps(&boundMin.x)));
  float maximum = extents.x > extents.y ? extents.x : extents.y;
  arMaxExtent = (maximum > extents.z ? maximum : extents.z) + margin;
  return true;
}
}

// Actor::IsOnMovingObject reads the actor and a minimum speed flag.
extern bool FUN_140d72ae0(Actor const *self, bool aCheckMinimumSpeed);
class PlayerCamera {
public:
  void Get1stPersonCameraPosition(NiPoint3 &);
};
extern Actor *DAT_145aa4388;
extern PlayerCamera *DAT_1458ceb28;
extern unsigned DAT_146541f68, DAT_146541f6c;
extern const float DAT_14374d430, DAT_1438c7bd8, DAT_14374d490;
namespace MovementUtils {
float ComputePitchFromVector(const NiPoint3 &);
float ComputeHeadingFromVector(const NiPoint3 &);
}
namespace BSSpring {
template <class T> class SpringState {
public:
  T Position, Velocity;
  float fSpringConstant;
  void Simulate(float, const T &);
};
template <> inline void SpringState<float>::Simulate(float afTimeDeltaSec, const float &arTarget) {
  const float delta = Position - arTarget;
  const float omega = sqrtf(fSpringConstant);
  const float decay = expf(-(omega * afTimeDeltaSec));
  const float offset = (delta + (Velocity + omega * delta) * afTimeDeltaSec) * decay;
  Velocity = (Velocity - (Velocity * omega + fSpringConstant * delta) * afTimeDeltaSec) * decay;
  Position = arTarget + offset;
}
}

namespace VATSCamera {
struct StateOutput {
  NiMatrix3 Rotation;
  NiPoint3 Translation;
  float fFOV;
};
class ModFuncLookAtRefr {
public:
  struct Data {
    const NiPointer<TESObjectREFR> &spTarget;
    BSSpring::SpringState<NiPoint3> &rPositionSpring;
    BSSpring::SpringState<float> &rMaxExtentSpring;
    float fTimeDelta;
  };
  static void Execute(StateOutput &, Data &);
};

// src: PC_PDB_2019 0x14083e560
void ModFuncLookAtRefr::Execute(StateOutput &arOutput, Data &arInput) {
  float fmaxExtent;
  NiPoint3 targetPos;
  TESObjectREFR *target = arInput.spTarget;
  if (!target || !GetBoundValues(*target, targetPos, fmaxExtent))
    return;
  arInput.rMaxExtentSpring.Simulate(arInput.fTimeDelta, fmaxExtent);
  const float extent = arInput.rMaxExtentSpring.Position;
  arInput.rPositionSpring.Simulate(arInput.fTimeDelta, targetPos);
  const NiPoint3 &pos = arInput.rPositionSpring.Position;
  NiPoint3 targetDir;
  NiPoint3 direction = pos - arOutput.Translation;
  float distance =
      sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
  if (distance > 0.000001f) {
    const float k = 1.0f / distance;
    direction *= k;
    targetDir = direction;
  } else {
    targetDir = NiPoint3(0, 0, 0);
    distance = 0;
  }
  arOutput.Rotation.FromEulerAnglesZXY(MovementUtils::ComputeHeadingFromVector(targetDir),
                                       -MovementUtils::ComputePitchFromVector(targetDir), 0.0f);
  float fov = atanf(extent * 0.5f / distance) * DAT_14374d430 * 2.0f;
  const float aspect = float(DAT_146541f68) / float(DAT_146541f6c);
  fov *= aspect > 1.0f ? aspect : 1.0f;
  if (fov > DAT_1438c7bd8)
    fov = DAT_1438c7bd8;
  else if (fov < DAT_14374d490)
    fov = DAT_14374d490;
  arOutput.fFOV = fov;
  if (FUN_140d72ae0(DAT_145aa4388, false)) {
    DAT_1458ceb28->Get1stPersonCameraPosition(arOutput.Translation);
    NiPoint3 &position = arOutput.Translation;
    position += DAT_145aa4388->data.Location;
  }
}
}
}   // namespace f4m_14083e560
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
