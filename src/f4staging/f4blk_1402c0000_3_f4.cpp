// src/f4staging/f4blk_1402c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1402c31a0
namespace f4m_1402c31a0 {
class AIProcess;
class Actor;
class BGSScene;
class BGSSceneActionNPCResponseDialogue;
class TESFurniture;
class TESTopicInfo;
class ExtraDataList;
class MenuTopicManager;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;

extern unsigned DAT_1438cce04;
template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() { this->value = DAT_1438cce04; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T> class NiPointer;
extern bool FUN_140315130(TESFurniture const *self);
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount);
extern bool FUN_140da8850(Actor const *self);
class AIProcess {
public:
  enum HEAD_TRACK_TYPE { DialogueTarget = 3 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const;
  ObjectHandle FUN_140e75370() const;
};
class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const;
};
class TESForm {
public:
  bool TestFormFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
  virtual ~TESForm();
  char formData[8];
  unsigned formFlags, formID;
  unsigned short inGameFlags;
  unsigned char formType;
  char tail[5];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() {
    if (!(_InterlockedDecrement(&refCount) & 1023))
      DeleteThis();
  }
};
struct RefMethods {
  void *formMethods[78];
  bool (*IsTalking)(const TESObjectREFR *);
  void *speechState[2];
  void (*UpdateSayTo)(TESObjectREFR *, bool);
  void *sceneMethods[15];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void *referenceMethods[94];
  bool (*IsDead)(const TESObjectREFR *, bool);
  void *actorMethods[56];
  void (*ExitFurniture)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xe0 - 0x30];
  TESFurniture *pObjectReference;
  char referenceTail[0x100 - 0xe8];
  ExtraDataList *spExtraList;
  RefMethods *methods() const {
    return *reinterpret_cast<RefMethods *const *>(this);
  }
  bool IsTalking() const { return methods()->IsTalking(this); }
  bool IsDead(bool abNotEssential) const {
    return methods()->IsDead(this, abNotEssential);
  }
  Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
  char actorHeader[0x130 - 0x108];
  unsigned stateFlags;
  char actorData[0x2d0 - 0x134];
  unsigned m_uFlags;
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char visibilityData[0x484 - 0x308];
  unsigned nVisFlags;
};
inline Actor *TESObjectREFR::AsActor() {
  return formType == 65 ? static_cast<Actor *>(this) : 0;
}
class PlayerCharacter : public Actor {
public:
  char playerData[0xd3c - 0x488];
  int conversationState;
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const ObjectHandle &h);
  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
template <class T> NiPointer<T>::NiPointer(const ObjectHandle &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class TESTopic {
public:
  char header[0x32];
  unsigned short subtype;
};
extern bool FUN_1402c21f0(BGSScene const *);
class BGSScene {
public:
  char header[40];
  unsigned m_uFlags;
  char sceneData[0xa8 - 44];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  char state[0xe0 - 0xbc];
  bool bFaceTarget;
  bool AllowsTemplateCamera() const {
    if (pTemplateScene)
      return FUN_1402c21f0(pTemplateScene);
    return (uiFlags >> 5) & 1;
  }
};
extern MenuTopicManager *DAT_1458ceb30;
extern PlayerCharacter *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
extern float DAT_145b5b6d0;
class BGSSceneAction {
public:
  bool FlagClear(unsigned bit) const { return ((~(iFlags >> bit)) & 1) != 0; }
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *);
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x68 - 0x20];
  struct HeadTargets : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned operator[](unsigned i) const {
      return static_cast<unsigned *>(data)[i];
    }
  } iHeadTrackTargetA;
  unsigned iHeadTargetValue;
  float fHeadTrackChangeTimer;
  TESTopic *pCurrentTopic;
};
class BGSSceneActionNPCResponseDialogue
    : public BGSSceneActionConversationBase {
public:
  virtual void UpdateAction(BGSScene *);
};
class TESTopicInfo {
public:
  char infoData[0x20];
  TESTopic *pTopic;
};
class DialogueItem {
public:
  char itemData[0x20];
  TESTopic *pTopic;
};
class ModelLoader;
class PlayerCamera;
class ExtraSayToTopicInfo;
extern ModelLoader *DAT_1458cee90;
extern PlayerCamera *DAT_1458ceb28;
extern const char *DAT_143730eb0;
extern class ExtraSayToTopicInfo *FUN_14008f5c0(ExtraDataList const *self);
extern class DialogueItem *FUN_140e3ab30(AIProcess *self);
extern void FUN_140e398e0(AIProcess *self, float afTimer);
extern bool FUN_14124e7f0(PlayerCamera const *self, unsigned int auiState);
extern bool FUN_140db62f0(Actor *self, class TESObjectREFR const &arRef,
                          bool abCheckLineOfSight);
