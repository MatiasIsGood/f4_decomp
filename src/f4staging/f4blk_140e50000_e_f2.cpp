// src/f4staging/f4blk_140e50000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x140e5ebc0
namespace f4m_140e5ebc0 {
class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandle() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  void release() {
    if (m_pObject)
      m_pObject->ReleaseHandle();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->ReleaseHandle();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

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
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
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
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
extern unsigned DAT_1438cce04;
extern Actor *DAT_145aa4388;
extern RefHandle DAT_145aa4390;

template<class T>
inline BSPointerHandle<T, BSUntypedPointerHandle<21,5> > MakeHandle(T *object) {
    if (object && !(object->m_uiRefCount & 0x3ff)) {
        BSPointerHandle<T, BSUntypedPointerHandle<21,5> > invalid;
        invalid.iBits = DAT_1438cce04;
        return invalid;
    }
    return BSPointerHandleManagerInterface<T,HandleManager>::CreateHandle(object);
}
class PackageTarget {
public:
    int GetTargValue() const;
};
extern int FUN_140729520(PackageTarget const *);
extern TESBoundObject *FUN_140729530(PackageTarget const *);
class TESPackage : public TESForm {
public:
    char packageData[0x20];
    PackageTarget *pPackTarg;
    TESObjectREFR *GetEscortTargetForPackage(Actor *,bool);
};
class ActorPackageData {};
class EscortActorPackageData : public ActorPackageData {
public:
    char packageState[0x20];
    BSSimpleList<ActorHandle> EscortedActors;
    int GetNumEscortedActorsOfType(Actor *,TESBoundObject *);
    void AddEscortedActor(ActorHandle);
};
class ActorPackage {
public:
    char packageState[0x20];
    float fPackageStartTime;
    char flags[12];
};
class MiddleHighProcessData {
public:
    char eventSourceAndPose[0x60];
    ActorPackage RunOncePackage;
};
class AIProcess {
public:
    void *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    void *pHigh;
    ActorPackage CurrentPackage;
    char processState[0xbc-0x48];
    RefHandle hTarget;
    ActorPackageData *GetInstanceDataThatIsRunning();
    void SetTarget(Actor *,RefHandle);
    void CreateFollowforEscort(Actor *,TESPackage *);
    void AddToProcedureIndexRunning(Actor *,int);
    void ProcessCreateFollow_High(Actor *);
};
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern float FUN_140d1dae0(Calendar *);
extern TESPackage *FUN_140e2a710(AIProcess *);
extern TESPackage *FUN_140e72bb0(AIProcess *);
extern bool FUN_140daf7c0(const Actor *);

// src: PC_PDB_2019 0x140e5ebc0
void AIProcess::ProcessCreateFollow_High(Actor *apActor) {
    TESPackage *package = FUN_140e2a710(this);
    if (!package || !package->pPackTarg) return;
    PackageTarget *target = package->pPackTarg;
    int type = FUN_140729520(target);
    bool single = type == 0 || type == 3;
    bool byObject = type == 1;
    EscortActorPackageData *data = static_cast<EscortActorPackageData *>(GetInstanceDataThatIsRunning());
    TESBoundObject *object = FUN_140729530(target);
    ActorHandle player = MakeHandle(DAT_145aa4388);
    BSSimpleList<ActorHandle> *node = &data->EscortedActors;
    while (node && node->m_item.iBits != player.iBits) node = node->m_pkNext;
    bool escortPlayer = node != 0;
    NiPointer<TESObjectREFR> sptarget;
    RefManager::GetSmartPointer(hTarget,sptarget);
    int needed = single ? 1 : target->GetTargValue();
    int count = needed;
    if (byObject) count -= data->GetNumEscortedActorsOfType(apActor,object);
    for (int i=0; i<count; ++i) {
        SetTarget(apActor,MakeHandle(package->GetEscortTargetForPackage(apActor,true)));
        RefManager::GetSmartPointer(hTarget,sptarget);
        TESObjectREFR *ref = sptarget;
        if (!ref) {
            if (!single) break;
            if (escortPlayer) SetTarget(apActor,DAT_145aa4390);
            FUN_140daf7c0(apActor);
            AddToProcedureIndexRunning(apActor,1);
            return;
        }
        Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
        if (actor) {
            if (ref != DAT_145aa4388) {
                CreateFollowforEscort(apActor,package);
                EscortActorPackageData *running = static_cast<EscortActorPackageData *>(GetInstanceDataThatIsRunning());
                ActorHandle hescortedActor = MakeHandle(ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0);
                running->AddEscortedActor(hescortedActor);
            } else { escortPlayer = true; --needed; }
        }
    }
    if (escortPlayer) SetTarget(apActor,DAT_145aa4390);
    RefManager::GetSmartPointer(hTarget,sptarget);
    if (needed > 0) needed -= data->GetNumEscortedActorsOfType(apActor,object);
    float start = (FUN_140e72bb0(this) ? pMiddleHigh->RunOncePackage : CurrentPackage).fPackageStartTime;
    if (fabsf(FUN_140d1dae0(DAT_1458d0ac0)-start) >= 0.15f || (sptarget && needed<=0))
        AddToProcedureIndexRunning(apActor,1);
    sptarget.release();
}
}   // namespace f4m_140e5ebc0
