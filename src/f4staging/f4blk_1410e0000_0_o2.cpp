// src/f4staging/f4blk_1410e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include <atomic>

// @f4 0x1410e0000
namespace f4m_1410e0000 {
class Actor;
class TESObjectREFR;

extern unsigned DAT_1438cce04;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class Actor;
extern bool FUN_140daf800(const Actor *self) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x128 - 0x30];
};
class Actor : public TESObjectREFR {
public:
  bool CanMove() const throw();
  bool IsPathing() const throw() { return FUN_140daf800(this); }
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return first;
  }
  T *end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return last;
  }
};


class CombatThreat;

// The time stamp AI code uses; default-constructed it is "never".
struct AITimeStamp {
  float fTime;
  AITimeStamp() : fTime(-FLT_MAX) {}
};

// The controller-owned state this behaviour reads (invented name: the PDB gives none here).
struct CombatAvoidThreatState {
  char statePad[0x68];
  AITimeStamp PathStartedTimeStamp;
  char statePad2[0x80 - 0x6c];
  BSTArray<NiPointer<CombatThreat> > Threats;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&DAT_1438cce04) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x48];
  CombatAvoidThreatState *pAvoidThreatState;
  char behaviorState2[0x68 - 0x50];
  ActorHandle hAttacker, hTarget;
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
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class CombatThreat {
public:
  virtual ~CombatThreat();
  long references;
  void DecRefCount() throw();
};

template <class T> class CombatBehaviorContext {};
class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat> {
public:
  NiPointer<CombatThreat> spThreat;
  bool ProcessThreats();
};

// The per-threat visitor: a lambda capturing this and the path start time (out of line in the game).
struct ProcessThreatFunctor {
  CombatBehaviorContextAvoidThreat *pThis;
  AITimeStamp *pPathStartedTimeStamp;
  int FUN_1410e4c40(NiPointer<CombatThreat> &arThreat) const throw();
};

// src: PC_PDB_2019 0x1410e0000
bool CombatBehaviorContextAvoidThreat::ProcessThreats() {
  CombatController *pController = GetCombatController();
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  if (spattacker->CanMove()) {
    AITimeStamp fpathStartedTimeStamp =
        spattacker->IsPathing() ? GetCombatController()->pAvoidThreatState->PathStartedTimeStamp : AITimeStamp();
    ProcessThreatFunctor kFunctor = {this, &fpathStartedTimeStamp};
    BSTArray<NiPointer<CombatThreat> > &rThreats = GetCombatController()->pAvoidThreatState->Threats;
    for (NiPointer<CombatThreat> *pIter = rThreats.begin(), *pEnd = rThreats.end(); pIter != pEnd; ++pIter) {
      if (kFunctor.FUN_1410e4c40(*pIter) != 1)
        break;
    }
  }
  return spThreat != 0;
}
}   // namespace f4m_1410e0000

// @f4 0x1410e0850
namespace f4m_1410e0850 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x10];
	unsigned int u10;
};

void FUN_1410f09e0();
void FUN_140d09a20(unsigned __int64, unsigned int, unsigned int);

void FUN_1410e0850(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1410f09e0();
	Type1_0* v0 = apThis->p0;
	unsigned int v1;
	if (v0)
	{
	v1 = v0->u10;
	}
	else
	{
	v1 = 0;
	}
	FUN_140d09a20(auiArg1, v1, 0);
}
}   // namespace f4m_1410e0850

// @f4 0x1410e0890
namespace f4m_1410e0890 {
uint64_t FUN_1410efdd0();
uint64_t FUN_140d06bc0(uint64_t, uint64_t);
uint64_t FUN_1410a8630(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410e0890_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_1458d3478;

uint64_t FUN_1410e0890(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_1410efdd0();
    outputValue1 = 0;
    FUN_140d06bc0(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value421 = outputValue1;
    const uint64_t value461 = DAT_1458d3478;
    const uint64_t callResult531 = FUN_1410a8630(value461, value421);
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value581 == callResult531) {
        return callResult531;
    } else {
        if (!(callResult531 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult531)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1) = callResult531;
        if (value581 == 0) {
            return callResult531;
        } else {
            const uint32_t atomicValue831 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
            if (atomicValue831 != 0) {
                return callResult531;
            } else {
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(value581);
                const uint64_t callResult921 = reinterpret_cast<DispatchInterface1410e0890_5c*>(value581)->Invoke();
                return callResult921;
            }
        }
    }
}
}   // namespace f4m_1410e0890

// @f4 0x1410e0900
namespace f4m_1410e0900 {
class CombatPath;
class BSPathingRequest;

// src: RTTI for BSHandleRefObject and its Actor base subobject
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        const unsigned int count =
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: RTTI for Actor and TESObjectREFR, position inferred from path restart
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    NiPoint3 position;
};

class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : pointer(0) {}
    ~NiPointer() throw()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    T* get() const { return pointer; }

    void adopt(T* acquired) throw() { pointer = acquired; }

private:
    T* pointer;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    explicit BSUntypedPointerHandle(unsigned int value) : value(value) {}

    unsigned int GetValue() const { return value; }
    bool HasValue() const { return value != 0; }

private:
    unsigned int value;
};

template <class T, class UntypedHandle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public UntypedHandle
{
public:
    explicit BSPointerHandle(unsigned int value) : UntypedHandle(value) {}
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw(); // Q14: Handle resolution does not unwind the temporary.
};

extern const BSPointerHandle<Actor> DAT_1438cce04;