extern bool FUN_140db9930(Actor *self);
extern bool FUN_140d73430(Actor const *self, class TESObjectREFR *apTarget);
extern bool FUN_1400e4680(ModelLoader const *self,
                          class TESObjectREFR const *apRef);
extern class TESTopicInfo *FUN_140eb8c00(PlayerCharacter const *self);
extern int FUN_140621cb0(TESTopicInfo const *self);
extern void FUN_140ae1e90(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning);
extern class TESTopicInfo *
FUN_1402c3880(BGSSceneActionNPCResponseDialogue const *self,
              class BGSScene *apParentScene);
extern bool FUN_140e2aaa0(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern void FUN_140ca2d00(MenuTopicManager *self, bool abSkip);
extern void FUN_140ca30f0(MenuTopicManager *self);
extern void FUN_14058e5b0(BGSScene *self, unsigned int aiValue);
extern void FUN_1402c2610(BGSScene *self, class TESObjectREFR *apRef);
extern bool FUN_140e3b300(AIProcess const *self);
extern void FUN_1402c1420(BGSSceneActionConversationBase *self,
                          class BGSScene *apParentScene, class Actor *apActor);

// src: PC_PDB_2019 0x1402c31a0
void BGSSceneActionNPCResponseDialogue::UpdateAction(BGSScene *apParentScene) {
  NiPointer<TESObjectREFR> spref(
      apParentScene->pParentQuest->GetAliasedRef(iActorID));
  if (spref.ptr) {
    Actor *actor = spref.ptr->AsActor();
    if (!actor) {
      if (FUN_14008f5c0(spref.ptr->spExtraList))
        spref.ptr->methods()->UpdateSayTo(spref.ptr, true);
      else
        EndAction(apParentScene);
    } else {
      if (!TestFlag(14)) {
        bool canStart = true;
        if (actor->IsTalking() && actor->pCurrentProcess) {
          DialogueItem *greet = FUN_140e3ab30(actor->pCurrentProcess);
          if (greet) {
            unsigned short subtype = greet->pTopic->subtype;
            if (subtype == 0x58 || subtype == 0x11 || subtype == 0x76)
              return;
          }
        }
        {
          ObjectHandle targetHandle =
              actor->pCurrentProcess
                  ? ObjectHandle(
                        actor->pCurrentProcess->GetCurrentHeadTrackTarget(
                            AIProcess::DialogueTarget))
                  : ObjectHandle();
          NiPointer<TESObjectREFR> sptarget(targetHandle);
          NiPointer<TESObjectREFR> spfurniture(
              actor->pCurrentProcess->FUN_140e75370());
          if (spfurniture.ptr &&
              FUN_140315130(spfurniture.ptr->pObjectReference) &&
              (FUN_140d79b00(actor, false) || FUN_140da8850(actor))) {
            if (!FUN_140da8850(actor))
              actor->methods()->ExitFurniture(actor);
            canStart = false;
          } else if (apParentScene->AllowsTemplateCamera() &&
                     actor == DAT_1459d6fd0) {
            if (DAT_145aa4388->conversationState < 4) {
              canStart = false;
              FUN_140e398e0(DAT_145aa4388->pCurrentProcess,
                            DAT_145b5b6d0 * -1.0f);
            }
          } else if (sptarget.ptr &&
                     ((actor->nVisFlags & 7) == 7 ||
                      FUN_14124e7f0(DAT_1458ceb28, 12)) &&
                     FUN_140db62f0(actor, *sptarget.ptr, false) &&
                     QFaceHeadTrackTarget(apParentScene)) {
            if (FUN_140db9930(actor))
              actor->m_uFlags |= 1u << 22;
            else
              actor->m_uFlags &= ~(1u << 22);
            if (TestFlag(22))
              canStart = FUN_140d73430(actor, sptarget.ptr);
            else
              canStart = true;
          }
        }
        if (!canStart)
          return;
        AIProcess *process = actor->pCurrentProcess;
        if (!actor->IsTalking()) {
          if (FUN_1400e4680(DAT_1458cee90, actor))
            return;
          if (FUN_140eb8c00(DAT_145aa4388) &&
              !FUN_140621cb0(FUN_140eb8c00(DAT_145aa4388)))
            FUN_140ae1e90(DAT_143730eb0, 0, true, true);
          TESTopicInfo *info = FUN_1402c3880(this, apParentScene);
          if (info) {
            pCurrentTopic = info->pTopic;
            iFlags |= 1u << 14;
            if (process && FUN_140e2aaa0(process, actor, info->pTopic, info,
                                         false, false, false, false)) {
              FUN_140ca2d00(DAT_1458ceb30, false);
              FUN_140ca30f0(DAT_1458ceb30);
              if (FlagClear(21)) {
                FUN_14058e5b0(apParentScene, iActorID);
                FUN_1402c2610(apParentScene, DAT_145aa4388);
              }
              return;
            }
          }
          EndAction(apParentScene);
        } else
          actor->methods()->StopCurrentDialogue(actor, false);
      } else {
        if (actor->IsDead(true) || actor->TestFormFlag(11) ||
            (!actor->IsTalking() && (!actor->pCurrentProcess ||
                                     !FUN_140e3b300(actor->pCurrentProcess)))) {
          EndAction(apParentScene);
        } else if (iHeadTrackTargetA.size > 1) {
          fHeadTrackChangeTimer -= DAT_145b5b6d0;
          if (!(fHeadTrackChangeTimer > 0))
            FUN_1402c1420(this, apParentScene, actor);
        }
      }
    }
  } else
    EndAction(apParentScene);
}
}   // namespace f4m_1402c31a0

