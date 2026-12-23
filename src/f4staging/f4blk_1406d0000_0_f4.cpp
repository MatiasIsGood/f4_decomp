// src/f4staging/f4blk_1406d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1406d0110
namespace f4m_1406d0110 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

class IAIWorldLocation;
class PathingRequest;
class BSPathingRequest;
class BSActorPathingMessageQueue;
class BSPathingSolution;
struct ActorHandle;

class AITimeStamp
{
public:
    AITimeStamp() : fTime(FLT_MAX) {}

    float fTime;
};

class BGSDeferredPathHelper
{
public:
    BGSDeferredPathHelper() : pOwner(0), bPending(false) {}

    BSTSmartPointer<BSPathingSolution> spSolution;
    void* pOwner;
    bool bPending;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

class BGSProcedureEscortExecState : public BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>
{
public:
    BGSProcedureEscortExecState();
    virtual ~BGSProcedureEscortExecState();

    const IAIWorldLocation* pDestination;
    BSTArray<ActorHandle> EscortedActorsA;
    BSTSmartPointer<PathingRequest> spPathRequest;
    BGSDeferredPathHelper DeferredPathHelper;
    BSTSmartPointer<BSPathingRequest> spMeToGoalRequest;
    BSTSmartPointer<BSPathingRequest> spEscortedToGoalRequest;
    BSTSmartPointer<BSActorPathingMessageQueue> spMeToGoalMessageQueue;
    BSTSmartPointer<BSActorPathingMessageQueue> spEscortedToGoalMessageQueue;
    float fStartStopDelay;
    AITimeStamp WaitEventTime;
    float fDistEscorterToGoal;
    float fDistEscortedToGoal;
    bool bInitialized;
    bool bPreferPreferredPath;
    bool bWaitingForEscortedActors;
    bool bEscorterArrived;
    bool bSucceeded;
};

// src: PC_PDB_2019 0x1406d0110
BGSProcedureEscortExecState::BGSProcedureEscortExecState()
    : pDestination(0),
      fStartStopDelay(0.0f),
      fDistEscorterToGoal(0.0f),
      fDistEscortedToGoal(0.0f),
      bInitialized(false),
      bPreferPreferredPath(false),
      bWaitingForEscortedActors(false),
      bEscorterArrived(false),
      bSucceeded(false)
{
}
}   // namespace f4m_1406d0110

// @f4 0x1406d0960
namespace f4m_1406d0960 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T &operator*() const { return *m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    DAT_1438cd030[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESForm {
public:
  virtual ~TESForm();
  bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
  void *sourceFiles;
  uint32_t formFlags;
  uint32_t formID;
  char pad18[8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class Actor;
class TESPackage {
public:
  bool GetIsCreated() const throw();
};

class AIProcess;
extern TESPackage *FUN_140e2a710(AIProcess *self) throw();

class AIProcess {
public:
  void SetUpdateEditorDeadActorModel(bool abVal) throw();
  TESPackage *GetPackageThatIsRunning() throw() { return FUN_140e2a710(this); }
  void ClearCurrentPackage(Actor &arActor) throw();
};

class Actor : public TESObjectREFR {
public:
  bool IsFollowing(Actor *apLeader) throw();
  char pad30[0x300 - 0x30];
  AIProcess *currentProcess;
};

namespace TESObjectREFR_Events {
void SendEscortWaitStop(const NiPointer<TESObjectREFR> &ahActor) throw();
}

struct BSTArrayIteratorBase {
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
  void Clear() {
    if (data) {
      Allocator::Deallocate();
      size = 0;
    }
  }
};

struct BGSProcedureCleanUpContext {
  Actor *pActor;
};

class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
protected:
  virtual void CleanUp(BGSProcedureCleanUpContext &arContext);
};

template <class T, class Base> class BGSTypedItem : public Base {};

class IAIWorldLocation;
class PathingRequest;

class BGSProcedureEscortExecState
    : public BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState> {
protected:
  const IAIWorldLocation *pDestination;
  BSTArray<BSPointerHandle<Actor> > EscortedActorsA;
  char pad28[0x7a - 0x28];
  bool bWaitingForEscortedActors;

  virtual void CleanUp(BGSProcedureCleanUpContext &arContext);
};

// src: PC_PDB_2019 0x1406d0960
void BGSProcedureEscortExecState::CleanUp(BGSProcedureCleanUpContext &arContext) {
  NiPointer<TESObjectREFR> spactor(arContext.pActor);
  if (bWaitingForEscortedActors)
    TESObjectREFR_Events::SendEscortWaitStop(spactor);
  if (arContext.pActor->currentProcess)
    arContext.pActor->currentProcess->SetUpdateEditorDeadActorModel(false);
  for (const BSPointerHandle<Actor> &hActor : EscortedActorsA) {
    NiPointer<Actor> spescortedActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spescortedActor);
    if (spescortedActor && !spescortedActor->IsDisabled()) {
      AIProcess *pProcess = spescortedActor->currentProcess;
      if (pProcess) {
        TESPackage *pPackage = pProcess->GetPackageThatIsRunning();
        if (pPackage && pPackage->GetIsCreated() && spescortedActor->IsFollowing(arContext.pActor))
          pProcess->ClearCurrentPackage(*spescortedActor);
      }
    }
  }
  EscortedActorsA.Clear();
}
}   // namespace f4m_1406d0960
