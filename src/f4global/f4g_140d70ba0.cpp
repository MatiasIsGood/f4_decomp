#include "Actor.h"
#include "AIProcess.h"
#include <intrin.h>

class NiAVObject;
class TESBoundObject : public TESForm {};
class PlayerCharacter : public Actor {};
template <class T> class NiPointer {
public:
  void release() {
    if (m_pObject) {
      m_pObject->DecRefCount();
      m_pObject = 0;
    }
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
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
      previous.release();
    }
  }
  T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AIProcess;
class Actor;
class BGSDialogueBranch;
class BGSKeyword;
class BGSScene;
class BGSStoryTeller;
class CombatController;
class MenuTopicManager;
class MovementControllerNPC;
class TESForm;
class TESFurniture;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
extern void FUN_140e3aaf0(AIProcess *self);
extern class TESObjectREFR *FUN_140ca3110(MenuTopicManager *self);
extern void FUN_140e48680(AIProcess *self, bool abForceGreet, class TESTopicInfo *apTopicInfo);
extern bool FUN_140315130(TESFurniture const *self);
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount);
extern void FUN_140e3b290(AIProcess *self, bool abTalking);
extern void FUN_14089ffd0(CombatController *self);
extern class TESTopicInfo *FUN_1403ee9f0(TESObjectREFR *self);
extern bool FUN_140ca29a0(MenuTopicManager *self, class TESObjectREFR *apSpeaker, bool abForceGreet,
                          class TESTopicInfo *apGreetingInfo, bool abSkipSpeakGreeting);
// The archetype selector is a signed 32-bit argument with -1 for no exception.
extern void FUN_140e155b0(Actor *self, int aeException);
extern class TESTopicInfo *FUN_140e3ceb0(AIProcess const *self);
extern void FUN_140e39910(AIProcess *self, float afTimer);
extern void FUN_140e3ced0(AIProcess *self, class TESTopicInfo *apInfo);
extern void FUN_140e398e0(AIProcess *self, float afTimer);
extern bool FUN_140024370(Actor const *self);
extern void FUN_140daeec0(Actor *self);
extern void FUN_140e13670(Actor *self, bool abRefund);
extern unsigned int FUN_140eb2070(PlayerCharacter *self, bool abArrestYield);
extern float FUN_140e398c0(AIProcess const *self);
extern void FUN_140e455d0(AIProcess *self, class Actor *apForActor, bool abHoldDefault);
extern void FUN_140e45380(AIProcess *self, class Actor *apForActor, class TESObjectREFR *apRef);
extern void FUN_140db94f0(Actor *self);
extern void FUN_1412b9d30();
// The dialogue type and subtype arrive as 32-bit selectors.
extern class TESTopicInfo *FUN_1407fa8e0(BGSStoryTeller *self, int aeType, int aeSubtype,
                                         class TESObjectREFR *apActor,
                                         class TESObjectREFR *apTarget, class TESTopic *apPrevTopic,
                                         class BGSDialogueBranch *apBranch,
                                         class BGSKeyword *apKeyword);
extern bool FUN_140d7e0e0(Actor *self, class TESTopicInfo *apTopicInfo, bool abActivated);
extern bool FUN_140e28f80(AIProcess *self, class Actor *apActor, bool abFlag);
// The actor action is also passed as a 32-bit selector.
extern void FUN_14058d890(BGSScene *self, class TESObjectREFR const *apRef, int aeAction,
                          bool abActionDone);
extern void FUN_140153b00(TESForm *self, bool abSpoke);

class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  char cPackType;
};
class TESFurniture : public TESBoundObject {};
class BGSScene : public TESForm {
public:
  void *sceneData;
  unsigned m_uFlags;
};
class TESQuest : public TESForm {
public:
  char questData[0xf6 - 0x20];
  unsigned char ucPriority;
};
class TESTopic : public TESForm {
public:
  char topicData[0x20];
  TESQuest *pOwnerQuest;
};
class TESTopicInfo : public TESForm {
public:
  TESTopic *pParentTopic;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  void SetSprinting(bool);
  long refCount;
};

