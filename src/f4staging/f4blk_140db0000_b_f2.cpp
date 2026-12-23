// src/f4staging/f4blk_140db0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <math.h>

// @f4 0x140dbb570
namespace f4m_140dbb570 {
class BShkbAnimationGraph;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};
typedef BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>
    GraphPtr;
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();

protected:
  virtual bool InitializeAnimationGraphVariables(const GraphPtr &) const;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refCount;
};
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
class Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class TESNPC;
struct OBJ_REFR {
  char orientationAndLocation[0x20];
  TESNPC *pObjectReference;
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {
public:
  char referenceState[0xc0 - 0x50];
  OBJ_REFR data;
  char loadedState[0x110 - 0xe8];
  float GetScale() const;
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  struct SpellDispelData;
  SpellDispelData *pPostUpdateDispelList;
  unsigned char ucFlags;
};
struct BSPathingLocation;
class IMovementState {
public:
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const;
  virtual void DoGetPathingLocation(BSPathingLocation &) const;
  virtual void DoGetLocation(NiPoint3 &) const;
  virtual void DoGetEulerAngles(NiPoint3 &) const;
  virtual float DoGetMovementSpeed() const;
  virtual float DoGetAnimationSpeed() const;
  virtual float DoGetCurrentSpeed() const;
  virtual void DoGetRotationSpeed(NiPoint3 &) const;
};
class ActorState : public IMovementState {
public:
  unsigned nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4,
      nMeleeAttackState : 3, bTalkingToPlayer : 1, bForceRun : 1,
      bForceSneak : 1, bHeadTracking : 1;
  unsigned bReanimating : 1, nWeaponState : 3, bWantBlocking : 1,
      bFlightBlocked : 1, nRecoil : 2, bAllowFlying : 1, bStaggered : 1,
      bInWrongProcessLevel : 1, nStance : 3, nGunState : 4;
};
class AIProcess {
public:
  float GetPitch() const;
};
extern float FUN_140e73970(const AIProcess *);
enum SEX { kMale, kFemale };
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
  char processState[0x300 - 0x138];

public:
  AIProcess *pCurrentProcess;
  SEX GetAnimationSex() const;
  bool IsOnMount() const;
  const TESNPC *GetActorBase() const { return data.pObjectReference; }
  unsigned GetKnockState() const { return nKnockState; }
  unsigned GetGunState() const { return nGunState; }
  unsigned GetStance() const { return nStance; }
  void GetRotationSpeed(NiPoint3 &speed) const { DoGetRotationSpeed(speed); }
  void GetWeight(NiPoint3 &result) const;

  float GetAnimationSpeed() const {
    return pCurrentProcess && !IsOnMount() ? FUN_140e73970(pCurrentProcess)
                                           : 0.0f;
  }
  float GetPitch() const {
    return pCurrentProcess ? pCurrentProcess->GetPitch() : 0.0f;
  }

protected:
  virtual bool
  InitializeAnimationGraphVariables(const GraphPtr &aspAnimGraph) const;
};
class NiPoint2 {
public:
  float x, y;
};
class TESNPC {
public:
  const NiPoint3 &GetWeight(const TESObjectREFR &, NiPoint3 &) const;
};
inline void Actor::GetWeight(NiPoint3 &result) const {
  GetActorBase()->GetWeight(*this, result);
}
extern bool FUN_141626a10(BShkbAnimationGraph *, const BSFixedString &, float);
extern bool FUN_141626a00(BShkbAnimationGraph *, const BSFixedString &, bool);
extern bool FUN_141626a20(BShkbAnimationGraph *, const BSFixedString &, int);
class BGSChargenUtils {
public:
  static bool ConvertWeightToTriangleCoord(NiPoint2 &, const NiPoint3 &);
  static float GetBodyMorphOffsetFromTriangleCoord(NiPoint2 &);
};
extern bool FUN_140560d00(int, const Actor *, ...);
extern BSFixedString DAT_1458d5058, DAT_1458d5040, DAT_1458d5048, DAT_1458d5050,
    DAT_1458d5068, DAT_1458d5070, DAT_1458d5360, DAT_1458d5090, DAT_1458d5078,
    DAT_1458d5028, DAT_1458d5080, DAT_1458d5220, DAT_1458d5230, DAT_1458d5228,
    DAT_1458d5388, DAT_1458d53e0, DAT_1458d5238, DAT_1458d5240, DAT_1458d5430,
    DAT_1458d5060;
extern bool DAT_143792a78;
extern const float DAT_1437925d4, DAT_1437925d8;
extern float DAT_145ac66e8;

// src: PC_PDB_2019 0x140dbb570
bool Actor::InitializeAnimationGraphVariables(
    const GraphPtr &aspAnimGraph) const {
  if (aspAnimGraph.ptr) {
    FUN_141626a10(aspAnimGraph.ptr, DAT_1458d5058, GetScale());
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5040, false);
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5048, true);
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5050, 0);
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5068, false);
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5070, DAT_143792a78);
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5360, GetKnockState() != 7);
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5090,
                  GetAnimationSex() == kFemale);
    float speed = GetAnimationSpeed();
    int moving = speed >= 5.0f;
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5078, moving);
    NiPoint2 triWeight;
    NiPoint3 morphWeights;
    GetWeight(morphWeights);
    BGSChargenUtils::ConvertWeightToTriangleCoord(triWeight, morphWeights);
    FUN_141626a10(
        aspAnimGraph.ptr, DAT_1458d5028,
        BGSChargenUtils::GetBodyMorphOffsetFromTriangleCoord(triWeight));
    int direction = 1;
    NiPoint3 currentRotationSpeed;
    GetRotationSpeed(currentRotationSpeed);
    float turn = -(currentRotationSpeed.z * DAT_1437925d4);
    if (fabsf(turn) * DAT_1437925d8 >= DAT_145ac66e8)
      direction = turn > 0 ? 2 : 0;
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5080, direction);
    int steep = 0, downward = 0;
    if (moving) {
      float pitch = GetPitch();
      const float pi = 3.14159265358979323846f;
      if (pitch > pi)
        pitch = fmodf(pitch - -pi, 2 * pi) - pi;
      else if (pitch < -pi)
        pitch = fmodf(pitch - -pi, 2 * pi) + pi;
      downward = pitch <= 0;
      steep = fabsf(pitch) > pi / 2;
    }
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5220, steep);
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5230, downward);
    unsigned posture = GetGunState();
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5228, ((posture - 6) & ~2u) == 0);
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5388, 1);
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d53e0, GetStance() == 1);
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5238, false);
    FUN_141626a00(aspAnimGraph.ptr, DAT_1458d5240, false);
    FUN_141626a20(aspAnimGraph.ptr, DAT_1458d5430, 0);
    FUN_141626a10(aspAnimGraph.ptr, DAT_1458d5060,
                  GetAnimationSex() == kFemale ? 1.0f : 0.0f);
    FUN_140560d00(0x36, this, aspAnimGraph.ptr);
    return true;
  }
  return false;
}
}   // namespace f4m_140dbb570
