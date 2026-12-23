// src/f4staging/f4blk_140e80000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x140e80650
namespace f4m_140e80650 {
class Actor;
class TESObjectREFR : public TESForm {
public:
  void InitDefaultWorn(bool, bool);
};
struct SitSleepMethods {
  void *movementMethods[36];
  unsigned (*DoGetSitSleepState)(const class ActorState *);
};
class ActorState {
public:
  SitSleepMethods *methods;
  unsigned GetSitSleepState() const {
    return methods->DoGetSitSleepState(this);
  }
};
class TESPackage : public TESForm {
public:
  struct {
    unsigned iPackFlags;
    unsigned char cPackType;
  } PackData;
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x128 - sizeof(TESObjectREFR)];
  ActorState State;
  bool IsinDialogue();
  bool IsAlarmed();
  bool IsRunningRunOnce();
  TESPackage *GetCurrentPackage() const;
  void RememberPackageStartLocation();
};
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern float FUN_140d1dae0(const Calendar *);
struct ObjectstoAcquire;
extern void *FUN_140e33e70(ObjectstoAcquire *, unsigned);
extern void FUN_140e33720(BSSimpleList<ObjectstoAcquire *> *);
class ActorPackageData;
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  ActorPackageData *pData;
  unsigned hTarget;
  int iCurrentProcedureIndex;
  float fPackageStartTime;
  unsigned iModifiedPackageFlag;
  unsigned short iModifiedInterruptFlag;
  unsigned char ucActorPackageFlags, ucPreferredSpeed;
  void Clear(Actor &);
  bool HasFlag(unsigned bit) const { return (iModifiedPackageFlag >> bit) & 1; }
};
class MiddleHighProcessData {
public:
  char inventoryState[0x60];
  ActorPackage RunOncePackage;
  char animationState[0x494 - 0x90];
  short iAnimActionSuccess;
};
struct MiddleLowProcessData {
  int iHourPackageEvaluated;
};
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  FUN_140e33720(node);
  MemoryManager::Instance().Deallocate(node, false);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
template <class T>
__forceinline void RemoveItem(BSSimpleList<T> *head, const T &item) {
  BSSimpleList<T> *node = 0, *predecessor = 0;
  if (head->m_pkNext || head->m_item) {
    node = head;
    predecessor = head;
  }
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item)
      break;
    predecessor = node;
  }
  if (node) {
    if (node == head) {
      RemoveHead(head);
    } else {
      predecessor->m_pkNext = node->m_pkNext;
      ReleaseNode(node);
    }
  }
}

class HighProcessData;
class AIProcess {
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  ActorPackage CurrentPackage;
  char cachedState[0x68 - 0x48];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  ActorPackage *GetCurrentActorPackage() {
    return CurrentPackage.pPackage ? &CurrentPackage : 0;
  }
  bool CheckforNewPackage_Priv(Actor *, bool);
  bool CheckforNewPackage_MiddleHigh(Actor *, bool);

public:
  void SetEvalTimer(float);
  void SetProcedureEvalTimer(float);
  void SetupNewPackage();
  void SetContinuingPackage(bool);
  void SetCurrentActionComplete(bool);
};
extern void FUN_140e2d170(AIProcess *, bool);
extern void FUN_140e2b850(AIProcess *, bool);
// src: PC_PDB_2019 0x140e80650
bool AIProcess::CheckforNewPackage_MiddleHigh(Actor *apActor, bool abFlag) {
  if (apActor->IsinDialogue() || apActor->IsAlarmed() ||
      apActor->IsRunningRunOnce())
    return false;
  switch (apActor->State.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
    TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
    pMiddleHigh->RunOncePackage.Clear(*apActor);
    SetEvalTimer(0);
    SetProcedureEvalTimer(0);
    if (previous)
      SetupNewPackage();
  }
  float hour = FUN_140d1dae0(DAT_1458d0ac0);
  TESPackage *package = apActor->GetCurrentPackage();
  ActorPackage *current = GetCurrentActorPackage();
  bool wasSleeping = package && (package->PackData.cPackType == 4 ||
                                 (current && current->HasFlag(21)));
  bool changed = CheckforNewPackage_Priv(apActor, abFlag);
  pMiddleLow->iHourPackageEvaluated = static_cast<int>(hour);
  if (changed) {
    pMiddleHigh->iAnimActionSuccess = 2;
    SetContinuingPackage(false);
    SetCurrentActionComplete(false);
    FUN_140e2d170(this, false);
    FUN_140e2b850(this, false);
    BSSimpleList<ObjectstoAcquire *> *head = &ObjectList;
    while (head->m_pkNext || head->m_item) {
      ObjectstoAcquire *item = head->m_item;
      if (item) {
        FUN_140e33e70(item, 1);
        RemoveItem(&ObjectList, item);
      }
    }
    if (wasSleeping) {
      current = GetCurrentActorPackage();
      apActor->InitDefaultWorn(!(current && current->HasFlag(21)), true);
    }
    apActor->RememberPackageStartLocation();
  }
  return changed;
}
}   // namespace f4m_140e80650

