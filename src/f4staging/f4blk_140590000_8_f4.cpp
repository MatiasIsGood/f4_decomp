// src/f4staging/f4blk_140590000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140598b30
namespace f4m_140598b30 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e75370() const; // AIProcess::GetOccupiedFurniture
};

class Actor : public TESObjectREFR
{
public:
    // pCurrentProcess (offset 0x300) is not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSScene : public TESForm
{
public:
    // pParentQuest (offset 0xa8) is not in the shared headers yet.
    TESQuest* QParentQuest() const { return *reinterpret_cast<TESQuest* const*>(reinterpret_cast<const char*>(this) + 0xa8); }
};

// A scene action's actor alias and flags (layout as in the modding community's Skyrim BGSSceneAction).
class BGSSceneAction
{
public:
    enum FLAGS
    {
        FACE_TARGET = 0x8000
    };

    virtual ~BGSSceneAction();

    unsigned int uiActorID;
    unsigned short usStartPhase;
    unsigned short usEndPhase;
    unsigned int uiFlags;
};

class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual bool QFaceHeadTrackTarget(const BGSScene* apParentScene) const;
};

// Whether the speaker faces its head-track target: only with the face-target flag, and not while it sits or lies in
// furniture.
// src: PC_PDB_2019 0x140598b30
bool BGSSceneActionDialogue::QFaceHeadTrackTarget(const BGSScene* apParentScene) const
{
    bool bResult = false;
    if (uiFlags & FACE_TARGET)
        bResult = true;
    if (apParentScene)
    {
        NiPointer<TESObjectREFR> spref = GetReference(apParentScene->QParentQuest()->GetAliasedRef(uiActorID));
        if (spref)
        {
            Actor* pActor = AsActor(spref);
            if (pActor && pActor->QCurrentProcess() && !(pActor->QCurrentProcess()->FUN_140e75370() == DAT_1438cce04))
                bResult = false;
        }
    }
    return bResult;
}
}   // namespace f4m_140598b30

