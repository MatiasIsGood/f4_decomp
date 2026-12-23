// src/f4staging/f4blk_140200000_7_f5_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140207eb0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140207eb0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class ActorValueInfo;
class BGSKeyword;
class BSExtraData;
class BaseExtraList;
class NiAVObject;
class TESObjectCELL;
class hknpBSWorld;
class TESObjectREFR;
class HandleManager;
template <int I, int J> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;

class BSReadWriteLock {
public:
  unsigned state[2];
};
extern void FUN_141b10930(BSReadWriteLock *self);
extern BSExtraData *FUN_140080680(BaseExtraList const *self, unsigned char acType);
extern void FUN_141b10bf0(BSReadWriteLock *self);
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock &r) : lock(&r) { FUN_141b10930(lock); }
  ~ReadGuard() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
class BaseExtraList {
public:
  void *entries[3];
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  __forceinline BSExtraData *Get(unsigned char type) {
    ReadGuard read(ExtraRWLock);
    return FUN_140080680(&ExtraData, type);
  }
};

class TESForm {
public:
  virtual void v00();
  char pad08[0x12];
  unsigned char cFormType;
  char pad1b[5];
};
class BGSKeyword : public TESForm {};

class BSHandleRefObject {
public:
  virtual void v00();
  virtual void DeleteThis();
  unsigned m_uiRefCount;
  char pad0c[4];
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
};
class IKeywordFormBase {
public:
  virtual void v00();
  virtual bool HasKeyword(BGSKeyword *apKeyword, void *apExtra);
};
class ActorValueOwner {
public:
  virtual void v00();
  virtual float GetActorValue(ActorValueInfo &arInfo);
};
struct LoadedRefData {
  char pad[0x20];
  unsigned char flags;
  bool QActive() const { return flags & 1; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v0a();
  virtual void v0b();
  virtual void v0c();
  virtual void v0d();
  virtual void v0e();
  virtual void v0f();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v1a();
  virtual void v1b();
  virtual void v1c();
  virtual void v1d();
  virtual void v1e();
  virtual void v1f();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v2a();
  virtual void v2b();
  virtual void v2c();
  virtual void v2d();
  virtual void v2e();
  virtual void v2f();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v3a();
  virtual void v3b();
  virtual void v3c();
  virtual void v3d();
  virtual void v3e();
  virtual void v3f();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v4a();
  virtual void v4b();
  virtual void v4c();
  virtual void v4d();
  virtual void v4e();
  virtual void v4f();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v5a();
  virtual void v5b();
  virtual void v5c();
  virtual void v5d();
  virtual void v5e();
  virtual void v5f();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v6a();
  virtual void v6b();
  virtual void v6c();
  virtual void v6d();
  virtual void v6e();
  virtual void v6f();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v7a();
  virtual void v7b();
  virtual void v7c();
  virtual void v7d();
  virtual void v7e();
  virtual void v7f();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v8a();
  virtual void v8b();
  virtual NiAVObject *Get3D();
  char pad30[0x20];
  IKeywordFormBase keywords;
  ActorValueOwner avOwner;
  char pad60[0x58];
  TESObjectCELL *pParentCell;
  char padC0[0x30];
  LoadedRefData *pLoadedData;
  char padF8[8];
  ExtraDataList *extraList;
  bool IsSpline() const;
  void SetLinkedRef(TESObjectREFR *apRef, BGSKeyword *apKeyword);
  bool Is3DActive() const {
    if (pLoadedData)
      return pLoadedData->QActive();
    return false;
  }
  TESObjectCELL *GetParentCell() const { return pParentCell; }
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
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
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

extern unsigned DAT_1438cce04;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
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
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {};
typedef BSPointerHandleSmartPointer<ReferenceHandles> RefrPointer;

class ActorValue {
public:
  char pad[0x400];
  ActorValueInfo *pInfo;
};
extern ActorValue &FUN_14006b1f0();
class bhkWorld {
public:
  char pad[0x60];
  hknpBSWorld *pWorld;
};

extern bool FUN_1401f2e00(TESObjectREFR const &arRefr);
extern bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);
extern TESObjectREFR *FUN_14008e480(ExtraDataList *self, BGSKeyword *apKeyword, TESObjectREFR *apFindAfter);
extern void FUN_140d241c0(const RefrHandle &ahRef);
extern bool FUN_141d70d60(NiAVObject *apObject, bool abRecurse, bool abForce);
extern void FUN_140200f50(TESObjectREFR &arSpline);
extern void FUN_140218320(TESObjectREFR &arItem);

extern RefrHandle DAT_1458dfdbc;
extern RefrHandle DAT_1458dfdac;
extern RefrHandle DAT_1458dfdb4;
extern RefrHandle DAT_1458dfdb8;
extern unsigned DAT_1458df5f4;
extern unsigned DAT_1458df5fc;
extern unsigned DAT_1458df600;
extern BGSKeyword *DAT_1458df8e0;
extern BGSKeyword *DAT_1458df790;
extern TESForm *DAT_1458df6b0;

__forceinline bool IsPowerRelated(TESObjectREFR &arRefr) {
  ActorValueInfo &rInfo = *FUN_14006b1f0().pInfo;
  return arRefr.avOwner.GetActorValue(rInfo) != 0.0f || arRefr.keywords.HasKeyword(DAT_1458df8e0, 0);
}

__forceinline void RemoveLinkedChild(TESObjectREFR &arRefr) {
  BGSKeyword *pKeyword = DAT_1458df6b0 && DAT_1458df6b0->cFormType == 4 ? static_cast<BGSKeyword *>(DAT_1458df6b0) : 0;
  if (pKeyword) {
    TESObjectREFR *pchild = FUN_14008e480(arRefr.extraList, pKeyword, 0);
    if (pchild) {
      pchild->SetLinkedRef(0, pKeyword);
      FUN_140d241c0(pchild->GetHandle());
    }
  }
}

namespace Workshop {
struct ContextData {
  char pad[0x10];
};
class ExtraData {
public:
  char pad[0x10];
};
void FinishDestroyItem(const ContextData &arContext, RefrPointer &arspRefr, bool aRemovingAttachedWire);
} // namespace Workshop
extern void FUN_1401f69c0(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void FUN_1401f7440(Workshop::ExtraData *self, TESObjectREFR &arRefr0, TESObjectREFR &arRefr1, TESObjectREFR *apConnectionRefr, bool abUpdatePowerOnRemoval);
extern void FUN_1402013c0(bool abEnable, Workshop::ContextData const &arContext);
extern void FUN_140207b10(Workshop::ContextData const &arContext, RefrPointer &arspRefr, bool aPreExisting, bool aRemovingAttachedWire, bool aBatch);

struct SplineLinks {
  RefrHandle &endpoint1;
  unsigned &linkType1;
  RefrHandle &endpoint2;
  unsigned &linkType2;
};
extern void FUN_140227a60(ExtraDataList *, SplineLinks &);

__forceinline void GatherSplineLinks(ExtraDataList *apList, RefrHandle &arEndpoint1, unsigned &arLinkType1, RefrHandle &arEndpoint2, unsigned &arLinkType2) {
  SplineLinks gatherWiresFunc = {arEndpoint1, arLinkType1, arEndpoint2, arLinkType2};
  FUN_140227a60(apList, gatherWiresFunc);
}
template <class T> class ArrayIterator {
  T *current;

public:
  ArrayIterator(T *p) : current(p) {}
  ArrayIterator(const ArrayIterator &rhs) : current(rhs.current) {}
  T &operator*() const { return *current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &rhs) const { return current != rhs.current; }
};
namespace SplineUtils {
class GatherDirectlyConnectedSplines : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~GatherDirectlyConnectedSplines() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  bool empty() const { return size == 0; }
  ArrayIterator<RefrHandle> begin() const {
    return empty() ? 0 : static_cast<RefrHandle *>(data);
  }
  ArrayIterator<RefrHandle> end() const {
    return empty() ? 0 : static_cast<RefrHandle *>(data) + size;
  }
};
} // namespace SplineUtils
extern void FUN_140227500(ExtraDataList *self, SplineUtils::GatherDirectlyConnectedSplines &arFunc);

struct ContextPowerLinks {
  const Workshop::ContextData *&context;
  unsigned &count;
};
extern void FUN_140226520(ExtraDataList *self, ContextPowerLinks &arFunc, BGSKeyword *apKeyword);
__forceinline void NotifyPowerLinks(const Workshop::ContextData &arContext, TESObjectREFR *apRefr, BGSKeyword *apKeyword) {
  const Workshop::ContextData *pContext = &arContext;
  __declspec(align(8)) unsigned uiCount = 0; // Q14: the game's frame gives the counter its own 8-byte slot
  if (apRefr && apKeyword) {
    ContextPowerLinks powerLinks = {pContext, uiCount};
    FUN_140226520(apRefr->extraList, powerLinks, apKeyword);
  }
}
struct AabbStorage {
  __declspec(align(16)) float bounds[8];
};
struct AabbVisitor {
  AabbStorage &aabb;
};
extern void FUN_14022b520(NiAVObject *apObject, AabbVisitor &arVisit);
extern void FUN_1414c0960(hknpBSWorld *self, AabbStorage const &aabb);
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) : world(w), mode(access) {
    if (!DAT_146a8d539) {
      if (world) {
        if (mode == Write)
          FUN_141d6d890(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

// src: PC_PDB_2019 0x140207eb0
void Workshop::FinishDestroyItem(const ContextData &arContext, RefrPointer &arspRefr, bool aRemovingAttachedWire) {
  if (arspRefr.m_pObject) {
    NiPointer<TESObjectREFR> spworkshop;
    ReferenceHandles::GetSmartPointer(DAT_1458dfdbc, spworkshop);
    ExtraData *pWorkshopExtra = spworkshop.m_pObject ? reinterpret_cast<ExtraData *>(spworkshop->extraList->Get(0xbf)) : 0;
    bool bSpline = arspRefr->IsSpline();
    if (arspRefr->Get3D() && arspRefr->pParentCell && FUN_1401f2e00(*arspRefr.m_pObject) && pWorkshopExtra && !bSpline) {
      FUN_1401f69c0(pWorkshopExtra, *arspRefr.m_pObject);
    } else if (bSpline) {
      NiPointer<TESObjectREFR> spwire;
      ReferenceHandles::GetSmartPointer(DAT_1458dfdac, spwire);
      if (spwire.m_pObject) {
        RefrHandle invalid;
        DAT_1458df5f4 = 0;
        DAT_1458df600 = 0;
        DAT_1458df5fc = 0;
        DAT_1458dfdac = invalid;
        DAT_1458dfdb8 = invalid;
        DAT_1458dfdb4 = invalid;
        FUN_1402013c0(false, arContext);
      }
      if (!aRemovingAttachedWire) {
        unsigned linkType1 = 0;
        unsigned linkType2 = 0;
        RefrHandle hendpoint2;
        RefrHandle hendpoint1;
        GatherSplineLinks(arspRefr->extraList, hendpoint1, linkType1, hendpoint2, linkType2);
        FUN_140200f50(*arspRefr.m_pObject);
        NiPointer<TESObjectREFR> spendPoint1;
        ReferenceHandles::GetSmartPointer(hendpoint1, spendPoint1);
        NiPointer<TESObjectREFR> spendPoint2;
        ReferenceHandles::GetSmartPointer(hendpoint2, spendPoint2);
        if (pWorkshopExtra && spendPoint1.m_pObject && spendPoint2.m_pObject)
          FUN_1401f7440(pWorkshopExtra, *spendPoint1.m_pObject, *spendPoint2.m_pObject, arspRefr.m_pObject, true);
      } else {
        FUN_140200f50(*arspRefr.m_pObject);
      }
      FUN_141d70d60(arspRefr->Get3D(), true, true);
    }
    if (IsPowerRelated(*arspRefr.m_pObject)) {
      SplineUtils::GatherDirectlyConnectedSplines handles;
      FUN_140227500(arspRefr->extraList, handles);
      ArrayIterator<RefrHandle> it = handles.begin();
      ArrayIterator<RefrHandle> *pIt = &it; // Q14: keeps the iterator in memory as the game does
      for (ArrayIterator<RefrHandle> itEnd = handles.end(); *pIt != itEnd; ++*pIt) {
        RefrHandle hspline = **pIt;
        RefrPointer spspline;
        ReferenceHandles::GetSmartPointer(hspline, spspline);
        if (spspline.m_pObject)
          FUN_140207b10(arContext, spspline, true, true, true);
      }
    }
    FUN_140218320(*arspRefr.m_pObject);
    if (DAT_1458df790)
      arspRefr->SetLinkedRef(0, DAT_1458df790);
    NotifyPowerLinks(arContext, arspRefr.m_pObject, DAT_1458df790);
    RemoveLinkedChild(*arspRefr.m_pObject);
    TESObjectCELL *pCell;
    if (arspRefr->Is3DActive() && (pCell = arspRefr->GetParentCell()) != 0) {
      bhkWorld *pbhkWorld = FUN_1403b49a0(pCell);
      if (pbhkWorld && pbhkWorld->pWorld) {
        hknpBSWorld *pWorld = pbhkWorld->pWorld;
        WorldLock lock(pWorld);
        AabbStorage refrAabb;
        AabbVisitor visit = {refrAabb};
        FUN_14022b520(arspRefr->Get3D(), visit);
        FUN_1414c0960(pWorld, refrAabb);
      }
    }
  }
}
}   // namespace f4m_140207eb0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