// @f4 0x1402c3700
namespace f4m_1402c3700 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
public:
    static void DialogueConversationCallBack(void* apData, bool abStarted);
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aHandle) : iBits(aHandle.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; a null or stale handle is cleared and the pointer points at nothing.
// src: PC_PDB_2019 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}



class BGSLoadFormBuffer;
class BGSScenePhase;
class BGSSceneAction;

// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// A quest; its aliases name the references that fill them.  src: f4decomp_symbols.json (TESQuest::GetAliasedRef)
class TESQuest : public TESForm {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator> layout)
template <class T>
struct Unknown1402c3700Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A list of conditions.  src: PC_PDB_2019 TESCondition
class TESCondition {
public:
    void* pHead;
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// A scene of a quest.  src: PC_PDB_2019 BGSScene (layout)
class BGSScene : public TESForm, public IKeywordFormBase {
public:
    uint32_t m_uFlags;
    Unknown1402c3700Array<BGSScenePhase*> PhasesA;
    Unknown1402c3700Array<unsigned int> ActorsA;
    Unknown1402c3700Array<unsigned int> ActorFlagsA;
    Unknown1402c3700Array<unsigned int> ActorProgressionFlagsA;
    Unknown1402c3700Array<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    bool bShouldNotRotateToTrack;
};

// One action of a scene.  src: PC_PDB_2019 BGSSceneAction
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual void InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer* apBuffer);

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    uint32_t iUniqueID : 30;
};

