#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
extern const unsigned DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};

class TESObjectCELL;
class TESWorldSpace;
class PackageLocation;
class BSPathingAvoidNodeArray;
struct ReferenceMethods {
    void* preceding[192];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsDead(bool notEssential) const {
        return (*reinterpret_cast<ReferenceMethods* const*>(this))->IsDead(this, notEssential);
    }
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    char eventAndValueComponents[0x88];
    TESObjectCELL* pParentCell;
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor*,bool,float,bool);
    bool IsWaiting() const { return (PackData.iPackFlags >> 16) & 1; }
    struct { unsigned iPackFlags; char parameters[12]; } PackData;
    void* pPackData;
    PackageLocation* pPackLoc;
    const NiPoint3 GetLocationCoord(Actor*);
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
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
// @f4-second-body 0x14000ab60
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
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;


struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    void* pData;
    ObjectHandle hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
    bool TestFlag(unsigned bit) const { return (iModifiedPackageFlag >> bit) & 1; }
};
class AIProcess {
public:
    bool ProcessFollowOneHour_High(Actor* apActor, bool abInterateIndex) throw();
    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
    ActorPackage CurrentPackage;
    char processingState[0x70];
    ObjectHandle hFollowTarget, hTarget;
};
extern PlayerCharacter* DAT_145aa4388;
extern int DAT_14371af28;
extern const float DAT_142c4b1f0;
extern class TESPackage * FUN_140e2a710(AIProcess *self);
extern bool FUN_140eb18d0(PlayerCharacter *self, class Actor * apActor);
extern int FUN_140eb1840(PlayerCharacter *self);
extern void FUN_140717950(TESPackage *self, bool abVal);
extern bool FUN_140e6fe70(AIProcess *self, class Actor * apActor);
extern void FUN_140e2a800(AIProcess *self, class Actor * apActor, int ainumb);
extern void FUN_140717de0(TESPackage *self, class TESObjectREFR * pref, bool abVal);
extern int FUN_140726610(PackageLocation const *self);
extern bool FUN_140717cf0(TESPackage const *self);
extern void FUN_140e2a670(AIProcess *self, class Actor & arActor);
extern bool FUN_140e28f80(AIProcess *self, class Actor * apActor, bool abFlag);
extern bool FUN_1403af7b0(TESObjectCELL *self, class TESObjectREFR * apActor);
extern bool FUN_140daa460(Actor *self, class Actor * apTarget, int aePriority);
extern float FUN_14071e7e0(TESPackage *self, class Actor * apMobileObject, bool __formal);
extern float FUN_14040f6f0(TESObjectREFR const *self, class TESObjectREFR const * apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern bool FUN_140daf800(Actor const *self);
extern class TESWorldSpace * FUN_14071a150(TESPackage *self, class Actor * apActor);
extern class TESObjectCELL * FUN_14071a3c0(TESPackage *self, class Actor * apActor);
extern bool FUN_140dae3f0(Actor *self, class NiPoint3 const & aGoalLocation, class TESObjectCELL * apCell, class TESWorldSpace * apWorldSpace, float afTargetRadius, class BSPathingAvoidNodeArray * apAvoidNodes);

// src: PC_PDB_2019 0x140e50090
bool AIProcess::ProcessFollowOneHour_High(Actor* apActor, bool abInterateIndex) throw() {
    TESPackage* package = FUN_140e2a710(this);
    if (!package) return false;
    if (package->IsWaiting()) {
        if (FUN_140eb18d0(DAT_145aa4388, apActor)) return false;
        int maxFollowers = DAT_14371af28;
        if (FUN_140eb1840(DAT_145aa4388) >= maxFollowers) return false;
        FUN_140717950(package, false);
    }
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget) {
        FUN_140e6fe70(this, apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
        if (!sptarget) {
            if (abInterateIndex) FUN_140e2a800(this, apActor, 1);
            return false;
        }
    }
    TESObjectREFR* target = sptarget;
    if (target->IsDeleted() || target->IsDisabled()) {
        if (target->IsDeleted()) FUN_140717de0(package, target, true);
        if (abInterateIndex) FUN_140e2a800(this, apActor, 1);
    } else if (target->IsDead(true)) {
        FUN_140717de0(package, target, true);
    } else {
        if (package->pPackLoc && FUN_140726610(package->pPackLoc) < 2 &&
            package->IsActorAtLocation(apActor, false, DAT_142c4b1f0, false)) {
            if (abInterateIndex) FUN_140e2a800(this, apActor, 1);
            if (FUN_140717cf0(package)) {
                FUN_140e2a670(this, *apActor);
                FUN_140e28f80(this, apActor, false);
                return false;
            }
        }
        Actor* targetActor = target->cFormType == 65 ? static_cast<Actor*>(target) : 0;
        if (FUN_140717cf0(package)) {
            ActorPackage* running = CurrentPackage.pPackage ? &CurrentPackage : 0;
            if (running) {
                TESObjectCELL* cell = apActor->pParentCell;
                if (running->TestFlag(9) && running->TestFlag(0) && cell &&
                    FUN_1403af7b0(cell, apActor) && targetActor && FUN_140daa460(apActor, targetActor, 3))
                    return false;
            }
        }
        float radius = FUN_14071e7e0(package, apActor, false);
        if (FUN_14040f6f0(apActor, target, false, false, true) > radius * radius &&
            (target != DAT_145aa4388 || !FUN_140daf800(apActor))) {
            FUN_140dae3f0(apActor, package->GetLocationCoord(apActor),
                FUN_14071a3c0(package, apActor), FUN_14071a150(package, apActor), radius, 0);
        }
    }
    return false;
}
