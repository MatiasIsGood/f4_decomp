#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include <math.h>
#include "ActorValue.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include "Actor.h"
#include "AIProcess.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<Actor *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BSFaceGenAnimationData;
class BSPathingAvoidNodeArray;
class GuardActorPackageData;
class GuardPackageData;
class TESTopic;
class TESTopicInfo;
class TESWorldSpace;
extern bool FUN_1424cbac0(IMovementState const *self);
extern class BSFaceGenAnimationData *FUN_140e703c0(AIProcess *self, class Actor &arActor);
// The tracking type is an integer argument with value 1.
extern void FUN_140e62ec0(struct HighProcessData &arData, struct MiddleHighProcessData &arMHData,
                          class Actor *apForActor, int aeType, class TESObjectREFR *apRef,
                          class BSFaceGenAnimationData *apFaceAnimData);
extern bool FUN_140da75a0(Actor const *self);
extern bool FUN_140e2aaa0(AIProcess *self, class Actor *apActor, class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub, bool abStop,
                          bool abQue, bool abSayCallBack);
extern bool FUN_14000ab60(Handle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
extern bool FUN_140d89d90(Actor const *self);
extern class ActorPackage *FUN_140e72d30(AIProcess *self);
extern void FUN_140e45650(AIProcess *self, class Actor *apForActor, bool abHoldDefault);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern class TESPackage *FUN_140e2a710(AIProcess *self);
extern class GuardPackageData const *FUN_14071b6b0(TESPackage const *self);
// The priority is passed as the integer 3.
extern int FUN_140daa580(Actor *self, class Actor *apTarget, int aePriority);
extern bool FUN_140daf800(Actor const *self);
extern bool FUN_140daf820(Actor const *self);
extern void FUN_1400269b0(NiPoint3 *self);
extern float FUN_141b8f7d0(NiPoint3 const *self);
extern void FUN_140e43f90(AIProcess *self, class Actor *apActor, class Actor *apWarnActor);
// The last stack argument is the aim location, passed as the integer 3.
extern bool FUN_140e46aa0(AIProcess *self, class Actor *apActor, class TESObjectREFR *apTarget,
                          bool abHighArc, float afAngleTolerance, int aeAimLocation);
extern void FUN_140daa730(Actor *self, class Actor *apTarget, bool abForceLOS, float afTime);
extern class ActorValue &FUN_14006b1f0();
extern void FUN_140e3b720(AIProcess *self, class Actor *apActor, class Actor *apTarget);
extern bool FUN_140e3b430(AIProcess *self, class Actor *apActor, class Actor *apTarget,
                          class Actor *apAlly);
extern void FUN_140d87870(Actor *self, bool abFlag);
extern void *FUN_1400030d0(unsigned __int64 aSize);
extern class TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
// Both path calls receive the address of a temporary owning pointer.
extern void FUN_140daf050(Actor *self, void *aspRequest, class NiPoint3 const &aGoalLocation,
                          class TESObjectCELL *apCell, class TESWorldSpace *apWorldSpace,
                          float afTargetRadius, class BSPathingAvoidNodeArray *apAvoidNodes,
                          bool bWalkingExitsOnly);
extern bool FUN_140dae310(Actor *self, void *aspPathingRequest);
extern void FUN_140e310d0(AIProcess *self, class Actor *apActor,
                          class GuardActorPackageData *apData);

extern float DAT_145b5b6d0;
extern const float DAT_143794ca0;
extern SettingT<GameSettingCollection> fWarningWarnTimer;
extern SettingT<GameSettingCollection> fWarningTimer;
extern SettingT<GameSettingCollection> fAIIdleWaitTime;
extern SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees;
extern SettingT<GameSettingCollection> fGuardWarnApproachDistance;
extern unsigned DAT_1438cce04;
extern Actor *DAT_145aa4388;
struct ActorMethods {
  void *base[192];
  bool (*IsDead)(Actor *, bool);
  void *attributes[6];
  float (*GetHeading)(Actor *);
  void *facing;
  void (*DrawWeapon)(Actor *, bool);
};
// Movement calls use the state subobject after the reference and magic target.
struct ActorComponents {
  TESObjectREFR reference;
  MagicTarget magicTarget;
  ActorState movement;
};

static inline ActorMethods *Methods(Actor *actor) {
  return *reinterpret_cast<ActorMethods **>(actor);
}

static inline float Value(Actor &actor, ActorValueInfo *info) { return actor.GetActorValue(*info); }

static inline bool TestFlag(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }

struct HighProcessData {
  char state[0x3e4];
  float alertTime;
  char dialogue[0x50];
  void *greeting;
  char headTracking[0x133];
  bool alerted;
};
class GuardPackageData {
public:
  char data[12];
  int maxWarnings;
};
struct IAIWorldLocation {
  struct Methods {
    void *base[5];
    bool (*Includes)(const IAIWorldLocation *, Actor *);
  } *methods;
  bool Contains(Actor *ref) const { return methods->Includes(this, ref); }
};
class GuardActorPackageData {
public:
  void *methods;
  unsigned eState;
  ActorHandle hGuardWarnedActor;
  int iWarningCount;
  float fGuardTimer;
  IAIWorldLocation *pWarnOnlyArea, *pWarnAndAttackArea, *pAttackImmediatelyArea;
  void *pSuspiciousOf, *pWarnFromLoc;
  bool bInterruptMode, bWaitingForWarnAnimToFinish;
};
// The caller passes the address of a copy of the handle.
extern void FUN_140f56d80(GuardActorPackageData *, const ActorHandle *);
class PathingRequest {
public:
  struct Methods {
    void (*destroy)(PathingRequest *, int);
  } *methods;
  long refCount;
  char parameters[116];
  struct Options {
    char data[3];
    unsigned char approach : 1, follow : 1, other : 6;
  } options;
};
// The constructor returns the initialized request in the result register.
extern PathingRequest *FUN_14077b570(void *);
struct RequestPtr {
  PathingRequest *ptr;
  RequestPtr(PathingRequest *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  __forceinline ~RequestPtr() {
    PathingRequest *request = ptr;
    if (request && !_InterlockedDecrement(&request->refCount))
      request->methods->destroy(request, 1);
  }
};
// The shared AIProcess layout omits this method. Its receiver precedes the actor and package data.
// src: PC_PDB_2019 0x140e5ca40
void ProcessGuardWaitToAttack(AIProcess *process, Actor *apActor, GuardActorPackageData *apData) {
  if (process->pHigh) {
    if (apData->bWaitingForWarnAnimToFinish) {
      apData->fGuardTimer += DAT_145b5b6d0;
      if (apData->fGuardTimer >= fWarningWarnTimer.Float()) {
        ++apData->iWarningCount;
        apData->fGuardTimer = 0;
        apData->bWaitingForWarnAnimToFinish = false;
      }
    }
    bool greeting = false;
    NiPointer<Actor> spwarnedActor;
    ActorHandle handle = apData->hGuardWarnedActor;
    FUN_140023870(handle, spwarnedActor);
    bool moving = FUN_1424cbac0(&reinterpret_cast<ActorComponents *>(apActor)->movement);
    Actor *&warned = spwarnedActor.m_pObject;
    if (!moving && process->pHigh)
      FUN_140e62ec0(*process->pHigh, *process->pMiddleHigh, apActor, 1, warned,
                    FUN_140e703c0(process, *apActor));
    if (process->pHigh->greeting) {
      greeting = true;
      if (FUN_140da75a0(apActor))
        FUN_140e2aaa0(process, warned, 0, 0, false, false, false, false);
    }
    NiPointer<TESObjectREFR> spgeneric;
    FUN_14000ab60(process->hGenericLocation, spgeneric);
    if (warned && !Methods(warned)->IsDead(warned, false) && warned->nLifeState != 1 &&
        !FUN_140d89d90(warned) &&
        !TestFlag(*reinterpret_cast<const unsigned *>(warned->m_uFlags), 31) &&
        warned->nLifeState != 3) {
      IAIWorldLocation *immediate = apData->pAttackImmediatelyArea,
                       *attack = apData->pWarnAndAttackArea, *warn = apData->pWarnOnlyArea;
      bool inImmediate = immediate ? immediate->Contains(warned) : false;
      bool inAttack = inImmediate || (attack && attack->Contains(warned));
      bool inWarn = warn ? warn->Contains(warned) : false;
      bool waiting = apData->bWaitingForWarnAnimToFinish;
      if (!inAttack && !inWarn && !inImmediate) {
        ActorPackage *package = FUN_140e72d30(process);
        if (!package || !TestFlag(package->iModifiedPackageFlag, 23))
          Methods(apActor)->DrawWeapon(apActor, false);
        FUN_140e45650(process, apActor, true);
        if (apData->bInterruptMode)
          FUN_140d892e0(apActor, false);
        else {
          apData->eState = 1;
          apData->iWarningCount = 0;
          apData->fGuardTimer = 0;
        }
      } else {
        if (process->pHigh)
          process->pHigh->alertTime = fAIIdleWaitTime.Float();
        process->pHigh->alerted = true;
        if (static_cast<int>(apActor->nWeaponState) < 3)
          Methods(apActor)->DrawWeapon(apActor, true);
        if ((!greeting && !waiting) || inImmediate) {
          TESPackage *package = FUN_140e2a710(process);
          const GuardPackageData *settings = package ? FUN_14071b6b0(package) : 0;
          int limit = settings ? settings->maxWarnings : 3;
          bool shouldWarn = apData->fGuardTimer >= fWarningTimer.Float() && !inImmediate &&
                            FUN_140daa580(apActor, warned, 3) > 0;
          bool shouldAttack = apData->iWarningCount > limit || inImmediate;
          apData->fGuardTimer += DAT_145b5b6d0;
          if (shouldWarn) {
            bool facing = false;
            if (!FUN_140daf800(apActor) && !FUN_140daf820(apActor)) {
              __declspec(align(16)) NiPoint3A offset;
              offset = warned->data.Location - apActor->data.Location;
              NiPoint3 toWarnedActor = offset;
              FUN_1400269b0(&toWarnedActor);
              float yaw = FUN_141b8f7d0(&toWarnedActor);
              facing = fabsf(yaw - Methods(apActor)->GetHeading(apActor)) <
                       fAIUseWeaponToleranceDegrees.Float() * DAT_143794ca0;
            }
            if (!facing)
              facing = apData->fGuardTimer >= fWarningTimer.Float() * 2;
            if (facing) {
              FUN_140e43f90(process, apActor, warned);
              apData->fGuardTimer = 0;
              if (!inWarn)
                apData->bWaitingForWarnAnimToFinish = true;
              else
                apData->fGuardTimer = -fWarningWarnTimer.Float();
              FUN_140e46aa0(process, apActor, warned, false,
                            fAIUseWeaponToleranceDegrees.Float() * DAT_143794ca0, 3);
            }
          }
          if (shouldAttack) {
            FUN_140daa730(apActor, warned, false, -1.0f);
            bool started = true;
            if (Value(*apActor, FUN_14006b1f0().pAGGRESSION) == 0 &&
                Value(*apActor, FUN_14006b1f0().pCONFIDENCE) == 0)
              FUN_140e3b720(process, apActor, warned);
            else {
              started = FUN_140e3b430(process, apActor, warned, 0);
              if (warned == DAT_145aa4388)
                FUN_140d87870(apActor, true);
            }
            if (started &&
                process->CurrentPackage.pData == reinterpret_cast<ActorPackageData *>(apData))
              apData->eState = 0;
          } else if (FUN_1424cbac0(&reinterpret_cast<ActorComponents *>(apActor)->movement) &&
                     FUN_1424cbac0(&reinterpret_cast<ActorComponents *>(warned)->movement)) {
            void *block = FUN_1400030d0(0x140);
            RequestPtr request(block ? FUN_14077b570(block) : 0);
            {
              RequestPtr base(request.ptr);
              TESObjectCELL *cell = warned->pParentCell;
              FUN_140daf050(apActor, &base, warned->data.Location, cell, FUN_14040f290(warned),
                            fGuardWarnApproachDistance.Float(), 0, false);
            }
            PathingRequest::Options &options = request.ptr->options;
            options.approach = false;
            options.follow = true;
            RequestPtr base(request.ptr);
            FUN_140dae310(apActor, &base);
          }
        }
      }
      return;
    } else {
      if (apData->bInterruptMode)
        FUN_140d892e0(apActor, false);
      else {
        ActorHandle invalid;
        invalid.iBits = DAT_1438cce04;
        FUN_140f56d80(apData, &invalid);
        apData->bWaitingForWarnAnimToFinish = false;
        apData->eState = 0;
        FUN_140e310d0(process, apActor, apData);
        apData->iWarningCount = 0;
        apData->fGuardTimer = 0;
        apData->fGuardTimer = fWarningTimer.Float() - 0.1f;
      }
    }
  }
}