class TESTopic;
class BGSKeyword;
class BGSSoundOutput;

// The shared part of the scene actions that run a conversation.  src: PC_PDB_2019 BGSSceneActionConversationBase
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
    TESTopic* pResponseTopicsA[4];
    BGSKeyword* pResponseSubtypeKeywordsA[4];
    BGSSoundOutput* pOutputModel;
    Unknown1402c3700Array<unsigned int> iHeadTrackTargetA;
    unsigned int iHeadTargetValue;
    float fHeadTrackChangeTimer;
    TESTopic* pCurrentTopic;
};

// A scene action in which an actor answers the player.  src: PC_PDB_2019 BGSSceneActionNPCResponseDialogue
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
    virtual void InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*);
};

// Restarts the conversation callback of the speaking actor of an action still running.
// src: PC_PDB_2019 0x1402c3700
void BGSSceneActionNPCResponseDialogue::InitLoadGame(BGSScene* apParentScene, BGSLoadFormBuffer*)
{
    if (bActive && !bActionComplete) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(apParentScene->pParentQuest->GetAliasedRef(iActorID));
        if (spref) {
            Actor::DialogueConversationCallBack(reinterpret_cast<void*>(static_cast<uintptr_t>(spref->iFormID)), true);
        }
    }
}
}   // namespace f4m_1402c3700

// @f4 0x1402c3790
namespace f4m_1402c3790 {
class HandleManager;
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

class TESTopic;
class BGSKeyword;
class BGSDialogueBranch;

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (DIALOGUE_TYPE)
enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_TOPIC = 0
};

// src: PC_PDB_2019 (DIALOGUE_SUBTYPE)
enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_CUSTOM = 0,
    DIALOGUE_SUBTYPE_SCENE = 2
};

// src: PC_PDB_2019 (TESTopicInfo)
// src: reasoned layout (the topic the info belongs to at 20)
class TESTopicInfo : public TESForm
{
public:
    TESTopic* pParentTopic;     // 20
};

// src: PC_PDB_2019 (BGSStoryTeller)
class BGSStoryTeller
{
public:
    // src: PC_PDB_2019 0x1407fa8e0
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
        TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (PlayerCharacter)
// src: reasoned layout (the player's chosen scene response at d3c; 4 while none is chosen)
class PlayerCharacter : public TESObjectREFR
{
public:
    int GetSceneResponse() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xd3c);
    }
};

extern BGSStoryTeller* DAT_1458d0778;              // BGSStoryTeller::pinstanceS
// The player, held through its smart pointer.
// Q14: declared as the smart pointer and read through it; as a plain PlayerCharacter* global the player is kept in
// rdx rather than rax, the response index moves to other registers and the story teller's arguments are set up in
// another order.
extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern const unsigned int DAT_1436e0238[];         // per response: the action flag that answers with a keyword

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSSceneActionConversationBase)
// src: reasoned layout (one topic and one subtype keyword per player response)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    TESTopic* pResponseTopicA[4];           // 20
    BGSKeyword* pResponseKeywordA[4];       // 40
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue; 0x90 bytes)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopic* GetCurrentTopic(BGSScene* apParentScene) const;
};

// src: PC_PDB_2019 0x1402c3790
TESTopic* BGSSceneActionNPCResponseDialogue::GetCurrentTopic(BGSScene* apParentScene) const
{
    TESTopic* pTopic = 0;
    // Look up the reference that fills the speaker's alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer is zeroed before the alias getter runs and saves the registers differently.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
    // The response the player chose; 4 means none yet.
    int iResponse = DAT_145aa4388->GetSceneResponse();
    if (iResponse != 4) {
        if (iFlags & DAT_1436e0238[iResponse]) {
            // This response answers with the topic of a running quest's info, picked by its subtype keyword when
            // there is one.
            BGSKeyword* pKeyword = pResponseKeywordA[iResponse];
            pTopic = DAT_1458d0778->GetRunningQuestTopicInfo(DIALOGUE_TYPE_TOPIC,
                pKeyword ? DIALOGUE_SUBTYPE_CUSTOM : DIALOGUE_SUBTYPE_SCENE, spref, DAT_145aa4388, 0, 0,
                pKeyword)->pParentTopic;
        } else {
            // Otherwise the response's own topic.
            pTopic = pResponseTopicA[iResponse];
        }
    }
    return pTopic;
}
}   // namespace f4m_1402c3790