// src: reasoned handle lookup inputs for a possibly borrowed actor
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* directPointer, const BSPointerHandle<T>& handle) throw() :
        directPointer(directPointer), handle((directPointer ? DAT_1438cce04 : handle).GetValue())
    {
    }

    T* directPointer;
    BSPointerHandle<T> handle;
};

// src: PC_PDB_2019 0x140ff8fd0
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& source, NiPointer<T>& owner) throw()
    {
        // Q14: The temporary keeps its reference only until the caller adopts it.
        NiPointer<T>* lookup = new (&lookupStorage) NiPointer<T>();
        if (source.handle.HasValue())
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(source.handle, *lookup);
            T* acquired = lookup->get();
            pointer = acquired;
            owner.adopt(acquired);
        }
        else
        {
            pointer = source.directPointer;
        }
    }

    T* operator->() const { return pointer; }
    operator T*() const { return pointer; }

private:
    typename std::aligned_storage<sizeof(NiPointer<T>), __alignof(NiPointer<T>)>::type lookupStorage;
    T* pointer;
};

// src: PC_PDB_2019 0x1410e0190, attacker fields inferred from handle resolution
class CombatBehaviorContextAvoidThreat
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    BSPointerHandle<Actor> attackerHandle;
    uint32_t : 32;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    Actor* attacker;
};

// src: reasoned active context entry
class CombatBehaviorContextEntry
{
public:
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    CombatBehaviorContextAvoidThreat* context;
};

// src: PC_PDB_2019 0x1410c7930, state and active context inferred from exit
class CombatBehaviorThread
{
public:
    enum State
    {
        Aborted = 2
    };

    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64;
    State state;
    uint32_t : 32;
    uint64_t : 64;
    CombatBehaviorContextEntry* activeContext;
};

// src: reasoned thread-local value for the current combat behavior thread
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PC_PDB_2019 0x1410e0900
template <class Context>
class CombatBehaviorContextAction
{
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    operator T*() const { return pointer; }

private:
    T* pointer;
};

struct BSTSmartPointerIntrusiveRefCount;

class CombatBehaviorAvoidThreatBase : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat>
{
public:
    void Exit();

protected:
    void RestartInterruptedPath(const NiPoint3& position) throw(); // src: PC_PDB_2019 0x1410e0ad0

private:
    NiPointer<CombatPath> spPath;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spInterruptedPath;
};

// src: PC_PDB_2019 0x1410e0900
void CombatBehaviorAvoidThreatBase::Exit()
{
    const CombatBehaviorContextAvoidThreat* context = DAT_146a8c8f0->activeContext->context;
    const BSPointerHandle<Actor> attackerHandle = context->attackerHandle;
    const CombatHandlePtr<Actor> attackerSource(context->attacker, attackerHandle);
    NiPointer<Actor> attackerOwner;
    Actor* attacker;
    {
        const CombatHandlePtrProxy<Actor> spattacker(attackerSource, attackerOwner);
        attacker = spattacker;
    }
    if (attacker && spInterruptedPath && DAT_146a8c8f0->state != CombatBehaviorThread::Aborted)
        RestartInterruptedPath(attacker->position);
}
}   // namespace f4m_1410e0900

// @f4 0x1410e09f0
namespace f4m_1410e09f0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void FUN_14108bbf0(uint64_t, uint64_t);
void FUN_140f3fe10(uint64_t, uint64_t);
void FUN_140f3fe30(uint64_t);

void FUN_1410e09f0(uint64_t *argument1,uint64_t argument2)

{
  int64_t alStack_18 [2];
  
  FUN_14108bbf0((uint64_t)(argument2),(uint64_t)(*argument1));
  FUN_140f3fe10((uint64_t)(alStack_18),(uint64_t)(argument2));
  (*reinterpret_cast<const StoredCallback1*>((alStack_18[0] + 0x60)))((uint64_t)(alStack_18), (uint64_t)(argument1 + 1));
  FUN_140f3fe30((uint64_t)(alStack_18));
  return;
}
}   // namespace f4m_1410e09f0

// @f4 0x1410e0a50
namespace f4m_1410e0a50 {
uint64_t FUN_14108b190(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140f3fa20(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback1410e0a50_58)(uint64_t, uint64_t);
uint64_t FUN_140f3fa40(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1410e0a50_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1410e0a50(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    const uint64_t callResult191 = FUN_14108b190(arg2, arg2, arg3, arg4);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value241 == callResult191)) {
        if (!(callResult191 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult191)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1) = callResult191;
        if (!(value241 == 0)) {
            const uint32_t atomicValue491 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue491 != 0)) {
                const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<DispatchInterface1410e0a50_3a*>(value241)->Invoke();
            }
        }
    }
    FUN_140f3fa20(reinterpret_cast<uintptr_t>(&outputValue1), arg2);
    const uint64_t value741 = outputValue1;
    (*reinterpret_cast<const MemberCallback1410e0a50_58*>(value741 + 0x68))(reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x8);
    const uint64_t callResult961 = FUN_140f3fa40(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult961;
}
}   // namespace f4m_1410e0a50

// @f4 0x1410e0ad0
namespace f4m_1410e0ad0 {
class DispatchInterface1410e0ad0_44 {
public:

    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};

void FUN_1410e0ad0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value1 + 0x14) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value1 + 0x18) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(value8 + 0x3a) = (*reinterpret_cast<const uint8_t*>(value8 + 0x3a) | 2);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value10 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    const uint32_t atomicValue12 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value10 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue12 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface1410e0ad0_44*>(value10)->Invoke(1, arg1, arg4);
    return;
}
}   // namespace f4m_1410e0ad0
