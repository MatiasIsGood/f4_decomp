// src/f4staging/f4blk_140810000_1_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x140811010
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140811010 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// A handle copy travels by address at each of the scene calls.
class ObjectRefHandle
    : public BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> {
public:
  ObjectRefHandle(unsigned bits) { iBits = bits; }
  ObjectRefHandle(const ObjectRefHandle &rhs) { iBits = rhs.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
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
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BGSAction;
class ActorState;
class ActionQueue;
class BGSAnimationSequencer;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);

public:
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  NiPointer<TESObjectREFR> spRef;
  NiPointer<TESObjectREFR> spTargetRef;
  BGSAction *pAction;
  ACTIONPRIORITY ePriority;
  Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ~ActionOutput() {}
  ActionOutput()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  ~TESActionData() {}
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};
extern unsigned DAT_1438cce04;
// CreateHandle writes its return value through a hidden pointer.
extern ObjectRefHandle FUN_14000a8a0(TESObjectREFR *);
static inline ObjectRefHandle GetHandle(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return ObjectRefHandle(DAT_1438cce04);
  return FUN_14000a8a0(ref);
}
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  explicit BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &rhs) const { return ptr != rhs.ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
struct CharacterData {
  char animationData[0x108];
  Handle hRefr;
  char animationState[0x142 - 0x10c];
  bool bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval;
  char flags[0x150 - 0x145];
};
struct CharacterArray
    : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator,
      BSTArrayBase {
  BSTArrayIterator<CharacterData> begin() const {
    CharacterData *first = !size ? 0 : static_cast<CharacterData *>(pBuffer);
    return BSTArrayIterator<CharacterData>(first);
  }
  BSTArrayIterator<CharacterData> end() const {
    CharacterData *last =
        !size ? 0 : static_cast<CharacterData *>(pBuffer) + size;
    return BSTArrayIterator<CharacterData>(last);
  }
};

class BGSSynchronizedAnimationInstance
    : public BSTEventSink<BSTransformDeltaEvent>,
      public BSIntrusiveRefCounted {
public:
  BGSSynchronizedAnimationInstance(unsigned);
  virtual ~BGSSynchronizedAnimationInstance();
  CharacterArray CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  char sceneState[0xa0 - 0x48];
  void RevertActorForSyncAnim(Actor &);
  unsigned uiCurrentNumCharactersInScene;
  char sceneTiming[0xc0 - 0xa4];
  void IncRef() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned ReleaseRef() {
    return _InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount));
  }
  bool AddCharactersToScene();
  void RemoveCharacter() {
    if (uiCurrentNumCharactersInScene)
      --uiCurrentNumCharactersInScene;
  }
};
typedef BGSSynchronizedAnimationInstance Scene;
// AddCharacter and SwitchPlayerPerspective take the scene first and a handle
// copy by address.
extern bool FUN_14080c450(Scene *, ObjectRefHandle, const BSFixedString &);
extern void FUN_14080fe60(Scene *, ObjectRefHandle);
struct ScenePtr {
  Scene *ptr;
  ScenePtr() : ptr(0) {}
  ScenePtr(const ScenePtr &rhs) : ptr(rhs.ptr) {
    if (rhs.ptr)
      rhs.ptr->IncRef();
  }
  void operator=(Scene *scene) {
    Scene *old = ptr;
    if (scene != old) {
      if (scene)
        scene->IncRef();
      ptr = scene;
      if (old && !old->ReleaseRef())
        delete old;
    }
  }
  ~ScenePtr() {
    if (ptr && !ptr->ReleaseRef())
      delete ptr;
  }
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<T> begin() const {
    T *first = !size ? 0 : static_cast<T *>(data);
    return BSTArrayIterator<T>(first);
  }
  BSTArrayIterator<T> end() const {
    T *last = !size ? 0 : static_cast<T *>(data) + size;
    return BSTArrayIterator<T>(last);
  }
};
class BGSSynchronizedAnimationManager {
public:
  char managerBases[24];
  SceneArray<ScenePtr> CurrentSynchAnimA;
  BSReadWriteLock SynchAnimALock;
  long AtomicSyncLock;
  bool EvaluateAction(BGSActionData &, bool &);
};
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
// HasLineOfSight takes the manager first, followed by both reference pointers.
extern bool FUN_140810a10(BGSSynchronizedAnimationManager *,
                          const NiPointer<TESObjectREFR> &,
                          const NiPointer<TESObjectREFR> &);
