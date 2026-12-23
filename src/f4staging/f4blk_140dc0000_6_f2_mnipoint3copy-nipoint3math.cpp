// src/f4staging/f4blk_140dc0000_6_f2_mnipoint3copy-nipoint3math.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x140dc6c20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
namespace f4m_140dc6c20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct ActorMovementMethods {
  void *baseMethods[90];
  bool (*DoesFloat)(const Actor *);
};
extern void FUN_140e73990(AIProcess *self, float afSpeed);
extern void FUN_140e73a30(AIProcess *self, float afDirection);
extern void FUN_140e73a70(AIProcess *self, float afPitch);
extern void FUN_140e73ab0(AIProcess *self, float afRoll);
extern void FUN_140e73af0(AIProcess *self, float afRotationSpeed);
extern void FUN_140e73b30(AIProcess *self, float afRotationSpeed);
extern void FUN_140e73b70(AIProcess *self, float afRotationSpeed);
extern bool FUN_1404de3d0(const Actor *);
extern bool FUN_141b8f6d0(const NiPoint3 *);
extern const NiPoint3 DAT_145c08da0, DAT_1437925f0;
namespace MovementUtils {
float ComputeHeadingOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
float ComputePitchOffsetBetweenVectors(const NiPoint3 &, const NiPoint3 &);
} // namespace MovementUtils

inline bool isFlying(const Actor &actor) {
  return actor.nFlyState != 0 && actor.nFlyState != 5;
}
// src: PC_PDB_2019 0x140dc6c20
void StoreMovementDeltaDerivedInfoOnProcess(const Actor &arActor,
                                            float afTimeDelta,
                                            const NiPoint3 &arMoveDelta,
                                            const NiPoint3 &arAngleDelta) {
  AIProcess *process = arActor.pCurrentProcess;
  if (process && afTimeDelta > FLT_EPSILON) {
    NiPoint3 moveDelta = arMoveDelta;
    NiPoint3 angleDelta = arAngleDelta;
    if (!FUN_141b8f6d0(&moveDelta))
      moveDelta = DAT_145c08da0;
    if (!FUN_141b8f6d0(&angleDelta))
      angleDelta = DAT_145c08da0;
    float inverseTime = 1.0f / afTimeDelta;
    NiPoint3 deltaVec = moveDelta;
    float speed = deltaVec.UnitizeGetLength() * inverseTime;
    FUN_140e73990(process, speed);
    if (speed > 0)
      FUN_140e73a30(process, MovementUtils::ComputeHeadingOffsetBetweenVectors(
                                 DAT_1437925f0, deltaVec));
    if (!FUN_1404de3d0(&arActor) || isFlying(arActor) ||
        (*reinterpret_cast<const ActorMovementMethods *const *>(&arActor))
            ->DoesFloat(&arActor)) {
      FUN_140e73a70(process, MovementUtils::ComputePitchOffsetBetweenVectors(
                                 deltaVec, DAT_1437925f0));
      FUN_140e73b30(process, angleDelta.x * inverseTime);
      if (isFlying(arActor))
        FUN_140e73b70(process, angleDelta.y * inverseTime);
    }
    FUN_140e73ab0(process, 0);
    FUN_140e73af0(process, angleDelta.z * inverseTime);
  }
}
}   // namespace f4m_140dc6c20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
