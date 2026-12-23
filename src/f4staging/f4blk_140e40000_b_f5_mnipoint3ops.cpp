// src/f4staging/f4blk_140e40000_b_f5_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x140e4b750
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140e4b750 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class TESAIForm {
public:
  bool HasAnAggroRadius() const;
  unsigned GetAggroRadius(unsigned type) const;
};
class TESActorBase {
public:
  char actorBaseComponents[0xf8];
  TESAIForm ai;
};
struct DetectionEvent {
  unsigned soundLevel;
  NiPoint3 location;
  float timeStamp;
};
struct HighProcessData {
  char processState[0x4b8];
  DetectionEvent *detectionEvent;
};
class AIProcess {
public:
  void *pMiddleLow;
  void *pMiddleHigh;
  HighProcessData *pHigh;
  void StartCombatFleePackage(Actor *, Actor *);
  bool EnterCombat(Actor *, Actor *, Actor *);

private:
  void ComputeIsAggroRadiusViolated(Actor *apActor);
};
enum DETECTION_TYPE { kAggroEvent = 2 };
enum ACTOR_CONFIDENCE { kCowardly };
class Actor {
public:
  char referenceState[0xd0];
  NiPoint3 position;
  char actorState[0x300 - 0xdc];
  AIProcess *pCurrentProcess;
  TESActorBase *GetActorBase() const;
  bool IsInCombatWithActor(Actor *) const;
  bool GetShouldAttackActor(Actor *, char);
  void ForceDetectEvent(Actor &, DETECTION_TYPE, NiPoint3 &);
  ACTOR_CONFIDENCE GetActorConfidence();
};
extern int FUN_140da37c0(Actor *);
struct ProjectileHandle {
  void *ptr;
};
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return Iterator(first);
  }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
};

struct ProjectileManager {
  void *singletonState;
  BSTArray<ProjectileHandle> UnlimitedA, LimitedA, PendingA;
  BSSpinLock ProjectileLock;
};
struct AggroCheck {
  Actor *&actor;
  float &distance;
  bool &violated;
};
extern bool FUN_140fc91c0(ProjectileHandle const &);
extern int FUN_140e65170(AggroCheck const &, ProjectileHandle const &);
extern Actor *DAT_145aa4388;
extern ProjectileManager *DAT_1458d32f0;
extern SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult;
extern SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult;
extern SettingT<GameSettingCollection>
    fAggroRadiusViolatedCheckProjectileDistance;
extern float DAT_145ac7a08;

// src: PC_PDB_2019 0x140e4b750
void AIProcess::ComputeIsAggroRadiusViolated(Actor *apActor) {
  if (!apActor->GetActorBase()->ai.HasAnAggroRadius() ||
      apActor->IsInCombatWithActor(DAT_145aa4388) ||
      !apActor->GetShouldAttackActor(DAT_145aa4388, 1))
    return;
  float radius;
  if (static_cast<float>(apActor->GetActorBase()->ai.GetAggroRadius(2)) >
      0.0f) {
    float scale = fAggroRadiusViolatedAttackRadiusMult.uValue.f;
    radius = apActor->GetActorBase()->ai.GetAggroRadius(2) * scale;
  } else {
    float scale = fAggroRadiusViolatedWarnAttackRadiusMult.uValue.f;
    radius = apActor->GetActorBase()->ai.GetAggroRadius(1) * scale;
  }
  if (radius > 0.0f) {
    bool bviolated = false;
    HighProcessData *high = DAT_145aa4388->pCurrentProcess->pHigh;
    DetectionEvent *event = high ? high->detectionEvent : 0;
    if (event && DAT_145ac7a08 - event->timeStamp < 0.1f) {
      NiPoint3 offset = event->location - apActor->position;
      if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z <
          radius * radius) {
        apActor->ForceDetectEvent(*DAT_145aa4388, kAggroEvent, event->location);
        bviolated = true;
      }
    }
    if (!bviolated) {
      float fdistance =
          radius < fAggroRadiusViolatedCheckProjectileDistance.uValue.f
              ? radius
              : fAggroRadiusViolatedCheckProjectileDistance.uValue.f;
      AggroCheck check = {apActor, fdistance, bviolated};
      ProjectileManager *manager = DAT_1458d32f0;
      BSAutoLock<BSSpinLock> guard(manager->ProjectileLock);
      for (const ProjectileHandle &handle : manager->UnlimitedA) {
        if (FUN_140fc91c0(handle) && FUN_140e65170(check, handle) != 1)
          break;
      }
    }
    if (bviolated) {
      if (!FUN_140da37c0(apActor) && apActor->GetActorConfidence() == kCowardly)
        StartCombatFleePackage(apActor, DAT_145aa4388);
      else
        EnterCombat(apActor, DAT_145aa4388, 0);
    }
  }
}
}   // namespace f4m_140e4b750
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