// @f4 0x1402c3880
namespace f4m_1402c3880 {
class HandleManager;
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

class TESTopicInfo;
class BGSKeyword;
class BGSDialogueBranch;

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (TESTopic)
class TESTopic
{
public:
    // src: PC_PDB_2019 0x14061a7a0
    TESTopicInfo* GetMatchingInfo(TESObjectREFR* apSpeaker, TESObjectREFR* apTarget) const;
};

// src: PC_PDB_2019 (DIALOGUE_TYPE)
enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_TOPIC = 0
};

// src: PC_PDB_2019 (DIALOGUE_SUBTYPE)
enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_CUSTOM = 0,
    DIALOGUE_SUBTYPE_SCENE = 2
};

// src: PC_PDB_2019 (BGSStoryTeller)
class BGSStoryTeller
{
public:
    // src: PC_PDB_2019 0x1407fa8e0
    TESTopicInfo* GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
        TESObjectREFR* apTarget, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (PlayerCharacter)
// src: reasoned layout (the player's chosen scene response at d3c; 4 while none is chosen)
class PlayerCharacter : public TESObjectREFR
{
public:
    int GetSceneResponse() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xd3c);
    }
};

extern BGSStoryTeller* DAT_1458d0778;              // BGSStoryTeller::pinstanceS
// The player, held through its smart pointer.
// Q14: declared as the smart pointer and read through it; as a plain PlayerCharacter* global the player is kept in
// rdx rather than r8 and the story teller's arguments are set up in another order.
extern NiPointer<PlayerCharacter> DAT_145aa4388;
extern const unsigned int DAT_1436e0238[];         // per response: the action flag that answers with a keyword

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSSceneActionConversationBase)
// src: reasoned layout (one topic and one subtype keyword per player response)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    TESTopic* pResponseTopicA[4];           // 20
    BGSKeyword* pResponseKeywordA[4];       // 40
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue; 0x90 bytes)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    TESTopicInfo* GetCurrentTopicInfo(BGSScene* apParentScene) const;
};

// src: PC_PDB_2019 0x1402c3880
TESTopicInfo* BGSSceneActionNPCResponseDialogue::GetCurrentTopicInfo(BGSScene* apParentScene) const
{
    TESTopicInfo* pInfo = 0;
    // Look up the reference that fills the speaker's alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer is zeroed before the alias getter runs and saves the registers differently.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
    // The response the player chose; 4 means none yet.
    int iResponse = DAT_145aa4388->GetSceneResponse();
    if (iResponse != 4) {
        if (iFlags & DAT_1436e0238[iResponse]) {
            // This response answers with a running quest topic, picked by its subtype keyword when there is one.
            BGSKeyword* pKeyword = pResponseKeywordA[iResponse];
            pInfo = DAT_1458d0778->GetRunningQuestTopicInfo(DIALOGUE_TYPE_TOPIC,
                pKeyword ? DIALOGUE_SUBTYPE_CUSTOM : DIALOGUE_SUBTYPE_SCENE, spref, DAT_145aa4388, 0, 0, pKeyword);
        } else {
            // Otherwise the response's own topic gives the info that matches the speaker and the player.
            TESTopic* pTopic = pResponseTopicA[iResponse];
            if (pTopic)
                pInfo = pTopic->GetMatchingInfo(spref, DAT_145aa4388);
        }
    }
    return pInfo;
}
}   // namespace f4m_1402c3880

