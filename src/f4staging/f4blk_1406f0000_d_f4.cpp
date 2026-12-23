// src/f4staging/f4blk_1406f0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1406fdd00
namespace f4m_1406fdd00 {
class AIProcess;
class Actor;
class BGSPackageDataList;
class BGSPackageDataTopic;
class BGSProcessContext;
class DialogueItem;
class ExtraDataList;
class IPackageData;
class PlayerCharacter;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
extern class TESTopic *FUN_140094050(ExtraDataList *self);
extern class DialogueItem *FUN_140094080(ExtraDataList *self);
extern class IPackageData *
FUN_1406c09e0(void *self, unsigned int aiIndex,
              class BGSPackageDataList &aPackageDataList);
extern TESTopicInfo *FUN_1406b24f0(BGSPackageDataTopic *self,
                                   TESObjectREFR *speaker,
                                   TESObjectREFR *target,
                                   bool &dispositionFailure);
extern void FUN_140e3c2b0(AIProcess *self, class Actor *apActor);
extern void FUN_140e39fa0(AIProcess *self);
extern int FUN_140d73dd0(Actor const *self);
extern void FUN_140e45500(AIProcess *self, class Actor *apForActor);
extern void FUN_140e45250(AIProcess *self, class Actor *apForActor,
                          class TESObjectREFR *apRef);
extern bool FUN_140e99520(PlayerCharacter *self);
extern int FUN_140db8920(Actor const *self);
extern bool FUN_140d71fa0(Actor const *self, bool abIncludeProtected);
extern bool FUN_140e2aaa0(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern bool FUN_14061a310(TESTopic *self, class DialogueItem &arOutItem,
                          class TESObjectREFR *apSpeaker,
                          class TESObjectREFR *apTarget,
                          class TESTopicInfo *apInfo,
                          class TESTopic *apPreviousTopic,
                          void *apConversationList);
extern bool FUN_140ca0ba0(DialogueItem *self);
extern void FUN_140ca0c40(DialogueItem *self, int aeScript, bool abMenuWaiting);
extern void FUN_1407170e0(BGSProcessContext *self);

extern unsigned DAT_1438cce04;
extern PlayerCharacter *DAT_145aa4388;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { this->handle = DAT_1438cce04; }
  BSPointerHandle(const BSPointerHandle &other) { this->handle = other.handle; }
  template <class U> BSPointerHandle(const BSPointerHandle<U, Base> &other) {
    this->handle = other.handle;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern bool FUN_14000ac90(const RefHandle &aHandle, void *spSmartPointerOut);
extern ActorHandle FUN_1400229c0(Actor *apPtr);
struct RefOps {
  void (*formOperations[0x61])();
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void (*referenceOperations[0x5e])();
  bool (*IsDead)(const TESObjectREFR *, bool);
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&refCount);
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  RefOps *ops;
  char formData[0x12];
  unsigned char formType;
  char formTail[5];
  BSHandleRefObject handleRef;
  char referenceData[0xd0];
  ExtraDataList *extraList;
};
class Actor : public TESObjectREFR {
public:
  char statePrefix[0x28];
  unsigned movementFlags;
  char actorData[0x1cc];
  AIProcess *pCurrentProcess;
  char combatData[0x74];
  RefHandle hDialogueItemTarget;
  void SetDialogueItemTarget(RefHandle target) { hDialogueItemTarget = target; }
  ActorHandle FUN_140d89690();
  ActorHandle GetHandle() {
    if (!(handleRef.refCount & 0x3ff))
      return ActorHandle();
    return FUN_1400229c0(this);
  }
};
struct TargetContext {
  TargetContext(Actor *speaker, void *owner) : actor(speaker), package(owner) {}
  Actor *actor;
  void *package;
};
class IAITarget {
public:
  virtual void DestroyTarget();
  virtual void CopyTarget();
  virtual void LoadTarget();
  virtual void SaveTarget();
  virtual RefHandle GetTarget(const TargetContext &);
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool QBool() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class BGSPackageDataTopic : public IPackageData {};
class TESTopicInfo {
public:
  char formData[0x20];
  TESTopic *pParentTopic;
};
class DialogueItem {
public:
  char responses[0x18];
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  void *pQuest;
  TESObjectREFR *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip, bSubtitle;
  DialogueItem();
  ~DialogueItem();
};
struct BGSProcessParams {
  Actor *actor;
  void *package;
  BGSPackageDataList *packageData;
};
struct BGSProcedureSayExecState {
  void *vtable;
  bool started;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  BGSProcedureSayExecState &rExecState;
  BGSPackageDataList &GetPackageData() const { return *rParams.packageData; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->handleRef.DecRefCount();
  }
};
class BGSProcedureBase {
public:
  virtual void Process(BGSProcessContext &arContext) const = 0;
  char Parameters[32];
  unsigned uiFlags;
  void *pFlagOverrides;
  IPackageData *Param(BGSProcessContext &context, unsigned index) const {
    return FUN_1406c09e0(const_cast<char *>(Parameters), index,
                         context.GetPackageData());
  }
  bool BoolParam(BGSProcessContext &context, unsigned index,
                 bool fallback) const {
    IPackageData *data = Param(context, index);
    return data ? data->QBool() : fallback;
  }
};
class BGSProcedureSay : public BGSProcedureBase {
public:
  virtual void Process(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406fdd00
void BGSProcedureSay::Process(BGSProcessContext &arContext) const {
  Actor *actor = arContext.rParams.actor;
  AIProcess *process = actor->pCurrentProcess;
  if (!process)
    return;
  BGSProcedureSayExecState &state = arContext.rExecState;
  if (state.started) {
    if (!FUN_140094050(actor->extraList) && !FUN_140094080(actor->extraList))
      FUN_1407170e0(&arContext);
  } else {
    BGSPackageDataTopic *data =
        static_cast<BGSPackageDataTopic *>(Param(arContext, 0));
    if (!data)
      return;
    NiPointer<TESObjectREFR> sptarget;
    BGSPackageDataList &packageData = arContext.GetPackageData();
    TESObjectREFR *resolved = 0;
    IAITarget *targetData = static_cast<TargetData *>(
        FUN_1406c09e0(const_cast<char *>(Parameters), 1, packageData));
    TargetContext targContext(actor, arContext.rParams.package);
    Actor *targetActor;
    if (targetData) {
      FUN_14000ac90(targetData->GetTarget(targContext), &resolved);
      sptarget.ptr = resolved;
    }
    if (sptarget.ptr)
      targetActor = sptarget.ptr->formType == 0x41
                        ? static_cast<Actor *>(sptarget.ptr)
                        : 0;
    else
      targetActor = 0;
    bool bdispositionFailure;
    TESTopicInfo *info =
        FUN_1406b24f0(data, actor, sptarget.ptr, bdispositionFailure);
    if (!info)
      return;
    TESTopic *topic = info->pParentTopic;
    bool wait = BoolParam(arContext, 2, true);
    bool track = BoolParam(arContext, 3, true);
    bool forceSub = BoolParam(arContext, 4, false);
    state.started = true;
    actor->ops->StopCurrentDialogue(actor, false);
    if (!actor->ops->IsDead(actor, true)) {
      FUN_140e3c2b0(process, actor);
      FUN_140e39fa0(process);
      if (FUN_140d73dd0(actor) == 0) {
        if (targetActor && track) {
          AIProcess *targetProcess = targetActor->pCurrentProcess;
          FUN_140e45500(targetProcess, targetActor);
          FUN_140e45250(targetProcess, targetActor, actor);
          targetActor->SetDialogueItemTarget(actor->GetHandle());
        }
        FUN_140e45500(process, actor);
        if (sptarget.ptr)
          FUN_140e45250(process, actor, sptarget.ptr);
      }
      if (!FUN_140e99520(DAT_145aa4388) && FUN_140db8920(actor) == 0 &&
          !(FUN_140d71fa0(actor, true) &&
            (actor->movementFlags & 0x1e0000) == 0xe0000)) {
        if (targetActor)
          actor->SetDialogueItemTarget(targetActor->FUN_140d89690());
        FUN_140e2aaa0(process, actor, topic, info, forceSub, false, true, true);
      } else {
        DialogueItem voice;
        if (FUN_14061a310(topic, voice, actor, sptarget.ptr, info, 0, 0)) {
          FUN_140ca0ba0(&voice);
          FUN_140ca0c40(&voice, 0, false);
          FUN_140ca0c40(&voice, 1, false);
        }
      }
    }
    if (!wait)
      FUN_1407170e0(&arContext);
  }
}
}   // namespace f4m_1406fdd00
