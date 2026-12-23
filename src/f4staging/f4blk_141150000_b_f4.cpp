// src/f4staging/f4blk_141150000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "NiPoint3.h"

// @f4 0x14115b060
namespace f4m_14115b060 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatTrackTargetAimController)
class CombatTrackTargetAimController : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown14115b060FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown14115b060FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown14115b060FrameTuple* heap;
        Unknown14115b060FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown14115b060FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A timer of the combat AI; a new timer has not started.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    float fStartTime;
    float fTargetTime;
};

// CombatBehaviorTrackedFlightAction<CombatBehaviorHover>::uiActiveCount.  src: PC_PDB_2019 (static member)
extern uint32_t DAT_145ad9780;

// The base of every combat behavior action.  src: PC_PDB_2019 CombatBehaviorAction
class CombatBehaviorAction {
};

// A flight action that counts how many of its kind are running.  src: PC_PDB_2019 CombatBehaviorTrackedFlightAction
template <class T>
class CombatBehaviorTrackedFlightAction : public CombatBehaviorAction {
public:
    CombatBehaviorTrackedFlightAction() { ++DAT_145ad9780; }
};

// Hovers in the air near the target.  src: PC_PDB_2019 CombatBehaviorHover
class CombatBehaviorHover : public CombatBehaviorTrackedFlightAction<CombatBehaviorHover> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatTrackTargetAimController> spAimController;
    AITimer HoverTimer;
    AITimer StrafeTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x14115b060
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorHover>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorHover>();
    apThread->GetCurrentObject<CombatBehaviorHover>()->LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_14115b060

// @f4 0x14115b260
namespace f4m_14115b260 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown14115b260FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown14115b260FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown14115b260FrameTuple* heap;
        Unknown14115b260FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown14115b260FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// Circles a target from far away.  src: PC_PDB_2019 CombatBehaviorOrbitDistant
class CombatBehaviorOrbitDistant {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatPath> spPath;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x14115b260
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorOrbitDistant>();
    apThread->GetCurrentObject<CombatBehaviorOrbitDistant>()->LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_14115b260

// @f4 0x14115bcc0
namespace f4m_14115bcc0 {
class HandleManager;
class Actor;

template <unsigned int BitCount, unsigned int ExtraBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_1438cce04;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* obj)
    {
        if (m_pObject != obj)
        {
            if (obj != 0)
                obj->IncRefCount();
            T* prev = m_pObject;
            m_pObject = obj;
            if (prev != 0)
                prev->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

struct HandleTableEntry
{
    uint32_t flags;
    uint32_t padding;
    void* object;
};

extern HandleTableEntry g_handleTable[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aSmartPointer)
    {
        uint32_t raw = aHandle.uiHandle;
        if (raw != 0)
        {
            uint32_t index = raw & 0x1FFFFFu;
            uint32_t age = raw & 0x3E00000u;
            HandleTableEntry& entry = g_handleTable[index];
            T* candidate = entry.object ? reinterpret_cast<T*>(reinterpret_cast<char*>(entry.object) - 0x20) : 0;
            aSmartPointer = candidate;
            if ((entry.flags & 0x4000000u) == 0 || (entry.flags & 0x3E00000u) != age ||
                entry.object == 0)
            {
                aSmartPointer = 0;
                return false;
            }
            return aSmartPointer.m_pObject != 0;
        }
        aSmartPointer = 0;
        return false;
    }
};

class HitData
{
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor* apAttacker, Actor* apTarget, float afDamage);

    uint64_t fields[28];
};

class Actor
{
public:
    float GetDamagePerSecond(Actor* apTarget);
    bool IsFleeing();
    void HitMe(const HitData& arHitData);

    void IncRefCount() { refObj.IncRefCount(); }
    void DecRefCount() { refObj.DecRefCount(); }

    uint64_t formData[4];
    BSHandleRefObject refObj;
};

struct CombatHandlePtrProxy
{
    Actor* pCached;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;

