// src/f4staging/f4blk_140f10000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"

// @f4 0x140f11a30
namespace f4m_140f11a30 {
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  T *m_pObject;
};

// The caller passes a separate copy of each handle by address.
template <class T> class ActionHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> {
public:
  ActionHandle() { this->iBits = 0; }
  ActionHandle(const ActionHandle &other) { this->iBits = other.iBits; }
};
typedef ActionHandle<Actor> ActorHandle;
typedef ActionHandle<TESObjectREFR> ObjectRefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The lookup reads a const handle and writes an owning pointer.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
// The nearby actor lookup also clears stale handles in the array.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorMethods {
  void (*formMethods[0x4e])();
  bool (*IsTalking)(Actor *);
  void (*actorMethods[0xc0 - 0x4f])();
  bool (*IsDead)(Actor *, bool);
  void (*stateMethods[0xfe - 0xc1])();
  bool (*IsInCombat)(Actor *);
};
struct StateMethods {
  void (*other[36])();
  int (*DoGetSitSleepState)(ActorState *);
};

static inline const ActorMethods &Methods(Actor *actor) {
  return **reinterpret_cast<const ActorMethods *const *>(actor);
}
static inline int SitSleep(ActorState *state) {
  return (*reinterpret_cast<const StateMethods *const *>(state))->DoGetSitSleepState(state);
}
class PlayerCharacter : public Actor {};
// The view caster returns a handle in caller storage.
class ViewCasterBase {
public:
  ObjectRefHandle FUN_1409dddf0() const;
};
extern PlayerCharacter *DAT_145aa4388;
extern ViewCasterBase *DAT_1458e2b30;
class BGSStoryTeller;
extern BGSStoryTeller *DAT_1458d0778;
extern float DAT_14372c2a0, DAT_1437199f8, DAT_14372a7d0;
extern unsigned DAT_145ac8e80, DAT_145ac8e88[];
struct NearbyActor {
  ActorHandle handle;
  float distanceSquared;
};
extern NearbyActor DAT_145ac8ef0[][64];
enum PLAYER_ACTION : int { kNoAction = 0 };
class BGSDialogueBranch;
class BGSKeyword;
class TESIdleForm;
class TESTopic;
class TESTopicInfo;
// Priorities, behaviors, idle IDs and dialogue codes pass as 32-bit integers.
extern bool FUN_140e3b300(AIProcess const *self);
extern int FUN_140daa580(Actor *self, Actor *apTarget, int aePriority);
extern bool FUN_140d72c90(Actor *self, int aeFalloutType);
extern float FUN_14040f6f0(TESObjectREFR const *self, class TESObjectREFR const *apRef,
                           bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern bool FUN_14047f770(TESObjectREFR const *self, const Actor *apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);
extern bool FUN_140daa460(Actor *self, Actor *apTarget, int aePriority);
extern bool FUN_140d9c270(Actor *self);
extern bool FUN_140db86e0(Actor const *self);
extern bool FUN_140d80c20(Actor *self, TESObjectREFR *apAvoidRef, float afTimer);
extern void FUN_140e47550(AIProcess *self, PLAYER_ACTION aeAction);
extern void FUN_140e35d50(AIProcess *self, bool abNew);
extern bool FUN_140e35510(AIProcess *self, Actor &arActor, int aeDefaultAction, TESIdleForm *apIdle,
                          bool abTestConditions, TESObjectREFR *apTargetOverride);
extern void FUN_140eb3540(PlayerCharacter *self, PLAYER_ACTION aeAction,
                          TESObjectREFR *apActObject);
extern TESTopicInfo *FUN_1407fa8e0(BGSStoryTeller *self, int aeType, int aeSubtype,
                                   TESObjectREFR *apActor, TESObjectREFR *apTarget,
                                   TESTopic *apPrevTopic, BGSDialogueBranch *apBranch,
                                   BGSKeyword *apKeyword);
extern bool FUN_140d7e0e0(Actor *self, TESTopicInfo *apTopicInfo, bool abActivated);

// The predicate receives a copy of the handle by address.
extern bool FUN_140f13f20(ActorHandle);
extern const float DAT_142d46b2c;

static inline bool GetFlag(const Actor *actor, unsigned bit) { return (actor->uiFlags >> bit) & 1; }
struct PickedReference : NiPointer<TESObjectREFR> {
  explicit PickedReference(const ObjectRefHandle &handle) { FUN_14000ac90(handle, *this); }
};
static inline unsigned CollectNearby(ActorHandle *out, unsigned capacity, float maxDistanceSquared,
                                     bool (*filter)(ActorHandle)) {
  unsigned list = DAT_145ac8e80;
  NearbyActor *actor = DAT_145ac8ef0[list];
  unsigned limit = DAT_145ac8e88[list] < capacity ? DAT_145ac8e88[list] : capacity;
  unsigned count = 0;
  while (limit--) {
    if (!(actor->distanceSquared < maxDistanceSquared))
      break;
    if (!filter || filter(actor->handle))
      out[count++] = actor->handle;
    ++actor;
  }
  return count;
}

// src: PC_PDB_2019 0x140f11a30
void CommentOnPlayerAction(PLAYER_ACTION eAction, TESObjectREFR *apObject,
                           float &fPlayerActionCommentTimer, float fPlayerKnockObjectCommentTimer) {
  if (eAction == kNoAction)
    return;
  int subtype = 0;
  Actor *speaker = 0;
  ActorHandle combat;
  combat.iBits = DAT_145aa4388->hCurrentCombatTarget.iBits;
  NiPointer<Actor> spcombatTarget;
  FUN_140023870(combat, spcombatTarget);
  const PickedReference sppickref(DAT_1458e2b30->FUN_1409dddf0());
  if (eAction == 8) {
    subtype = 109;
    if (sppickref.m_pObject) {
      speaker =
          sppickref.m_pObject->cFormType == 65 ? static_cast<Actor *>(sppickref.m_pObject) : 0;
      if (!speaker || SitSleep(speaker) == 7 || !GetFlag(speaker, 13) ||
          (Methods(speaker).IsTalking(speaker) && FUN_140e3b300(speaker->pCurrentProcess) &&
           FUN_140daa580(speaker, DAT_145aa4388, 3) <= 0) ||
          FUN_140d72c90(speaker, 4) ||
          FUN_14040f6f0(speaker, DAT_145aa4388, false, false, true) > DAT_142d46b2c ||
          Methods(speaker).IsDead(speaker, false) || Methods(speaker).IsInCombat(speaker))
        speaker = 0;
    }
  } else if (!apObject || sppickref.m_pObject == apObject || eAction == 6) {
    ActorHandle closeToPlayerA[10];
    unsigned count = CollectNearby(closeToPlayerA, 10, 122500.f, FUN_140f13f20);
    for (unsigned i = 0; i < count; ++i) {
      NiPointer<Actor> spact;
      FUN_140023740(closeToPlayerA[i], spact);
      Actor *actor = spact.m_pObject;
      if (!actor)
        continue;
      float distanceSquared = FUN_14040f6f0(actor, DAT_145aa4388, false, false, true);
      if (fPlayerActionCommentTimer <= 0 && !speaker) {
        if (eAction == 4 || eAction == 6) {
          if (apObject && FUN_14047f770(apObject, actor, true, false) &&
              fPlayerKnockObjectCommentTimer <= 0) {
            fPlayerKnockObjectCommentTimer = DAT_14372c2a0;
            speaker = actor;
          }
        } else
          speaker = actor;
        switch (eAction) {
        case 1: subtype = 89; break;
        case 3: subtype = 90; break;
        case 4: subtype = 91; break;
        case 5: subtype = 92; break;
        case 6: subtype = 93; break;
        case 9: subtype = 94; break;
        case 7: subtype = 95; break;
        case 10: subtype = 96; break;
        case 11: subtype = 97; break;
        case 2: subtype = 101; break;
        case 12: subtype = 102; break;
        case 13: subtype = 103; break;
        }
        switch (eAction) {
        case 1:
        case 2:
        case 3:
          if (distanceSquared < DAT_1437199f8 * DAT_1437199f8 &&
              FUN_140daa460(actor, DAT_145aa4388, 3) && !FUN_140d9c270(actor) &&
              (!FUN_140db86e0(actor) || FUN_140d80c20(actor, DAT_145aa4388, 1.f))) {
            AIProcess *process = actor->pCurrentProcess;
            FUN_140e47550(process, eAction);
            FUN_140e35d50(process, true);
            FUN_140e35510(process, *actor, 53, 0, true, 0);
            FUN_140e47550(process, kNoAction);
          }
          break;
        }
      }
    }
  }
  if (fPlayerActionCommentTimer <= 0 && eAction == 1)
    FUN_140eb3540(DAT_145aa4388, eAction, 0);
  if (speaker) {
    TESTopicInfo *info = FUN_1407fa8e0(DAT_1458d0778, 7, subtype, speaker, DAT_145aa4388, 0, 0, 0);
    if (info)
      FUN_140d7e0e0(speaker, info, false);
    fPlayerActionCommentTimer = DAT_14372a7d0;
  }
}
}   // namespace f4m_140f11a30
