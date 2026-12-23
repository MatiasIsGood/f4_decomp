#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPointer.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <float.h>

class TESNPC : public TESForm {};
class BGSKeyword;
class PackageLocation;
class PackageTarget;
class TESDataHandler;
class ProcessLists;
class TESPackage;
class MagicItem : public TESForm {};
class BGSListForm : public TESForm {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

// The shared reference and actor layouts stop at the form virtuals.
// These calls use slots 192 and 254 of the primary table.
#define DECLARE_SLOT(n) virtual void slot##n();
#define DECLARE_TEN(prefix) DECLARE_SLOT(prefix##0) DECLARE_SLOT(prefix##1) DECLARE_SLOT(prefix##2) DECLARE_SLOT(prefix##3) DECLARE_SLOT(prefix##4) DECLARE_SLOT(prefix##5) DECLARE_SLOT(prefix##6) DECLARE_SLOT(prefix##7) DECLARE_SLOT(prefix##8) DECLARE_SLOT(prefix##9)

template<class Base> class ReferenceVirtuals : public Base {
public:
    DECLARE_SLOT(74) DECLARE_SLOT(75) DECLARE_SLOT(76) DECLARE_SLOT(77) DECLARE_SLOT(78) DECLARE_SLOT(79)
    DECLARE_TEN(8) DECLARE_TEN(9) DECLARE_TEN(10) DECLARE_TEN(11) DECLARE_TEN(12) DECLARE_TEN(13)
    DECLARE_TEN(14) DECLARE_TEN(15) DECLARE_TEN(16) DECLARE_TEN(17) DECLARE_TEN(18)
    DECLARE_SLOT(190) DECLARE_SLOT(191)
    virtual bool IsDead(bool abNotEssential) const;
};
typedef ReferenceVirtuals<TESObjectREFR> TargetReference;
class TargetActor : public ReferenceVirtuals<Actor> {
public:
    DECLARE_SLOT(193) DECLARE_SLOT(194) DECLARE_SLOT(195) DECLARE_SLOT(196)
    DECLARE_SLOT(197) DECLARE_SLOT(198) DECLARE_SLOT(199)
    DECLARE_TEN(20) DECLARE_TEN(21) DECLARE_TEN(22) DECLARE_TEN(23) DECLARE_TEN(24)
    DECLARE_SLOT(250) DECLARE_SLOT(251) DECLARE_SLOT(252) DECLARE_SLOT(253)
    virtual bool IsInCombatOrBusy() const;
};
#undef DECLARE_TEN
#undef DECLARE_SLOT

class TESObjectCELL {
public:
  char pad00[0x40];
  unsigned char cellFlags;
  bool IsInterior() const { return (cellFlags & 1) != 0; }
};

class TESPackage : public TESForm {
public:
  unsigned packFlags;
  unsigned char packType;
  char pad25[0x13];
  PackageLocation *pPackLoc;
  NiPoint3 const GetSearchLocationCoord(Actor *apActor);
};

struct ObjectstoAcquire {
  ObjectRefHandle hObject;
  char pad04[0x1c];
  int eReason;
};

typedef BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> AcquireArray;
extern void FUN_140e340b0(AcquireArray *self, bool abFreeMemory);
struct EvaluateForAcquire_Results {
  Actor *pActor;
  void *pReserved;
  int eObjectType;
  TESForm *pObject;
  TESForm *pKeyword;
  AcquireArray objects;
  EvaluateForAcquire_Results() : pActor(0), pReserved(0), eObjectType(0), pObject(0), pKeyword(0) {}
  ~EvaluateForAcquire_Results() { FUN_140e340b0(&objects, true); }
};

struct MiddleHighProcessData {
  char pad000[0x3a4];
  ObjectRefHandle hOccupiedFurniture;
  char pad3a8[0x28];
  MagicItem *pCurrentSpell;
  char pad3d8[0xb8];
  int eAcquireObjectType;
};

class PackageTarget {
public:
  ObjectRefHandle FUN_14072a210() const;
};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool abArg);
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern TESObjectREFR *FUN_140726700(PackageLocation const *self);
extern int FUN_140729520(PackageTarget const *self);
extern bool FUN_140717cf0(TESPackage *self);
extern void FUN_140717de0(TESPackage *self, TESObjectREFR *pref, bool abVal);
extern TESObjectREFR *FUN_140481000(TESObjectREFR *self, BGSKeyword *apKeyword);
extern TESForm *FUN_140729530(PackageTarget const *self);
extern TESForm *FUN_1404b0940(BGSListForm *self, unsigned int auiIndex);
extern int FUN_140729550(PackageTarget const *self);
extern void FUN_140e110f0(Actor *self, int aeSpellType, bool abDualCast, void *apReason);
extern void FUN_140e2d300(AIProcess *self, Actor *apActor, TESObjectREFR *pref, int eType);
extern PackageLocation *FUN_140717f60(TESPackage *self);
extern unsigned int FUN_14071b5f0(TESPackage *self, Actor *apActor);
extern TESObjectCELL *FUN_14071b530(TESPackage *self, Actor *apActor);
extern void FUN_1401125e0(TESDataHandler *self, TESObjectCELL *apPoint1Cell, NiPoint3 const &aPoint1,
                          float afRadius1, NiPoint3 const &aPoint2, float afRadius2,
                          bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
extern bool FUN_140718120(TESPackage *self, Actor *apActor, float &afResult);
extern void FUN_140e7b990(AIProcess *self, EvaluateForAcquire_Results &arResults);
extern int FUN_14071c730(TESPackage *self);
extern bool FUN_14071d660(TESPackage const *self);
extern void FUN_140e34610(BSSimpleList<ObjectstoAcquire *> *self, ObjectstoAcquire *const &item,
                          void *apDeallocateFn, void *apArg);
extern TESForm *FUN_14047ed20(TESObjectREFR const *self);
extern unsigned int FUN_14047c410(TESObjectREFR *self, Actor const *apActorC, bool abIgnoreReservations);

namespace AIProcessPriv {
bool EvaluateReferenceforAcquire(TESObjectREFR *apRef, __int64 aiData);
}

extern Actor *DAT_145aa4388;
extern TESDataHandler *DAT_1458cf080;
extern ProcessLists *DAT_1458cee98;
extern float DAT_14371a8f8;

static inline Actor *AsActor(TESObjectREFR *ref) {
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
static __forceinline NiPointer<Actor> GetOwnerActor(const ActorHandle &handle) {
  NiPointer<Actor> owner;
  FUN_140023870(handle, owner);
  return owner;
}
static inline bool IsListEmpty(const BSSimpleList<ObjectstoAcquire *> &arList) {
  return !arList.m_pkNext && !arList.m_item;
}
static inline NiPointer<TESObjectREFR> GetReference(const ObjectRefHandle &arHandle) {
  NiPointer<TESObjectREFR> spResult;
  FUN_14000ac90(arHandle, spResult);
  return spResult;
}
static inline NiPointer<TESObjectREFR> GetReference(ObjectRefHandle &arHandle) {
  NiPointer<TESObjectREFR> spResult;
  FUN_14000ab60(arHandle, spResult);
  return spResult;
}

// AIProcess::SetTargetData receives the process first. Its shared class declares data only.
// src: PC_PDB_2019 0x140e7c120
TESObjectREFR *SetTargetData(AIProcess *self, Actor *apActor, TESPackage *apPackage,
                             PackageTarget *ptarg) {
  TESObjectREFR *pref = 0;
  if (self->pMiddleHigh && apPackage && ptarg) {
    NiPointer<TESObjectREFR> sptarget;
    FUN_14000ab60(self->hTarget, sptarget);
    TESObjectREFR *plocationRef;
    if (apPackage->packType != 2 && apPackage->pPackLoc)
      plocationRef = FUN_140726700(apPackage->pPackLoc);
    else
      plocationRef = apActor;
    if (FUN_140729520(ptarg) == 0) {
      NiPointer<TESObjectREFR> spref(GetReference(ptarg->FUN_14072a210()));
      TESObjectREFR *ptargetRef = spref;
      if (ptargetRef && static_cast<TargetReference *>(ptargetRef)->IsDead(true) &&
          !FUN_140717cf0(apPackage))
        FUN_140717de0(apPackage, ptargetRef, true);
      else
        pref = ptargetRef;
      return pref;
    } else if (FUN_140729520(ptarg) == 3) {
      TESObjectREFR *plinked = FUN_140481000(apActor, 0);
      if (plinked && static_cast<TargetReference *>(plinked)->IsDead(true) && !FUN_140717cf0(apPackage))
        FUN_140717de0(apPackage, plinked, true);
      else
        pref = plinked;
      return pref;
    } else {
      bool bsearched = false;
      do {
        if (IsListEmpty(self->ObjectList)) {
          TESObjectCELL *pcell = apActor->pParentCell;
          const NiPoint3 &pointA = apActor->data.Location;
          NiPoint3 pointB(pointA);
          bsearched = true;
          int etargType = FUN_140729520(ptarg);
          EvaluateForAcquire_Results results;
          results.pActor = apActor;
          if (etargType == 1) {
            TESForm *pobject = FUN_140729530(ptarg);
            if (pobject->cFormType == 0x5e) {
              if (!self->pTargetFormList) {
                self->pTargetFormList = static_cast<BGSListForm *>(pobject);
                self->sFormListNumb = 0;
              } else {
                ++self->sFormListNumb;
              }
              TESForm *pitem = FUN_1404b0940(self->pTargetFormList, self->sFormListNumb);
              results.eObjectType = 0;
              results.pObject = pitem ? pitem : results.pObject;
            } else if (pobject->cFormType == 0xe) {
              results.pKeyword = pobject;
              results.eObjectType = 0x19;
            } else if (FUN_140729530(ptarg) && FUN_140729530(ptarg)->IsBoundObject()) {
              results.pObject = FUN_140729530(ptarg);
              results.eObjectType = 0;
            }
          } else if (etargType == 2) {
            results.pObject = 0;
            results.eObjectType = FUN_140729550(ptarg);
            self->pMiddleHigh->eAcquireObjectType = results.eObjectType;
          }
          bool bsearch = true;
          if (!results.pObject) {
            switch (results.eObjectType) {
            case 21:
            case 22:
            case 23:
            case 24:
              FUN_140e110f0(apActor, results.eObjectType, false, 0);
              self->pMiddleHigh->eAcquireObjectType = results.eObjectType;
              bsearch = false;
              break;
            case 0: {
              MagicItem *pspell = dynamic_cast<MagicItem *>(FUN_140729530(ptarg));
              if (pspell)
                self->pMiddleHigh->pCurrentSpell = pspell;
              bsearch = false;
              break;
            }
            case 2:
            case 11:
            case 16:
            case 17:
            case 19:
            case 20:
              if (!static_cast<TargetActor *>(apActor)->IsInCombatOrBusy()) {
                FUN_140e2d300(self, apActor, plocationRef, results.eObjectType);
                self->pMiddleHigh->eAcquireObjectType = results.eObjectType;
                bsearch = false;
              }
              break;
            }
          }
          if (bsearch) {
            float facquireDist = 0.0f;
            if (FUN_140717f60(apPackage)) {
              unsigned int uiradius = FUN_14071b5f0(apPackage, apActor);
              TESObjectCELL *psearchCell = FUN_14071b530(apPackage, apActor);
              if (psearchCell)
                pcell = psearchCell;
              pointB = apPackage->GetSearchLocationCoord(apActor);
              if (uiradius)
                facquireDist = static_cast<float>(uiradius);
              else if (pcell && pcell->IsInterior())
                facquireDist = FLT_MAX;
              else
                facquireDist = DAT_14371a8f8;
              FUN_1401125e0(DAT_1458cf080, pcell, pointB, facquireDist, pointB, facquireDist,
                            AIProcessPriv::EvaluateReferenceforAcquire,
                            reinterpret_cast<__int64>(&results));
            } else {
              if (!self->CurrentPackage.pPackage ||
                  !FUN_140718120(self->CurrentPackage.pPackage, apActor, facquireDist))
                facquireDist = DAT_14371a8f8;
              FUN_1401125e0(DAT_1458cf080, pcell, pointB, facquireDist, pointA, facquireDist,
                            AIProcessPriv::EvaluateReferenceforAcquire,
                            reinterpret_cast<__int64>(&results));
            }
            results.eObjectType = 0;
            results.pObject = 0;
            results.pKeyword = 0;
            FUN_140e7b990(self, results);
          }
          self->iNumberItemsActivate = FUN_14071c730(apPackage);
        }
        bool breserve = apActor != DAT_145aa4388 && FUN_14071d660(apPackage);
        while (!IsListEmpty(self->ObjectList)) {
          self->pAcquireObject = self->ObjectList.m_item;
          FUN_140e34610(&self->ObjectList, self->pAcquireObject, 0, 0);
          NiPointer<TESObjectREFR> spacquireReference;
          FUN_14000ab60(self->pAcquireObject->hObject, spacquireReference);
          if (spacquireReference && self->pAcquireObject->eReason == 3) {
            Actor *pactor = AsActor(spacquireReference);
            if (!pactor) {
              TESForm *powner = FUN_14047ed20(spacquireReference);
              if (!powner || powner->cFormType != 0x2d)
                continue;
              NiPointer<Actor> spowner =
                  GetOwnerActor(DAT_1458cee98->GetActorRefInHigh(static_cast<TESNPC *>(powner), false));
              spacquireReference = spowner;
            }
          }
          bool boccupied = breserve && spacquireReference &&
                           GetReference(self->pMiddleHigh->hOccupiedFurniture) != spacquireReference;
          if (!boccupied || !breserve || !spacquireReference || sptarget == spacquireReference ||
              static_cast<int>(FUN_14047c410(spacquireReference, apActor, false)) >= 0)
            return spacquireReference;
        }
      } while (!sptarget && !bsearched);
    }
  }
  return 0;
}