struct WriteGuard {
  BSReadWriteLock *pLock;
  WriteGuard(BSReadWriteLock &lock) : pLock(&lock) { pLock->LockForWrite(); }
  ~WriteGuard() {
    if (pLock)
      pLock->UnlockWrite();
  }
};
// The manager is the receiver and the second argument holds the scene pointer.
// @f4-second-body 0x140810900
void FUN_140810900(BGSSynchronizedAnimationManager *manager,
                   ScenePtr &arspAnimationInstance,
                   unsigned auiNumCharactersInScene) {
  WriteGuard guard(manager->SynchAnimALock);
  arspAnimationInstance =
      new (MemoryManager::Instance().Allocate(sizeof(Scene), 0, false))
          Scene(auiNumCharactersInScene);
  SceneArray<ScenePtr> &scenes = manager->CurrentSynchAnimA;
  BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&scenes);
  unsigned index =
      scenes.AddUninitialized(allocator, scenes.capacity, sizeof(ScenePtr));
  if (index != ~0u)
    new (static_cast<ScenePtr *>(scenes.data) + index)
        ScenePtr(arspAnimationInstance);
}
struct ReadGuard {
  BSReadWriteLock *pLock;
  ReadGuard(BSReadWriteLock &lock) : pLock(&lock) { pLock->LockForRead(); }
  ~ReadGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
// The scene is the receiver and the copied handle is passed by address.
// @f4-second-body 0x14080ce90
bool FUN_14080ce90(Scene *scene, ObjectRefHandle ahRefr,
                   bool abRemoveFromScene) {
  bool found = false;
  Actor *actor = 0;
  {
    ReadGuard guard(scene->CharacterALock);
    for (CharacterData &character : scene->CurSceneCharactersA) {
      found = character.bAddedToScene && character.hRefr == ahRefr;
      if (found) {

        if (abRemoveFromScene) {
          RefPointer sprefr;
          FUN_14000ab60(character.hRefr, sprefr);
          if (sprefr && sprefr->cFormType == 0x41)
            actor = static_cast<Actor *>(sprefr.m_pObject);
          character.bRemovedEarly = true;
          character.bFlaggedForEarlyRemoval = true;
        }
        break;
      }
    }
  }
  if (actor) {
    WriteGuard guard(scene->CharacterALock);
    scene->RevertActorForSyncAnim(*actor);
  }
  return found;
}
static inline bool IsSynchronized(const Actor *actor) {
  return actor->bInSyncAnim != 0;
}
// src: PC_PDB_2019 0x140811010
bool BGSSynchronizedAnimationManager::EvaluateAction(BGSActionData &arData,
                                                     bool &arStartedSyncSync) {
  bool result = true;
  const NiPointer<TESObjectREFR> &sourceRef = arData.spRef;
  ObjectRefHandle href(GetHandle(sourceRef).iBits);
  ObjectRefHandle htargetRef(GetHandle(arData.spTargetRef).iBits);
  arStartedSyncSync = false;
  const BSFixedString &targetEvent = arData.TargetAnimEvent;
  if (targetEvent.QLength()) {
    Actor *actor = sourceRef->cFormType == 0x41
                       ? static_cast<Actor *>(sourceRef.m_pObject)
                       : 0;
    Actor *target = arData.spTargetRef->cFormType == 0x41
                        ? static_cast<Actor *>(arData.spTargetRef.m_pObject)
                        : 0;
    if (_InterlockedIncrement(&AtomicSyncLock) == 1 && actor && target &&
        !IsSynchronized(actor) && !IsSynchronized(target) &&
        FUN_140810a10(this, arData.spRef, arData.spTargetRef)) {
      actor->bInSyncAnim = true;
      target->bInSyncAnim = true;
      ScenePtr spsynchScene;
      FUN_140810900(DAT_1459d7608, spsynchScene, 2);
      BGSSynchronizedAnimationInstance *instance = spsynchScene.ptr;

      bool addedSource = FUN_14080c450(instance, href, arData.AnimEvent);
      bool addedTarget = FUN_14080c450(instance, htargetRef, targetEvent);
      if (addedTarget && addedSource) {
        result = instance->AddCharactersToScene();
        if (result) {
          TESActionData targetAction(arData.ePriority, arData.spTargetRef,
                                     arData.pAction, sourceRef, 0.0f);
          targetAction.AnimEvent = targetEvent;
          targetAction.TargetAnimEvent = arData.AnimEvent;
          if (!targetAction.DoIt())
            FUN_14080fe60(instance, htargetRef);
        }
        arStartedSyncSync = true;
      } else
        result = false;
      if (!result) {
        if (addedSource)
          instance->RemoveCharacter();
        if (addedTarget)
          instance->RemoveCharacter();
        arStartedSyncSync = false;
        result = false;
        actor->bInSyncAnim = false;
        target->bInSyncAnim = false;
      }
    }
    _InterlockedDecrement(&AtomicSyncLock);
    if (!arStartedSyncSync) {
      bool found = false;
      for (ScenePtr &scene : CurrentSynchAnimA) {
        found = FUN_14080ce90(scene.ptr, href, false) &&
                FUN_14080ce90(scene.ptr, htargetRef, false);
        if (found)
          break;
      }
      result = found;
    }
  }
  return result;
}
}   // namespace f4m_140811010
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
