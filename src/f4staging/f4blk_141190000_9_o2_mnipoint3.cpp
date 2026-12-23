// src/f4staging/f4blk_141190000_9_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1411991b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411991b0 {
#define NIPOINT3_SPECIAL_MEMBERS

class Actor;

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
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorMovementState {
  struct Methods {
    void *movementQueries[16];
    float (*GetHeight)(const ActorMovementState *) throw();
  };
  Methods *methods;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x128 - sizeof(TESForm) - sizeof(BSHandleRefObject)];
  ActorMovementState movementState;
  float GetLookingHeight() const {
    return movementState.methods->GetHeight(&movementState);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}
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
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    char acLocal[N];
  };
};
class CombatBehaviorStack {
public:
  struct ObjectEntry {
    unsigned __int64 uiTypeData;
    unsigned uiOffset;
  };
  class ObjectPtr {
  public:
    template <class T> T *GetObject() const {
      const ObjectEntry *pEntries =
          static_cast<const ObjectEntry *>(pStack->kObjects.GetBuffer());
      return reinterpret_cast<T *>(pStack->pBuffer +
                                   pEntries[uiIndex].uiOffset);
    }
    CombatBehaviorStack *pStack;
    unsigned uiIndex;
  };
  char *pBuffer;
  unsigned __int64 uiBufferSize;
  BSTSmallArrayHeapAllocator<0x100> kObjects;
};
class CombatBehaviorThread {
public:
  char aUnknown[0x128];
  CombatBehaviorStack::ObjectPtr kCurrentObject;
  char pad138[0x20];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatAimController : public NiRefObject {
public:
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID, Flags;
  AITimer UpdateTimer;
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void Update() throw();
  unsigned char IsFlagClear(unsigned bit) const {
    return ~(unsigned char)(Flags >> bit) & 1;
  }
  enum PRIORITY { kInvestigatePriority = 3 };
  CombatAimController(CombatController *, PRIORITY, const NiPoint3 &) throw();
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct CombatBehaviorSearchData {
  void *behaviorData;
  NiPoint3 position;
};
struct CombatBehaviorIdle {
  void *idleState;
};
class CombatBehaviorSearchInvestigateFromCover : public CombatBehaviorIdle {
public:
  NiPointer<CombatAimController> spAimController;
  void Enter() throw();
};
extern bool FUN_141011920(Actor *) throw();
extern float DAT_145ac7a08;

// src: PC_PDB_2019 0x1411991b0
void CombatBehaviorSearchInvestigateFromCover::Enter() throw() {
  CombatController *controller = GetCombatController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  if (FUN_141011920(spattacker.pActor)) {
    const CombatBehaviorSearchData &context =
        *DAT_146a8c8f0->kCurrentObject.GetObject<CombatBehaviorSearchData>();
    spAimController = new CombatAimController(
        GetCombatController(), CombatAimController::kInvestigatePriority,
        NiPoint3(context.position.x, context.position.y,
                 spattacker->GetLookingHeight() + context.position.z));
    CombatAimController *aim = spAimController;
    if (DAT_145ac7a08 - aim->UpdateTimer.fStartTime >=
            aim->UpdateTimer.fTargetTime &&
        aim->IsFlagClear(1))
      aim->Update();
  } else {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1411991b0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