// @f4 0x140598c10
namespace f4m_140598c10 {
class AIProcess;
class Actor;
class BGSKeyword;
class BGSScene;
class BGSSceneActionDialogue;
class BGSSoundOutput;
class BSInputEnableManager;
class ExtraDataList;
class MenuTopicManager;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;
class ViewCasterBase;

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
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T> class NiPointer;
extern void FUN_140e39910(AIProcess *self, float afTimer);
extern void FUN_140ea2360(PlayerCharacter *self, TESObjectREFR *apRef, bool abForce);
extern bool FUN_140e04f60(Actor *self, unsigned int auiAction, TESObjectREFR *apTarget);
extern void FUN_140dfd2e0(Actor *self);
extern void FUN_140e13670(Actor *self, bool abRefund);
extern bool FUN_141b22180(BSInputEnableManager *self, void *arpNewLayer, void *arDebugNameFunctor);
extern void FUN_141b21ea0(BSInputEnableManager *self, unsigned int auiLayer, unsigned int auiUserEventFlags,
                          bool abEnable, int aeSenderID);
extern void FUN_140e452b0(AIProcess *self, Actor *apForActor, TESObjectREFR *apRef);
extern void FUN_140ca2d00(MenuTopicManager *self, bool abSkip);
extern void FUN_140e3c4a0(AIProcess *self, BGSSoundOutput *apModel);
extern bool FUN_1402c21f0(const BGSScene *self);
extern void FUN_140da7430(Actor *self, bool abSceneHeadTrackRotation);
extern int FUN_140db8920(Actor const *self);
extern TESObjectREFR *FUN_140ca3110(MenuTopicManager *self);
extern void FUN_140e3b290(AIProcess *self, bool abTalking);
extern void FUN_1412ba200();
extern void FUN_140ca3c30(MenuTopicManager *self, TESObjectREFR *apRef);
extern int FUN_141b12de0(int aMin, int aMax);
extern ActorHandle FUN_1400229c0(Actor *apPtr);
extern float FUN_1406606a0(float afMin, float afMax);
extern void FUN_140e45500(AIProcess *self, Actor *apForActor);
extern void FUN_14058e5b0(BGSScene *self, unsigned int aiValue);
extern void FUN_1402c2610(BGSScene *self, TESObjectREFR *apRef);
extern void FUN_140094c80(ExtraDataList *self);
extern void FUN_1403ef240(TESObjectREFR *self, TESTopic *apTopic, BGSSoundOutput *apOutputModel);
extern float FUN_141b12e50(float aMin, float aMax);

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const;
};
struct ViewCasterData {
  ObjectHandle hRef;
  char data[0x2c];
};
class ViewCasterBase {
public:
  ViewCasterData GetViewCasterData() const;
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
  void *speechState[3];
  void (*SetDialogueWithPlayer)(Actor *, bool, bool, void *);
  void *speechMethods[9];
  BGSScene *(*GetCurrentScene)(const TESObjectREFR *);
  void *sceneMethods[4];
  void (*StopCurrentDialogue)(TESObjectREFR *, bool);
  void *referenceMethods[42];
  void *(*Get3D)(const TESObjectREFR *);
  void *nodeMethods[51];
  bool (*IsDead)(const TESObjectREFR *, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x100 - 0x30];
  ExtraDataList *spExtraList;
  RefMethods *methods() const { return *reinterpret_cast<RefMethods *const *>(this); }
  bool IsTalking() const { return methods()->IsTalking(this); }
  bool IsDead(bool abNotEssential) const { return methods()->IsDead(this, abNotEssential); }
  BGSScene *GetCurrentScene() const { return methods()->GetCurrentScene(this); }
  Actor *AsActor();
};
class Actor : public TESObjectREFR {
public:
  char actorHeader[0x130 - 0x108];
  unsigned stateFlags;
  char actorData[0x2d0 - 0x134];
  unsigned m_uFlags;
  bool TestActorFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  char secondaryFlags[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processState[0x37c - 0x308];
  ObjectHandle hDialogueTarget;
  char timers[0x38c - 0x380];
  float fVoiceTimer;
  ActorHandle GetHandle() {
    if (!(refCount & 1023))
      return ActorHandle();
    return FUN_1400229c0(this);
  }
};
inline Actor *TESObjectREFR::AsActor() { return formType == 65 ? static_cast<Actor *>(this) : 0; }
class PlayerCharacter : public Actor {};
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
  char header[0x60];
  unsigned uiNumTopicInfos;
};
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
  bool TestSceneFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  bool AllowsTemplateCamera() const {
    if (pTemplateScene)
      return FUN_1402c21f0(pTemplateScene);
    return (uiFlags >> 5) & 1;
  }
  __forceinline bool UsesDialogueCamera() const { return AllowsTemplateCamera() && !TestSceneFlag(9); }
};
class MenuTopicManager {
public:
  char header[0x4c];
  bool bMenuOpen;
  char menuState[8];
  bool bCanSkipOverride;
};
class BSInputEnableLayer {
public:
  unsigned uiLayerID;
};
extern const void *DAT_142cb78e8[];
class BSInputEnableManager {
public:
  template <class F> struct DebugNameFunctor {
    const void *const *vtable;
    const F *pFunctor;
  };
  template <class F> bool AllocateNewLayer(BSInputEnableLayer *&arpNewLayer, const F &aFunctor) {
    DebugNameFunctor<F> functor;
    functor.vtable = DAT_142cb78e8;
    functor.pFunctor = &aFunctor;
    return FUN_141b22180(this, &arpNewLayer, &functor);
  }
};
extern MenuTopicManager *DAT_1458ceb30;
extern BSInputEnableManager *DAT_1458d0780;
extern ViewCasterBase *DAT_1458e2b30;
extern PlayerCharacter *DAT_145aa4388;
extern ObjectHandle DAT_145aa4390;
extern Actor *DAT_1459d6fd0;
extern float DAT_145b5b6d0;
extern float DAT_14371b510;
extern float DAT_14371aa48;
extern float DAT_14371aa60;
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
class BGSSceneActionDialogue : public BGSSceneAction {
public:
  TESTopic *pTopic;
  float fMaxLoopTime, fMinLoopTime;
  struct HeadTargets : BSTArrayHeapAllocator, BSTArrayBase {
    unsigned operator[](unsigned i) const { return static_cast<unsigned *>(data)[i]; }
  } iHeadTrackTargetA;
  float fCurrentLoopTimer;
  BGSKeyword *pAnimFaceArchType, *pSubtypeKeyword;
  BGSSoundOutput *pOutputModel;
  BSInputEnableLayer *pInputLayer;
  unsigned iHeadTargetValue;
  float fHeadTrackChangeTimer;
  virtual void StartAction(BGSScene *);
};
struct SceneInputLayerName {
  BGSScene **scene;
  BGSSceneActionDialogue *action;
};
// src: PC_PDB_2019 0x140598c10
void BGSSceneActionDialogue::StartAction(BGSScene *apParentScene) {
  if (QIsLooping() && fCurrentLoopTimer > 0.0f) {
    fCurrentLoopTimer -= DAT_145b5b6d0;
    return;
  }
  bActive = true;
  iFlags &= ~(1 << 14);
  TESQuest *quest = apParentScene->pParentQuest;
  NiPointer<TESObjectREFR> spref(quest->GetAliasedRef(iActorID));
  if (spref.ptr) {
    if (spref.ptr != DAT_145aa4388 && spref.ptr->IsTalking())
      FUN_140e39910(DAT_145aa4388->pCurrentProcess, DAT_14371b510);
    Actor *actor = spref.ptr->AsActor();
    if (spref.ptr->IsDead(true) || spref.ptr->TestFormFlag(11) || spref.ptr->TestFormFlag(5) ||
        (actor && (actor->stateFlags & 0x1e0000) == 0x80000) || spref.ptr->GetCurrentScene() != apParentScene)
      EndAction(apParentScene);
    else {
      if (actor) {
        AIProcess *process = actor->pCurrentProcess;
        if (!(0.0f >= actor->fVoiceTimer) && actor->TestActorFlag(8) && actor->TestActorFlag(7))
          actor->fVoiceTimer = -1.0f;
        if (actor->IsDead(true) || actor->TestFormFlag(11) || actor->TestFormFlag(5) || !actor->pCurrentProcess)
          EndAction(apParentScene);
        else if (actor == DAT_1459d6fd0) {
          if (iHeadTrackTargetA.size > 0) {
            NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
            if (sphead.ptr) {
              FUN_140ea2360(DAT_145aa4388, sphead.ptr, false);
              FUN_140e04f60(DAT_145aa4388, 111, 0);
              FUN_140dfd2e0(DAT_145aa4388);
              FUN_140e13670(DAT_145aa4388, true);
              if (TestFlag(20) && !pInputLayer) {
                SceneInputLayerName name = {&apParentScene, this};
                DAT_1458d0780->AllocateNewLayer(pInputLayer, name);
              }
              if (pInputLayer)
                FUN_141b21ea0(DAT_1458d0780, pInputLayer->uiLayerID, 3, false, 2);
            }
          }
        } else {
          if (FlagClear(21) && !DAT_1458ceb30->bCanSkipOverride)
            FUN_140ca2d00(DAT_1458ceb30, false);
          if (pOutputModel && process)
            FUN_140e3c4a0(process, pOutputModel);
          if (pTopic && pTopic->uiNumTopicInfos > 0 && apParentScene->UsesDialogueCamera()) {
            TESObjectREFR *target = 0;
            if (iHeadTrackTargetA.size > 0) {
              NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
              if (sphead.ptr) {
                FUN_140e452b0(process, actor, sphead.ptr);
                target = sphead.ptr;
              }
              FUN_140da7430(actor, QFaceHeadTrackTarget(apParentScene));
            } else if (TestFlag(17)) {
              target = DAT_145aa4388;
              FUN_140e452b0(process, actor, target);
            }
            if (!DAT_1458ceb30->bMenuOpen && FlagClear(21)) {
              if (actor != DAT_1459d6fd0)
                actor->methods()->SetDialogueWithPlayer(actor, true, false, 0);
            } else if (!FUN_140db8920(actor) && FlagClear(21) && actor != FUN_140ca3110(DAT_1458ceb30) && target &&
                       target == DAT_1459d6fd0) {
              ViewCasterData currentVCData = DAT_1458e2b30->GetViewCasterData();
              NiPointer<TESObjectREFR> spcurrentpickref(currentVCData.hRef);
              if (spref.ptr->methods()->Get3D(spref.ptr) && spcurrentpickref.ptr == spref.ptr) {
                FUN_140e3b290(actor->pCurrentProcess, true);
                FUN_1412ba200();
                FUN_140ca2d00(DAT_1458ceb30, false);
                DAT_1458ceb30->bCanSkipOverride = false;
                FUN_140ca3c30(DAT_1458ceb30, spref.ptr);
                FUN_140ea2360(DAT_145aa4388, spref.ptr, false);
              }
            }
          }
        }
        if (TestFlag(17)) {
          FUN_140e452b0(process, actor, DAT_145aa4388);
          actor->hDialogueTarget = DAT_145aa4390;
          if (!QFaceHeadTrackTarget(apParentScene))
            apParentScene->bFaceTarget = true;
        } else if (iHeadTrackTargetA.size) {
          iHeadTargetValue = FUN_141b12de0(0, iHeadTrackTargetA.size);
          NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
          if (sphead.ptr) {
            FUN_140e452b0(process, actor, sphead.ptr);
            Actor *headActor = sphead.ptr->AsActor();
            if (headActor)
              actor->hDialogueTarget.value = headActor->GetHandle().value;
            fHeadTrackChangeTimer = FUN_1406606a0(DAT_14371aa60, DAT_14371aa48);
            FUN_140da7430(actor, QFaceHeadTrackTarget(apParentScene));
          } else
            FUN_140e45500(process, actor);
          if (!QFaceHeadTrackTarget(apParentScene))
            apParentScene->bFaceTarget = true;
        } else {
          FUN_140e45500(process, actor);
          if (!QFaceHeadTrackTarget(apParentScene))
            apParentScene->bFaceTarget = false;
        }
      } else {
        if (FlagClear(21)) {
          FUN_14058e5b0(apParentScene, iActorID);
          if (TestFlag(17))
            FUN_1402c2610(apParentScene, DAT_145aa4388);
          else if (iHeadTrackTargetA.size) {
            iHeadTargetValue = FUN_141b12de0(0, iHeadTrackTargetA.size);
            NiPointer<TESObjectREFR> sphead(quest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue]));
            FUN_1402c2610(apParentScene, sphead.ptr);
          } else
            FUN_1402c2610(apParentScene, 0);
        }
        spref.ptr->methods()->StopCurrentDialogue(spref.ptr, true);
        FUN_140094c80(spref.ptr->spExtraList);
        FUN_1403ef240(spref.ptr, pTopic, pOutputModel);
      }
      if (QIsLooping())
        fCurrentLoopTimer = FUN_141b12e50(fMinLoopTime, fMaxLoopTime);
    }
  } else
    EndAction(apParentScene);
}
}   // namespace f4m_140598c10