// @f4 0x140e80940
namespace f4m_140e80940 {
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned handle;
};
template<class T, class Handle = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) { handle = rhs.handle; }
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->ReleaseHandleRef(); }
    NiPointer& operator=(T* other) {
        if (ptr != other) {
            T* old = ptr;
            if (other) other->IncRefCount();
            ptr = other;
            if (old) old->ReleaseHandleRef();
        }
        return *this;
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromReference(const TESObjectREFR*, bool, bool, bool) const;
    TESWorldSpace* GetWorldspace();
};
template<class T,class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> GetHandle(T*);
    static bool GetSmartPointer(BSPointerHandle<T>&, NiPointer<T>&);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pointer;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x14000ab60
template<class T,class Manager>
bool BSPointerHandleManagerInterface<T,Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
{
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<T*>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;
class Actor : public TESObjectREFR {
public:
    void InitiateFlee(TESObjectREFR* fleeRef, bool runOnce, bool knows, bool combat, TESObjectCELL* cell,
                      TESObjectREFR* destination, float fromDistance, float toDistance) {
        struct VTable {
            void* precedingMethods[248];
            void (*InitiateFlee)(Actor*, TESObjectREFR*, bool, bool, bool, TESObjectCELL*, TESObjectREFR*, float, float);
        };
        (*reinterpret_cast<VTable**>(this))->InitiateFlee(this, fleeRef, runOnce, knows, combat, cell, destination, fromDistance, toDistance);
    }
};
class PackageTarget {
public:
    int GetTargValue() const;
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    char packageData[0x20];
    PackageTarget* pPackTarg;
    unsigned GetLocationRadius(Actor*);
    const NiPoint3 GetLocationCoord(Actor*);
};
class FleePackage : public TESPackage {
public:
    void AddAvoidedRef(BSPointerHandle<TESObjectREFR>);
};
class AIProcess {
    char processData[0xbc];
    BSPointerHandle<TESObjectREFR> hTarget;
public:
    bool SetTargetForPackage(Actor*);
    TESObjectREFR* SetLocationForPackage(Actor*, bool);
    void SetActorsAnimation(Actor*, int, bool);
private:
    bool SetupPathFinding(Actor*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
    void ProcessFleeNonCombat_MiddleHigh(Actor* apActor) throw();
};
extern TESPackage* FUN_140e2a710(AIProcess*);
extern TESObjectCELL* FUN_14071a3c0(TESPackage*, Actor*);
extern bool FUN_140daf7c0(const Actor*);

// src: PC_PDB_2019 0x140e80940
void AIProcess::ProcessFleeNonCombat_MiddleHigh(Actor* apActor) throw()
{
    TESPackage* package = FUN_140e2a710(this);
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.ptr) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    SetLocationForPackage(apActor, false);
    float radius = package->pPackTarg ? static_cast<float>(package->pPackTarg->GetTargValue()) :
                                        static_cast<float>(package->GetLocationRadius(apActor));
    if ((sptarget.ptr && apActor->GetDistanceSqFromReference(sptarget.ptr, false, false, true) > radius * radius) ||
        (!sptarget.ptr && !package->IsActorAtLocation(apActor, false, -1.0f, false))) {
        if (sptarget.ptr) {
            apActor->InitiateFlee(apActor, true, true, true, 0, 0, -1.0f, -1.0f);
            FleePackage* flee = dynamic_cast<FleePackage*>(FUN_140e2a710(this));
            Actor* targetActor = sptarget.ptr->cFormType == 0x41 ? static_cast<Actor*>(sptarget.ptr) : 0;
            if (flee && targetActor)
                flee->AddAvoidedRef(ReferenceHandles::GetHandle(targetActor));
        } else {
            TESObjectCELL* cell = FUN_14071a3c0(package, apActor);
            NiPoint3 point = package->GetLocationCoord(apActor);
            if (FUN_140daf7c0(apActor))
                SetupPathFinding(apActor, point, cell, apActor->GetWorldspace());
            else
                SetActorsAnimation(apActor, 0x81, true);
        }
    } else {
        FUN_140daf7c0(apActor);
    }
}
}   // namespace f4m_140e80940
