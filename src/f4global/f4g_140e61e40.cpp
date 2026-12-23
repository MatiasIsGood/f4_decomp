#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class Crime;
class CombatGroup;
class CombatManager;
class PackageLocation {
public:
  virtual ~PackageLocation();
};
class IPackageDataAIWorldLocationHandle {
public:
  const void *worldLocationMethods;
  const void *packageMethods;
};
class BGSPackageDataLocation : public IPackageDataAIWorldLocationHandle {
public:
  BSFixedString name;
  PackageLocation *location;
  BGSPackageDataLocation();
  ~BGSPackageDataLocation();
};
extern const void *DAT_142ceea18[];
extern const void *DAT_142ceea48[];
extern const void *DAT_142cee978[];
extern const void *DAT_142cee9a8[];
extern const void *DAT_142cee8d8[];
extern const void *DAT_142cee908[];
extern void FUN_1406ab230(BGSPackageDataLocation *);
extern void FUN_141b41e60(BSFixedString *);
inline BGSPackageDataLocation::BGSPackageDataLocation() {
  FUN_1406ab230(this);
  worldLocationMethods = DAT_142ceea18;
  packageMethods = DAT_142ceea48;
}
inline BGSPackageDataLocation::~BGSPackageDataLocation() {
  worldLocationMethods = DAT_142cee978;
  packageMethods = DAT_142cee9a8;
  delete location;
  name.pData =
      reinterpret_cast<BSStringPool::Entry *>(size_t(name.pData) & ~size_t(3));
  worldLocationMethods = DAT_142cee8d8;
  packageMethods = DAT_142cee908;
  FUN_141b41e60(&name);
}

class TESObjectCELL : public TESForm {};
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  unsigned char cPackType;
};
class FleePackage : public TESPackage {
public:
  char fleeState[0xfa - sizeof(TESPackage)];
  bool bFleeSucceeded;
};
class ActorKnowledge : public NiRefObject {
public:
  ActorHandle hOwner, hTarget;
};
class ProcessLists {
public:
  char processState[0x30];
  bool bRunDetection;
};
extern ProcessLists *DAT_1458cee98;
extern Actor *DAT_145aa4388;
extern CombatManager *DAT_1459d9dc8;