// @f4 0x1402c3970
namespace f4m_1402c3970 {
class HandleManager;
class BGSScene;
class DialogueResponse;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (ExtraSayToTopicInfo)
// src: reasoned layout (the time spoken so far at 48, the length of the line at 4c, done flag at 51)
class ExtraSayToTopicInfo
{
public:
    uint64_t unk00[0x48 / 8];
    float fElapsed;             // 48
    float fDuration;            // 4c
    bool bUnk50;                // 50
    bool bDone;                 // 51
};

// src: PC_PDB_2019 (DialogueItem)
class DialogueItem
{
public:
    bool HasNextResponse() const;                       // src: PC_PDB_2019 0x140ca0c00
    DialogueResponse* GetCurrentResponse() const;       // src: PC_PDB_2019 0x140ca0c20
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraSayToTopicInfo* GetSayToExtra() const;         // src: PC_PDB_2019 0x14008f5c0
    DialogueItem* GetExtraSayToTopicDialogueItem();     // src: PC_PDB_2019 0x140094080
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (the extra data list at 100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30[(0x100 - 0x30) / 8];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();                    // src: PC_PDB_2019 0x140e3ab30
};

// src: RTTI (Actor)
// src: modding-community layout (the current process at 300)
class Actor : public TESObjectREFR
{
public:
    float GetPercentVoiceDone();                        // src: PC_PDB_2019 0x140d7a4e0

    uint64_t unk108[(0x300 - 0x108) / 8];
    AIProcess* pCurrentProcess; // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

extern const float DAT_142c4b7a8;                   // 1.0, a finished action

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    // src: reasoned name (tests one bit of the action flags)
    bool IsFlagSet(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

class TESTopic;
class BGSKeyword;

// src: PC_PDB_2019 (BGSSceneActionConversationBase)
// src: reasoned layout (one topic and one subtype keyword per player response)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    TESTopic* pResponseTopicA[4];           // 20
    BGSKeyword* pResponseKeywordA[4];       // 40
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue; 0x90 bytes)
class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase
{
public:
    virtual float GetActionPercentDone(const BGSScene* apParentScene);
};

// src: PC_PDB_2019 0x1402c3970
float BGSSceneActionNPCResponseDialogue::GetActionPercentDone(const BGSScene* apParentScene)
{
    float fPercent = 0.0f;
    if (IsFlagSet(14)) {
        // Look up the reference that fills the speaker's alias in the scene's quest.
        // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
        // GetSmartPointer is zeroed before the alias getter runs and keeps the pointer on the stack (335 bytes).
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(apParentScene->pParentQuest->GetAliasedRef(iActorID)));
        if (spref) {
            Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor) {
                // An actor: the line it is greeting with, else the topic it was told to say.
                DialogueItem* pItem = pActor->pCurrentProcess->GetGreetingInfo();
                if (!pItem)
                    pItem = pActor->pExtraList->GetExtraSayToTopicDialogueItem();
                if (!pItem)
                    fPercent = DAT_142c4b7a8;
                else if (!pItem->HasNextResponse())
                    fPercent = pActor->GetPercentVoiceDone();
            } else {
                // Any other speaker: the share of the current line still to go, from its say-to-topic data.
                ExtraSayToTopicInfo* pSayTo = spref->pExtraList->GetSayToExtra();
                if (pSayTo && !pSayTo->bDone) {
                    DialogueItem* pItem = spref->pExtraList->GetExtraSayToTopicDialogueItem();
                    if (pItem && !pItem->GetCurrentResponse() && pSayTo->fDuration > 0.0f)
                        fPercent = DAT_142c4b7a8 - pSayTo->fElapsed / pSayTo->fDuration * DAT_142c4b7a8;
                    else
                        fPercent = DAT_142c4b7a8;
                } else {
                    fPercent = DAT_142c4b7a8;
                }
            }
        }
    }
    return fPercent;
}
}   // namespace f4m_1402c3970