    CombatHandlePtrProxy(Actor* apCached, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahHandle)
        : pCached(apCached), hHandle(apCached ? DAT_1438cce04 : ahHandle)
    {}
};

struct CombatHandlePtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    CombatHandlePtr(const CombatHandlePtrProxy& aProxy)
        : spActor()
    {
        if (aProxy.hHandle.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(aProxy.hHandle, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = aProxy.pCached;
        }
    }

    Actor* const& GetPtr() const { return pActor; }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }
};

class CombatController
{
public:
    uint64_t data00[13];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    uint64_t data70[33];
    Actor* pCachedAttacker;
    Actor* pCachedTarget;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy GetAttacker() const
    {
        return CombatHandlePtrProxy(pCachedAttacker, GetAttackerHandle());
    }

    CombatHandlePtrProxy GetTarget() const
    {
        return CombatHandlePtrProxy(pCachedTarget, GetTargetHandle());
    }
};

class CombatBehaviorController
{
public:
    uint64_t data00[13];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    uint64_t data00[43];
    CombatBehaviorController* pController;

    CombatController* GetCombatController() const { return pController->pCombatController; }
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

namespace BSRandom {
float Float0To1();
}

extern float DAT_1437266d8;
extern float DAT_1437266c0;

class CombatBehaviorAction
{
};

class CombatBehaviorAttackLow : public CombatBehaviorAction
{
public:
    void Update();
};

// src: PC_PDB_2019 0x14115bcc0
void CombatBehaviorAttackLow::Update()
{
    CombatHandlePtr spattacker(DAT_146a8c8f0->GetCombatController()->GetAttacker());
    CombatHandlePtr sptarget(DAT_146a8c8f0->GetCombatController()->GetTarget());

    float fDamage = spattacker->GetDamagePerSecond(sptarget);
    float fChance = sptarget->IsFleeing() ? DAT_1437266d8 : DAT_1437266c0;
    if (BSRandom::Float0To1() > fChance)
        return;

    HitData data;
    data.InitializeHitData(spattacker, sptarget, fDamage);
    sptarget->HitMe(data);
}
}   // namespace f4m_14115bcc0

// @f4 0x14115beb0
namespace f4m_14115beb0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    if (ptr != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      T *old = ptr;
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
struct CombatPathRequest {
  char state[0x83];
  unsigned char bA : 1;
  unsigned char bB : 1;
};
class CombatPath {
public:
  virtual ~CombatPath() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!count)
      DeleteThis();
  }
  virtual void v2() throw();
  virtual void v3() throw();
  virtual void v4() throw();
  virtual void v5() throw();
  virtual void v6() throw();
  virtual void Start() throw();
  virtual void v8() throw();
  virtual void v9() throw();
  virtual void v10() throw();
  virtual void v11() throw();
  virtual void v12() throw();
  virtual void v13() throw();
  virtual void v14() throw();
  virtual void v15() throw();
  virtual void v16() throw();
  virtual CombatPathRequest *GetRequest() throw();
};
template <class T> class CombatFlagsT {
public:
  template <class F>
  CombatFlagsT(const F &arFlags) : Flags(arFlags.iFlags) {}
  T Flags;
};
struct CombatPathFlag {
  CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
  __int64 iFlags;
};
class CombatPathUtilities {
public:
  static CombatPath *CreatePath(Actor *apActor, Actor *apTarget, float afRadius,
                                CombatFlagsT<__int64> aParameters) throw();
};
class CombatBehaviorPursueTarget {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};
// src: PC_PDB_2019 0x14115beb0
void CombatBehaviorPursueTarget::Enter() {
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  spPath.Set(CombatPathUtilities::CreatePath(spattacker.actor, sptarget.actor,
                                             -1.0f, CombatPathFlag(5)));
  spPath.ptr->Start();
}
}   // namespace f4m_14115beb0
