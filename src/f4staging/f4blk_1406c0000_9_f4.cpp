// src/f4staging/f4blk_1406c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"
#include "BSFixedString.h"

// @f4 0x1406c9250
namespace f4m_1406c9250 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406c9250
{
    UnkArray_1406c9250()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406c9250
{
    UnkList_1406c9250() { unk18 = false; }

    UnkArray_1406c9250 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406c9250 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureDialogue : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureDialogue();
};

BGSProcedureBase* FUN_1406c9250()
{
    return new BGSProcedureDialogue();
}
}   // namespace f4m_1406c9250

// @f4 0x1406c9800
namespace f4m_1406c9800 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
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
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class AIProcess;
class Actor : public TESObjectREFR {
public:
  char padRef[0x300 - 0x30];
  
  AIProcess *pCurrentProcess;
};
extern int FUN_140db8920(const Actor *self);

class IAIWorldLocation {
public:
  struct Methods {
    void *slots[19];
    bool (*IsValid)(const IAIWorldLocation *);
  } *methods;
  bool IsValid() const { return methods->IsValid(this); }
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius);
};

class BGSProcessContext;
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState {
public:
  const IAIWorldLocation *pLocation;
  char pad10[0x10];
  ObjectHandle hactorToSpeakTo;
  ObjectHandle GetActorToSpeakTo() const { return hactorToSpeakTo; }

protected:
  friend class BGSProcedureDialogueActivate;
  void ProcessLow(BGSProcessContext &arContext);
  void ProcessHigh(BGSProcessContext &arContext);
};

class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  IProcedureTreeExecState *pExecState;
  void SetNodeFailed();
  Actor *GetActor() const { return pData->pActor; }
};

class BGSProcedureDialogueActivate {
public:
  struct Methods {
    void *slots[9];
    void (*Setup)(const BGSProcedureDialogueActivate *, BGSProcessContext &);
  } *methods;
  void Setup(BGSProcessContext &arContext) const { methods->Setup(this, arContext); }
  void Process(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406c9800
void BGSProcedureDialogueActivate::Process(BGSProcessContext &arContext) const {
  if (!arContext.GetActor()->pCurrentProcess)
    return;
  BGSProcedureDialogueActivateExecState *pExecState =
      static_cast<BGSProcedureDialogueActivateExecState *>(arContext.pExecState);
  NiPointer<TESObjectREFR> spactorToSpeakTo;
  RefrHandles::GetSmartPointer(pExecState->GetActorToSpeakTo(), spactorToSpeakTo);
  if (!spactorToSpeakTo) {
    Setup(arContext);
    RefrHandles::GetSmartPointer(pExecState->GetActorToSpeakTo(), spactorToSpeakTo);
    if (!spactorToSpeakTo) {
      arContext.SetNodeFailed();
      return;
    }
  }
  if ((!pExecState->pLocation || !pExecState->pLocation->IsValid()) && spactorToSpeakTo) {
    MemoryContext memContext(0x70);
    NiPointer<TESObjectREFR> refPtr(spactorToSpeakTo);
    pExecState->pLocation = BGSAIWorldLocationRefRadius::Allocate(refPtr, 128.0f);
  }
  switch (FUN_140db8920(arContext.GetActor())) {
  case 0:
  case 1:
    pExecState->ProcessHigh(arContext);
    break;
  case 2:
  case 3:
    pExecState->ProcessLow(arContext);
    break;
  }
}
}   // namespace f4m_1406c9800

// @f4 0x1406c9b60
namespace f4m_1406c9b60 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& arSrc) { this->uiHandle = arSrc.uiHandle; }
};
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSPathingRequest;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;   // name is a guess
};
class BGSProcedureDialogueExecState;

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation
{
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& aspRef, float afRadius);
};

extern float DAT_142c4cfe4;

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<Actor> ahActorToSpeakTo, bool abHeadTrackTarget);

    const IAIWorldLocation* pWaitLocation;               // +0x08
    const IAIWorldLocation* pTargetTriggerLocation;      // +0x10
    BSTSmartPointer<BSPathingRequest> spPathRequest;     // +0x18
    BSPointerHandle<Actor> hActorToSpeakTo;              // +0x20
    float fEventWaitTimer;                               // +0x24
    uint64_t uiUnknown28;                                // +0x28 BGSTopicSubtypeUnion TopicSelection (layout unknown)
    BGSProcedureDialogueExecState* pDialogueExecState;   // +0x30
    bool bHeadTrackTarget;                               // +0x38
    bool bSceneRequested;                                // +0x39
    bool bScenePlaying;                                  // +0x3A
};

// src: PC_PDB_2019 0x1406c9b60
void BGSProcedureDialogueActivateExecState::Init(BSPointerHandle<Actor> ahActorToSpeakTo, bool abHeadTrackTarget)
{
    hActorToSpeakTo = ahActorToSpeakTo;
    bHeadTrackTarget = abHeadTrackTarget;
    pDialogueExecState = 0;
    pWaitLocation = 0;

    NiPointer<Actor> spactorToSpeakTo;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActorToSpeakTo, spactorToSpeakTo);
    if (spactorToSpeakTo)
    {
        MemoryContextScope kContext(0x70);
        NiPointer<TESObjectREFR> refPtr(spactorToSpeakTo);
        pWaitLocation = BGSAIWorldLocationRefRadius::Allocate(refPtr, DAT_142c4cfe4);
    }
}
}   // namespace f4m_1406c9b60