struct DialogueRefs {
  NiPointer<TESObjectREFR> spfurniture;
  NiPointer<Actor> spmount;
  DialogueRefs() { spfurniture.m_pObject = 0; }
  ~DialogueRefs() { spfurniture.release(); }
};
struct ControllerReference {
  MovementControllerNPC *p;
  explicit ControllerReference(MovementControllerNPC *const &source) : p(0) {
    if (source) {
      p = source;
      _InterlockedIncrement(&p->refCount);
    }
  }
  ~ControllerReference() {
    if (p) {
      const size_t count = _InterlockedDecrement(&p->refCount);
      if (!count)
        delete p;
    }
  }
};
// The dialogue calls dispatch through the primary actor table.
struct ActorMethods {
  void *formMethods[78];
  bool (*IsTalking)(Actor *);
  void *dialogueMethods[13];
  BGSScene *(*GetCurrentScene)(Actor *);
  void *sceneMethods[4];
  void (*StopCurrentDialogue)(Actor *, bool);
  void *modelMethods[42];
  NiAVObject *(*Get3D)(Actor *);
  void *movementMethods[108];
  void (*InitiateGetUpPackage)(Actor *);
};

static inline const ActorMethods &Methods(Actor *actor) {
  return **reinterpret_cast<ActorMethods **>(actor);
}
static inline bool IsGettingUp(const Actor *actor) {
  unsigned state = actor->nInteractingState;
  return state == 1 || state == 3;
}
static inline bool IsFlagSet(const Actor *actor, unsigned bit) {
  // The shared actor stores the 32-bit flag word as four aligned bytes.
  const unsigned flags = *reinterpret_cast<const unsigned *>(actor->m_uFlags);
  return static_cast<unsigned char>(flags >> bit) & 1;
}
// The handle results are returned through the caller's buffer in the second argument.
extern RefHandle *FUN_140e75370(const AIProcess *, RefHandle *);
// The mount accessor uses the same indirect return convention.
extern ActorHandle *FUN_140e0f130(const Actor *, ActorHandle *);
extern PlayerCharacter *DAT_145aa4388;
extern MenuTopicManager *DAT_1458ceb30;
extern BGSStoryTeller *DAT_1458d0778;
extern const float DAT_14371b510, DAT_14371b528;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x72; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