struct ActorMethods {
  void *beforeDead[192];
  bool (*IsDead)(const Actor *, bool);
  void *beforeGroup[49];
  CombatGroup *(*GetCombatGroup)(Actor *);
  void *beforeFlee[5];
  void (*InitiateFlee)(Actor *, Actor *, bool, bool, bool, TESObjectREFR *,
                       TESObjectREFR *, float, float);
  void *beforeCombat[5];
  bool (*IsInCombat)(Actor *);
  static const ActorMethods &of(const Actor *actor) {
    return **reinterpret_cast<const ActorMethods *const *>(actor);
  }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->BSHandleRefObject::DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->BSHandleRefObject::DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

// GetSmartPointer takes its handle and smart-pointer output by reference.
// @f4-second-body 0x140023870
bool FUN_140023870(
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<Actor> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
// The process, assistance and confidence enums each return a 32-bit value.
extern int FUN_140db8920(Actor const *self); // GetProcessLevel
extern bool FUN_140e649b0(class Actor *apOwner,
                          class Actor *apTarget);        // CheckShouldArrest
extern void FUN_140e2cc70(AIProcess *self, bool abFlag); // SetEndAlarm
extern void FUN_140d949c0(Actor *self, class Crime *apCrime,
                          int aiProcedureIndex, bool abSendAlarm,
                          class Actor *apActor); // InitiateAlarm
extern bool FUN_140e64360(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldAggro
extern bool FUN_140e3b430(AIProcess *self, class Actor *apActor,
                          class Actor *apTarget,
                          class Actor *apAlly); // EnterCombat
extern bool FUN_140e64460(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldHelp
extern bool FUN_140dff960(Actor const *self,
                          class Actor *apActor); // IsInCombatWithActor
extern void FUN_141029300(CombatGroup *self, class Actor *apMember,
                          class Actor *apAttacker); // NotifyMemberKilled
extern bool FUN_140e64810(class Actor *apOwner,
                          class Actor *apTarget); // CheckAggroRadius
extern class TESPackage *FUN_140e72bb0(AIProcess *self);
extern int FUN_140da37c0(Actor *self); // GetActorAssistance
extern int FUN_140da3820(Actor *self); // GetActorConfidence
extern bool FUN_140dac410(Actor *self, class Actor *apTarget,
                          int aeRadius); // IsTargetInAggroRadius
extern bool FUN_140e64600(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldSpectate
extern void
FUN_1410850c0(CombatManager *self, class Actor *apSpectator,
              class Actor *apCombatant); // AddSpectatorForCombatGroup
extern bool FUN_140e64c50(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldWarnToLeave
extern void FUN_1407268b0(PackageLocation *self,
                          class TESForm *apObj); // SetLocObject
extern void FUN_140d81840(Actor *self, class Actor *apActorToPursue,
                          class IPackageDataAIWorldLocationHandle const
                              *apWhileWithinLoc); // InitiateWarnToLeavePackage
extern bool
FUN_140e64940(class Actor *apOwner,
              class Actor *apTarget); // CheckShouldCallTrespassAlarm
extern class TrespassPackage *
FUN_14008b730(ExtraDataList *self); // GetTrespassPackage
extern bool
FUN_140d91210(Actor *self,
              class TrespassPackage *apPack); // InitiateTresPassPackage
extern bool FUN_140e646c0(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldAvoid
extern bool FUN_140d97220(Actor *self);           // IsFleeing
extern class TESPackage *FUN_140e2a710(AIProcess *self);
extern bool FUN_140e64b40(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldReactToDeadBody
extern void FUN_140d81ce0(Actor *self,
                          class Actor *apTarget); // InitiateDeadReaction
// The two member calls return a handle through a caller-owned slot after this.
extern RefHandle *FUN_140411410(TESObjectREFR *,
                                RefHandle *);              // GetReferenceHandle
extern ActorHandle *FUN_140d89690(Actor *, ActorHandle *); // GetActorHandle
// The static getter takes the result slot before the reference.
extern RefHandle *FUN_14000aac0(RefHandle *,
                                TESObjectREFR *); // GetHandleFromReference
// Each call passes the address of a by-value handle copy.
extern void FUN_140f54d30(FleePackage *, const RefHandle &); // AddAvoidedRef
extern void
FUN_140d80360(Actor *, const ActorHandle &); // InitiateAggroRadiusGuardPackage
extern void FUN_140e78e40(AIProcess *,
                          const ActorHandle &); // AddActorToDeadBodyArray

#define GetSmartPointer FUN_140023870
#define GetProcessLevel FUN_140db8920
#define CheckShouldArrest FUN_140e649b0
#define SetEndAlarm FUN_140e2cc70
#define InitiateAlarm FUN_140d949c0
#define CheckShouldAggro FUN_140e64360
#define EnterCombat FUN_140e3b430
#define CheckShouldHelp FUN_140e64460
#define IsInCombatWithActor FUN_140dff960
#define NotifyMemberKilled FUN_141029300
#define CheckAggroRadius FUN_140e64810
#define GetActorAssistance FUN_140da37c0
#define GetActorConfidence FUN_140da3820
#define GetReferenceHandle FUN_140411410
#define AddAvoidedRef FUN_140f54d30
#define IsTargetInAggroRadius FUN_140dac410
#define InitiateAggroRadiusGuardPackage FUN_140d80360
#define CheckShouldSpectate FUN_140e64600
#define AddSpectatorForCombatGroup FUN_1410850c0
#define CheckShouldWarnToLeave FUN_140e64c50
#define SetLocObject FUN_1407268b0
#define InitiateWarnToLeavePackage FUN_140d81840
#define CheckShouldCallTrespassAlarm FUN_140e64940
#define GetTrespassPackage FUN_14008b730
#define InitiateTresPassPackage FUN_140d91210
#define CheckShouldAvoid FUN_140e646c0
#define IsFleeing FUN_140d97220
#define GetHandleFromReference FUN_14000aac0
#define CheckShouldReactToDeadBody FUN_140e64b40
#define InitiateDeadReaction FUN_140d81ce0
#define GetActorHandle FUN_140d89690
#define AddActorToDeadBodyArray FUN_140e78e40

namespace {
// src: PC_PDB_2019 0x140e61e40
bool HandleDetection(ActorKnowledge *apKnowledge) {
  bool continueDetection = true;
  if (DAT_1458cee98->bRunDetection) {
    ActorHandle ownerHandle = apKnowledge->hOwner;
    NiPointer<Actor> spowner;
    GetSmartPointer(ownerHandle, spowner);
    ActorHandle targetHandle = apKnowledge->hTarget;
    NiPointer<Actor> sptarget;
    GetSmartPointer(targetHandle, sptarget);

    if (!spowner || !sptarget || GetProcessLevel(spowner) ||
        ActorMethods::of(spowner).IsDead(spowner, false))
      continueDetection = false;
    else if (CheckShouldArrest(spowner, sptarget)) {
      if (sptarget->pCurrentProcess)
        SetEndAlarm(sptarget->pCurrentProcess, false);
      InitiateAlarm(spowner, 0, 0, false, DAT_145aa4388);
      continueDetection = false;
    } else if (CheckShouldAggro(spowner, sptarget) &&
               EnterCombat(spowner->pCurrentProcess, spowner, sptarget, 0))
      continueDetection = false;
    else if (CheckShouldHelp(spowner, sptarget)) {
      if (ActorMethods::of(sptarget).IsInCombat(sptarget) &&
          EnterCombat(spowner->pCurrentProcess, spowner, 0, sptarget))
        continueDetection = false;
      if (continueDetection && sptarget->hMyKiller.iBits) {
        ActorHandle killerHandle = sptarget->hMyKiller;
        NiPointer<Actor> spkiller;
        GetSmartPointer(killerHandle, spkiller);
        Actor *killer = spkiller.m_pObject;
        if (killer &&
            (IsInCombatWithActor(spowner, killer) ||
             EnterCombat(spowner->pCurrentProcess, spowner, killer, 0))) {
          CombatGroup *group =
              ActorMethods::of(spowner).GetCombatGroup(spowner);
          if (group)
            NotifyMemberKilled(group, sptarget, killer);
          continueDetection = false;
        }
      }
    }
    if (continueDetection && CheckAggroRadius(spowner, sptarget)) {
      if (!ActorMethods::of(spowner).IsInCombat(spowner)) {
        FleePackage *flee =
            static_cast<FleePackage *>(FUN_140e72bb0(spowner->pCurrentProcess));
        if (flee && flee->cPackType == 22 && !flee->bFleeSucceeded &&
            !GetActorAssistance(spowner) && !GetActorConfidence(spowner)) {
          RefHandle avoided;
          AddAvoidedRef(flee, *GetReferenceHandle(sptarget, &avoided));
        } else if (!IsTargetInAggroRadius(spowner, sptarget, 2) ||
                   !EnterCombat(spowner->pCurrentProcess, spowner, sptarget,
                                0)) {
          ActorHandle warn = apKnowledge->hTarget;
          InitiateAggroRadiusGuardPackage(spowner, warn);
        }
        continueDetection = false;
      } else if (EnterCombat(spowner->pCurrentProcess, spowner, sptarget, 0)) {
        continueDetection = false;
      }
    }
    if (continueDetection) {
      if (CheckShouldSpectate(spowner, sptarget)) {
        AddSpectatorForCombatGroup(DAT_1459d9dc8, spowner, sptarget);
        continueDetection = false;
      } else if (CheckShouldWarnToLeave(spowner, sptarget)) {
        BGSPackageDataLocation whileWithinCell;
        SetLocObject(whileWithinCell.location, sptarget->pParentCell);
        InitiateWarnToLeavePackage(spowner, sptarget, &whileWithinCell);
        continueDetection = false;
      } else if (CheckShouldCallTrespassAlarm(spowner, sptarget)) {
        InitiateTresPassPackage(spowner,
                                GetTrespassPackage(sptarget->spExtraList.pPtr));
        continueDetection = false;
      } else if (CheckShouldAvoid(spowner, sptarget)) {
        if (!IsFleeing(spowner))
          ActorMethods::of(spowner).InitiateFlee(spowner, sptarget, false, true,
                                                 true, 0, 0, -1.0f, -1.0f);
        FleePackage *flee =
            static_cast<FleePackage *>(FUN_140e2a710(spowner->pCurrentProcess));
        if (flee && flee->cPackType == 22) {
          RefHandle avoided;
          AddAvoidedRef(flee, *GetHandleFromReference(&avoided, sptarget));
        }
        continueDetection = false;
      } else if (CheckShouldReactToDeadBody(spowner, sptarget)) {
        InitiateDeadReaction(spowner, sptarget);
        AIProcess *process = spowner->pCurrentProcess;
        ActorHandle dead;
        AddActorToDeadBodyArray(process, *GetActorHandle(sptarget, &dead));
        continueDetection = false;
      }
    }
  }
  return continueDetection;
}

} // namespace
#undef GetSmartPointer
#undef GetProcessLevel
#undef CheckShouldArrest
#undef SetEndAlarm
#undef InitiateAlarm
#undef CheckShouldAggro
#undef EnterCombat
#undef CheckShouldHelp
#undef IsInCombatWithActor
#undef NotifyMemberKilled
#undef CheckAggroRadius
#undef GetActorAssistance
#undef GetActorConfidence
#undef GetReferenceHandle
#undef AddAvoidedRef
#undef IsTargetInAggroRadius
#undef InitiateAggroRadiusGuardPackage
#undef CheckShouldSpectate
#undef AddSpectatorForCombatGroup
#undef CheckShouldWarnToLeave
#undef SetLocObject
#undef InitiateWarnToLeavePackage
#undef CheckShouldCallTrespassAlarm
#undef GetTrespassPackage
#undef InitiateTresPassPackage
#undef CheckShouldAvoid
#undef IsFleeing
#undef GetHandleFromReference
#undef CheckShouldReactToDeadBody
#undef InitiateDeadReaction
#undef GetActorHandle
#undef AddActorToDeadBodyArray