// @f4 0x1406c9cb0
namespace f4m_1406c9cb0 {
class TESPackage
{
public:
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint32_t flags;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    long uiRefCount;
};

class Actor
{
public:
    TESPackage* GetCurrentPackage() const;
    void EndInterruptPackage(bool force);

    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    BSHandleRefObject refObject;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject != 0)
            pObject->refObject.DecRefCount();
    }

    NiPointer& operator=(T* obj)
    {
        if (pObject != obj)
        {
            if (obj != 0)
                obj->refObject.IncRefCount();
            T* prev = pObject;
            pObject = obj;
            if (prev != 0)
                prev->refObject.DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <int Bits, int GenBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    Handle handle;
};

struct HandleTableEntry
{
    uint32_t flags;
    uint32_t padding;
    BSHandleRefObject* object;
};

extern HandleTableEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& outPtr)
    {
        uint32_t raw = handle.handle.handle;
        if (raw != 0)
        {
            uint32_t index = raw & 0x1FFFFFu;
            uint32_t age = raw & 0x3E00000u;
            HandleTableEntry& entry = DAT_1438cd030[index];
            T* candidate = entry.object ? reinterpret_cast<T*>(reinterpret_cast<char*>(entry.object) - 0x20) : 0;
            outPtr = candidate;
            if ((entry.flags & 0x4000000u) == 0 || (entry.flags & 0x3E00000u) != age ||
                ((static_cast<uint32_t>(outPtr.pObject->refObject.uiRefCount) >> 11) != index))
            {
                handle.handle.handle = 0;
                outPtr = 0;
            }
        }
        else
        {
            outPtr = 0;
        }
        return outPtr.pObject != 0;
    }
};

class IAIWorldLocation
{
public:
    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual void VSlot02() {}
    virtual void VSlot03() {}
    virtual void VSlot04() {}
    virtual void VSlot05() {}
    virtual void VSlot06() {}
    virtual void VSlot07() {}
    virtual void VSlot08() {}
    virtual void VSlot09() {}
    virtual void VSlot10() {}
    virtual void VSlot11() {}
    virtual void VSlot12() {}
    virtual void VSlot13() {}
    virtual void VSlot14() {}
    virtual void VSlot15() {}
    virtual void VSlot16() {}
    virtual void VSlot17() {}
    virtual void VSlot18() {}
    virtual void VSlot19() {}
    virtual void VSlot20() {}
    virtual void VSlot21() {}
    virtual void VSlot22() {}
    virtual const BSFixedString& GetTypeName() const = 0;
};

class IProcedureTreeExecState
{
public:
    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual void VSlot02() {}
    virtual void VSlot03() {}
    virtual void VSlot04() {}
    virtual const BSFixedString& GetTypeName() const = 0;
};

class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
};

template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
    virtual void Destroy(const T* obj) const = 0;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class Key, class Creator, int Size, template <class> class Singleton>
class BSTFactoryManager
{
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> WorldLocationFactoryManager;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ExecStateFactoryManager;

IBSTCreator<IAIWorldLocation>* FUN_140004370(WorldLocationFactoryManager* mgr, const BSFixedString& key);
IBSTCreator<IProcedureTreeExecState>* FUN_1406beae0(ExecStateFactoryManager* mgr, const BSFixedString& key);

static inline void RecycleWorldLocation(const IAIWorldLocation* location)
{
    if (location != 0)
    {
        const BSFixedString& typeName = location->GetTypeName();
        IBSTCreator<IAIWorldLocation>* creator = FUN_140004370(&BSTSingletonImplicit<WorldLocationFactoryManager>::QInstance(), typeName);
        if (creator != 0)
            creator->Destroy(location);
    }
}

static inline void RecycleExecState(const IProcedureTreeExecState* state)
{
    if (state != 0)
    {
        const BSFixedString& typeName = state->GetTypeName();
        IBSTCreator<IProcedureTreeExecState>* creator = FUN_1406beae0(&BSTSingletonImplicit<ExecStateFactoryManager>::QInstance(), typeName);
        if (creator != 0)
            creator->Destroy(state);
    }
}

class BGSProcedureDialogueActivateExecState
{
public:
    virtual ~BGSProcedureDialogueActivateExecState() {}
    virtual void VSlot01() {}
    virtual void RecycleChildren();

    const IAIWorldLocation* pWaitLocation;
    const IAIWorldLocation* pTargetTriggerLocation;
    void* spPathRequest;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorToSpeakTo;
    float fEventWaitTimer;
    uint64_t TopicSelection;
    BGSProcedureDialogueExecState* pDialogueExecState;
    bool bHeadTrackTarget;
    bool bSceneRequested;
    bool bScenePlaying;
};

// src: PC_PDB_2019 0x1406c9cb0
void BGSProcedureDialogueActivateExecState::RecycleChildren()
{
    NiPointer<Actor> spactorToSpeakTo;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActorToSpeakTo, spactorToSpeakTo);
    if (spactorToSpeakTo.pObject != 0)
    {
        TESPackage* package = spactorToSpeakTo.pObject->GetCurrentPackage();
        if (package != 0 && ((static_cast<uint8_t>(package->flags >> 5)) & 1) != 0)
        {
            spactorToSpeakTo.pObject->EndInterruptPackage(false);
        }
    }

    RecycleWorldLocation(pWaitLocation);
    RecycleWorldLocation(pTargetTriggerLocation);
    RecycleExecState(pDialogueExecState);

    pWaitLocation = 0;
    pTargetTriggerLocation = 0;
    pDialogueExecState = 0;
}
}   // namespace f4m_1406c9cb0