// Actor::SetDialoguewithPlayer receives the actor first. The shared class omits this virtual slot.
// src: PC_PDB_2019 0x140d70ba0
bool SetDialoguewithPlayer(Actor *self, bool abFlag, bool abForceGreet, TESTopicInfo *apTopicInfo) {
  MemoryContext context;
  if (abForceGreet)
    Methods(self).StopCurrentDialogue(self, false);
  bool arrest = IsFlagSet(self, 30) && self->pCurrentProcess &&
                self->pCurrentProcess->CurrentPackage.pPackage &&
                self->pCurrentProcess->CurrentPackage.pPackage->cPackType == 21;
  if (abFlag && self->pCurrentProcess)
    FUN_140e3aaf0(self->pCurrentProcess);
  if (!self->pCurrentProcess || (abForceGreet && FUN_140ca3110(DAT_1458ceb30) && !arrest))
    return false;
  bool handled;
  {
    RefHandle furniture;
    const RefHandle &occupied = *FUN_140e75370(self->pCurrentProcess, &furniture);
    DialogueRefs refs;
    FUN_14000ac90(occupied, refs.spfurniture);
    if (!Methods(self).Get3D(self)) {
      handled = false;
      FUN_140e48680(self->pCurrentProcess, abForceGreet, apTopicInfo);
    } else if (refs.spfurniture.m_pObject &&
               FUN_140315130(static_cast<TESFurniture *>(
                   refs.spfurniture.m_pObject->data.pObjectReference)) &&
               (FUN_140d79b00(self, false) || IsGettingUp(self))) {
      if (!IsGettingUp(self))
        Methods(self).InitiateGetUpPackage(self);
      FUN_140e48680(self->pCurrentProcess, abForceGreet, apTopicInfo);
      handled = false;
    } else {
      TESTopicInfo *greeting = 0;
      bool started = true;
      if (abFlag) {
        FUN_140e3b290(self->pCurrentProcess, true);
        if (self->pCombatController)
          FUN_14089ffd0(self->pCombatController);
        if (abForceGreet) {
          greeting = apTopicInfo;
          if (!greeting)
            greeting = FUN_1403ee9f0(self);
          started = FUN_140ca29a0(DAT_1458ceb30, self, true, greeting, false);
          FUN_140e155b0(self, -1);
        } else {
          TESTopicInfo *last = FUN_140e3ceb0(self->pCurrentProcess);
          greeting = FUN_1403ee9f0(self);
          FUN_140e39910(DAT_145aa4388->pCurrentProcess, DAT_14371b510);
          started = FUN_140ca29a0(DAT_1458ceb30, self, false, last, true);
        }
      }
      if (abFlag && started) {
        if (greeting)
          FUN_140e3ced0(self->pCurrentProcess, greeting);
        FUN_140e398e0(self->pCurrentProcess, DAT_14371b528);
        if (FUN_140024370(self)) {
          ActorHandle mount;
          const ActorHandle &ride = *FUN_140e0f130(self, &mount);
          refs.spmount.m_pObject = 0;
          FUN_140023870(ride, refs.spmount);
          FUN_140daeec0(refs.spmount.m_pObject);
          refs.spmount.release();
        }
        if (abForceGreet) {
          FUN_140e13670(DAT_145aa4388, true);
          if (arrest)
            FUN_140eb2070(DAT_145aa4388, true);
        }
        ControllerReference controller(self->spMovementController.pPtr);
        if (controller.p)
          controller.p->SetSprinting(false);
      } else {
        float timer = FUN_140e398c0(self->pCurrentProcess);
        FUN_140e398e0(self->pCurrentProcess, timer - FUN_140e398c0(self->pCurrentProcess));
        FUN_140e3b290(self->pCurrentProcess, false);
        if (!abFlag)
          FUN_140e455d0(self->pCurrentProcess, self, true);
        else
          FUN_140e45380(self->pCurrentProcess, self, DAT_145aa4388);
        if (self->pSpeakingAnimArchType) {
          FUN_140db94f0(self);
          self->pSpeakingAnimArchType = 0;
        }
        if (!started && !Methods(self).IsTalking(self)) {
          FUN_1412b9d30();
          if (!greeting) {
            TESTopicInfo *candidate =
                FUN_1407fa8e0(DAT_1458d0778, 7, 118, self, DAT_145aa4388, 0, 0, 0);
            greeting = FUN_1407fa8e0(DAT_1458d0778, 7, 88, self, DAT_145aa4388, 0, 0, 0);
            if (candidate) {
              TESTopicInfo *response =
                  FUN_1407fa8e0(DAT_1458d0778, 7, 118, DAT_145aa4388, self, 0, 0, 0);
              if (!response || response->pParentTopic->pOwnerQuest->ucPriority <=
                                   candidate->pParentTopic->pOwnerQuest->ucPriority)
                greeting = candidate;
            }
          }
          FUN_140d7e0e0(self, greeting, false);
        } else
          FUN_140e28f80(self->pCurrentProcess, self, true);
        if (!Methods(self).IsTalking(self)) {
          BGSScene *scene = Methods(self).GetCurrentScene(self);
          if (scene && (static_cast<unsigned char>(scene->m_uFlags >> 2) & 1))
            FUN_14058d890(scene, self, 2, true);
        }
      }
      handled = true;
    }
  }
  if (handled)
    FUN_140153b00(self, true);
  return handled;
}
