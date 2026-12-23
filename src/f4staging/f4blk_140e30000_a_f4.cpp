// src/f4staging/f4blk_140e30000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stddef.h>
#include <new>

// @f4 0x140e3a4d0
namespace f4m_140e3a4d0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern unsigned DAT_1438cce04;
extern const float DAT_142c48d60;

struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apObject);
};

static inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apObject) {
  if (apObject && !(apObject->uiRefCount & 0x3ff))
    return BSPointerHandle<TESObjectREFR>();
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

class AIProcess;
class TESTopic;
class BGSScene;
class BGSKeyword;
class BGSDialogueBranch;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};

class TESTopicInfo {
public:
  char pad00[0x20];
  TESTopic *pParentTopic;
  BGSScene *GetScene() const;
};

class DialogueItem {
public:
  char pad00[0x18];
  TESTopicInfo *pInfo;
};

class Actor : public TESObjectREFR {
public:
  char pad30[0x300 - 0x30];
  AIProcess *currentProcess;
  char pad308[0x37c - 0x308];
  BSPointerHandle<TESObjectREFR> hDialogueTarget;
  void StopMoving(float afDecelerationMult);
};

class PlayerCharacter : public Actor {};

class BGSStoryTeller {
public:
  TESTopicInfo *GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                                         TESObjectREFR *apActor, TESObjectREFR *apTarget,
                                         TESTopic *apPrevTopic, BGSDialogueBranch *apBranch,
                                         BGSKeyword *apKeyword);
};

extern BGSStoryTeller *DAT_1458d0778;
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;

class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;

  bool ProcessGreet(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                    TESObjectREFR *apTarget, BGSDialogueBranch *apBranch, bool abForceSub,
                    bool abStop, bool abQue, bool abSayCallBack);
  DialogueItem *GetGreetingInfo();
  void CreateFollownoEscort(Actor *apActor, bool abflag, bool abForce);

private:
  bool ProcessGreet_High(Actor *apActor, TESTopic *apGreetTopic, TESTopicInfo *apGreetTopicInfo,
                         bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);
};

// src: PC_PDB_2019 0x140e3a4d0
bool AIProcess::ProcessGreet(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                             TESObjectREFR *apTarget, BGSDialogueBranch *apBranch,
                             bool abForceSub, bool abStop, bool abQue, bool abSayCallBack) {
  bool bResult = false;
  if (pHigh) {
    MemoryContextScope context(0x72);
    TESTopicInfo *pInfo = DAT_1458d0778->GetRunningQuestTopicInfo(aeType, aeSubtype, apActor,
                                                                 apTarget, 0, apBranch, 0);
    if (pInfo) {
      Actor *pTargetActor = 0;
      if (apTarget) {
        apActor->hDialogueTarget = GetHandle(apTarget);
        if (apTarget->cFormType == 0x41)
          pTargetActor = static_cast<Actor *>(apTarget);
      }
      bResult = ProcessGreet_High(apActor, pInfo->pParentTopic, pInfo, abForceSub, abStop, abQue,
                                  abSayCallBack);
      if (bResult && pTargetActor && apActor == DAT_1459d6fd0) {
        DialogueItem *pItem = DAT_145aa4388->currentProcess->GetGreetingInfo();
        if (pItem && pItem->pInfo->GetScene()) {
          pTargetActor->StopMoving(DAT_142c48d60);
          pTargetActor->currentProcess->CreateFollownoEscort(pTargetActor, true, true);
        }
      }
    }
  }
  return bResult;
}
}   // namespace f4m_140e3a4d0

// @f4 0x140e3a7d0
namespace f4m_140e3a7d0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() throw() { DAT_146a8c9c0 = previous; }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool) throw();

enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};

class TESObjectREFR;
class TESTopicInfo;
class BGSDialogueBranch;
class Actor;

struct ActorVtbl {
    void *slots[0x4e];
    bool (*IsTalking)(const Actor *);
};
class Actor {
public:
    const ActorVtbl *vtbl;
    bool IsTalking() const throw() { return vtbl->IsTalking(this); }
};

class PlayerCharacter;
extern TESObjectREFR *DAT_145aa4388;

class TESTopic {
public:
    TESTopicInfo *GetMatchingInfo(bool &abDispositionFailure, TESObjectREFR *apSpeaker, TESObjectREFR *apTarget) const throw();
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Add(const T &value) throw() {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T *>(data) + index) T(value);
    }
};

struct QueuedDialogue {
    DIALOGUE_TYPE eType;
    DIALOGUE_SUBTYPE eSubtype;
    TESTopic *pTopic;
    TESTopicInfo *pInfo;
    TESObjectREFR *pTarget;
    QueuedDialogue() throw() : eType(DIALOGUE_TYPE(0)), eSubtype(DIALOGUE_SUBTYPE(0)), pTopic(0), pInfo(0), pTarget(0) {}
    static void *operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
};

struct HighProcessData {
    char state[0x308];
    BSTArray<QueuedDialogue *> dialogueQueue;
};

class AIProcess {
public:
    void *pMiddleLow;
    void *pMiddleHigh;
    HighProcessData *pHigh;

    bool ProcessGreet(Actor *apActor, TESTopic *apGreetTopic, TESTopicInfo *apGreetTopicInfo, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack) throw();
    bool ProcessGreet(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR *apTarget, BGSDialogueBranch *apBranch, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack) throw();
    void QueueDialogueToSay(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESTopic *apTopic, TESObjectREFR *apTarget);
};

// src: PC_PDB_2019 0x140e3a7d0
void AIProcess::QueueDialogueToSay(Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESTopic *apTopic, TESObjectREFR *apTarget)
{
    if (!pHigh)
        return;
    MemoryContextScope context(0x72);
    if (apActor && !apActor->IsTalking()) {
        if (apTopic)
            ProcessGreet(apActor, apTopic, 0, false, false, false, false);
        else
            ProcessGreet(apActor, aeType, aeSubtype, apTarget, 0, false, false, false, false);
    } else {
        QueuedDialogue *pDialogue = new QueuedDialogue;
        pDialogue->eType = aeType;
        pDialogue->eSubtype = aeSubtype;
        pDialogue->pTopic = apTopic;
        pDialogue->pTarget = apTarget;
        if (apTopic) {
            bool bdispositionfailure = false;
            pDialogue->pInfo = apTopic->GetMatchingInfo(bdispositionfailure, reinterpret_cast<TESObjectREFR *>(apActor), DAT_145aa4388);
        }
        pHigh->dialogueQueue.Add(pDialogue);
    }
}
}   // namespace f4m_140e3a7d0
